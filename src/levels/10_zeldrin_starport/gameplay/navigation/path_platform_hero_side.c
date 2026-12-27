#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/zeldrin_starport_records.h"
#include "structs/shared_weapons_records.h"
#include "structs/sound.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L10_00358008 */
extern u8 hero_position[];
extern u8 *cuboids[] __attribute__((section(".sdata")));
extern f32 vec_distance(void *, void *);

/* Says which end of the platform's run the hero is nearer: 1 the start, 0 the far end. The far
   end is the cuboid at pvars+0x90; with none, it is pvars+0xA0 above the moby and only heights
   are compared, and 2 is returned if that rise is zero. */
s32 path_platform_hero_side(struct Moby *moby) {
    struct CuboidPlatformVars *pvars = moby->pvar;
    f32 home_distance;
    f32 moby_z;
    f32 hero_z;
    f32 start_distance;
    f32 end_distance;
    s32 side;

    if (pvars->cuboid != -1) {
        home_distance = vec_distance(hero_position, &pvars->from_position);
        end_distance = vec_distance(hero_position, cuboids[0] + pvars->cuboid * 0x80 + 0x30);
        start_distance = home_distance;
        side = 0;
        if (!(end_distance < start_distance)) {
            side = 1;
        }
        return side;
    }
    if (pvars->unk_A0 == 0.0f) {
        return 2;
    }
    moby_z = moby->position.z;
    hero_z = ((struct SniperBeamRecord *)hero_position)->unk_00.z;
    start_distance = fabs_asm(hero_z - moby_z);
    end_distance = fabs_asm(hero_z - (moby_z + pvars->unk_A0));
    side = 0;
    if (!(end_distance < start_distance)) {
        side = 1;
    }
    return side;
}
/* localdecomp:end func_L10_00358008 */

/* localdecomp:start func_L10_003580D8 */
extern struct Hero hero;
extern u8 sound_slots_base[];
extern u8 camera_transform_starport[];
extern s32 path_platform_hero_side(struct Moby *);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern s32 moby_group_count(s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern f32 fast_cos(f32);
extern void moby_lerp_to_cuboid(void *, void *, void *, s32, f32);
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_record_motion(void *, void *, void *, void *);
extern void moby_set_state(void *, s32, s32);

/* Update for a platform that travels between its starting pose and the cuboid at pvars+0x90. It
   leaves when its triggered bit is set, when the hero is nearer the other end, or after he has
   stood on it for 8 frames, and it records its motion each frame so that riders are carried. The
   return trip from the far end also waits for the moby group at pvars+0xA4 to be empty the first
   time, and pauses while the hero is in the cuboid at pvars+0x98 below it. */
void cuboid_platform_update(struct Moby *moby) {
    struct CuboidPlatformVars *pvars;
    vu0_v4 prev_position;
    vu0_v4 prev_angles;
    vu0_v4 movement;
    s32 t;
    struct SoundSlot *slot;
    s32 sound_slot;
    s32 side;
    u8 hero_at_far_end;

    prev_position = *(vu0_v4 *)&moby->position;
    prev_angles = *(vu0_v4 *)&moby->rotation;
    pvars = moby->pvar;
    if (hero.ground_moby == moby && hero.ground_frames >= 2 && hero.air_frames <= 0) {
        pvars->timer++;
    } else if (hero.ground_moby != moby && pvars->timer != 0) {
        pvars->timer--;
    }
    if (pvars->timer > 8) {
        pvars->timer = 8;
    }
    /* States: 0 set up, 1 waiting at the start, 2 traveling out, 3 waiting at the far end, 4
       traveling back, 5 finished. */
    switch (moby->state) {
    case 0:
        if (pvars == 0) {
            moby_set_state(moby, 6, -1);
            return;
        }
        if (pvars->cuboid == -1) {
            moby->mode_flags |= 2;
            moby_set_state(moby, 6, -1);
            return;
        }
        pvars->unk_A8 = 0;
        pvars->unk_6C |= 1;
        *(vu0_v4 *)&pvars->from_position = *(vu0_v4 *)&moby->position;
        *(vu0_v4 *)&pvars->from_angles = *(vu0_v4 *)&moby->rotation;
        pvars->unk_9E = 0;
        if (pvars->unk_9C != 0) {
            *(vu0_v4 *)&moby->position = ((Cuboid *)cuboids[0])[pvars->cuboid].position;
            *(vu0_v4 *)&moby->rotation = ((Cuboid *)cuboids[0])[pvars->cuboid].angles;
            pvars->from_angles.w = 1.0f;
            moby_set_state(moby, 3, -1);
        } else {
            pvars->from_angles.w = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        hero_at_far_end = path_platform_hero_side(moby) == 0;
        if (pvars->unk_9E == 0 && (moby_is_triggered(moby) != 0 || hero_at_far_end != 0 || pvars->timer >= 8)) {
            pvars->unk_9E = 1;
            moby_set_state(moby, 2, -1);
            break;
        }
        if (moby_is_triggered(moby) == 0 && pvars->timer == 0) {
            pvars->unk_9E = 0;
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (pvars->unk_AA != 0) {
                pvars->sound_slot = moby_play_sound(pvars->unk_A9, 4, moby);
            } else {
                moby_play_sound(pvars->unk_A9, 0, moby);
            }
        }
        pvars->from_angles.w += 1.0f / ((pvars->unk_94 * 5.0f + 2.0f) / 6.0f);
        if (1.0f < pvars->from_angles.w) {
            pvars->from_angles.w = 1.0f;
        }
        moby_lerp_to_cuboid(moby, &pvars->from_position, &pvars->from_angles, pvars->cuboid, (1.0f - fast_cos(pvars->from_angles.w * 3.1415927f)) * 0.5f);
        if (1.0f <= pvars->from_angles.w) {
            if (pvars->unk_AA != 0) {
                sound_slot = pvars->sound_slot;
                if (sound_slot != -1) {
                    slot = sound_slots_base + (sound_slot << 7);
                    if (slot->owner == moby && slot->state != 0) {
                        sound_stop(sound_slot);
                    }
                }
                pvars->sound_slot = -1;
            }
            pvars->from_angles.w = 1.0f;
            if (pvars->unk_9D != 0) {
                moby_set_state(moby, 5, -1);
            } else {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        side = path_platform_hero_side(moby);
        if (side == 1) {
            t = 1;
        } else {
            t = 0;
        }
        if ((pvars->unk_A8 == 1 || moby_group_count(pvars->group, -1, 0) == 0) && pvars->unk_9E == 0 &&
            (moby_is_triggered(moby) != 0 || t != 0 || pvars->timer >= 8)) {
            pvars->unk_9E = 1;
            pvars->unk_A8 = 1;
            moby_set_state(moby, 4, -1);
            break;
        }
        if (moby_is_triggered(moby) == 0 && pvars->timer == 0) {
            pvars->unk_9E = 0;
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (pvars->unk_AA != 0) {
                pvars->sound_slot = moby_play_sound(pvars->unk_A9, 4, moby);
            } else {
                moby_play_sound(pvars->unk_A9, 0, moby);
            }
        }
        t = 0;
        if (pvars->cuboid_index != -1 && hero.pos.z < moby->position.z) {
            if (point_in_cuboid(&hero.pos, pvars->cuboid_index, 0) != 0 || point_in_cuboid(camera_transform_starport, pvars->cuboid_index, 0) != 0) {
                t = 1;
            }
        }
        if (t == 0) {
            pvars->from_angles.w -= 1.0f / ((pvars->unk_94 * 5.0f + 2.0f) / 6.0f);
            if (pvars->from_angles.w < 0.0f) {
                pvars->from_angles.w = 0.0f;
            }
            moby_lerp_to_cuboid(moby, &pvars->from_position, &pvars->from_angles, pvars->cuboid, (1.0f - fast_cos(pvars->from_angles.w * 3.1415927f)) * 0.5f);
        }
        if (pvars->from_angles.w <= 0.0f) {
            if (pvars->unk_AA != 0) {
                sound_slot = pvars->sound_slot;
                if (sound_slot != -1) {
                    slot = sound_slots_base + (sound_slot << 7);
                    if (slot->owner == moby && slot->state != 0) {
                        sound_stop(sound_slot);
                    }
                }
                pvars->sound_slot = -1;
            }
            pvars->from_angles.w = 0.0f;
            if (pvars->unk_9D != 0) {
                moby_set_state(moby, 5, -1);
            } else {
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 5:
        moby->mode_flags |= 2;
        break;
    }
    if (moby->state < 5) {
        vec_sub_ba(&movement, &moby->position, &prev_position);
        moby_record_motion(pvars->unk_30, &movement, &prev_angles, &moby->rotation);
    }
}
/* localdecomp:end func_L10_003580D8 */
