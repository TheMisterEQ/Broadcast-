// HTTPS and validated local cache. Only the worker touches compressed data.
DLLIMPORT int __stdcall MoveFileExA(const char *, const char *, u32);
DLLIMPORT int __stdcall WritePrivateProfileStringA(const char *, const char *, const char *, const char *);
DLLIMPORT u32 __stdcall GetPrivateProfileStringA(const char *, const char *, const char *, char *, u32,
                                                 const char *);
static bc::Database tables[2];
static int front = 0;
static void *guard = 0, *thread = 0;
static volatile long stopFlag = 0, request = 0, state = 0;
static char path[512], tmp[512], ini[512];
static u8 zipBytes[bc::MaxZip];
static bool stopping() { return InterlockedCompareExchange(&stopFlag, 0, 0) != 0; }
static void paths() {
    char s[480];
    u32 n = GetModuleFileNameA(nullptr, s, sizeof s);
    if (!n || n >= sizeof s)
        return;
    while (n && s[n - 1] != '\\' && s[n - 1] != '/')
        --n;
    if (!n)
        return;
    s[n] = 0;
    path[0] = tmp[0] = ini[0] = 0;
    bc::add(path, s);
    bc::add(path, "broadcast_hfcc.zip");
    bc::add(tmp, path);
    bc::add(tmp, ".tmp");
    bc::add(ini, s);
    bc::add(ini, "broadcast.ini");
}
static u32 cached() {
    void *f = CreateFileA(path, 0x80000000, 1, nullptr, 3, 128, nullptr);
    if (f == (void *)-1)
        return 0;
    u32 n = 0;
    bool ok = ReadFile(f, zipBytes, sizeof zipBytes, &n, 0);
    CloseHandle(f);
    return ok ? n : 0;
}
static bool storeZip(u32 n) {
    void *f = CreateFileA(tmp, 0x40000000, 0, nullptr, 2, 128, nullptr);
    if (f == (void *)-1)
        return false;
    u32 written = 0;
    bool ok = WriteFile(f, zipBytes, n, &written, 0);
    CloseHandle(f);
    return ok && written == n && MoveFileExA(tmp, path, 9);
}
static u32 fetch(const wchar_t *host, const char *season) {
    wchar_t url[] = L"/data/b26/b26allx2.zip";
    for (int i = 0; i < 3; i++)
        url[6 + i] = url[10 + i] = season[i];
    void *h = WinHttpOpen(L"BroadcastPlusPlus/1.0", 0, 0, 0, 0);
    if (!h)
        return 0;
    WinHttpSetTimeouts(h, 4000, 4000, 4000, 5000);
    void *c = WinHttpConnect(h, host, 443, 0);
    void *r = c ? WinHttpOpenRequest(c, L"GET", url, 0, 0, 0, 0x00800000) : 0;
    u32 status = 0, len = 4, n = 0;
    bool ok = false;
    if (r && WinHttpSendRequest(r, 0, 0, 0, 0, 0, 0) && WinHttpReceiveResponse(r, 0) &&
        WinHttpQueryHeaders(r, 19 | 0x20000000, 0, &status, &len, 0) && status == 200) {
        while (!stopping() && n + 32768 <= sizeof zipBytes) {
            u32 got = 0;
            if (!WinHttpReadData(r, zipBytes + n, 32768, &got))
                break;
            if (!got) {
                ok = true;
                break;
            }
            n += got;
        }
    }
    if (r)
        WinHttpCloseHandle(r);
    if (c)
        WinHttpCloseHandle(c);
    WinHttpCloseHandle(h);
    return ok ? n : 0;
}
static bool publish(u32 n, int today) {
    if (!n)
        return false;
    auto &db = tables[1 - front];
    if (!bc::load(db, zipBytes, n) || today < db.first || today > db.last)
        return false;
    AcquireSRWLockExclusive(&guard);
    front = 1 - front;
    g_generation++;
    ReleaseSRWLockExclusive(&guard);
    return true;
}
static int utcDay(const WinSystemTime &t) { return bc::day(t.year, t.month, t.day); }
static u32 __stdcall worker(void *) {
    WinSystemTime t;
    GetSystemTime(&t);
    publish(cached(), utcDay(t));
    int lastDay = -1, ticks = 0;
    while (!stopping()) {
        GetSystemTime(&t);
        int d = utcDay(t);
        if (d != lastDay || !ticks || InterlockedExchange(&request, 0)) {
            lastDay = d;
            InterlockedExchange(&state, 1);
            char season[4];
            bc::season(t.year, d, season);
            bool ok = false;
            for (int k = 0; k < 2 && !stopping(); k++) {
                u32 n = fetch(k ? L"hfcc.org" : L"new.hfcc.org", season);
                if (publish(n, d)) {
                    InterlockedExchange(&state, storeZip(n) ? 2 : 4);
                    ok = true;
                    break;
                }
            }
            if (!ok)
                InterlockedExchange(&state, 3);
            ticks = ok ? 345600 : 14400;
        }
        Sleep(250);
        --ticks;
    }
    return 0;
}
