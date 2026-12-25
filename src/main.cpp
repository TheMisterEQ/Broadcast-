// Broadcast++ 1.0.1 | SDR++ 1.3.2 x64
#include "schedule.h"
#include "abi.h"
#include "network.h"
using namespace bc;
struct ImVec4 {
    float x, y, z, w;
};
static bool follow = true, live = true, polish = false, local = false, settings = false;
static char query[96], latitude[24] = "", longitude[24] = "";
static double rxLat = 999, rxLon = 999;
static const char *message = "";
static int armedKhz = 0, armedMinute = 0;
static char armedName[104];
static int freq() {
    auto v = selected_vfo();
    double hz = v ? wf_getCenterFrequency(core_waterfall) + *(double *)v : 0;
    return hz > 0 && hz < 1000000000 ? int(hz + .5) : 0;
}
static void tune(int khz) {
    message = "Wybierz aktywny odbiornik Radio.";
    if (!radio_ready())
        return;
    int mode = 2, current = -1;
    if (!radio_cmd(0, 0, &current))
        return;
    if (current != mode && (!radio_cmd(1, &mode, 0) || !radio_cmd(0, 0, &current) || current != mode))
        return;
    CoreString name;
    core_stringCopy(&name, core_waterfall + 0x30);
    core_tune(1, &name, khz * 1000.);
    message = "";
}
static bool coordinate(const char *s, double &v, int limit) {
    int sign = *s == '-' ? -1 : 1;
    if (sign < 0)
        s++;
    double n = 0, f = 1;
    bool point = false, digits = false;
    for (; *s; s++) {
        if (!point && (*s == '.' || *s == ',')) {
            point = true;
            continue;
        }
        if (*s < '0' || *s > '9')
            return false;
        digits = true;
        if (point) {
            f *= .1;
            n += (*s - 48) * f;
        } else
            n = n * 10 + *s - 48;
    }
    if (!digits || n > limit)
        return false;
    v = n * sign;
    return true;
}
static void location(bool save) {
    double x, y;
    if (!coordinate(latitude, x, 90) || !coordinate(longitude, y, 180)) {
        message = "Sprawdz wspolrzedne.";
        return;
    }
    rxLat = x;
    rxLon = y;
    message = "";
    if (save) {
        if (!*ini || !WritePrivateProfileStringA("QTH", "lat", latitude, ini) ||
            !WritePrivateProfileStringA("QTH", "lon", longitude, ini))
            message = "QTH tylko na czas sesji.";
        settings = false;
    }
}
static void text(const char *s) { ui_TextUnformatted(s, nullptr); }
static void sameLine() { ui_SameLine(0, 6); }
static bool btn(const char *s) { return ui_Button(s, ImVec2()); }
static void hint(const char *s) {
    if (ui_IsItemHovered(0))
        ui_SetTooltip("%s", s);
}
static void accent(const char *s) { ui_TextColored({0.36f, .88f, .76f, 1}, "%s", s); }
static void cell(const char *s) {
    ui_TableNextColumn();
    text(s);
    hint(s);
}
static void tick(void *, ContextHook *) {
    if (!g_supported || !g_enabled)
        return;
    const u8 *io = (const u8 *)ui_GetIO();
    if (io && !io[0xCA] && !ui_IsAnyItemActive() && !io[0xD1C] && !io[0xD1D] && !io[0xD1E] && !io[0xD1F] &&
        ui_IsKeyPressed(547, false))
        g_float_open = !g_float_open;
    if (!armedKhz)
        return;
    WinSystemTime u;
    GetSystemTime(&u);
    int delta = (armedMinute - utcDay(u) * 1440 - u.hour * 60 - u.minute) * 60 - u.second;
    if (delta <= 10) {
        int k = armedKhz;
        armedKhz = 0;
        if (delta >= -5)
            tune(k);
        else
            message = "Termin automatycznego strojenia minal.";
    }
}
static void menu_frame(void *) {
    if (!g_enabled || !g_supported)
        return;
    if (btn(g_float_open ? "Zamknij Broadcast++ [B]" : "Otworz Broadcast++ [B]"))
        g_float_open = !g_float_open;
    WinSystemTime u;
    GetSystemTime(&u);
    int now = u.hour * 60 + u.minute, hz = freq(), today = utcDay(u);
    AcquireSRWLockShared(&guard);
    auto &db = tables[front];
    int found = 0;
    for (int i = 0; i < db.count; i++) {
        auto &r = db.rows[i];
        if (r.matches(hz) && r.when(today, now) <= 0) {
            if (found++ >= 4)
                break;
            accent(r.station);
            char buf[200] = {};
            add(buf, r.freq);
            add(buf, " kHz | ");
            add(buf, r.lang);
            add(buf, " | do ");
            hm(buf, r.start + r.duration);
            add(buf, " UTC");
            text(buf);
            hint(r.site);
        }
    }
    if (!found)
        text(db.count
                 ? "Brak dopasowania HFCC"
                 : (InterlockedCompareExchange(&state, 0, 0) == 3 ? "HFCC offline" : "Wczytywanie HFCC..."));
    ReleaseSRWLockShared(&guard);
}
struct Result {
    int idx, delta;
};
static Result hits[Limit];
static int results = 0;
static void panel() {
    WinSystemTime u, l;
    GetSystemTime(&u);
    GetLocalTime(&l);
    int today = utcDay(u), now = u.hour * 60 + u.minute,
        offset = local ? (utcDay(l) - today) * 1440 + l.hour * 60 + l.minute - now : 0;
    int hz = freq();
    char clock[32] = {};
    hm(clock, now + offset);
    add(clock, ":");
    number(clock, u.second, 2);
    if (btn(local ? "LOCAL" : "UTC")) {
        local = !local;
        offset = local ? (utcDay(l) - today) * 1440 + l.hour * 60 + l.minute - now : 0;
        clock[0] = 0;
        hm(clock, now + offset);
        add(clock, ":");
        number(clock, u.second, 2);
    }
    hint("Zmien czas UTC / lokalny");
    sameLine();
    accent(clock);
    sameLine();
    if (btn("Odswiez"))
        InterlockedExchange(&request, 1);
    hint("Pobierz aktualny harmonogram HFCC");
    sameLine();
    if (btn(rxLat > 90 ? "Ustaw QTH" : "QTH"))
        settings = !settings;
    hint("Pozycja odbiornika do obliczania dystansu");
    sameLine();
    auto &db = tables[front];
    long status = InterlockedCompareExchange(&state, 0, 0);
    text(status == 1   ? "Pobieranie HFCC..."
         : status == 3 ? "Offline | sprawdz baze HFCC"
         : status == 4 ? "HFCC | nie zapisano kopii"
                       : db.description);
    if (settings) {
        text("QTH");
        sameLine();
        ui_SetNextItemWidth(110);
        ui_InputTextWithHint("##lat", "lat", latitude, sizeof latitude, 0, 0, 0);
        hint("Szerokosc geograficzna, N dodatnia");
        sameLine();
        ui_SetNextItemWidth(110);
        ui_InputTextWithHint("##lon", "lon", longitude, sizeof longitude, 0, 0, 0);
        hint("Dlugosc geograficzna, E dodatnia");
        sameLine();
        if (btn("Zapisz"))
            location(true);
        sameLine();
        text("N / E (+)    S / W (-)");
    }
    ui_Separator();
    bool dirty = false;
    if (btn(follow ? "VFO *" : "VFO")) {
        follow = true;
        live = true;
        dirty = true;
    }
    hint("Pokaz harmonogram dla wybranego sygnalu +/- 2,5 kHz");
    sameLine();
    if (btn(!follow && live ? "Teraz *" : "Teraz")) {
        follow = false;
        live = true;
        dirty = true;
    }
    sameLine();
    if (btn(!live ? "24 h *" : "24 h")) {
        live = false;
        follow = false;
        dirty = true;
    }
    hint("Trwajace i nadchodzace audycje");
    sameLine();
    dirty |= ui_Checkbox("Po polsku", &polish);
    sameLine();
    float width = ui_GetContentRegionAvail().x - 80;
    ui_SetNextItemWidth(width > 90 ? width : 90);
    dirty |=
        ui_InputTextWithHint("##search", "Stacja, jezyk, kraj, nadajnik, kHz", query, sizeof query, 0, 0, 0);
    sameLine();
    if (btn("Wyczysc")) {
        polish = false;
        query[0] = 0;
        dirty = true;
    }
    static int lastMinute = -1, lastHz = -1, lastGeneration = -1;
    int stamp = today * 1440 + now;
    if (dirty || lastMinute != stamp || lastGeneration != g_generation || (follow && lastHz != hz)) {
        lastMinute = stamp;
        lastGeneration = g_generation;
        lastHz = hz;
        results = 0;
        for (int i = 0; i < db.count; i++) {
            const auto &r = db.rows[i];
            if ((follow && !r.matches(hz)) || (polish && !contains(r.iso, "Pol")))
                continue;
            int delta = r.when(today, now);
            if (delta >= 1440 || (live && delta > 0) || !r.search(query))
                continue;
            hits[results++] = {i, delta};
        }
        // Stable counting sort by UTC start for future transmissions, active first.
        if (!live) {
            static int counts[1441];
            static Result sorted[Limit];
            memset(counts, 0, sizeof counts);
            for (int i = 0; i < results; i++)
                counts[hits[i].delta > 0 ? hits[i].delta + 1 : 1]++;
            for (int i = 1; i <= 1440; i++)
                counts[i] += counts[i - 1];
            for (int i = 0; i < results; i++)
                sorted[counts[hits[i].delta > 0 ? hits[i].delta : 0]++] = hits[i];
            memcpy(hits, sorted, results * sizeof(Result));
        }
    }
    char desc[165] = {};
    if (hz) {
        number(desc, hz / 1000);
        add(desc, ".");
        number(desc, hz % 1000, 3);
        add(desc, " kHz   |   ");
    }
    add(desc, "Dopasowania HFCC: ");
    number(desc, results);
    add(desc, "   |   Kliknij kHz, aby dostroic");
    text(desc);
    hint("Wyniki zgodne z planem emisji. Nie potwierdzaja tozsamosci stacji.");
    if (*message)
        text(message);
    if (armedKhz) {
        char buf[165] = "Auto  ";
        hm(buf, armedMinute + offset);
        add(buf, "  ");
        add(buf, armedName);
        add(buf, "  ");
        number(buf, armedKhz);
        add(buf, " kHz");
        accent(buf);
        sameLine();
        if (btn("Anuluj"))
            armedKhz = 0;
    }
    if (!db.count && status == 1) {
        text("Wczytywanie tabel HFCC...");
        return;
    }
    if (!db.count || today > db.last || today < db.first) {
        text("Brak aktualnego planu. Odswiez lub wgraj broadcast_hfcc.zip.");
        return;
    }
    if (!results) {
        text(follow ? "Wybierz sygnal na wodospadzie lub kliknij Teraz."
                    : "Brak wynikow dla wybranych filtrow.");
        return;
    }
    int flags = 1 | 64 | 128 | 256 | 512 | 1024 | (3 << 13) | (1 << 25);
    if (!ui_BeginTable("##bc", 8, flags, ImVec2(0, 0), 0))
        return;
    const char *labels[] = {"kHz", "Stacja", "Jezyk", local ? "Lokalny" : "UTC", "Kraj / nadajnik",
                            "kW",  "km",     "Start"};
    float widths[] = {65, 188, 100, 105, 171, 45, 56, 74};
    for (int i = 0; i < 8; i++)
        ui_TableSetupColumn(labels[i], 8, widths[i], 0);
    ui_TableHeadersRow();
    ImGuiListClipper clip = {};
    ui_ClipperCtor(&clip);
    ui_ClipperBegin(&clip, results, -1);
    while (ui_ClipperStep(&clip))
        for (int j = clip.DisplayStart; j < clip.DisplayEnd; j++) {
            int i = hits[j].idx;
            auto &r = db.rows[i];
            int delta = hits[j].delta;
            ui_PushID(i + 100);
            ui_TableNextRow(0, 0);
            ui_TableNextColumn();
            if (!r.digital) {
                if (ui_Selectable(r.freq, r.matches(hz), 0, ImVec2()))
                    tune(r.khz);
                hint("Dostroj w AM");
            } else {
                text(r.freq);
                hint("Emisja cyfrowa - bez strojenia AM");
            }
            cell(r.station);
            cell(r.lang);
            char time[40] = {};
            hm(time, r.start + offset);
            add(time, "-");
            hm(time, r.start + r.duration + offset);
            if (delta > 0 && (now + offset + 1440) % 1440 + delta >= 1440)
                add(time, " +1");
            cell(time);
            char tx[130] = {};
            add(tx, r.country);
            add(tx, " / ");
            add(tx, r.site);
            cell(tx);
            cell(r.power);
            char km[10] = {};
            int distance = rxLat > 90 ? -1 : r.distance(rxLat, rxLon);
            if (distance >= 0)
                number(km, distance);
            else
                add(km, "-");
            cell(km);
            ui_TableNextColumn();
            if (r.digital)
                text("DRM");
            else if (delta <= 0)
                accent("TERAZ");
            else {
                bool armed = armedKhz == r.khz && armedMinute == stamp + delta;
                if (ui_Selectable("Auto", armed, 0, ImVec2())) {
                    armedKhz = armed ? 0 : r.khz;
                    armedMinute = stamp + delta;
                    armedName[0] = 0;
                    add(armedName, r.station);
                }
                hint("Jednorazowo przestroj 10 s przed startem. Zastepuje poprzedni wybor.");
            }
            ui_PopID();
        }
    ui_ClipperDtor(&clip);
    ui_EndTable();
}
static void window_frame(void *, ContextHook *) {
    restore_overlay_mouse(true);
    if (!g_supported || !g_enabled || !g_float_open) {
        g_floating_rect[2] = g_floating_rect[3] = 0;
        return;
    }
    ui_SetNextWindowPos(ImVec2(180, 120), 4, ImVec2());
    ui_SetNextWindowSize(ImVec2(890, 402), 4);
    ui_SetNextWindowSizeConstraints(ImVec2(630, 210), ImVec2(10000, 10000), 0, 0);
    bool visible = ui_Begin("Broadcast++ v1.0.1###broadcastpp", &g_float_open, 0);
    ImVec2 pos = ui_GetWindowPos(), sz = ui_GetWindowSize();
    g_floating_rect[0] = pos.x;
    g_floating_rect[1] = pos.y;
    g_floating_rect[2] = sz.x;
    g_floating_rect[3] = sz.y;
    if (visible) {
        AcquireSRWLockShared(&guard);
        panel();
        ReleaseSRWLockShared(&guard);
    }

    ui_End();
    mask_after_window();
}
static ModuleManager::Instance *g_menu_instance = 0;
static void bind_ui() {
    if (g_menu_bound)
        return;
    CoreString name;
    core_stringFromText(&name, "Broadcast++");
    menu_register(core_menu, &name, menu_frame, 0, g_menu_instance);
    g_menu_bound = true;
    g_context = ui_GetContext();
    if (g_context) {
        ContextHook h = {0, 1, 0, input_begin_frame, 0};
        g_input_hook = ui_AddHook(g_context, &h);
        h.Callback = tick;
        g_tick_hook = ui_AddHook(g_context, &h);
        h.Type = 2;
        h.Callback = window_frame;
        g_window_hook = ui_AddHook(g_context, &h);
        h.Type = 3;
        h.Callback = input_end_frame;
        g_restore_hook = ui_AddHook(g_context, &h);
    }
}
static void unbind_ui() {
    restore_overlay_mouse(false);
    if (g_context) {
        if (g_input_hook)
            ui_RemoveHook(g_context, g_input_hook);
        if (g_tick_hook)
            ui_RemoveHook(g_context, g_tick_hook);
        if (g_window_hook)
            ui_RemoveHook(g_context, g_window_hook);
        if (g_restore_hook)
            ui_RemoveHook(g_context, g_restore_hook);
        g_input_hook = g_tick_hook = g_window_hook = g_restore_hook = 0;
        g_context = 0;
    }
    if (g_menu_bound) {
        CoreString name;
        core_stringFromText(&name, "Broadcast++");
        menu_remove(core_menu, &name);
        g_menu_bound = false;
    }
}
class BroadcastInstance : public ModuleManager::Instance {
  public:
    ~BroadcastInstance() override {}
    void postInit() override {}
    void enable() override { g_enabled = true; }
    void disable() override {
        g_enabled = false;
        armedKhz = 0;
        g_overlay_drag = false;
        restore_overlay_mouse(false);
    }
    bool isEnabled() override { return g_enabled && g_supported; }
};
alignas(16) static u8 g_instance_buf[128];
static BroadcastInstance *g_instance = 0;
void *operator new(usize, void *p) noexcept { return p; }
void operator delete(void *) noexcept {}
void operator delete(void *, usize) noexcept {}
extern "C" {
int _fltused = 0;
}
EXPORT const ModuleManager::ModuleInfo_t _INFO_ = {
    "Broadcast++", "HFCC schedules and AM tuning", "TheMisterEQ", 1, 0, 1, 1};
EXPORT ModuleManager::Instance *_CREATE_INSTANCE_(void *) {

    if (!g_instance)
        g_instance = new ((void *)g_instance_buf) BroadcastInstance();
    g_menu_instance = g_instance;
    if (g_supported)
        bind_ui();
    return g_instance;
}
EXPORT void _INIT_() {
    g_supported = supported_core();
    if (!g_supported)
        return;
    paths();
    if (*ini) {
        GetPrivateProfileStringA("QTH", "lat", "", latitude, sizeof latitude, ini);
        GetPrivateProfileStringA("QTH", "lon", "", longitude, sizeof longitude, ini);
        if (*latitude && *longitude)
            location(false);
    }
    _CREATE_INSTANCE_(nullptr);
    thread = CreateThread(0, 0, worker, 0, 0, 0);
    if (!thread) {
        state = 3;
        WinSystemTime t;
        GetSystemTime(&t);
        publish(cached(), utcDay(t));
    }
}
EXPORT void _DELETE_INSTANCE_(ModuleManager::Instance *) {
    armedKhz = 0;
    unbind_ui();
    g_menu_instance = nullptr;
    if (g_instance) {
        g_instance->~BroadcastInstance();
        g_instance = nullptr;
    }
}
EXPORT void _END_() {
    InterlockedExchange(&stopFlag, 1);
    if (thread) {
        WaitForSingleObject(thread, 0xffffffff);
        CloseHandle(thread);
        thread = 0;
    }
    _DELETE_INSTANCE_(g_instance);
    g_supported = false;
}
