// Broadcast++ | HFCC standard files, UTC calendar and receiver matching
#pragma once
#include "../vendor/miniz_tinfl.c"
#ifdef _WIN32
extern "C" double cos(double);
extern "C" double acos(double);
#else
#include <math.h>
#endif
namespace bc {
constexpr int Limit = 9000, MaxZip = 2097152;
using Byte = unsigned char;
inline char lower(char c) { return c >= 'A' && c <= 'Z' ? c + 32 : c; }
inline bool same(const char *a, const char *b) {
    while (*a && lower(*a) == lower(*b)) {
        a++;
        b++;
    }
    return lower(*a) == lower(*b);
}
inline bool contains(const char *s, const char *q) {
    if (!*q)
        return true;
    for (; *s; s++) {
        int i = 0;
        while (q[i] && lower(s[i]) == lower(q[i]))
            i++;
        if (!q[i])
            return true;
    }
    return false;
}
template <size_t N> void add(char (&s)[N], const char *t) {
    size_t i = 0;
    while (i < N && s[i])
        i++;
    while (i + 1 < N && *t)
        s[i++] = *t++;
    if (i < N)
        s[i] = 0;
}
template <size_t N> void number(char (&s)[N], int n, int width = 1) {
    char tmp[16] = {};
    int j = 14;
    do {
        tmp[j--] = '0' + n % 10;
        n /= 10;
    } while (n);
    while (14 - j < width)
        tmp[j--] = '0';
    add(s, tmp + j + 1);
}
template <size_t N> void hm(char (&s)[N], int minutes) {
    int t = (minutes + 1440) % 1440;
    number(s, t / 60, 2);
    add(s, ":");
    number(s, t % 60, 2);
}
inline int decimal(const char *p, int n) {
    int x = 0;
    while (n && *p == ' ') {
        p++;
        n--;
    }
    if (!n)
        return -1;
    for (int i = 0; i < n; i++) {
        if (p[i] < '0' || p[i] > '9')
            return -1;
        x = x * 10 + p[i] - 48;
    }
    return x;
}
inline int minutes(const char *p) {
    int h = decimal(p, 2), m = decimal(p + 2, 2);
    return h >= 0 && m >= 0 && m < 60 && h * 60 + m <= 1440 ? h * 60 + m : -1;
}
inline int day(int y, int m, int d) {
    // Days relative to 1970-01-01. Calendar restricted to 2000..2099.
    if (m < 1 || m > 12 || d < 1 || y < 2000 || y > 2099)
        return -1;
    const int lengths[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (d > lengths[m - 1] + (m == 2 && y % 4 == 0))
        return -1;
    int a = y - 2000, v = 10957 + 365 * a + (a + 3) / 4 + d - 1;
    for (int i = 1; i < m; i++)
        v += lengths[i - 1] + (i == 2 && y % 4 == 0);
    return v;
}
inline int date(const char *p) { return day(2000 + decimal(p + 4, 2), decimal(p + 2, 2), decimal(p, 2)); }
inline int weekday(int d) { return (d + 4) % 7; }
inline void season(int year, int today, char *code) {
    int march = day(year, 3, 31), oct = day(year, 10, 31);
    bool summer = today >= march - weekday(march) && today < oct - weekday(oct);
    if (today < march - weekday(march))
        year--;
    code[0] = summer ? 'a' : 'b';
    code[1] = '0' + year / 10 % 10;
    code[2] = '0' + year % 10;
    code[3] = 0;
}
struct Record {
    int khz, start, duration, first, last, days;
    char station[104], code[5], lang[104], iso[12], country[58], site[52], power[8], freq[8];
    double lat, lon;
    bool geo, digital;
    bool scheduled(int d) const { return d >= first && d <= last && (days & (1 << weekday(d))); }
    // Return minutes until the active or next transmission in the next 24 h.
    int when(int today, int now) const {
        for (int i = -1; i <= 1; i++) {
            int delta = i * 1440 + start - now;
            if (delta + duration > 0 && delta < 1440 && scheduled(today + i))
                return delta;
        }
        return 1441;
    }
    bool matches(int hz) const { return hz > 0 && hz >= khz * 1000 - 2500 && hz <= khz * 1000 + 2500; }
    bool search(const char *q) const {
        return contains(station, q) || contains(code, q) || contains(lang, q) || contains(iso, q) ||
               contains(site, q) || contains(country, q) || contains(freq, q);
    }
    int distance(double x, double y) const {
        if (!geo)
            return -1;
        const double rad = 0.017453292519943295;
        double c = cos((x - lat) * rad) - cos(x * rad) * cos(lat * rad) * (1 - cos((lon - y) * rad));
        return int(6371 * acos(c > 1 ? 1 : c < -1 ? -1 : c) + 0.5);
    }
};
struct Database {
    Record rows[Limit];
    int count, first, last;
    char description[64];
};
inline unsigned le16(const Byte *p) { return p[0] + 256u * p[1]; }
inline unsigned le32(const Byte *p) { return le16(p) + (le16(p + 2) << 16); }
static tinfl_decompressor inflater;
static char unpacked[5000000];
static char *refs[4][36 * 36 * 36];
inline int key(const char *p) {
    int k = 0;
    for (int i = 0; i < 3; i++) {
        char c = lower(p[i]);
        if (!c || c == ' ') {
            while (i++ < 3)
                k *= 36;
            break;
        }
        k = k * 36 + (c >= 'a' && c <= 'z' ? c - 'a' + 10 : c >= '0' && c <= '9' ? c - '0' : 0);
    }
    return k;
}
template <size_t N> void field(char (&out)[N], const char *s, int count) {
    int i = 0;
    while (count-- > 0 && *s && *s != '\r' && *s != '\n' && i < int(N) - 1) {
        unsigned char c = *s++;
        if (!i && c == ' ')
            continue;
        if (c >= 128) {
            if (i + 2 >= int(N))
                break;
            out[i++] = 192 + (c >> 6);
            out[i++] = 128 + (c & 63);
        } else
            out[i++] = c < 32 ? ' ' : c;
    }
    while (i && out[i - 1] == ' ')
        --i;
    out[i] = 0;
}
inline int length(const char *s) {
    int n = 0;
    while (s[n])
        n++;
    return n;
}
inline char *line(char *&s) {
    char *cur = s;
    while (*s && *s != '\n')
        s++;
    if (*s)
        *s++ = 0;
    return cur;
}
inline const char *lookup(int table, const char *code) {
    auto p = refs[table][key(code)];
    return p ? p + 4 : code;
}
inline double coord(const char *s, int n) {
    int deg = decimal(s, n), min = decimal(s + n + 1, 2);
    if (deg < 0 || min < 0 || min >= 60)
        return 999;
    return (deg + min / 60.) * (s[n] == 'S' || s[n] == 'W' ? -1 : 1);
}
inline bool parseRow(Record &r, const char *s) {
    if (length(s) < 120 || *s == ';')
        return false;
    r = {};
    r.khz = decimal(s, 5);
    r.start = minutes(s + 6);
    int stop = minutes(s + 11);
    r.first = date(s + 80);
    r.last = date(s + 87);
    if (r.khz < 1 || r.khz > 30000 || r.first < 0 || r.last < r.first || stop < 0 || r.start < 0 ||
        r.start >= 1440)
        return false;
    r.duration = stop - r.start;
    if (r.duration <= 0)
        r.duration += 1440;
    for (int i = 72; i < 79; i++)
        if (s[i] >= '1' && s[i] <= '7')
            r.days |= 1 << (s[i] - '1');
    if (!r.days)
        return false;
    number(r.freq, r.khz);
    field(r.power, s + 51, 4);
    field(r.code, s + 117, 3);
    field(r.station, lookup(0, r.code), 90);
    field(r.iso, s + 102, 10);
    for (int i = 0; i < length(r.iso); i += 3) {
        char iso[4] = {};
        field(iso, r.iso + i, 3);
        char label[55] = {};
        field(label, lookup(1, iso), 48);
        if (i)
            add(r.lang, "/");
        add(r.lang, same(iso, "pol") ? "Polski" : label);
    }
    if (!*r.lang)
        add(r.lang, "?");
    char site[5], adm[5];
    field(site, s + 47, 3);
    field(adm, s + 113, 3);
    auto t = refs[2][key(site)];
    if (t && length(t) >= 51) {
        field(r.site, t + 4, 30);
        field(adm, t + 35, 3);
        r.lat = coord(t + 39, 2);
        r.lon = coord(t + 45, 3);
        r.geo = r.lat >= -90 && r.lat <= 90 && r.lon >= -180 && r.lon <= 180;
    } else
        add(r.site, site);
    field(r.country, lookup(3, adm), 50);
    r.digital = s[94] == 'N';
    return true;
}
inline unsigned crc32(const Byte *p, unsigned n) {
    unsigned v = ~0u;
    while (n--) {
        v ^= *p++;
        for (int i = 0; i < 8; i++)
            v = (v >> 1) ^ ((0u - (v & 1)) & 0xedb88320u);
    }
    return ~v;
}
// Accept only bounded HFCC entries. No paths or extracted files are written.
inline bool load(Database &out, const Byte *z, size_t size) {
    if (size > MaxZip)
        return false;
    char *part[5] = {};
    size_t pos = 0, used = 0;
    const char *names[] = {"broadcas.txt", "language.txt", "site.txt", "admin.txt"};
    while (pos + 30 <= size && le32(z + pos) == 0x04034b50) {
        auto h = z + pos;
        unsigned n = le16(h + 26), method = le16(h + 8);
        size_t compressed = le32(h + 18), plain = le32(h + 22);
        pos += 30 + n + le16(h + 28);
        if (pos > size || compressed > size - pos || n > 96 || le16(h + 6) & 9)
            return false;
        char name[100] = {};
        field(name, (const char *)h + 30, n);
        int which = -1;
        for (int i = 0; i < 4; i++)
            if (same(name, names[i]))
                which = i;
        if (n == 12 && same(name + 3, "all00.txt"))
            which = 4;
        if (which >= 0) {
            if (!plain || used + plain + 1 > sizeof(unpacked) || part[which])
                return false;
            auto dst = (Byte *)unpacked + used;
            part[which] = (char *)dst;
            size_t a = compressed, b = plain;
            tinfl_init(&inflater);
            if (method == 8) {
                if (tinfl_decompress(&inflater, z + pos, &a, dst, dst, &b,
                                     TINFL_FLAG_USING_NON_WRAPPING_OUTPUT_BUF) != TINFL_STATUS_DONE ||
                    b != plain)
                    return false;
            } else if (!method && compressed == plain)
                memcpy(dst, z + pos, plain);
            else
                return false;
            if (crc32(dst, plain) != le32(h + 14))
                return false;
            dst[plain] = 0;
            used += plain + 1;
        }
        pos += compressed;
    }
    for (auto p : part)
        if (!p)
            return false;
    memset(refs, 0, sizeof(refs));
    for (int i = 0; i < 4; i++) {
        char *s = part[i];
        while (*s) {
            char *p = line(s);
            if (*p != ';' && length(p) > 4 && p[3] == ' ')
                refs[i][key(p)] = p;
        }
    }
    out.count = 0;
    out.first = 99999;
    out.last = 0;
    char *s = part[4];
    field(out.description, s + 1, 55);
    while (*s) {
        auto p = line(s);
        if (*p == ';' || !*p)
            continue;
        if (out.count >= Limit)
            return false;
        Record &r = out.rows[out.count];
        if (!parseRow(r, p))
            continue;
        if (r.first < out.first)
            out.first = r.first;
        if (r.last > out.last)
            out.last = r.last;
        out.count++;
    }
    return out.count > 100;
}
} // namespace bc
