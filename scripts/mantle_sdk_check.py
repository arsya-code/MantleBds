#!/usr/bin/env python3
"""
MantleBDS Community Plugin Validator & .mpl Packager CLI.

Usage:
  # Validate a .mpl bundle before release or deployment:
  python3 scripts/mantle_sdk_check.py MyPlugin.mpl [--max-glibc 2.36] [--json]

  # Package a .so + mantle-plugin.json (+ optional defaults/, resource_pack/, behavior_pack/) into .mpl:
  python3 scripts/mantle_sdk_check.py --pack build/MyPlugin.so --manifest mantle-plugin.json \\
      [--defaults defaults/] [--resource-pack resource_pack/] [--behavior-pack behavior_pack/] \\
      -o dist/MyPlugin-1.0.0.mpl
"""
import argparse
import hashlib
import json
import pathlib
import re
import struct
import sys
import zipfile

KNOWN_CAPABILITIES = {
    "native_block_access", "native_chunk_query", "native_pre_damage", "native_pre_login",
    "native_anti_dupe", "native_commands", "native_ui_packets", "fake_seed", "anti_xray",
    "packet_vtable_hooks", "item_stack_request", "animate_hook", "client_loaded_hook",
    "command_send_filter", "container_close_hook", "login_packet_hook", "inv_tx_hook",
    "chunk_view_hook", "chunk_radius_hook", "auth_input_hook", "player_action_hook",
    "player_skin_hook", "abilities_hook", "move_player_hook", "actor_event_hook",
    "level_event_hook", "mob_effect_hook", "block_actor_data_hook", "modal_form_resp_hook",
    "native_scoreboard", "bridge_inspector", "sqlite", "mysql", "tls_openssl",
    "websocket", "hot_reload", "http_server", "packs",
}

SENSITIVE_SYMBOLS = (
    "system", "popen", "execve", "execl", "execvp",
    "fork", "vfork", "mprotect", "ptrace", "dlopen",
)


def is_safe_zip_path(path: str) -> bool:
    if not path or len(path) > 512:
        return False
    if path.startswith("/") or path.startswith("\\") or "\\" in path or "\x00" in path:
        return False
    trimmed = path[:-1] if path.endswith("/") else path
    if not trimmed:
        return True
    for seg in trimmed.split("/"):
        if seg in ("..", "."):
            return False
    return True


def bytes_contain_cstring(data: bytes, sym: str) -> bool:
    needle = b"\x00" + sym.encode("ascii") + b"\x00"
    return needle in data


def parse_ver_tuple(ver: str):
    parts = ver.strip().split(".")
    try:
        return (int(parts[0]), int(parts[1]))
    except (ValueError, IndexError):
        return (0, 0)


def audit_elf(elf_bytes: bytes, max_glibc_allowed: str):
    errors = []
    warnings = []
    info = {
        "validElf64X64": False,
        "hasOnLoad": False,
        "hasGetInfo": False,
        "hasOnUnload": False,
        "maxGlibc": "",
        "sensitiveSymbols": [],
    }
    if len(elf_bytes) < 64:
        errors.append("Binary too small to be a valid ELF64 shared library.")
        return info, errors, warnings
    if elf_bytes[:4] != b"\x7fELF":
        errors.append("Invalid ELF magic bytes.")
        return info, errors, warnings
    if elf_bytes[4] != 2:
        errors.append("Not a 64-bit ELF (EI_CLASS != 2).")
    if elf_bytes[5] != 1:
        errors.append("Not Little-Endian ELF.")
    e_type, e_machine = struct.unpack_from("<HH", elf_bytes, 16)
    if e_type != 3:
        errors.append(f"Not a shared library ELF (e_type={e_type}, expected ET_DYN=3).")
    if e_machine != 62:
        errors.append(f"Not x86_64 architecture (e_machine={e_machine}, expected EM_X86_64=62).")
    if errors:
        return info, errors, warnings

    info["validElf64X64"] = True
    info["hasOnLoad"] = bytes_contain_cstring(elf_bytes, "Mantle_OnLoad")
    info["hasGetInfo"] = bytes_contain_cstring(elf_bytes, "Mantle_GetInfo")
    info["hasOnUnload"] = bytes_contain_cstring(elf_bytes, "Mantle_OnUnload")

    if not info["hasOnLoad"]:
        errors.append("Required C ABI entrypoint 'Mantle_OnLoad' not found in binary.")

    glibc_matches = re.findall(rb"GLIBC_(\d+\.\d+)", elf_bytes)
    best_ver = (0, 0)
    best_str = ""
    for m in glibc_matches:
        s = m.decode("ascii", errors="ignore")
        t = parse_ver_tuple(s)
        if 2 <= t[0] <= 9 and t > best_ver:
            best_ver = t
            best_str = s
    info["maxGlibc"] = best_str
    allowed_tuple = parse_ver_tuple(max_glibc_allowed)
    if best_ver > allowed_tuple and allowed_tuple != (0, 0):
        warnings.append(
            f"Binary requires GLIBC_{best_str} (> {max_glibc_allowed}); "
            "build inside gcc:12-bookworm or gcc:11-bullseye for hosting compatibility."
        )

    found_sens = [sym for sym in SENSITIVE_SYMBOLS if bytes_contain_cstring(elf_bytes, sym)]
    info["sensitiveSymbols"] = found_sens
    if found_sens:
        warnings.append(f"Sensitive ELF symbols detected: {', '.join(found_sens)}")

    return info, errors, warnings


def validate_manifest(manifest_text: str):
    errors = []
    warnings = []
    try:
        data = json.loads(manifest_text)
    except json.JSONDecodeError as e:
        return None, [f"Invalid mantle-plugin.json: {e}"], warnings
    if not isinstance(data, dict):
        return None, ["mantle-plugin.json root must be a JSON object."], warnings

    for req_key in ("name", "version"):
        if not isinstance(data.get(req_key), str) or not data[req_key].strip():
            errors.append(f"Manifest missing required non-empty string field '{req_key}'.")

    api_ver = data.get("apiVersion", 1)
    if api_ver != 1:
        errors.append(f"Unsupported apiVersion={api_ver} (current MantleAPI version is 1).")

    req_caps = data.get("requiredCapabilities", [])
    if not isinstance(req_caps, list):
        errors.append("Manifest 'requiredCapabilities' must be an array of strings.")
    else:
        for cap in req_caps:
            if not isinstance(cap, str) or cap not in KNOWN_CAPABILITIES:
                warnings.append(f"Unknown capability '{cap}' in requiredCapabilities.")

    return data, errors, warnings


def check_plugin(path: pathlib.Path, max_glibc: str):
    raw = path.read_bytes()
    sha256 = hashlib.sha256(raw).hexdigest()
    is_bundle = path.suffix == ".mpl" or zipfile.is_zipfile(path)

    report = {
        "file": path.name,
        "format": ".mpl" if is_bundle else ".so",
        "size": len(raw),
        "sha256": sha256,
        "manifest": None,
        "elf": None,
        "bundle": None,
        "errors": [],
        "warnings": [],
        "ok": False,
    }

    elf_bytes = raw
    if is_bundle:
        try:
            with zipfile.ZipFile(path, "r") as zf:
                entries = zf.infolist()
                if len(entries) > 65534:
                    report["errors"].append(f"Too many ZIP entries ({len(entries)} > 65534).")
                names = []
                for zi in entries:
                    if not is_safe_zip_path(zi.filename):
                        report["errors"].append(f"Unsafe path in .mpl: {zi.filename}")
                    unix_mode = (zi.external_attr >> 16) & 0xF000
                    if unix_mode == 0xA000:
                        report["errors"].append(f"Symlink entry rejected in .mpl: {zi.filename}")
                    names.append(zi.filename)

                if "mantle-plugin.json" not in names:
                    report["errors"].append("Missing required 'mantle-plugin.json' at root of .mpl.")
                else:
                    m_text = zf.read("mantle-plugin.json").decode("utf-8", errors="replace")
                    m_data, m_err, m_warn = validate_manifest(m_text)
                    report["manifest"] = m_data
                    report["errors"].extend(m_err)
                    report["warnings"].extend(m_warn)

                bin_entry = None
                if "bin/linux-x64.so" in names:
                    bin_entry = "bin/linux-x64.so"
                else:
                    root_sos = [n for n in names if "/" not in n and n.endswith(".so")]
                    if root_sos:
                        bin_entry = root_sos[0]

                if not bin_entry:
                    report["errors"].append("Missing 'bin/linux-x64.so' inside .mpl.")
                    elf_bytes = b""
                else:
                    elf_bytes = zf.read(bin_entry)

                defaults = [n for n in names if n.startswith("defaults/") and not n.endswith("/")]
                rp_files = [n for n in names if n.startswith("resource_pack/") and not n.endswith("/")]
                bp_files = [n for n in names if n.startswith("behavior_pack/") and not n.endswith("/")]
                has_rp = len(rp_files) > 0
                has_bp = len(bp_files) > 0
                bp_has_scripts = any(
                    n.lower().startswith("behavior_pack/scripts/") or n.lower().endswith(".js")
                    for n in bp_files
                )
                if has_rp and "resource_pack/manifest.json" not in rp_files:
                    report["errors"].append("resource_pack/ is missing required 'resource_pack/manifest.json'.")
                if has_bp and "behavior_pack/manifest.json" not in bp_files:
                    report["errors"].append("behavior_pack/ is missing required 'behavior_pack/manifest.json'.")
                if bp_has_scripts:
                    report["warnings"].append(
                        "behavior_pack/ contains JavaScript files (scripts/*.js) — server admins will be notified during inspect."
                    )

                report["bundle"] = {
                    "entries": len(entries),
                    "binaryEntry": bin_entry,
                    "defaultFiles": len(defaults),
                    "hasResourcePack": has_rp,
                    "hasBehaviorPack": has_bp,
                    "behaviorPackHasScripts": bp_has_scripts,
                }
        except zipfile.BadZipFile as e:
            report["errors"].append(f"Corrupt .mpl ZIP archive: {e}")
            elf_bytes = b""
    else:
        report["errors"].append(
            "Raw .so files are no longer accepted by MantleBDS PluginLoader. "
            "Package into a .mpl bundle using --pack."
        )

    if elf_bytes:
        elf_info, e_err, e_warn = audit_elf(elf_bytes, max_glibc)
        report["elf"] = elf_info
        report["errors"].extend(e_err)
        report["warnings"].extend(e_warn)

    report["ok"] = len(report["errors"]) == 0
    return report


def pack_bundle(so_path: pathlib.Path, manifest_path: pathlib.Path,
                defaults_dir: pathlib.Path, rp_dir: pathlib.Path,
                bp_dir: pathlib.Path, out_path: pathlib.Path):
    if not so_path.is_file():
        print(f"ERROR: Binary not found: {so_path}", file=sys.stderr)
        return 2
    if not manifest_path.is_file():
        print(f"ERROR: Manifest not found: {manifest_path}", file=sys.stderr)
        return 2

    m_data, m_err, _ = validate_manifest(manifest_path.read_text(encoding="utf-8"))
    if m_err:
        for e in m_err:
            print(f"ERROR: {e}", file=sys.stderr)
        return 1

    out_path.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(out_path, "w", compression=zipfile.ZIP_DEFLATED) as zf:
        zf.write(manifest_path, "mantle-plugin.json")
        zf.write(so_path, "bin/linux-x64.so")
        if defaults_dir and defaults_dir.is_dir():
            for p in sorted(defaults_dir.rglob("*")):
                if p.is_file():
                    rel = p.relative_to(defaults_dir).as_posix()
                    zf.write(p, f"defaults/{rel}")
        if rp_dir and rp_dir.is_dir():
            for p in sorted(rp_dir.rglob("*")):
                if p.is_file():
                    rel = p.relative_to(rp_dir).as_posix()
                    zf.write(p, f"resource_pack/{rel}")
        if bp_dir and bp_dir.is_dir():
            for p in sorted(bp_dir.rglob("*")):
                if p.is_file():
                    rel = p.relative_to(bp_dir).as_posix()
                    zf.write(p, f"behavior_pack/{rel}")

    print(f"Packed {out_path} ({m_data.get('name')} v{m_data.get('version')})")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description="MantleBDS Plugin SDK Validator & .mpl Packager")
    parser.add_argument("target", nargs="?", help="Path to .mpl bundle to validate")
    parser.add_argument("--max-glibc", default="2.36", help="Max recommended GLIBC version (default: 2.36)")
    parser.add_argument("--json", action="store_true", help="Output report as JSON")
    parser.add_argument("--pack", help="Path to compiled linux-x64 .so to package into .mpl")
    parser.add_argument("--manifest", help="Path to mantle-plugin.json (required with --pack)")
    parser.add_argument("--defaults", help="Optional directory of default config/lang files")
    parser.add_argument("--resource-pack", help="Optional directory of companion resource pack")
    parser.add_argument("--behavior-pack", help="Optional directory of companion behavior pack")
    parser.add_argument("-o", "--output", help="Output .mpl path (required with --pack)")
    args = parser.parse_args()

    if args.pack:
        if not args.manifest or not args.output:
            print("ERROR: --pack requires --manifest and -o/--output.", file=sys.stderr)
            return 2
        rc = pack_bundle(
            pathlib.Path(args.pack),
            pathlib.Path(args.manifest),
            pathlib.Path(args.defaults) if args.defaults else None,
            pathlib.Path(args.resource_pack) if args.resource_pack else None,
            pathlib.Path(args.behavior_pack) if args.behavior_pack else None,
            pathlib.Path(args.output),
        )
        if rc != 0:
            return rc
        target_path = pathlib.Path(args.output)
    else:
        if not args.target:
            parser.print_help()
            return 2
        target_path = pathlib.Path(args.target)

    if not target_path.is_file():
        print(f"ERROR: File not found: {target_path}", file=sys.stderr)
        return 2

    rep = check_plugin(target_path, args.max_glibc)
    if args.json:
        print(json.dumps(rep, indent=2))
    else:
        print(f"=== Mantle SDK Check: {rep['file']} ===")
        print(f"  Format   : {rep['format']} ({rep['size']} bytes)")
        print(f"  SHA-256  : {rep['sha256']}")
        if rep["bundle"]:
            b = rep["bundle"]
            bp_desc = "NO"
            if b.get("hasBehaviorPack"):
                bp_desc = "YES [WARN: scripts/*.js]" if b.get("behaviorPackHasScripts") else "YES (data-only)"
            print(f"  Bundle   : {b['entries']} entries, binary={b['binaryEntry']}, "
                  f"defaults={b['defaultFiles']}, resource_pack={'YES' if b['hasResourcePack'] else 'NO'}, "
                  f"behavior_pack={bp_desc}")
        if rep["manifest"]:
            m = rep["manifest"]
            print(f"  Manifest : {m.get('name', '?')} v{m.get('version', '?')} by {m.get('author', 'Unknown')} "
                  f"(apiVersion={m.get('apiVersion', 1)})")
            caps = m.get("requiredCapabilities", [])
            if caps:
                print(f"  Caps     : {', '.join(caps)}")
        if rep["elf"]:
            e = rep["elf"]
            print(f"  ELF      : ELF64 x86_64 (OnLoad={'OK' if e['hasOnLoad'] else 'MISSING'}, "
                  f"GetInfo={'OK' if e['hasGetInfo'] else 'opt'}, OnUnload={'OK' if e['hasOnUnload'] else 'opt'})")
            print(f"  GLIBC    : {e['maxGlibc'] or 'none detected'} (max allowed: {args.max_glibc})")
            print(f"  Audit    : {'Clean' if not e['sensitiveSymbols'] else ', '.join(e['sensitiveSymbols'])}")
        for w in rep["warnings"]:
            print(f"  [WARN]   {w}")
        for err in rep["errors"]:
            print(f"  [ERROR]  {err}")
        print(f"  Verdict  : {'PASS (READY FOR RELEASE)' if rep['ok'] else 'FAIL'}")

    return 0 if rep["ok"] else 1


if __name__ == "__main__":
    sys.exit(main())
