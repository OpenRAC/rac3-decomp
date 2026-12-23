#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_00359418 (src/levels/shared/L30_00359418.c): 101 -> 121 */
/* localdecomp:start func_L30_00358310 */
typedef struct { s32 f0; s32 f4; char p8[0x3C]; s32 f44; s32 f48; char p4C[0x54]; s32 fA0; char pA4[0x18]; s32 fBC; } VidcomicLevel32EventVars;
extern u8 *D_L30_001DF71C_00358310;
extern s32 D_L30_001DF2C0_00358310;
extern u8 hero_position_us[];
extern u8 sound_slots_base_us[];
extern void moby_set_triggered(void *, s32);
extern s32 func_0037E0F0(void *, s32, s32);
extern void vidcomic_help_show_once(int, int);
extern s32 level_l01_sound_play(s32, s32, void *, s32);
extern void func_0039FB08(s32);

/* Per-frame update of a controller moby: sets a linked moby's flag once a counter reaches 121,
 * calls `vidcomic_help_show_once` when the hero is inside a box, plays or stops a sound by the hero's mode
 * 0xAD, and sets two hero fields in another box. */
void func_L30_00358310(u8 *moby) {
    VidcomicLevel32EventVars *v = *(VidcomicLevel32EventVars **)(moby + 0x68);
    u8 *h;
    s32 id;
    if (v->f0 != 0) {
        if (v->f4 != 0 && D_L30_001DF71C_00358310[(v->f4 << 8) + 0x20] >= 0xFD) {
            if (v->fA0 < 0x79) {
                v->fA0++;
            }
        }
        if (v->fA0 >= 0x79) {
            moby_set_triggered(D_L30_001DF71C_00358310 + (v->f0 << 8), 1);
        } else {
            moby_set_triggered(D_L30_001DF71C_00358310 + (v->f0 << 8), 0);
        }
    }
    if (func_0037E0F0(hero_position_us, v->f44, 0)) {
        vidcomic_help_show_once(0xCA3, 0x66);
    }
    h = hero_position_us - 0x80;
    if (*(s32 *)(h + 0x25C4) == 0xAD) {
        if (v->fBC == -1 || sound_slots_base_us[v->fBC * 0x80 + 0xD0] == 0) {
            v->fBC = level_l01_sound_play(0x11, 4, *(void **)(h + 0x25C0), 0);
        }
    } else {
        id = v->fBC;
        if (id != -1 && sound_slots_base_us[id * 0x80 + 0xD0] != 0) {
            func_0039FB08(id);
            v->fBC = -1;
        }
    }
    if (func_0037E0F0(hero_position_us, v->f48, 0) && D_L30_001DF2C0_00358310 < 0x1E) {
        u8 *g = hero_position_us - 0x80;
        *(s32 *)(g + 0x1B04) = 3;
        *(s32 *)(g + 0x1B08) = 0x14;
    }
}
/* localdecomp:end func_L30_00358310 */
