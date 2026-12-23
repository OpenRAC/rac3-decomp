#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_004FD298 */
extern u8 hero[];
extern f32 vec_distance_xy(void *a0, void *a1);
extern void approach_float(f32 *a0, f32 a1, f32 a2);
extern void game_spring(f32 *a0, f32 *a1, f32 a2, f32 a3, f32 a4, f32 a5);

/* Chooses the hero's body dimensions (+0x278 to +0x280) from his form and state, then moves the
   live values toward them. With a0 nonzero it snaps them at once. */
void hero_size_update(s32 snap) {
    switch (hero[0x25E4]) {
    case 0:
        *(f32 *)(hero + 0x278) = 0.8f;
        *(f32 *)(hero + 0x27C) = 0.7f;
        *(f32 *)(hero + 0x280) = 0.45f;
        break;
    case 1:
        *(f32 *)(hero + 0x278) = 0.55f;
        *(f32 *)(hero + 0x27C) = 0.45f;
        *(f32 *)(hero + 0x280) = 0.25f;
        break;
    case 3:
        *(f32 *)(hero + 0x278) = 0.8f;
        *(f32 *)(hero + 0x27C) = 0.6f;
        *(f32 *)(hero + 0x280) = 0.45f;
        break;
    }
    {
        u8 *hero_data = hero;
        if (*(s32 *)(hero_data + 0x25CC) == 4) {
            if (*(s16 *)(hero_data + 0x47C) < *(s32 *)(hero_data + 0x1B8) && !hero_data[0x46E]) {
                *(f32 *)(hero_data + 0x27C) = *(f32 *)(hero_data + 0x488);
            }
        } else if (*(s32 *)(hero_data + 0x25C4) == 6) {
            *(f32 *)(hero_data + 0x27C) = 0.5f;
        } else if (*(s32 *)(hero_data + 0x25C4) == 4) {
            *(f32 *)(hero_data + 0x278) = 0.350000023841858f;
        } else if (*(s32 *)(hero_data + 0x25CC) == 0x11 || *(s32 *)(hero_data + 0x25CC) == 0x12) {
            *(f32 *)(hero_data + 0x278) = 0.0f;
            *(f32 *)(hero_data + 0x27C) = 0.0f;
        } else if (*(s32 *)(hero_data + 0x25C4) == 0x81) {
            *(f32 *)(hero_data + 0x280) = 0.8f;
        } else if (*(s32 *)(hero_data + 0x25C4) == 0x50) {
            *(f32 *)(hero_data + 0x280) = 0.5f;
        }
    }
    if (snap != 0) {
        u8 *hero_data = hero;
        *(f32 *)(hero_data + 0x270) = *(f32 *)(hero_data + 0x278);
        *(f32 *)(hero_data + 0x274) = *(f32 *)(hero_data + 0x27C);
        *(f32 *)(hero_data + 0x284) = *(f32 *)(hero_data + 0x280);
    }
    if (!hero[0x2A7] || *(s32 *)(hero + 0x25D4) == 0x12 ||
        *(s32 *)(hero + 0x25E0) == 0x12 ||
        (!hero[0x25E4] && *(f32 *)(hero + 0x274) < 0.53f) ||
        *(s32 *)(hero + 0x25CC) == 0x11 || hero[0x1476] ||
        vec_distance_xy(hero + 0x260, hero + 0x80) > *(f32 *)(hero + 0x284) * 0.5f) {
        f32 *live = (f32 *)(hero + 0x270);
        u8 *hero_data = hero;
        approach_float(live, *(f32 *)(hero_data + 0x278), 0.024f);
        approach_float(live + 1, *(f32 *)(hero_data + 0x27C), 0.024f);
        game_spring(live + 5, live + 6, *(f32 *)(hero_data + 0x280), 0.0288000014f, 0.43200004f, 0.0800000056f);
    }
}
/* localdecomp:end func_L04_004FD298 */
