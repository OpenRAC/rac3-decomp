#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"


/* localdecomp:start func_L30_003A1210 */
extern s32 vidcomic_enemy_explode_glow_color;
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* Switches the moby to state a1, then starts the matching animation blend (moby_anim_blend) for
 * that state if it is not already playing, resetting the scale at obj+0x48 to 1.0 for states 66, 4,
 * 5 and 7. */
void vidcomic_enemy_set_state_us(struct Moby *a0, s32 a1) {
    struct VidcomicEnemyBytes *o = (struct VidcomicEnemyBytes *)a0;

    moby_set_state(a0, a1, -1);
    switch (o->state) {
    case 1:
        if (o->unk_43 == 1) {
            return;
        }
        moby_anim_blend_us(a0, 1, 0, vidcomic_enemy_explode_glow_color);
        return;
    case 66:
        if (o->unk_43 != 5) {
            moby_anim_blend_us(a0, 5, 0, vidcomic_enemy_explode_glow_color);
        }
        o->unk_48 = 1.0f;
        return;
    case 2:
    case 3:
        if (o->unk_43 == 3) {
            return;
        }
        moby_anim_blend_us(a0, 3, 0, vidcomic_enemy_explode_glow_color);
        return;
    case 4:
        if (o->unk_43 != 0) {
            moby_anim_blend_us(a0, 0, 0, 0);
        }
        o->unk_48 = 1.0f;
        return;
    case 5:
        if (o->unk_43 != 4) {
            moby_anim_blend_us(a0, 4, 0, vidcomic_enemy_explode_glow_color);
        }
        o->unk_48 = 1.0f;
        return;
    case 6:
        if (o->unk_43 == 5) {
            return;
        }
        moby_anim_blend_us(a0, 5, 0, 2);
        return;
    case 7:
        if (o->unk_43 != 2) {
            moby_anim_blend_us(a0, 2, 0, vidcomic_enemy_explode_glow_color);
        }
        o->unk_48 = 1.0f;
        return;
    case 0:
        break;
    }
}
/* localdecomp:end func_L30_003A1210 */
