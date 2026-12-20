use mantle_sdk::{ffi, mantle_plugin, ScopedListener, Server};
use std::ffi::{c_char, c_void};
use std::sync::Mutex;

static SERVER: Mutex<Option<Server>> = Mutex::new(None);
static LISTENERS: Mutex<Vec<ScopedListener>> = Mutex::new(Vec::new());

extern "C" fn on_rusthello_cmd(raw_args: *const c_char, _ud: *mut c_void) {
    let args = mantle_sdk::cstr_to_string(raw_args);
    if let Ok(guard) = SERVER.lock() {
        if let Some(srv) = *guard {
            let log = srv.logger("RustStarterPlugin");
            if let Some(stats) = srv.diagnostics().stats() {
                log.info(&format!(
                    "Halo dari Rust! Args='{}' | TPS={:.2} | MSPT={:.2} ms",
                    args, stats.tps, stats.averageMspt
                ));
            } else {
                log.info(&format!("Halo dari Rust! Args='{}'", args));
            }
        }
    }
}

fn on_load(server: Server) -> bool {
    let log = server.logger("RustStarterPlugin");
    log.info(&format!(
        "RustStarterPlugin aktif di MantleBDS v{} (100% native Rust C ABI)!",
        server.mantle_version()
    ));

    if let Ok(mut g) = SERVER.lock() {
        *g = Some(server);
    }

    server
        .commands()
        .register_console("rusthello", "Perintah contoh dari plugin Rust", on_rusthello_cmd);

    let srv_copy = server;
    if let Some(join_listener) =
        server
            .events()
            .on_player_join(ffi::MANTLE_PRIORITY_NORMAL, move |name, _xuid| {
                srv_copy.players().send_message(
                    name,
                    "§a[RustStarter] §fSelamat datang! Plugin ini berjalan 100% native dengan Rust.",
                );
            })
    {
        if let Ok(mut list) = LISTENERS.lock() {
            list.push(join_listener);
        }
    }

    true
}

fn on_unload() {
    if let Ok(mut list) = LISTENERS.lock() {
        list.clear(); // RAII: otomatis unregister semua listener sebelum dlclose()
    }
    if let Ok(mut g) = SERVER.lock() {
        if let Some(srv) = g.take() {
            srv.logger("RustStarterPlugin")
                .info("RustStarterPlugin dimatikan dengan bersih.");
        }
    }
}

mantle_plugin! {
    name: "RustStarterPlugin",
    version: "1.0.0",
    author: "CommunityDev",
    description: "Official Rust native plugin starter for MantleBDS",
    on_load: on_load,
    on_unload: on_unload,
}
