#include "common.h"

/* localdecomp:start func_L01_00431810 */
typedef struct {
    u8 pad[0x464];
    u8 spent[1];
} S_00431810;

extern s32 D_L01_001D7278[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7278, 4");
extern s32 D_L01_001D728C;
__asm__(".extern D_L01_001D728C, 4");
extern u8 D_L01_001D7294;
__asm__(".extern D_L01_001D7294, 1");
extern u8 D_L01_001D7298;
__asm__(".extern D_L01_001D7298, 1");
extern u8 D_L01_001D729C;
__asm__(".extern D_L01_001D729C, 1");
extern u8 D_L01_001D72A0;
__asm__(".extern D_L01_001D72A0, 1");
extern s32 D_001D545C;
extern u8 *D_L01_001E001C;
extern u8 *D_L01_001E0020;
extern S_00431810 D_L01_00237800;
extern u8 D_001BBE90[];
extern void func_L01_004316B0(f32 *a, f32 *b, s32 idx, s32 m, f32 x, f32 y);
extern s32 func_00396968(s32, s32);
extern void func_L01_004208E0(int idx, int x, int y, int w, int h, int a, unsigned int col);

/* Draws a pulsing marker on the map for each live moby whose class is in the list at
   D_L01_001D7278, inside the map rectangle. Classes 0x199F and 0x19C2 are checked for having
   been collected already. */
void func_L01_00431810(f32 x0, f32 x1, f32 y0, f32 y1, f32 scale) {
    s32 *classes = D_L01_001D7278;
    f32 map_pos[2];
    s32 i;
    u8 *moby;
    s16 class_id;
    u16 uid;
    s32 kill_byte;
    f32 sz;
    f32 size;
    s32 sprite;

    D_L01_001D7294 = D_L01_001D72A0 ? D_L01_001D7294 + D_L01_001D7298 : D_L01_001D7294 - D_L01_001D729C;
    if (D_L01_001D7294 < 0x60 || D_L01_001D7294 > 0xF0) {
        D_L01_001D72A0 ^= 1;
        if (D_L01_001D7294 > 0xF0) {
            D_L01_001D7294 = 0xF0;
        }
        if (D_L01_001D7294 < 0x30) {
            D_L01_001D7294 = 0x30;
        }
    }

    size = 96.0f;
    for (i = 0; classes[i] != 0 && i < 10; i++) {
        for (moby = D_L01_001E001C; moby < D_L01_001E0020; moby += 0x100) {
            if (moby == 0) continue;
            class_id = *(s16 *)(moby + 0xAA);
            if (class_id != classes[i]) continue;
            if (moby[0x20] == 0xFE) continue;
            if (moby[0x20] == 0xFD) continue;
            if (((class_id == 0x199F || class_id == 0x19C2) &&
                 !(uid = *(u16 *)(moby + 0xB2), D_L01_00237800.spent[(s16)uid] ||
                   (kill_byte = D_001BBE90[((s16)uid >> 1) + (D_001D545C << 10)], (uid & 1) ? (kill_byte >> 4) & 7 : kill_byte & 7))) ||
                (classes[i] != 0x199F && classes[i] != 0x19C2)) {
                ((void (*)(f32 *, f32 *, f32, f32, s32, s32))func_L01_004316B0)(&map_pos[0], &map_pos[1], *(f32 *)(moby + 0x10), *(f32 *)(moby + 0x14), D_001D545C, -1);
            }
            /* The collected test only skips the position update, so the marker is still drawn
               here with the leftover position. */
            sz = scale * size;
            map_pos[0] = x0 + map_pos[0] * (x1 - x0);
            map_pos[1] = y0 + map_pos[1] * (y1 - y0);
            map_pos[0] -= sz * 0.5f;
            map_pos[1] -= sz * 0.5f;
            sprite = func_00396968(0xEAA2, 1);
            func_L01_004208E0(sprite, map_pos[0], map_pos[1], sz + 24.0f, sz + 24.0f, D_L01_001D7294, 0x80000000);
            func_L01_004208E0(func_00396968(0xEAA2, 1), map_pos[0], map_pos[1], sz, sz, D_L01_001D7294, D_L01_001D728C);
        }
    }
}
/* localdecomp:end func_L01_00431810 */

/* localdecomp:start func_L01_00431B58 */
typedef struct {
    s32 cur;
    u8 pad4[8];
    s32 count;
} S_00431B58;

extern s32 D_L01_001D72A8[] __attribute__((section(".sdata")));
extern s32 D_L01_001D72B8[] __attribute__((section(".sdata")));
extern s32 D_L01_001D7290;
__asm__(".extern D_L01_001D72A8, 4");
__asm__(".extern D_L01_001D72B8, 4");
__asm__(".extern D_L01_001D7290, 4");
extern s32 D_001D545C;
extern u8 *D_L01_001E001C;
extern u8 *D_L01_001E0020;
extern u32 D_00142BA0[];
extern u8 D_00142CA0[];
extern S_00431B58 D_L01_001F3F40;
extern u8 D_L01_001F3F60[][16];
extern s32 func_L01_0040F5B8(void *, void *, void *);
extern s32 func_L01_00430460(void *, s32);
extern void func_L01_004316B0(f32 *a, f32 *b, s32 idx, s32 m, f32 x, f32 y);
extern s32 func_00396968(s32, s32);
extern void func_L01_004208E0(int idx, int x, int y, int w, int h, int a, unsigned int col);

/* Draws an icon on the current level's map for every live moby of the classes listed at
   D_L01_001D72A8, choosing the map chunk each one is in. Some classes show only once their spot
   is explored or a flag is set, unless item 5 is owned. */
void func_L01_00431B58(f32 x0, f32 x1, f32 y0, f32 y1, f32 scale) {
    f32 map_pos[2];
    s32 i;
    s32 j;
    s32 chunk;
    u8 *moby;
    f32 sz;
    s32 sprite;

    i = 0;
    if (D_L01_001D72A8[0] != 0) do {
        if (D_001D545C == 3 && D_L01_001D72A8[i] == 11) {
            continue;
        }
        for (moby = D_L01_001E001C; moby < D_L01_001E0020; moby += 0x100) {
            if (moby == 0) continue;
            if (*(s16 *)(moby + 0xAA) != D_L01_001D72A8[i]) continue;
            if (moby[0x20] == 0xFE) continue;
            if (moby[0x20] == 0xFD) continue;
            if (*(s16 *)(moby + 0xAA) == 11) {
                if (!func_L01_00430460(moby + 0x10, 1) && !D_00142CA0[5]) continue;
            } else if (*(s16 *)(moby + 0xAA) == 0x1F28) {
                if (!(D_00142BA0[0x25] & 0x200000) && !D_00142CA0[5]) continue;
            }
            chunk = 0;
            for (j = D_L01_001F3F40.count - 1; j >= 0; j--) {
                if (func_L01_0040F5B8(moby + 0x10, D_L01_001F3F60[j], D_L01_001F3F60[j + 2])) {
                    chunk = j + 1;
                    break;
                }
            }
            func_L01_004316B0(&map_pos[0], &map_pos[1], D_001D545C, chunk, *(f32 *)(moby + 0x10), *(f32 *)(moby + 0x14));
            map_pos[0] = x0 + map_pos[0] * (x1 - x0);
            map_pos[1] = y0 + map_pos[1] * (y1 - y0);
            map_pos[0] -= scale * 64.0f;
            map_pos[1] -= scale * 64.0f;
            sprite = func_00396968(0xE99A, D_L01_001D72B8[i]);
            sz = scale * 128.0f;
            func_L01_004208E0(sprite, map_pos[0], map_pos[1], sz + 24.0f, sz + 24.0f, 100, 0x80000000);
            func_L01_004208E0(func_00396968(0xE99A, D_L01_001D72B8[i]), map_pos[0], map_pos[1], sz, sz, 100, D_L01_001D7290);
        }
    } while (D_L01_001D72A8[++i] != 0 && i < 10);
}
/* localdecomp:end func_L01_00431B58 */
