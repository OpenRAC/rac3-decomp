#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_34.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L34_00350A90 */
typedef struct {
    /* 0x00 */ VidcomicLauncherBurst e[14];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 timer;
    /* 0x78 */ s32 shots_left;
    /* 0x7C */ s32 burst_index;
    /* 0x80 */ f32 shot_speed;
    /* 0x84 */ s32 unk_84;
} VidcomicLauncherVars;
extern struct Hero hero;
extern void vidcomic_launcher_upkeep(struct Moby *);
extern f32 vec_distance_xy(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick(void *);
extern s32 vidcomic_bolt_spawn(s32, s32);

/* Update of a launcher that fires bursts of shots following a table of burst sizes and pauses.
   It holds its fire while the hero is inside a fixed box (x 108 to 120, z 83 to 100). */
void vidcomic_launcher_update(struct Moby *moby) {
    struct VidcomicLauncherVars *pvars = moby->pvar;
    f32 hero_distance;
    s32 hero_in_safe_area;
    struct Moby *shot;
    struct VidcomicBoltVars *bolt;
    s32 shots_left;
    struct Hero *ratchet;

    vidcomic_launcher_upkeep(moby);
    hero_distance = vec_distance_xy(&moby->position, &hero.pos);
    ratchet = &hero;
    hero_in_safe_area = 0;
    if (ratchet->pos.z > 83.0f && ratchet->pos.z < 100.0f &&
        ratchet->pos.x > 108.0f && ratchet->pos.x < 120.0f) {
        hero_in_safe_area = 1;
    }
    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (hero_in_safe_area) {
            break;
        }
        moby_play_sound(0, 0, moby);
        pvars->shots_left = pvars->shots_left2;
        if (moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, 6);
        }
        moby_set_state(moby, 2, -1);
        break;
    case 2:
        if (timer_tick(&pvars->timer)) {
            shot = (struct Moby *)vidcomic_bolt_spawn((s32)moby, 0);
            if (shot != 0) {
                bolt = shot->pvar;
                bolt->speed = pvars->shot_speed;
                if (pvars->unk_84 != 0) {
                    bolt->unk_00 = pvars->unk_84;
                }
            }
            shots_left = pvars->shots_left - 1;
            pvars->shots_left = shots_left;
            if (shots_left < 0) {
                pvars->shots_left = 0;
            }
            pvars->timer = 0xC;
        }
        if (pvars->shots_left == 0) {
            pvars->timer = ((VidcomicLauncherVars *)pvars)->e[pvars->burst_index].b;
            pvars->burst_index += 1;
            if (((VidcomicLauncherVars *)pvars)->e[pvars->burst_index].a == 0) {
                pvars->burst_index = 0;
            }
            pvars->shots_left = ((VidcomicLauncherVars *)pvars)->e[pvars->burst_index].a;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (hero_in_safe_area) {
            moby_set_state(moby, 1, -1);
        }
        if (moby->state_time >= 0x1A && moby->cur_seq != 0) {
            moby_play_sound(1, 0, moby);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 6);
            }
        }
        if (timer_tick(&pvars->timer) && hero_distance > 5.0f) {
            moby_play_sound(0, 0, moby);
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 6);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L34_00350A90 */

/* localdecomp:start func_L34_00350D80 */
extern u8 vidcomic_zero_vector;
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn(void *, s32, u8 *, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);

/* Advances the launcher's frame counter and destroys it, with an explosion and debris, when it
   is hit by a moby of class 0x15C6, 0x1363 or 0x1EF9. */
void vidcomic_launcher_upkeep(struct Moby *moby) {
    struct MobyHit *hit;
    struct Moby *attacker;
    s16 attacker_class;
    if (moby->state_time < 0xFFFF) {
        moby->state_time += 1;
    }
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit == 0) {
        return;
    }
    moby->hit = 0xFF;
    attacker = (struct Moby *)hit->attacker;
    if (attacker == 0) {
        return;
    }
    attacker_class = attacker->oclass;
    if (attacker_class != 0x15C6 && attacker_class != 0x1363 && attacker_class != 0x1EF9) {
        return;
    }
    moby_play_sound(2, 0, moby);
    explosion_spawn(&moby->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.57f, 0.0f, 0.0f, 2.0f, 1, 1, 1, 0, 1, 0,
                      0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                      0x280000FF, 0x3064FF, 0);
    crate_debris_spawn(moby, 0xF, &vidcomic_zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0xFF, 0xB4, 0, 0, 0x23, 0, 3);
    moby_remove(moby);
}
/* localdecomp:end func_L34_00350D80 */
