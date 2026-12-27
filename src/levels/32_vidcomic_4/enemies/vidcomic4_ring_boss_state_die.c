#include "common.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_ring_boss_state_die.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L32_003A20C8 */
s32 moby_state_entered(void *);
extern s32 vidcomic_point_in_view(void *, f32);
extern void moby_set_triggered(void *, s32);
extern void moby_set_colour(void *, s32, s32, s32);
extern void moby_remove(void *);
extern void vidcomic4_ring_boss_set_camera_weights(struct Moby *, s32);
extern u8 *moby_array;

/* Ring boss death: on entry it triggers the orbiters that are on screen and removes the others,
   restores the camera weights, clears the two linked mobys' trigger flags and removes the boss. */
void vidcomic4_ring_boss_state_die(struct Moby *moby) {
    struct Vidcomic4RingBossVars *pvars = moby->pvar;
    s32 i;
    s32 *links;
    u8 **orbiter;

    if (moby_state_entered(moby) != 0) {
        for (i = 0; i < 6; i++) {
            orbiter = &((u8 **)&pvars->unk_1FC[4])[i];
            if (*orbiter != 0 && vidcomic_point_in_view(*orbiter + 0x10, 1.5f) != 0) {
                moby_set_triggered(*orbiter, 1);
                moby_set_colour(*orbiter, pvars->pulse.from[0], pvars->pulse.from[1], pvars->pulse.from[2]);
                (*orbiter)[0xA8] = 0xFF;
            } else {
                moby_remove(*orbiter);
            }
            *orbiter = 0;
        }
        vidcomic4_ring_boss_set_camera_weights(moby, 0);
        links = (s32 *)&pvars->unk_C4[28];
        for (i = 0; i < 2; i++) {
            if (*links != -1) {
                moby_set_triggered(moby_array + (*links << 8), 0);
            }
            links++;
        }
        moby_remove(moby);
    }
}
/* localdecomp:end func_L32_003A20C8 */

/* localdecomp:start func_L32_003A21E0 */
extern s32 vidcomic4_ring_boss_brake_frames;
extern f32 vidcomic4_ring_boss_fly_speed;
extern u8 *cuboid_table;

typedef struct {
    /* 0x00 */ u8 pad_00[0x90];
    /* 0x90 */ s32 unk_90;
} Vidcomic4RingBossStateDiePvars;

__asm__(".extern D_L32_001DE6F8, 4");
__asm__(".extern D_L32_001DE614, 4");
__asm__(".extern D_L32_001DFF00, 16");
s32 moby_state_entered(void *);
f32 lerp(f32, f32, f32);
void vidcomic4_ring_boss_move_towards(void *, void *, f32, f32);
void vidcomic4_ring_boss_set_state(void *, s32);

/* Ring boss moby state 1: brakes from full speed to zero over `vidcomic4_ring_boss_brake_frames` frames while
   heading for its movement point, and changes to moby state 2 once the ring is at rest (pvars
   +0x229). */
void vidcomic4_ring_boss_state_brake(struct Moby *moby) {
    struct Vidcomic4RingBossVars *pvars = moby->pvar;
    f32 progress;
    f32 speed;
    s32 frames;
    u8 ring_at_rest;

    if (moby_state_entered(moby) != 0) {
        pvars->alive = 0;
    }
    frames = pvars->alive;
    progress = (f32) (frames + 1) / (f32) vidcomic4_ring_boss_brake_frames;
    pvars->alive = frames + 1;
    if (progress > 1.0f) {
        progress = 1.0f;
    }
    speed = lerp(vidcomic4_ring_boss_fly_speed, 0.0f, progress);
    if (pvars->unk_22A != -1) {
        vidcomic4_ring_boss_move_towards(moby, cuboid_table + ((((Vidcomic4RingBossStateDiePvars *)((u8 *)pvars + (pvars->unk_22A << 2)))->unk_90) << 7) + 0x30, speed, 1.0f - progress);
    } else {
        vidcomic4_ring_boss_move_towards(moby, &moby->position, speed, 1.0f);
    }
    ring_at_rest = pvars->ring_at_rest;
    if (ring_at_rest != 0) {
        vidcomic4_ring_boss_set_state(moby, 2);
    }
}
/* localdecomp:end func_L32_003A21E0 */

/* localdecomp:start func_L32_003A22E0 */
extern f32 vidcomic4_ring_boss_arrive_distance;
__asm__(".extern D_L32_001DFF00, 16");
f32 vec_distance(void *, void *);
void vidcomic4_ring_boss_pick_move_point(void *);

/* Returns the position of the cuboid that is the ring boss's current movement point. */
static __inline__ u8 *target_pos_003A22E0(struct Vidcomic4RingBossVars *pvars) {
    u8 *points = &pvars->ids;

    return cuboid_table + (*(s32 *)(points + (pvars->unk_22A << 2)) << 7) + 0x30;
}

/* Ring boss moby state 2: flies to its movement point. On arrival (or with none) it picks the
   next one and requests an attack; when the ring leaves rest it goes back to moby state 1. */
void vidcomic4_ring_boss_state_fly(struct Moby *moby) {
    struct Vidcomic4RingBossVars *pvars = moby->pvar;

    if (pvars->unk_22A == -1 ||
        vec_distance(&moby->position, target_pos_003A22E0(pvars)) < vidcomic4_ring_boss_arrive_distance) {
        vidcomic4_ring_boss_pick_move_point(moby);
        pvars->unk_228 = 1;
    }
    vidcomic4_ring_boss_move_towards(moby, target_pos_003A22E0(pvars), vidcomic4_ring_boss_fly_speed, 1.0f);
    if (pvars->ring_at_rest == 0) {
        vidcomic4_ring_boss_set_state(moby, 1);
    }
}
/* localdecomp:end func_L32_003A22E0 */

/* localdecomp:start func_L32_003A23C8 */
extern s32 point_in_cuboid(void *, s32, s32);
extern void vidcomic4_ring_boss_set_state(void *, s32);
extern u8 hero_position[];

/* Ring boss waiting state: once the hero enters the cuboid at pvars +0xEC it sets the camera
   weights, triggers the two linked mobys and starts flying. */
void vidcomic4_ring_boss_state_wait_for_hero(struct Moby *moby) {
    struct Vidcomic4RingBossVars *pvars = moby->pvar;
    s32 i;
    s32 none;
    s32 *links;
    u8 *base;

    if (point_in_cuboid(hero_position, pvars->cuboid_index, 0)) {
        vidcomic4_ring_boss_set_camera_weights(moby, 1);
        links = (s32 *)&pvars->unk_C4[28];
        none = -1;
        for (i = 1; i >= 0; i--) {
            base = moby_array;
            if (*links != none) {
                moby_set_triggered(base + (*links << 8), 1);
            }
            links++;
        }
        vidcomic4_ring_boss_set_state(moby, 2);
    }
}
/* localdecomp:end func_L32_003A23C8 */

/* localdecomp:start func_L32_003A2468 */
extern s32 D_L32_001DEC54;
__asm__(".extern D_L32_001DEC54, 16");

/* Returns entry n of a table of 0x20-byte records as a float pointer. */
static __inline__ f32 *elem_003A2468(u8 **table, s32 index) {
    return (f32 *)(*table + (index << 5));
}

/*
 * Switches the float weights in the pvars of the moby at pvars +0x218 (probably the camera's):
 * with a nonzero flag the entry whose index is is 1 and the entries named by the four indices are
 * 0, and with zero the reverse.
 */
void vidcomic4_ring_boss_set_camera_weights(struct Moby *moby, s32 fight) {
    struct Vidcomic4RingBossVars *pvars = moby->pvar;
    struct Moby *camera;
    u8 *camera_pvars;
    u8 *base;
    s32 i;
    f32 *weight;

    if (pvars == 0) {
        return;
    }
    camera = pvars->camera;
    if (camera == 0) {
        return;
    }
    camera_pvars = camera->pvar;
    if (camera_pvars == 0) {
        return;
    }
    base = camera_pvars + 0x4C;
    for (i = 0; i < 4; i++) {
        if ((&pvars->unk_80)[i] != -1) {
            weight = elem_003A2468(&base, (&pvars->unk_80)[i]);
            if (fight != 0) {
                *weight = 0.0f;
            } else {
                *weight = 1.0f;
            }
        }
    }
    weight = elem_003A2468(&base, pvars->unk_E8);
    if (fight != 0) {
        *weight = 1.0f;
    } else {
        *weight = 0.0f;
    }
    D_L32_001DEC54 = fight ^ 1;
}
/* localdecomp:end func_L32_003A2468 */
