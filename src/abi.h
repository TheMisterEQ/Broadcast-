// Windows x64 bridge adapted from TheMisterEQ/SDRPlusPlus-Priyom.org 2.5.5 (MIT)
// SPDX-License-Identifier: MIT
#define CORE_ALIAS(sym) __asm__(sym)
#define DLLIMPORT extern "C" __declspec(dllimport)
#define EXPORT extern "C" __declspec(dllexport)
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef decltype(sizeof(0)) usize;
struct ImVec2 {
    float x, y;
    ImVec2(float X = 0, float Y = 0) : x(X), y(Y) {}
};
struct ImDrawList;
namespace ModuleManager {
struct ModuleInfo_t {
    const char *name;
    const char *description;
    const char *author;
    const int versionMajor, versionMinor, versionBuild, maxInstances;
};
class Instance {
  public:
    virtual ~Instance() {};
    virtual void postInit() = 0;
    virtual void enable() = 0;
    virtual void disable() = 0;
    virtual bool isEnabled() = 0;
};
} // namespace ModuleManager
struct alignas(8) CoreString {
    u8 bytes[32];
};
struct ContextHook {
    u32 HookId;
    int Type;
    u32 Owner;
    void (*Callback)(void *, ContextHook *);
    void *UserData;
};
static_assert(sizeof(CoreString) == 32 && sizeof(ContextHook) == 32, "SDR++/ImGui x64 ABI");

DLLIMPORT u8 core_waterfall[] CORE_ALIAS("waterfall");
DLLIMPORT u8 core_mod_com[] CORE_ALIAS("modComManager");
DLLIMPORT u8 core_vfo_manager[] CORE_ALIAS("vfoManager");
DLLIMPORT u8 core_menu[] CORE_ALIAS("menu");
DLLIMPORT void *core_stringCopy(void *, const void *)
    CORE_ALIAS("??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QEAA@AEBV01@@Z");
DLLIMPORT void *core_stringFromText(void *, const char *)
    CORE_ALIAS("??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QEAA@QEBD@Z");
DLLIMPORT void core_stringDestroy(void *)
    CORE_ALIAS("??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QEAA@XZ");
DLLIMPORT void menu_register(void *, void *, void (*)(void *), void *, ModuleManager::Instance *)
    CORE_ALIAS("?registerEntry@Menu@@QEAAXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@"
               "P6AXPEAX@Z1PEAVInstance@ModuleManager@@@Z");
DLLIMPORT void menu_remove(void *, void *)
    CORE_ALIAS("?removeEntry@Menu@@QEAAXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z");
DLLIMPORT bool com_exists(void *, void *)
    CORE_ALIAS("?interfaceExists@ModuleComManager@@QEAA_NV?$basic_string@DU?$char_traits@D@std@@V?$allocator@"
               "D@2@@std@@@Z");
DLLIMPORT void *com_moduleName(void *, void *, void *)
    CORE_ALIAS("?getModuleName@ModuleComManager@@QEAA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@"
               "2@@std@@V23@@Z");
DLLIMPORT bool com_call(void *, void *, int, void *, void *)
    CORE_ALIAS("?callInterface@ModuleComManager@@QEAA_NV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@"
               "2@@std@@HPEAX1@Z");
DLLIMPORT void core_tune(int, void *, double)
    CORE_ALIAS("?tune@tuner@@YAXHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@N@Z");
DLLIMPORT double wf_getCenterFrequency(void *) CORE_ALIAS("?getCenterFrequency@WaterFall@ImGui@@QEAANXZ");
DLLIMPORT void **wf_vfo_index(void *, void *) CORE_ALIAS(
    "??A?$map@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PEAVWaterfallVFO@ImGui@@U?$less@"
    "V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_"
    "string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PEAVWaterfallVFO@ImGui@@@std@@@2@@std@@"
    "QEAAAEAPEAVWaterfallVFO@ImGui@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z");
DLLIMPORT void *ui_GetContext() CORE_ALIAS("?GetCurrentContext@ImGui@@YAPEAUImGuiContext@@XZ");
DLLIMPORT const char *ui_GetVersion() CORE_ALIAS("?GetVersion@ImGui@@YAPEBDXZ");
DLLIMPORT u32 ui_AddHook(void *, const ContextHook *)
    CORE_ALIAS("?AddContextHook@ImGui@@YAIPEAUImGuiContext@@PEBUImGuiContextHook@@@Z");
DLLIMPORT void ui_RemoveHook(void *, u32) CORE_ALIAS("?RemoveContextHook@ImGui@@YAXPEAUImGuiContext@@I@Z");
DLLIMPORT bool ui_Begin(const char *, bool *, int) CORE_ALIAS("?Begin@ImGui@@YA_NPEBDPEA_NH@Z");
DLLIMPORT void ui_End() CORE_ALIAS("?End@ImGui@@YAXXZ");
DLLIMPORT void ui_SetNextWindowPos(const ImVec2 &, int, const ImVec2 &)
    CORE_ALIAS("?SetNextWindowPos@ImGui@@YAXAEBUImVec2@@H0@Z");
DLLIMPORT void ui_SetNextWindowSize(const ImVec2 &, int)
    CORE_ALIAS("?SetNextWindowSize@ImGui@@YAXAEBUImVec2@@H@Z");
DLLIMPORT ImVec2 ui_GetContentRegionAvail() CORE_ALIAS("?GetContentRegionAvail@ImGui@@YA?AUImVec2@@XZ");
DLLIMPORT ImVec2 ui_GetWindowPos() CORE_ALIAS("?GetWindowPos@ImGui@@YA?AUImVec2@@XZ");
DLLIMPORT ImVec2 ui_GetWindowSize() CORE_ALIAS("?GetWindowSize@ImGui@@YA?AUImVec2@@XZ");
DLLIMPORT void ui_SetNextWindowSizeConstraints(const ImVec2 &, const ImVec2 &, void *, void *) CORE_ALIAS(
    "?SetNextWindowSizeConstraints@ImGui@@YAXAEBUImVec2@@0P6AXPEAUImGuiSizeCallbackData@@@ZPEAX@Z");
DLLIMPORT bool ui_Button(const char *, const ImVec2 &) CORE_ALIAS("?Button@ImGui@@YA_NPEBDAEBUImVec2@@@Z");
DLLIMPORT bool ui_Checkbox(const char *, bool *) CORE_ALIAS("?Checkbox@ImGui@@YA_NPEBDPEA_N@Z");
DLLIMPORT bool ui_Selectable(const char *, bool, int, const ImVec2 &)
    CORE_ALIAS("?Selectable@ImGui@@YA_NPEBD_NHAEBUImVec2@@@Z");
DLLIMPORT void ui_SameLine(float, float) CORE_ALIAS("?SameLine@ImGui@@YAXMM@Z");
DLLIMPORT void ui_Separator() CORE_ALIAS("?Separator@ImGui@@YAXXZ");
DLLIMPORT void ui_TextUnformatted(const char *, const char *)
    CORE_ALIAS("?TextUnformatted@ImGui@@YAXPEBD0@Z");
DLLIMPORT void ui_TextColored(const struct ImVec4 &, const char *, ...)
    CORE_ALIAS("?TextColored@ImGui@@YAXAEBUImVec4@@PEBDZZ");
DLLIMPORT bool ui_BeginTable(const char *, int, int, const ImVec2 &, float)
    CORE_ALIAS("?BeginTable@ImGui@@YA_NPEBDHHAEBUImVec2@@M@Z");
DLLIMPORT void ui_EndTable() CORE_ALIAS("?EndTable@ImGui@@YAXXZ");
DLLIMPORT void ui_TableSetupColumn(const char *, int, float, u32)
    CORE_ALIAS("?TableSetupColumn@ImGui@@YAXPEBDHMI@Z");
DLLIMPORT void ui_TableHeadersRow() CORE_ALIAS("?TableHeadersRow@ImGui@@YAXXZ");
DLLIMPORT void ui_TableNextRow(int, float) CORE_ALIAS("?TableNextRow@ImGui@@YAXHM@Z");
DLLIMPORT bool ui_TableNextColumn() CORE_ALIAS("?TableNextColumn@ImGui@@YA_NXZ");
DLLIMPORT void ui_PushID(int) CORE_ALIAS("?PushID@ImGui@@YAXH@Z");
DLLIMPORT void ui_PopID() CORE_ALIAS("?PopID@ImGui@@YAXXZ");
DLLIMPORT void ui_SetNextItemWidth(float) CORE_ALIAS("?SetNextItemWidth@ImGui@@YAXM@Z");

DLLIMPORT ImVec2 ui_GetMousePos() CORE_ALIAS("?GetMousePos@ImGui@@YA?AUImVec2@@XZ");
DLLIMPORT void *ui_GetIO() CORE_ALIAS("?GetIO@ImGui@@YAAEAUImGuiIO@@XZ");
DLLIMPORT int ui_GetFrameCount() CORE_ALIAS("?GetFrameCount@ImGui@@YAHXZ");
DLLIMPORT bool ui_IsItemDeactivatedAfterEdit() CORE_ALIAS("?IsItemDeactivatedAfterEdit@ImGui@@YA_NXZ");
DLLIMPORT bool ui_IsKeyPressed(int, bool) CORE_ALIAS("?IsKeyPressed@ImGui@@YA_NH_N@Z");
DLLIMPORT bool ui_IsAnyItemActive() CORE_ALIAS("?IsAnyItemActive@ImGui@@YA_NXZ");
DLLIMPORT bool ui_InputTextWithHint(const char *, const char *, char *, usize, int, int (*)(void *), void *)
    CORE_ALIAS("?InputTextWithHint@ImGui@@YA_NPEBD0PEAD_KHP6AHPEAUImGuiInputTextCallbackData@@@ZPEAX@Z");
DLLIMPORT bool ui_IsMouseDown(int) CORE_ALIAS("?IsMouseDown@ImGui@@YA_NH@Z");
DLLIMPORT bool ui_SliderFloat(const char *, float *, float, float, const char *, int)
    CORE_ALIAS("?SliderFloat@ImGui@@YA_NPEBDPEAMMM0H@Z");
DLLIMPORT void ui_PushStyleVarFloat(int, float) CORE_ALIAS("?PushStyleVar@ImGui@@YAXHM@Z");
DLLIMPORT void ui_PopStyleVar(int) CORE_ALIAS("?PopStyleVar@ImGui@@YAXH@Z");
DLLIMPORT bool ui_IsItemHovered(int) CORE_ALIAS("?IsItemHovered@ImGui@@YA_NH@Z");
DLLIMPORT void ui_SetTooltip(const char *, ...) CORE_ALIAS("?SetTooltip@ImGui@@YAXPEBDZZ");
struct ImGuiListClipper {
    int DisplayStart, DisplayEnd, ItemsCount;
    float ItemsHeight, StartPosY;
    void *TempData;
};
static_assert(sizeof(ImGuiListClipper) == 32, "ImGui 1.87 clipper ABI");
DLLIMPORT void ui_ClipperCtor(ImGuiListClipper *) CORE_ALIAS("??0ImGuiListClipper@@QEAA@XZ");
DLLIMPORT void ui_ClipperDtor(ImGuiListClipper *) CORE_ALIAS("??1ImGuiListClipper@@QEAA@XZ");
DLLIMPORT void ui_ClipperBegin(ImGuiListClipper *, int, float)
    CORE_ALIAS("?Begin@ImGuiListClipper@@QEAAXHM@Z");
DLLIMPORT bool ui_ClipperStep(ImGuiListClipper *) CORE_ALIAS("?Step@ImGuiListClipper@@QEAA_NXZ");
extern "C" void *__cdecl malloc(usize);
// WinAPI imports. Network I/O happens exclusively on a worker thread.
struct WinFileTime {
    u32 lo, hi;
};
struct WinSystemTime {
    unsigned short year, month, dayOfWeek, day, hour, minute, second, milliseconds;
};
DLLIMPORT void __stdcall GetSystemTimeAsFileTime(WinFileTime *);
DLLIMPORT void __stdcall GetSystemTime(WinSystemTime *);
DLLIMPORT void __stdcall GetLocalTime(WinSystemTime *);
DLLIMPORT unsigned short __stdcall GetUserDefaultUILanguage();
DLLIMPORT void *__stdcall GetModuleHandleA(const char *);
DLLIMPORT u32 __stdcall GetModuleFileNameA(void *, char *, u32);
DLLIMPORT void *__stdcall GetProcAddress(void *, const char *);
DLLIMPORT u32 __stdcall GetEnvironmentVariableA(const char *, char *, u32);
DLLIMPORT int __stdcall CreateDirectoryA(const char *, void *);
DLLIMPORT void *__stdcall CreateFileA(const char *, u32, u32, void *, u32, u32, void *);
DLLIMPORT int __stdcall ReadFile(void *, void *, u32, u32 *, void *);
DLLIMPORT int __stdcall WriteFile(void *, const void *, u32, u32 *, void *);
DLLIMPORT int __stdcall CloseHandle(void *);
DLLIMPORT void *__stdcall CreateThread(void *, usize, u32(__stdcall *)(void *), void *, u32, u32 *);
DLLIMPORT u32 __stdcall WaitForSingleObject(void *, u32);
DLLIMPORT void __stdcall Sleep(u32);
// x64 Windows does NOT export InterlockedExchange/InterlockedCompareExchange
// from KERNEL32.dll. They must be compiler intrinsics (the old import
// caused LoadLibraryA to fail with ERROR_PROC_NOT_FOUND / error 127).
// Sequentially consistent atomics preserve the required full memory barrier.
static long InterlockedExchange(volatile long *p, long value) {
    return __atomic_exchange_n(p, value, __ATOMIC_SEQ_CST);
}
static long InterlockedCompareExchange(volatile long *p, long value, long expected) {
    __atomic_compare_exchange_n(p, &expected, value, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    return expected;
}
DLLIMPORT void __stdcall AcquireSRWLockExclusive(void *);
DLLIMPORT void __stdcall ReleaseSRWLockExclusive(void *);
DLLIMPORT void __stdcall AcquireSRWLockShared(void *);
DLLIMPORT void __stdcall ReleaseSRWLockShared(void *);
DLLIMPORT void *__stdcall ShellExecuteA(void *, const char *, const char *, const char *, const char *, int);
DLLIMPORT void *__stdcall WinHttpOpen(const wchar_t *, u32, const wchar_t *, const wchar_t *, u32);
DLLIMPORT void *__stdcall WinHttpConnect(void *, const wchar_t *, unsigned short, u32);
DLLIMPORT void *__stdcall WinHttpOpenRequest(void *, const wchar_t *, const wchar_t *, const wchar_t *,
                                             const wchar_t *, const wchar_t *const *, u32);
DLLIMPORT int __stdcall WinHttpSetTimeouts(void *, int, int, int, int);
DLLIMPORT int __stdcall WinHttpSendRequest(void *, const wchar_t *, u32, void *, u32, u32, usize);
DLLIMPORT int __stdcall WinHttpReceiveResponse(void *, void *);
DLLIMPORT int __stdcall WinHttpQueryHeaders(void *, u32, const wchar_t *, void *, u32 *, u32 *);
DLLIMPORT int __stdcall WinHttpReadData(void *, void *, u32, u32 *);
DLLIMPORT int __stdcall WinHttpCloseHandle(void *);
static bool g_enabled = true, g_supported = false, g_menu_bound = false, g_float_open = false;
static void *g_context = 0;
static u32 g_tick_hook = 0, g_window_hook = 0;
static float g_floating_rect[4] = {0, 0, 0, 0};
// ImGuiIO layout for SDR++ 1.3.2 (unchanged in 2026-11-18 nightly):
// MousePos=0xD04, MouseWheel=0xD14. Check MousePos against GetMousePos()
// before writing; do not touch VFO or re-tune as an input workaround.
static constexpr usize IO_MOUSE_POS = 0xD04, IO_MOUSE_WHEEL = 0xD14;
static bool g_overlay_drag = false, g_overlay_masked = false, g_after_window_mask = false;
static ImVec2 g_saved_mouse;
static float g_saved_wheel = 0;
static int g_mask_frame = -1;
static u32 g_input_hook = 0, g_restore_hook = 0;
static volatile int g_generation = 0;
static void restore_overlay_mouse(bool restore_wheel) {
    if (!g_overlay_masked && !g_after_window_mask)
        return;
    u8 *io = (u8 *)ui_GetIO();
    if (io && g_mask_frame == ui_GetFrameCount()) {
        *(ImVec2 *)(io + IO_MOUSE_POS) = g_saved_mouse;
        if (restore_wheel)
            *(float *)(io + IO_MOUSE_WHEEL) = g_saved_wheel;
    }
    g_overlay_masked = false;
    g_after_window_mask = false;
}
static bool in_floating_rect(ImVec2 p) {
    return g_float_open && g_floating_rect[2] > 0 && g_floating_rect[3] > 0 && p.x >= g_floating_rect[0] &&
           p.x <= g_floating_rect[0] + g_floating_rect[2] && p.y >= g_floating_rect[1] &&
           p.y <= g_floating_rect[1] + g_floating_rect[3];
}
// Runs AFTER ImGui's own hover, scrolling and window-drag processing,
// but BEFORE SDR++ waterfall and Essential++ read mouse coordinates.
// Thus the floating window keeps normal interactions, while the spectrum
// underneath cannot respond to the same click/wheel/drag.
static void input_begin_frame(void *, ContextHook *) {
    restore_overlay_mouse(false); // defensive recovery after an interrupted frame
    if (!g_supported || !g_enabled || !g_float_open) {
        g_overlay_drag = false;
        return;
    }
    ImVec2 mouse = ui_GetMousePos();
    bool down = ui_IsMouseDown(0) || ui_IsMouseDown(1) || ui_IsMouseDown(2);
    bool inside = in_floating_rect(mouse);
    if (inside && down)
        g_overlay_drag = true;
    bool own = inside || g_overlay_drag;
    if (!down)
        g_overlay_drag = false;
    if (!own)
        return;
    u8 *io = (u8 *)ui_GetIO();
    if (!io)
        return;
    ImVec2 actual = *(ImVec2 *)(io + IO_MOUSE_POS);
    // ABI safety check: fail closed rather than corrupt an unexpected ImGuiIO.
    if (actual.x != mouse.x || actual.y != mouse.y)
        return;
    g_saved_mouse = mouse;
    g_saved_wheel = *(float *)(io + IO_MOUSE_WHEEL);
    g_mask_frame = ui_GetFrameCount();
    *(ImVec2 *)(io + IO_MOUSE_POS) = ImVec2(-100000.0f, -100000.0f);
    *(float *)(io + IO_MOUSE_WHEEL) = 0.0f;
    g_overlay_masked = true;
}
// Called at EndFramePost. ImGui has already handled the window and resets
// MouseWheel itself. Restore only MousePos, never revive a consumed wheel.
static void input_end_frame(void *, ContextHook *) { restore_overlay_mouse(false); }
static bool supported_core() {
    u8 *p = (u8 *)GetModuleHandleA("sdrpp_core.dll");
    if (!p || *(unsigned short *)p != 0x5A4D)
        return false;
    u32 pe = *(u32 *)(p + 0x3C);
    if (pe >= 4096 || *(u32 *)(p + pe) != 0x4550)
        return false;
    u32 stamp = *(u32 *)(p + pe + 8), size = *(u32 *)(p + pe + 24 + 56);
    // Verified Windows x64 SDR++ 1.3.2 nightlies. Keep prior builds
    // supported without weakening the ABI guard for unknown binaries:
    // 2026-11-07: PE image 0x817000, timestamp 0x6AEE9887.
    // 2026-11-18: PE image 0x819000, timestamp 0x6AFE16EB.
    // MainWindow, WaterFall, radio and ImGui interfaces are unchanged
    // between these source revisions; native exports are checked in tests.
    bool known_build = (size == 0x817000 && (stamp == 0x6A49A9F8 || stamp == 0x6AEE9887)) ||
                       (size == 0x819000 && stamp == 0x6AFE16EB);
    return known_build && bc::same(ui_GetVersion(), "1.87");
}
static void *selected_vfo() {
    // Only read the verified WaterFall x64 layout. Never create map entries for an absent VFO.
    u64 name_length = *(u64 *)(core_waterfall + 0x40);
    if (!name_length || name_length > 255)
        return 0;
    void *name = core_waterfall + 0x30;
    void *map = core_waterfall + 0x20;
    // The std::map operator[] can insert if the selected name is missing, as in native SDR++.
    void **ptr = wf_vfo_index(map, name);
    return ptr ? *ptr : 0;
}
static bool radio_ready() {
    if (!selected_vfo())
        return false;
    CoreString name;
    core_stringCopy(&name, core_waterfall + 0x30);
    if (!com_exists(core_mod_com, &name))
        return false;
    CoreString module;
    core_stringCopy(&name, core_waterfall + 0x30);
    com_moduleName(core_mod_com, &module, &name);
    const char *str =
        *(u64 *)(module.bytes + 24) >= 16 ? *(const char **)module.bytes : (const char *)module.bytes;
    bool ready = bc::same(str, "radio");
    core_stringDestroy(&module);
    return ready;
}
static bool radio_cmd(int code, void *in, void *out) {
    CoreString name;
    core_stringCopy(&name, core_waterfall + 0x30);
    return com_call(core_mod_com, &name, code, in, out);
}
