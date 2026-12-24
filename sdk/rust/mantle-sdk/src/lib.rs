//! Official Rust SDK for **MantleBDS** (`MantleAPI v1`).
//!
//! Zero external crate dependencies, 100% native C ABI performance, panic-safe
//! FFI boundaries, and RAII handles (`ScopedListener`, `ScopedTask`).

pub mod ffi;

use std::ffi::{c_char, c_void, CStr, CString};

/// Convert a C string pointer safely into an owned `String`.
pub fn cstr_to_string(ptr: *const c_char) -> String {
    if ptr.is_null() {
        return String::new();
    }
    unsafe { CStr::from_ptr(ptr).to_string_lossy().into_owned() }
}

fn fixed_cstr_to_string(buf: &[c_char]) -> String {
    let bytes: Vec<u8> = buf
        .iter()
        .take_while(|&&c| c != 0)
        .map(|&c| c as u8)
        .collect();
    String::from_utf8_lossy(&bytes).into_owned()
}

fn to_cstring(s: &str) -> CString {
    CString::new(s.replace('\0', "")).unwrap_or_else(|_| CString::new("").unwrap())
}

/// Safe handle to the live `MantleServerContext`.
#[derive(Clone, Copy)]
pub struct Server {
    ctx: *const ffi::MantleServerContext,
}

unsafe impl Send for Server {}
unsafe impl Sync for Server {}

impl Server {
    /// Wrap a raw `MantleServerContext*` passed to `Mantle_OnLoad`.
    pub unsafe fn from_raw(ctx: *const ffi::MantleServerContext) -> Option<Self> {
        if ctx.is_null() {
            return None;
        }
        let r = &*ctx;
        if r.apiVersion != ffi::MANTLE_API_VERSION {
            return None;
        }
        Some(Self { ctx })
    }

    pub fn raw(&self) -> *const ffi::MantleServerContext {
        self.ctx
    }

    pub fn mantle_version(&self) -> String {
        unsafe { cstr_to_string((*self.ctx).mantleVersion) }
    }

    pub fn logger(&self, plugin_name: &'static str) -> Logger {
        Logger {
            api: unsafe { (*self.ctx).logger },
            plugin_name,
        }
    }

    pub fn commands(&self) -> Commands {
        Commands {
            api: unsafe { (*self.ctx).commands },
        }
    }

    pub fn players(&self) -> Players {
        Players {
            api: unsafe { (*self.ctx).players },
        }
    }

    pub fn worlds(&self) -> Worlds {
        Worlds {
            api: unsafe { (*self.ctx).worlds },
        }
    }

    pub fn events(&self) -> Events {
        Events {
            api: unsafe { (*self.ctx).events },
        }
    }

    pub fn scheduler(&self) -> Scheduler {
        Scheduler {
            api: unsafe { (*self.ctx).scheduler },
        }
    }

    pub fn permissions(&self) -> Permissions {
        Permissions {
            api: unsafe { (*self.ctx).permissions },
        }
    }

    pub fn scoreboard(&self) -> Scoreboard {
        Scoreboard {
            api: unsafe { (*self.ctx).scoreboard },
        }
    }

    pub fn storage(&self) -> Storage {
        Storage {
            api: unsafe { (*self.ctx).storage },
        }
    }

    pub fn diagnostics(&self) -> Diagnostics {
        Diagnostics {
            api: unsafe { (*self.ctx).diagnostics },
        }
    }
}

/// Domain: `MantleLoggerApi`
#[derive(Clone, Copy)]
pub struct Logger {
    api: *const ffi::MantleLoggerApi,
    plugin_name: &'static str,
}

impl Logger {
    pub fn info(&self, msg: &str) {
        if self.api.is_null() {
            return;
        }
        let p = to_cstring(self.plugin_name);
        let m = to_cstring(msg);
        unsafe {
            if let Some(f) = (*self.api).info {
                f(p.as_ptr(), m.as_ptr());
            }
        }
    }

    pub fn warn(&self, msg: &str) {
        if self.api.is_null() {
            return;
        }
        let p = to_cstring(self.plugin_name);
        let m = to_cstring(msg);
        unsafe {
            if let Some(f) = (*self.api).warn {
                f(p.as_ptr(), m.as_ptr());
            }
        }
    }

    pub fn error(&self, msg: &str) {
        if self.api.is_null() {
            return;
        }
        let p = to_cstring(self.plugin_name);
        let m = to_cstring(msg);
        unsafe {
            if let Some(f) = (*self.api).error {
                f(p.as_ptr(), m.as_ptr());
            }
        }
    }

    pub fn debug(&self, msg: &str) {
        if self.api.is_null() {
            return;
        }
        let p = to_cstring(self.plugin_name);
        let m = to_cstring(msg);
        unsafe {
            if let Some(f) = (*self.api).debug {
                f(p.as_ptr(), m.as_ptr());
            }
        }
    }
}

/// Domain: `MantleCommandApi`
#[derive(Clone, Copy)]
pub struct Commands {
    api: *const ffi::MantleCommandApi,
}

impl Commands {
    pub fn dispatch(&self, cmd: &str, silent: bool) -> bool {
        if self.api.is_null() {
            return false;
        }
        let c = to_cstring(cmd);
        unsafe {
            (*self.api)
                .dispatchCommand
                .map_or(false, |f| f(c.as_ptr(), silent))
        }
    }

    pub fn register_console(
        &self,
        name: &str,
        description: &str,
        handler: ffi::MantleConsoleCommandHandler,
    ) -> bool {
        if self.api.is_null() {
            return false;
        }
        let n = to_cstring(name);
        let d = to_cstring(description);
        unsafe {
            (*self.api)
                .registerConsole
                .map_or(false, |f| f(n.as_ptr(), d.as_ptr(), handler, std::ptr::null_mut()))
        }
    }

    pub fn register_chat(
        &self,
        name: &str,
        description: &str,
        handler: ffi::MantleChatCommandHandler,
    ) -> bool {
        if self.api.is_null() {
            return false;
        }
        let n = to_cstring(name);
        let d = to_cstring(description);
        unsafe {
            (*self.api).registerChatCommand.map_or(false, |f| {
                f(n.as_ptr(), d.as_ptr(), handler, std::ptr::null_mut())
            })
        }
    }
}

/// Safe snapshot of an online player.
#[derive(Clone, Debug)]
pub struct PlayerInfo {
    pub name: String,
    pub xuid: String,
    pub dimension: String,
    pub x: f64,
    pub y: f64,
    pub z: f64,
    pub health: f32,
    pub max_health: f32,
    pub gamemode: i32,
    pub online: bool,
}

/// Domain: `MantlePlayerApi`
#[derive(Clone, Copy)]
pub struct Players {
    api: *const ffi::MantlePlayerApi,
}

impl Players {
    pub fn send_message(&self, player: &str, msg: &str) -> bool {
        if self.api.is_null() {
            return false;
        }
        let p = to_cstring(player);
        let m = to_cstring(msg);
        unsafe {
            (*self.api)
                .sendMessage
                .map_or(false, |f| f(p.as_ptr(), m.as_ptr()))
        }
    }

    pub fn send_action_bar(&self, player: &str, msg: &str) -> bool {
        if self.api.is_null() {
            return false;
        }
        let p = to_cstring(player);
        let m = to_cstring(msg);
        unsafe {
            (*self.api)
                .sendActionBar
                .map_or(false, |f| f(p.as_ptr(), m.as_ptr()))
        }
    }

    pub fn kick(&self, player: &str, reason: &str) -> bool {
        if self.api.is_null() {
            return false;
        }
        let p = to_cstring(player);
        let r = to_cstring(reason);
        unsafe {
            (*self.api)
                .kick
                .map_or(false, |f| f(p.as_ptr(), r.as_ptr()))
        }
    }

    pub fn online_players(&self) -> Vec<PlayerInfo> {
        if self.api.is_null() {
            return Vec::new();
        }
        let mut buf: Vec<ffi::MantlePlayerState> =
            vec![unsafe { std::mem::zeroed() }; 128];
        let count = unsafe {
            (*self.api)
                .getOnlinePlayers
                .map_or(0, |f| f(buf.as_mut_ptr(), buf.len()))
        };
        buf.into_iter()
            .take(count)
            .map(|s| PlayerInfo {
                name: fixed_cstr_to_string(&s.name),
                xuid: fixed_cstr_to_string(&s.xuid),
                dimension: fixed_cstr_to_string(&s.dimension),
                x: s.x,
                y: s.y,
                z: s.z,
                health: s.health,
                max_health: s.maxHealth,
                gamemode: s.gamemode,
                online: s.online,
            })
            .collect()
    }
}

/// Domain: `MantleWorldApi`
#[derive(Clone, Copy)]
pub struct Worlds {
    api: *const ffi::MantleWorldApi,
}

impl Worlds {
    pub fn set_time(&self, ticks: i32) -> bool {
        if self.api.is_null() {
            return false;
        }
        unsafe { (*self.api).setTime.map_or(false, |f| f(ticks)) }
    }

    pub fn is_chunk_loaded(&self, dimension: &str, cx: i32, cz: i32) -> bool {
        if self.api.is_null() {
            return false;
        }
        let d = to_cstring(dimension);
        unsafe {
            (*self.api)
                .isChunkLoaded
                .map_or(false, |f| f(d.as_ptr(), cx, cz))
        }
    }
}

/// RAII listener handle that automatically unregisters on `Drop`.
pub struct ScopedListener {
    api: *const ffi::MantleEventApi,
    id: u64,
    drop_fn: Option<Box<dyn FnOnce() + Send>>,
}

unsafe impl Send for ScopedListener {}

impl Drop for ScopedListener {
    fn drop(&mut self) {
        if !self.api.is_null() && self.id != 0 {
            unsafe {
                if let Some(unreg) = (*self.api).unregister {
                    unreg(self.id);
                }
            }
            self.id = 0;
        }
        if let Some(f) = self.drop_fn.take() {
            f();
        }
    }
}

/// Domain: `MantleEventApi`
#[derive(Clone, Copy)]
pub struct Events {
    api: *const ffi::MantleEventApi,
}

impl Events {
    pub fn on_tick<F>(&self, cb: F) -> Option<ScopedListener>
    where
        F: Fn(u64, f64) + Send + 'static,
    {
        if self.api.is_null() {
            return None;
        }
        extern "C" fn trampoline<F: Fn(u64, f64) + Send + 'static>(
            tick: u64,
            mspt: f64,
            ud: *mut c_void,
        ) {
            if ud.is_null() {
                return;
            }
            let _ = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| {
                let f = unsafe { &*(ud as *const F) };
                f(tick, mspt);
            }));
        }
        let boxed = Box::into_raw(Box::new(cb));
        let id = unsafe {
            (*self.api)
                .onTick
                .map_or(0, |f| f(trampoline::<F>, boxed as *mut c_void))
        };
        if id == 0 {
            unsafe { drop(Box::from_raw(boxed)) };
            return None;
        }
        let ptr_addr = boxed as usize;
        Some(ScopedListener {
            api: self.api,
            id,
            drop_fn: Some(Box::new(move || unsafe {
                drop(Box::from_raw(ptr_addr as *mut F));
            })),
        })
    }

    pub fn on_player_join<F>(&self, priority: ffi::MantleEventPriority, cb: F) -> Option<ScopedListener>
    where
        F: Fn(&str, &str) + Send + 'static,
    {
        if self.api.is_null() {
            return None;
        }
        extern "C" fn trampoline<F: Fn(&str, &str) + Send + 'static>(
            ev: *const ffi::MantlePlayerJoinEvent,
            ud: *mut c_void,
        ) {
            if ev.is_null() || ud.is_null() {
                return;
            }
            let _ = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| {
                let name = unsafe { cstr_to_string((*ev).playerName) };
                let xuid = unsafe { cstr_to_string((*ev).xuid) };
                let f = unsafe { &*(ud as *const F) };
                f(&name, &xuid);
            }));
        }
        let boxed = Box::into_raw(Box::new(cb));
        let id = unsafe {
            (*self.api)
                .onPlayerJoin
                .map_or(0, |f| f(trampoline::<F>, priority, boxed as *mut c_void))
        };
        if id == 0 {
            unsafe { drop(Box::from_raw(boxed)) };
            return None;
        }
        let ptr_addr = boxed as usize;
        Some(ScopedListener {
            api: self.api,
            id,
            drop_fn: Some(Box::new(move || unsafe {
                drop(Box::from_raw(ptr_addr as *mut F));
            })),
        })
    }
}

/// Domain: `MantleSchedulerApi`
#[derive(Clone, Copy)]
pub struct Scheduler {
    api: *const ffi::MantleSchedulerApi,
}

impl Scheduler {
    pub fn is_primary_thread(&self) -> bool {
        if self.api.is_null() {
            return false;
        }
        unsafe { (*self.api).isPrimaryThread.map_or(false, |f| f()) }
    }
}

/// Domain: `MantlePermissionApi`
#[derive(Clone, Copy)]
pub struct Permissions {
    api: *const ffi::MantlePermissionApi,
}

impl Permissions {
    pub fn has_permission(&self, name_or_xuid: &str, perm: &str) -> bool {
        if self.api.is_null() {
            return false;
        }
        let n = to_cstring(name_or_xuid);
        let p = to_cstring(perm);
        unsafe {
            (*self.api)
                .hasPermission
                .map_or(false, |f| f(n.as_ptr(), p.as_ptr()))
        }
    }
}

/// Domain: `MantleScoreboardApi`
#[derive(Clone, Copy)]
pub struct Scoreboard {
    api: *const ffi::MantleScoreboardApi,
}

impl Scoreboard {
    pub fn set_score(&self, objective: &str, target: &str, score: i32) -> bool {
        if self.api.is_null() {
            return false;
        }
        let o = to_cstring(objective);
        let t = to_cstring(target);
        unsafe {
            (*self.api)
                .setScore
                .map_or(false, |f| f(o.as_ptr(), t.as_ptr(), score))
        }
    }
}

/// Domain: `MantleStorageApi`
#[derive(Clone, Copy)]
pub struct Storage {
    api: *const ffi::MantleStorageApi,
}

impl Storage {
    pub fn set_world_property(&self, key: &str, value: &str) -> bool {
        if self.api.is_null() {
            return false;
        }
        let t = to_cstring("world");
        let k = to_cstring(key);
        let v = to_cstring(value);
        unsafe {
            (*self.api).setProperty.map_or(false, |f| {
                f(ffi::MANTLE_STORAGE_WORLD, t.as_ptr(), k.as_ptr(), v.as_ptr())
            })
        }
    }

    pub fn get_world_property(&self, key: &str) -> Option<String> {
        if self.api.is_null() {
            return None;
        }
        let t = to_cstring("world");
        let k = to_cstring(key);
        let mut buf = vec![0 as c_char; 1024];
        let ok = unsafe {
            (*self.api).getProperty.map_or(false, |f| {
                f(
                    ffi::MANTLE_STORAGE_WORLD,
                    t.as_ptr(),
                    k.as_ptr(),
                    buf.as_mut_ptr(),
                    buf.len(),
                )
            })
        };
        if ok {
            Some(fixed_cstr_to_string(&buf))
        } else {
            None
        }
    }
}

/// Domain: `MantleDiagnosticsApi`
#[derive(Clone, Copy)]
pub struct Diagnostics {
    api: *const ffi::MantleDiagnosticsApi,
}

impl Diagnostics {
    pub fn stats(&self) -> Option<ffi::MantleStatsSnapshot> {
        if self.api.is_null() {
            return None;
        }
        let mut snap: ffi::MantleStatsSnapshot = unsafe { std::mem::zeroed() };
        unsafe {
            if let Some(f) = (*self.api).getStats {
                f(&mut snap);
                return Some(snap);
            }
        }
        None
    }
}

/// Macro to export a panic-safe `MantlePlugin` (`Mantle_GetInfo`, `Mantle_OnLoad`, `Mantle_OnUnload`).
#[macro_export]
macro_rules! mantle_plugin {
    (
        name: $name:literal,
        version: $version:literal,
        author: $author:literal,
        description: $desc:literal,
        on_load: $on_load:path,
        on_unload: $on_unload:path $(,)?
    ) => {
        static MANTLE_PLUGIN_INFO: $crate::ffi::MantlePluginInfo = $crate::ffi::MantlePluginInfo {
            name: concat!($name, "\0").as_ptr() as *const std::ffi::c_char,
            version: concat!($version, "\0").as_ptr() as *const std::ffi::c_char,
            author: concat!($author, "\0").as_ptr() as *const std::ffi::c_char,
            description: concat!($desc, "\0").as_ptr() as *const std::ffi::c_char,
            depend: std::ptr::null(),
            dependCount: 0,
            softDepend: std::ptr::null(),
            softDependCount: 0,
            apiVersion: $crate::ffi::MANTLE_API_VERSION,
            minMantleVersion: std::ptr::null(),
            loadBefore: std::ptr::null(),
            loadBeforeCount: 0,
            provides: std::ptr::null(),
            providesCount: 0,
            license: std::ptr::null(),
            website: std::ptr::null(),
            reloadable: false,
        };

        #[no_mangle]
        pub extern "C" fn Mantle_GetInfo() -> *const $crate::ffi::MantlePluginInfo {
            &MANTLE_PLUGIN_INFO
        }

        #[no_mangle]
        pub extern "C" fn Mantle_OnLoad(ctx: *const $crate::ffi::MantleServerContext) -> bool {
            std::panic::catch_unwind(|| {
                let Some(server) = (unsafe { $crate::Server::from_raw(ctx) }) else {
                    return false;
                };
                $on_load(server)
            })
            .unwrap_or(false)
        }

        #[no_mangle]
        pub extern "C" fn Mantle_OnUnload(_ctx: *const $crate::ffi::MantleServerContext) {
            let _ = std::panic::catch_unwind(|| {
                $on_unload();
            });
        }
    };
}
