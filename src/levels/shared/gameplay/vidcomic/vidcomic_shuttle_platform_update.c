#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_shuttle_platform_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L30_00344E80 */


extern struct Hero hero;
extern u8 sound_slots_base[];
extern s32 vidcomic_shuttle_platform_return_delay;
extern s32 vidcomic_shuttle_platform_end_wait;
extern f32 vidcomic_shuttle_platform_follow_drop;

extern s32 moby_state_entered(struct Moby *);
extern void platform_slide_step(struct Moby *);
extern f32 vec_distance(void *, void *);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 hero_is_on_moby(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);
extern void platform_follow_hero(struct Moby *);
extern void platform_set_fraction(struct Moby *, f32);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);

/* Update of a platform that shuttles between its two end points. In state 0xB it keeps changing
   ends; after the hero has been off it for long enough it enters state 0xC and heads back to its
   rest end, or follows its progress when it is below the hero, until he boards again. Class
   0x19B9 and 0x1B16 also run a movement sound. */
void vidcomic_shuttle_platform_update(struct Moby *moby)
{
    struct VidcomicVars *pvars = moby->pvar;
    u8 state = moby->state;
    s32 saved_side;
    f32 target_fraction;
    f32 fraction;
    struct SoundSlot *sound_slot;

    switch (state) {
    case 0xB:
        if (moby_state_entered(moby) != 0) {
            if (pvars->unk_1B7 == 0) {
                pvars->saved_side = (pvars->saved_side + 1) % 2;
            }
            pvars->unk_1B7 = 0;
            pvars->hero_on = 1;
            pvars->timer = 0;
        }
        platform_slide_step(moby);
        if (moby->oclass == 0x19B9) {
            if ((pvars->saved_side != 0 && vec_distance(&pvars->position.x, &pvars->end.x) <= 0.0f)
                || (pvars->saved_side == 0 && vec_distance(&pvars->position.x, &pvars->position2.x) <= 0.0f)) {
                if (pvars->sound != -1) {
                    sound_slot = sound_slots_base + (pvars->sound << 7);
                    if (sound_slot->owner == moby && sound_slot->state != 0) {
                        sound_stop(pvars->sound);
                    }
                }
                pvars->sound = -1;
            } else {
                if (pvars->sound != -1) {
                    sound_slot = sound_slots_base + (pvars->sound << 7);
                    if (sound_slot->owner == moby && sound_slot->state != 0) {
                        goto skip;
                    }
                }
                pvars->sound = moby_play_sound(0, 4, moby);
            }
        }
    skip:
        if (hero_is_on_moby(moby) == 0) {
            if (pvars->hero_on != 0) {
                pvars->hero_on = 0;
                pvars->timer = 0;
            } else {
                pvars->timer++;
            }
            if (pvars->timer > vidcomic_shuttle_platform_return_delay) {
                pvars->unk_1B7 = 1;
                moby_set_state(moby, 0xC, -1);
            }
        } else {
            if (pvars->hero_on == 0) {
                pvars->timer = 0;
                pvars->hero_on = 1;
            } else if ((pvars->saved_side != 0 && vec_distance(&pvars->position.x, &pvars->end.x) <= 0.0f)
                       || (pvars->saved_side == 0 && vec_distance(&pvars->position.x, &pvars->position2.x) <= 0.0f)) {
                pvars->timer++;
            }
            if (pvars->timer > vidcomic_shuttle_platform_end_wait) {
                pvars->timer = 0;
                pvars->saved_side = !pvars->saved_side;
            }
        }
        break;
    case 0xC:
        if (pvars->unk_1B7 == 0 || pvars->saved_side2 == 0xFF) {
            platform_follow_hero(moby);
        } else {
            saved_side = pvars->saved_side;
            pvars->saved_side = pvars->saved_side2;
            if (pvars->position.z < hero.pos.z - vidcomic_shuttle_platform_follow_drop) {
                fraction = vec_distance(&pvars->position.x, &pvars->position2.x);
                fraction = fraction / vec_distance(&pvars->position2.x, &pvars->end.x);
                target_fraction = fraction;
                approach_eased(&target_fraction, &pvars->unk_164, fraction, pvars->acceleration, pvars->decel, pvars->max_speed);
                if (target_fraction > 1.0f) {
                    target_fraction = 1.0f;
                } else if (target_fraction < 0.0f) {
                    target_fraction = 0.0f;
                }
                platform_set_fraction(moby, target_fraction);
                pvars->saved_side = saved_side;
            } else {
                platform_slide_step(moby);
                pvars->saved_side = saved_side;
            }
        }
        if (hero.air_frames == 0 && hero.ground_moby == moby) {
            moby_set_state(moby, 0xB, -1);
        }
        break;
    }
    if (moby->oclass == 0x1B16) {
        if (moby->state == 0xB && pvars->unk_164 > 0.0f) {
            if (pvars->sound != -1) {
                sound_slot = sound_slots_base + (pvars->sound << 7);
                if (sound_slot->owner == moby && sound_slot->state != 0) {
                    return;
                }
            }
            pvars->sound = moby_play_sound(0, 4, moby);
        } else if (moby->state == 0xB && pvars->unk_164 < 0.0f) {
            if (pvars->sound != -1) {
                sound_slot = sound_slots_base + (pvars->sound << 7);
                if (sound_slot->owner == moby && sound_slot->state != 0) {
                    return;
                }
            }
            pvars->sound = moby_play_sound(1, 4, moby);
        } else {
            if (pvars->sound != -1) {
                sound_slot = sound_slots_base + (pvars->sound << 7);
                if (sound_slot->owner == moby && sound_slot->state != 0) {
                    sound_stop(pvars->sound);
                }
            }
            pvars->sound = -1;
        }
    }
}
/* localdecomp:end func_L30_00344E80 */
