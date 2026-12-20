const std = @import("std");

pub fn build(b: *std.Build) void {
    // Default target: universal Linux x64 GLIBC 2.31+ (compatible Ubuntu 20.04+/Debian 11+)
    const target = b.standardTargetOptions(.{
        .default_target = .{
            .cpu_arch = .x86_64,
            .os_tag = .linux,
            .abi = .gnu,
            .glibc_version = .{ .major = 2, .minor = 31, .patch = 0 },
        },
    });
    const optimize = b.standardOptimizeOption(.{
        .preferred_optimize_mode = .ReleaseFast,
    });

    const mantle_mod = b.createModule(.{
        .root_source_file = b.path("../../sdk/zig/mantle.zig"),
        .target = target,
        .optimize = optimize,
    });
    mantle_mod.addIncludePath(b.path("../../sdk/include"));

    const lib_mod = b.createModule(.{
        .root_source_file = b.path("src/main.zig"),
        .target = target,
        .optimize = optimize,
    });
    lib_mod.addIncludePath(b.path("../../sdk/include"));
    lib_mod.addImport("mantle", mantle_mod);

    const lib = b.addLibrary(.{
        .linkage = .dynamic,
        .name = "mantle_zig_starter",
        .root_module = lib_mod,
    });
    lib.linkLibC();
    b.installArtifact(lib);
}
