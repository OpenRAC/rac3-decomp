#include "common.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_00413218 */
extern int map_tile_cache_get(int);
extern struct { int a, b, c; char *p; } map_marked_tiles_aquatos __attribute__((section(".data")));

/* from rac2-decomp's func_L00_00308408, renamed */
void map_marked_tiles_decode(int x, int y0, int w, int h) {
    int y = y0;
    for (; y < y0 + h; y++) {
        int row_first_tile = (y >> 5) << 4;
        int i;
        for (i = x; i < x + w; i++) {
            unsigned char *mark = (unsigned char *)map_marked_tiles_aquatos.p + (y << 6) + i / 8;
            if (*mark != 0) {
                int bit = 1 << (i & 7);
                if (*mark & bit) {
                    map_tile_cache_get((i >> 5) + row_first_tile);
                    *mark = *mark & ~bit;
                }
            }
        }
    }
}
/* localdecomp:end func_L08_00413218 */
