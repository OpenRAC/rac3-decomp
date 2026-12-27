#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_2.h"
#include "structs/moby.h"
#include "structs/vidcomic_2_records.h"

/* localdecomp:start func_L33_003A2838 */

extern u8 *hero_moby[];
extern u8 vidcomic_glob_split_cross_axis[];
extern u8 vidcomic_breakable_glint_velocity;
extern s32 vidcomic_breakable_glint_color;
__asm__(".extern D_L33_001DEB00, 4");

extern void moby_set_class(void *, s32);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 moby_is_triggered(void *);
extern s32 class_sound_play(s32, s32, u8 *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void vec_set_length(void *, void *, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 rand_int(s32, s32);
extern void glint_pieces_spawn(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void moby_sounds_stop(void *, s32);

/* Update of a breakable moby: state 0 switches to the class in pvars+0 if it differs, state 1
   waits to be triggered or hit by the hero or the hero's weapon, and state 2 throws debris and
   then changes to the class in pvars+4, or hides when that is negative. Class 0x1907 also
   scatters glinting pieces. */
void vidcomic_breakable_update_l33(struct Moby *moby) {
    struct VidcomicBreakableVars *pvars = moby->pvar;
    u8 base_velocity[16] __attribute__((aligned(16)));
    struct VidcomicBreakableUpdateL33Damage *damage;
    s32 was_hit;
    s16 attacker_class;
    s32 new_class;

    switch (moby->state) {
    case 0:
        new_class = pvars->intact_class;
        if (new_class != moby->oclass && new_class > 0) {
            moby_set_class(moby, new_class);
            refresh_moby_spatial_bounds_from_basis(moby);
            moby->prev_key = 0;
            moby->cur_key = 0;
            moby->mode_flags &= 0xFFFA;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        was_hit = 0;
        if (pvars->breaks_on_hit != 0) {
            moby->collision = moby->pclass->collision;
            damage = damage_queue_get(moby, 0x10000, 0);
            if (damage != 0) {
                moby->hit = 0xFF;
                if (0.0f < damage->unk_2C) {
                    attacker_class = ((struct Moby *)damage->unk_20)->oclass;
                    if (attacker_class == ((struct Moby *)hero_moby[0])->oclass || attacker_class == 0x173F || attacker_class == 0x1F01) {
                        was_hit = 1;
                    }
                }
            }
        }
        if (moby_is_triggered(moby) != 0 || was_hit != 0) {
            if (pvars->intact_class == 0x1985) {
                class_sound_play(1, 0, moby, 0x1985);
            }
            if (pvars->intact_class == 0x1C5D) {
                class_sound_play(0, 0, moby, 0x1C5D);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            vec_set_length(base_velocity, vidcomic_glob_split_cross_axis, 0.014f);
            moby_play_sound(0, 0, moby);
            crate_debris_spawn(moby, 0x1F, base_velocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f,
                              0x50, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            if (moby->oclass == 0x1907) {
                glint_pieces_spawn(moby, &moby->position, 1.5f, rand_int(10, 13), 1, &vidcomic_breakable_glint_velocity, 3.0f, 1.75f, 2.5f, vidcomic_breakable_glint_color, 0, 0x46);
            }
            if (pvars->broken_class >= 0) {
                moby_set_class(moby, pvars->broken_class);
                refresh_moby_spatial_bounds_from_basis(moby);
                moby->cur_key = 0;
                moby->prev_key = 0;
                moby->mode_flags &= 0xFFFA;
            } else {
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
            }
        }
        break;
    }
}
/* localdecomp:end func_L33_003A2838 */
