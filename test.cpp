#include <cstdio>
#include <cassert>
#include "src/schedule.h"
using namespace bc;
static Database db;
static Byte zip[MaxZip];
int main(int argc, char **argv) {
    assert(argc >= 2);
    FILE *f = fopen(argv[1], "rb");
    assert(f);
    size_t n = fread(zip, 1, sizeof zip, f);
    fclose(f);
    assert(load(db, zip, n));
    printf("%s : %d\n", db.description, db.count);
    int count = 0, today = day(2026, 12, 25);
    assert(weekday(today) == 5);
    for (int i = 0; i < db.count; i++) {
        auto &r = db.rows[i];
        if (!same(r.iso, "Pol") || r.when(today, 1210) > 0)
            continue;
        printf("%s %s %s %s %s %s %d km\n", r.freq, r.station, r.lang, r.site, r.country, r.power,
               r.distance(52.23, 21.01));
        assert(r.matches(r.khz * 1000) && !r.matches(r.khz * 1000 + 3000) && r.search("polski"));
        assert(r.when(today, 1200) == 0 && r.when(today, 1260) > 0);
        if (r.khz == 6020 || r.khz == 7305)
            count++;
    }
    if (argc == 3)
        assert(count == 2);
    Record r = {};
    r.first = r.last = today;
    r.days = 32;
    r.start = 1410;
    r.duration = 90;
    assert(r.when(today + 1, 20) == -50 && r.when(today + 1, 60) > 0 && r.when(today - 1, 1439) == 1411);
    char buf[12] = {};
    hm(buf, 125);
    assert(same(buf, "02:05"));
    char code[4];
    season(2027, day(2027, 3, 27), code);
    assert(same(code, "b26"));
    season(2027, day(2027, 3, 28), code);
    assert(same(code, "a27"));
    assert(!load(db, zip, 400));
    zip[54] ^= 1;
    assert(!load(db, zip, n));
}
