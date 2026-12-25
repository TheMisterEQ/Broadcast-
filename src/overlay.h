#pragma once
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
// Like Priyom, expose the real pointer only to our window. Essential++
// draws in EndFramePre, either before this window or after it.
static void mask_after_window() {
    if (!g_float_open || g_mask_frame != ui_GetFrameCount())
        return;
    if (auto *io = (u8 *)ui_GetIO()) {
        *(ImVec2 *)(io + IO_MOUSE_POS) = ImVec2(-100000.0f, -100000.0f);
        g_after_window_mask = true;
    }
}
// Called at EndFramePost. ImGui has already handled the window and resets
// MouseWheel itself. Restore only MousePos, never revive a consumed wheel.
static void input_end_frame(void *, ContextHook *) { restore_overlay_mouse(false); }
