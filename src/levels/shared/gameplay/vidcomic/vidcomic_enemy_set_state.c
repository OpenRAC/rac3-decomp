#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x30]; u8 x30[0x20]; s32 x50; u8 pad54[0x6C - 0x54]; f32 x6C; u8 pad70[8]; f32 x78; } VidcomicEnemyVars;
typedef struct { u8 pad[0x68]; VidcomicEnemyVars *x68; u8 pad6C[0xF0 - 0x6C]; f32 xF0; } VidcomicEnemyMoby;

/* localdecomp:start func_L30_003A2C68 */
extern s32 vidcomic_enemy_anim_blend_ticks;
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Puts the vid-comic enemy into a state and blends in that state's animation unless it is
   already playing; states 0x42, 4, 5 and 7 also set the word at +0x48 to 1.0. */
void vidcomic_enemy_set_state(VidcomicEnemyMoby *moby, s32 state) {
    u8 *bytes = (u8 *)moby;

    moby_set_state(moby, state, -1);
    switch (bytes[0x20]) {
    case 1:
        if (bytes[0x43] == 1) {
            return;
        }
        moby_anim_blend(moby, 1, 0, (vidcomic_enemy_anim_blend_ticks * 5 + 2) / 6);
        return;
    case 66:
        if (bytes[0x43] != 5) {
            moby_anim_blend(moby, 5, 0, (vidcomic_enemy_anim_blend_ticks * 5 + 2) / 6);
        }
        *(f32 *)(bytes + 0x48) = 1.0f;
        return;
    case 2:
    case 3:
        if (bytes[0x43] == 3) {
            return;
        }
        moby_anim_blend(moby, 3, 0, (vidcomic_enemy_anim_blend_ticks * 5 + 2) / 6);
        return;
    case 4:
        if (bytes[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        *(f32 *)(bytes + 0x48) = 1.0f;
        return;
    case 5:
        if (bytes[0x43] != 4) {
            moby_anim_blend(moby, 4, 0, (vidcomic_enemy_anim_blend_ticks * 5 + 2) / 6);
        }
        *(f32 *)(bytes + 0x48) = 1.0f;
        return;
    case 6:
        if (bytes[0x43] == 5) {
            return;
        }
        moby_anim_blend(moby, 5, 0, 2);
        return;
    case 7:
        if (bytes[0x43] != 2) {
            moby_anim_blend(moby, 2, 0, (vidcomic_enemy_anim_blend_ticks * 5 + 2) / 6);
        }
        *(f32 *)(bytes + 0x48) = 1.0f;
        return;
    case 0:
        break;
    }
}
/* localdecomp:end func_L30_003A2C68 */
