// Exercise the actual overlay callbacks with a minimal ImGui 1.87 IO model.
#include <cassert>
#include <cstddef>
using u8 = unsigned char;
using u32 = unsigned;
using usize = size_t;
struct ContextHook {};
struct ImVec2 {
    float x,y;
    ImVec2(float x=0,float y=0): x(x),y(y) {}
};
struct IO { u8 pad[0xD04]; ImVec2 mouse, delta; float wheel; } io;
static int frame;
static bool down, g_enabled=true, g_supported=true, g_float_open=true;
static void *ui_GetIO(){return &io;}
static ImVec2 ui_GetMousePos(){return io.mouse;}
static int ui_GetFrameCount(){return frame;}
static bool ui_IsMouseDown(int i){return i==0 && down;}
#include "src/overlay.h"
static_assert(offsetof(IO,mouse)==IO_MOUSE_POS && offsetof(IO,wheel)==IO_MOUSE_WHEEL);
static void simulate(float x, bool drag, bool owns) {
    ++frame;
    io.mouse=ImVec2(x,45);
    io.wheel=1;
    down=drag;
    input_begin_frame(nullptr,nullptr);
    // Essential++ drawing first.
    assert(io.mouse.x==(owns?-100000.f:x));
    assert(io.wheel==(owns?0:1));
    restore_overlay_mouse(true);
    assert(io.mouse.x==x && io.mouse.y==45 && io.wheel==1);
    mask_after_window();
    // Essential++ drawing last.
    assert(io.mouse.x==(owns?-100000.f:x));
    io.wheel=0;
    input_end_frame(nullptr,nullptr);
    assert(io.mouse.x==x && io.mouse.y==45 && io.wheel==0);
}
int main(){
    g_floating_rect[0]=10;g_floating_rect[1]=20;
    g_floating_rect[2]=90;g_floating_rect[3]=80;
    simulate(5,false,false);
    simulate(50,false,true);
    simulate(101,false,false);
    simulate(80,true,true);
    simulate(145,true,true);
    simulate(145,false,true);
    simulate(145,false,false);
    g_float_open=false;
    simulate(50,false,false);
}
