#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_shuttle_platform_update.h"

/* localdecomp:start func_L30_00344E80 */
typedef struct {
    u8 pad_0[0x130];
    f32 position[4];        /* 0x130 */
    f32 start[4];           /* 0x140 */
    f32 end[4];             /* 0x150 */
    f32 progress;           /* 0x160 */
    f32 speed;              /* 0x164 */
    f32 pad_168[2];
    f32 acceleration;       /* 0x170 */
    f32 f174;               /* 0x174 */
    f32 max_speed;          /* 0x178 */
    u8 pad_17C[0x180 - 0x17C];
    s32 timer;              /* 0x180 */
    u8 pad_184[0x194 - 0x184];
    s32 side;               /* 0x194 */
    u8 pad_198[0x1A0 - 0x198];
    s32 sound;              /* 0x1A0 */
    u8 pad_1A4[0x1B5 - 0x1A4];
    u8 hero_on;             /* 0x1B5 */
    u8 b1B6;                /* 0x1B6 */
    u8 b1B7;                /* 0x1B7 */
} VidcomicShuttlePlatformVars;

typedef struct {
    u8 pad_0[0x88];
    f32 z;                  /* 0x88 */
    u8 pad_8C[0x35C - 0x8C];
    u8 *p35C;               /* 0x35C */
    u8 pad_360[0x36E - 0x360];
    s16 h36E;               /* 0x36E */
} ShuttlePlatformHeroView;

extern ShuttlePlatformHeroView hero;
extern u8 sound_slots_base[];
extern s32 vidcomic_shuttle_platform_return_delay;
extern s32 vidcomic_shuttle_platform_end_wait;
extern f32 vidcomic_shuttle_platform_follow_drop;

extern s32 moby_state_entered(u8 *);
extern void platform_slide_step(u8 *);
extern f32 vec_distance(void *, void *);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 hero_is_on_moby(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void platform_follow_hero(u8 *);
extern void platform_set_fraction(u8 *, f32);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);

/* Update of a platform that shuttles between its two end points. In state 0xB it keeps changing
   ends; after the hero has been off it for long enough it enters state 0xC and heads back to its
   rest end, or follows its progress when it is below the hero, until he boards again. Class
   0x19B9 and 0x1B16 also run a movement sound. */
void vidcomic_shuttle_platform_update(u8 *moby)
{
    VidcomicShuttlePlatformVars *pvars = *(VidcomicShuttlePlatformVars **)(moby + 0x68);
    u8 state = moby[0x20];
    s32 saved_side;
    f32 target_fraction;
    f32 fraction;
    u8 *sound_slot;

    switch (state) {
    case 0xB:
        if (moby_state_entered(moby) != 0) {
            if (pvars->b1B7 == 0) {
                pvars->side = (pvars->side + 1) % 2;
            }
            pvars->b1B7 = 0;
            pvars->hero_on = 1;
            pvars->timer = 0;
        }
        platform_slide_step(moby);
        if (*(s16 *)(moby + 0xAA) == 0x19B9) {
            if ((pvars->side != 0 && vec_distance(pvars->position, pvars->end) <= 0.0f)
                || (pvars->side == 0 && vec_distance(pvars->position, pvars->start) <= 0.0f)) {
                if (pvars->sound != -1) {
                    sound_slot = sound_slots_base + (pvars->sound << 7);
                    if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                        sound_stop(pvars->sound);
                    }
                }
                pvars->sound = -1;
            } else {
                if (pvars->sound != -1) {
                    sound_slot = sound_slots_base + (pvars->sound << 7);
                    if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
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
                pvars->b1B7 = 1;
                moby_set_state(moby, 0xC, -1);
            }
        } else {
            if (pvars->hero_on == 0) {
                pvars->timer = 0;
                pvars->hero_on = 1;
            } else if ((pvars->side != 0 && vec_distance(pvars->position, pvars->end) <= 0.0f)
                       || (pvars->side == 0 && vec_distance(pvars->position, pvars->start) <= 0.0f)) {
                pvars->timer++;
            }
            if (pvars->timer > vidcomic_shuttle_platform_end_wait) {
                pvars->timer = 0;
                pvars->side = !pvars->side;
            }
        }
        break;
    case 0xC:
        if (pvars->b1B7 == 0 || pvars->b1B6 == 0xFF) {
            platform_follow_hero(moby);
        } else {
            saved_side = pvars->side;
            pvars->side = pvars->b1B6;
            if (pvars->position[2] < hero.z - vidcomic_shuttle_platform_follow_drop) {
                fraction = vec_distance(pvars->position, pvars->start);
                fraction = fraction / vec_distance(pvars->start, pvars->end);
                target_fraction = fraction;
                approach_eased(&target_fraction, &pvars->speed, fraction, pvars->acceleration, pvars->f174, pvars->max_speed);
                if (target_fraction > 1.0f) {
                    target_fraction = 1.0f;
                } else if (target_fraction < 0.0f) {
                    target_fraction = 0.0f;
                }
                platform_set_fraction(moby, target_fraction);
                pvars->side = saved_side;
            } else {
                platform_slide_step(moby);
                pvars->side = saved_side;
            }
        }
        if (hero.h36E == 0 && hero.p35C == moby) {
            moby_set_state(moby, 0xB, -1);
        }
        break;
    }
    if (*(s16 *)(moby + 0xAA) == 0x1B16) {
        if (moby[0x20] == 0xB && pvars->speed > 0.0f) {
            if (pvars->sound != -1) {
                sound_slot = sound_slots_base + (pvars->sound << 7);
                if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    return;
                }
            }
            pvars->sound = moby_play_sound(0, 4, moby);
        } else if (moby[0x20] == 0xB && pvars->speed < 0.0f) {
            if (pvars->sound != -1) {
                sound_slot = sound_slots_base + (pvars->sound << 7);
                if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    return;
                }
            }
            pvars->sound = moby_play_sound(1, 4, moby);
        } else {
            if (pvars->sound != -1) {
                sound_slot = sound_slots_base + (pvars->sound << 7);
                if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    sound_stop(pvars->sound);
                }
            }
            pvars->sound = -1;
        }
    }
}
/* localdecomp:end func_L30_00344E80 */
