#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/variants/levels/01_veldin/weapons/small_carrier_update.h"
#include "structs/moby.h"
#include "structs/veldin_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L01_003BCDF8 */
#include "vu0.h"
extern Snd80 sound_slots_base[];
extern u8 *map_path_table_003BCDF8[];
__asm__(".extern D_L01_001DEA20, 8");
extern s32 small_carrier_smoke_joints[2];
extern int small_carrier_pre_update(struct Moby *);
extern void small_carrier_remove(struct Moby *, int);
extern void small_carrier_break_apart();
extern void small_carrier_update_visuals();
extern void small_carrier_fire_shot();
extern void moby_points_smoke_and_explode(void *, s32, void *, f32);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_change_state(void *, s32, s32);
extern void walker_move_by(void *, void *);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern void explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void moby_point_position(void *, s32, void *);
extern void approach_eased_speed(void *, f32, f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_length(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_sub(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick_short(void *);


/* Update for a smaller path-bound carrier (probably a Tyhrranoid vehicle): drives along its
   path, turns towards the target and fires bursts, and on death throws debris and releases its
   passengers. */
void small_carrier_update(struct Moby *moby) {
    SmallCarrierVars *pvars = moby->pvar;
    s32 substate;
    s32 knockback;
    s32 engine_sound, fire_stop_sound, fire_start_sound, death_fire_sound, death_engine_sound;
    f32 f20, f21, f12;
    u8 *path;
    u8 *end_point;
    struct SoundSlot *sound_slot;
    vu0_v4 sp90, spA0, spB0, spC0;

    if (small_carrier_pre_update((SmallCarrierUpdateView *)moby)) {
        small_carrier_remove((SmallCarrierUpdateView *)moby, 1);
        return;
    }
    engine_sound = pvars->h33C;
    if (engine_sound == -1 || (sound_slot = (struct SoundSlot *)&sound_slots_base[engine_sound])->owner != moby || sound_slot->state == 0) {
        pvars->h33C = moby_play_sound(1, 4, moby);
    }
    substate = moby->behavior;
    switch (substate) {
    case 0:
        if (moby->state != 8) {
            if (moby_substate_entered(moby) != 0 || moby->state == 3) {
                moby_set_state(moby, 2, -1);
            }
            if (pvars->target_info.valid == 1) {
                moby_set_state(moby, 1, 1);
            }
        }
        break;
    case 1:
        if (moby->state != 8) {
            moby_substate_entered(moby);
            if (pvars->target_info.valid == substate) {
                moby_change_state(moby, 4, -1);
            } else {
                fire_stop_sound = pvars->unk_33E;
                if (fire_stop_sound != -1) {
                    sound_slot = (struct SoundSlot *)&sound_slots_base[fire_stop_sound];
                    if (sound_slot->owner == moby && sound_slot->state != 0) {
                        sound_stop(fire_stop_sound);
                    }
                    pvars->unk_33E = -1;
                }
                moby_set_state(moby, 1, 0);
            }
        }
        break;
    default:
        break;
    }
    switch (moby->state) {
    case 2:
        if (moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, 8);
        }
        if (pvars->path_index != -1) {
            sp90.x = fast_cos(fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
            sp90.y = fast_sin(fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
            sp90.z = 0;
            *(vu0_q *)&spA0 = ((MapPathTableData *)map_path_table_003BCDF8[pvars->path_index])->unk_10;
            vec_sub_ab(&spA0, &spA0, &moby->position);
            f12 = vec_length(&spA0);
            approach_eased_speed(&pvars->vel_x, f12, pvars->unk_338 * 0.00040000002f, pvars->unk_338 * 0.00040000002f, pvars->unk_334 * 0.020000002f);
            vec_set_length(&spA0, &spA0, pvars->vel_x);
            walker_move_by(moby, &spA0);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            pvars->timer = 5;
            fire_start_sound = pvars->unk_33E;
            if (fire_start_sound == -1 || (sound_slot = (struct SoundSlot *)&sound_slots_base[fire_start_sound])->owner != moby || sound_slot->state == 0) {
                pvars->unk_33E = moby_play_sound(0, 4, moby);
            }
        }
        if (pvars->path_index != -1) {
            sp90.x = fast_cos(fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
            sp90.y = fast_sin(fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
            sp90.z = 0;
            f20 = moby->matrix[1].x * sp90.x + moby->matrix[1].y * sp90.y;
            f21 = sp90.z;
            path = map_path_table_003BCDF8[pvars->path_index];
            end_point = path + 0x10;
            if (!(f21 < f20)) {
                end_point = end_point + (*(s32 *)path - 1) * 16;
            }
            *(vu0_q *)&spA0 = *(vu0_q *)end_point;
            vec_sub_ab(&spA0, &spA0, &moby->position);
            {
                f32 q = f20 / vec_length(&sp90);
                if (!(f21 < f20)) q = -q;
                approach_eased_speed(&pvars->vel_x, q, pvars->unk_338 * 0.00040000002f, pvars->unk_338 * 0.00040000002f, pvars->unk_334 * 0.020000002f);
            }
            vec_set_length(&spA0, &spA0, pvars->vel_x);
            walker_move_by(moby, &spA0);
        }
        angle_approach(&moby->rotation.z, pvars->rate, 0.040000003f, 0.040000003f, 2.0000002f, &pvars->walker.turn_speed, 0);
        moby_point_position(moby, 0, &sp90);
        f12 = angle_sub(fast_atan2(vec_distance_xy(&pvars->target_info.position.x, &sp90), sp90.z - pvars->target_info.position.z), moby->rotation.y);
        if (1.5707964f < f12) {
            f12 = 1.5707964f;
        } else if (f12 < 0.0f) {
            f12 = 0.0f;
        }
        pvars->unk_2D4 = f12;
        if (timer_tick_short(&pvars->timer)) {
            moby_point_position(moby, 0xC, &spA0);
            moby_point_position(moby, 0xB, &spB0);
            vec_sub_ab(&spC0, &spB0, &spA0);
            vec_set_length(&spC0, &spC0, 0.70000005f);
            small_carrier_fire_shot(moby, 0);
            pvars->timer = 5;
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            if (pvars->point_count < 3) {
                pvars->point_count++;
            }
        }
        knockback = enemy_knockback_update(moby, &pvars->reaction.pulse.timer);
        death_fire_sound = pvars->unk_33E;
        if (death_fire_sound != -1) {
            sound_slot = (struct SoundSlot *)&sound_slots_base[death_fire_sound];
            if (sound_slot->owner == moby && sound_slot->state != 0) {
                sound_stop(death_fire_sound);
            }
            pvars->unk_33E = -1;
        }
        if ((knockback & 1) || pvars->health <= 0.0f) {
            death_engine_sound = pvars->h33C;
            if (death_engine_sound != -1) {
                sound_slot = (struct SoundSlot *)&sound_slots_base[death_engine_sound];
                if (sound_slot->owner == moby && sound_slot->state != 0) {
                    sound_stop(death_engine_sound);
                }
            }
            pvars->h33C = -1;
            moby_play_sound(2, 0, moby);
            moby->collision = 0;
            small_carrier_break_apart(moby);
            explosion_spawn((u8 *)&moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            small_carrier_remove((SmallCarrierUpdateView *)moby, 1);
            return;
        }
        if (knockback & 2) {
            moby_set_state(moby, 1, 0);
        }
        break;
    default:
        break;
    }
    if (moby->behavior != 0) {
        moby_points_smoke_and_explode(moby, pvars->point_count, small_carrier_smoke_joints, 1.0f);
    }
    small_carrier_update_visuals(moby);
}
/* localdecomp:end func_L01_003BCDF8 */

/* localdecomp:start func_L01_003BD608 */
extern u8 *moby_array_a;
__asm__(".extern D_L01_001E001C_a, 16");
extern u8 *moby_array_b;
__asm__(".extern D_L01_001E001C_b, 16");
extern s32 moby_group_total;
__asm__(".extern D_001E0058_sda, 4");
extern s16 *moby_groups[];
extern void func_00444D90(void *, s32, s32, s32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
/* Seats the carrier's passengers: keeps the pilot on joint 1 and the group members of classes
   0x16BD and 0x16E4 on joints 2 up, setting their animation and switching off their collision. */
void small_carrier_seat_riders(void *carrier, SmallCarrierRiderLinks *pvars) {
    SmallCarrierRider *passenger;
    s16 *member;
    s32 seat;
    if (pvars->moby_index != -1) {
        passenger = (SmallCarrierRider *)(moby_array_a + (pvars->moby_index << 8));
        if (passenger->cur_seq != 5) func_00444D90(passenger, 5, 0, 6);
        moby_attach_to_joint(carrier, passenger, 1, 0);
        passenger->collision = 0;
    }
    if (pvars->moby_group_index != -1) {
        seat = 0;
        member = moby_groups[pvars->moby_group_index];
        while ((pvars->moby_group_index & 0xFF) != 0xFF && pvars->moby_group_index <= moby_group_total && member != 0 && (member[-1] >= 0 || member == moby_groups[pvars->moby_group_index])) {
            passenger = (SmallCarrierRider *)(moby_array_b + ((*(u16 *)member & 0x7FFF) << 8));
            if (passenger == 0) break;
            switch (passenger->state) {
            case 0x16BD:
                if (passenger->cur_seq != 0) func_00444D90(passenger, 0, 0, 6);
                break;
            case 0x16E4:
                if (passenger->cur_seq != 5) func_00444D90(passenger, 5, 0, 6);
                break;
            }
            if (passenger->state == 0x16BD || passenger->state == 0x16E4) {
                moby_attach_to_joint(carrier, passenger, seat + 2, 0);
                seat++;
                passenger->collision = 0;
            }
            member++;
        }
    }
}
/* localdecomp:end func_L01_003BD608 */

/* localdecomp:start func_L01_003BD7D8 */
typedef struct S {
    /* 0x000 */ char unk_00[0x30];
    /* 0x030 */ float health;
    /* 0x034 */ char p1[0xa];
    /* 0x03E */ unsigned char b3e;
    /* 0x03F */ char p2[0x20];
    /* 0x05F */ unsigned char b5f;
    /* 0x060 */ char p3[6];
    /* 0x066 */ short counter;
    /* 0x068 */ char p4[0xf8];
    /* 0x160 */ char unk_160[0x190];
    /* 0x2F0 */ int w2f0;
    /* 0x2F4 */ float f2f4;
    /* 0x2F8 */ int w2f8;
    /* 0x2FC */ float f2fc;
    /* 0x300 */ char p6[0x20];
    /* 0x320 */ int map_path_index;
} S;
extern struct MapPathTable *map_path_table[];
extern int small_carrier_init(void *);
extern int enemy_take_hit(SmallCarrierUpdateView *, void *, int, int, int);
extern void small_carrier_seat_riders(void *, SmallCarrierRiderLinks *);
extern void enemy_roster_add(SmallCarrierUpdateView *, int);
extern void enemy_find_target(SmallCarrierUpdateView *, int, int, int, int, int, int, int, int, int, float, float, float);
/* Per-frame upkeep of the smaller carrier: initializes it, takes hits, seats passengers while it
   has health, follows its path's height, joins the enemy roster and searches for a target.
   Returns 1 only when initialisation asks the update to stop. */
int small_carrier_pre_update(struct Moby *moby) {
    S *pvars = (S *)moby->pvar;
    if (moby->state == 0 && small_carrier_init(moby)) return 1;
    if (enemy_take_hit(moby, pvars->unk_160, 0, 0, 0)) {
        if (pvars->counter < 3) pvars->counter++;
    }
    if (0.0f < pvars->health) small_carrier_seat_riders(moby, pvars);
    if (pvars->b3e == 2) small_carrier_remove(moby, 1);
    if (pvars->b5f) enemy_roster_add(moby, 5); else enemy_roster_add(moby, 3);
    if (pvars->map_path_index != -1) moby->position.z = map_path_table[pvars->map_path_index]->pts[0].z;
    if (pvars->b5f) {
        if (moby->behavior == 0) enemy_find_target(moby, pvars->w2f0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->f2f4, 10.0f, 1.0f);
        else enemy_find_target(moby, pvars->w2f8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->f2fc, 10.0f, 1.0f);
    } else {
        enemy_find_target(moby, pvars->w2f8, 0, 0, 0, 0, 1, 0, 0, 0, pvars->f2fc, 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L01_003BD7D8 */

/* localdecomp:start func_L01_003BD9A8 */
#include "vu0.h"
extern f32 rand_angle(void);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void vec3_cross(void *, void *, void *);
extern void *class_vtable_get_kind0(s32, s32);
/* Initializes the smaller carrier: walker settings from its pvars, hit reaction and health, and,
   if it has a path, places it on the first point turned across the path. Returns 0. */
int small_carrier_init(void *arg) {
    struct Moby *moby = arg;
    SmallCarrierInitVars *pvars = (SmallCarrierInitVars *)moby->pvar;
    moby->scale = moby->pclass->scale;
    pvars->angle = rand_angle();
    moby->bangles = 0x1F;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.no_flinch = 1;
    pvars->reaction.light_hit_sequence = 2;
    pvars->reaction.behavior = 0xFF;
    pvars->reaction.heavy_hit_sequence = 2;
    pvars->reaction.light_hit_key = 2;
    pvars->reaction.heavy_hit_key = 2;
    pvars->reaction.death_key = 0;
    pvars->reaction.probe_offset = 0.5f;
    pvars->walker.step_down = 1.0f;
    pvars->reaction.state = 8;
    pvars->reaction.repel = 0.15f;
    pvars->reaction.finish_frame = 0xFF;
    pvars->walker.radius = 0.9f;
    pvars->walker.clearance = 0.05f;
    pvars->walker.step_up = 0.5f;
    pvars->walker.max_slope = 0.7853982f;
    pvars->walker.turn_limit = 0.34906584f;
    pvars->walker.flags |= 4;
    pvars->walker.gravity = 0.00392f;
    walker_set_params(moby, pvars->unk_338 * 0.00040000002f, pvars->unk_334 * 0.020000001f,
                      pvars->unk_338 * 0.017453292f * 0.00040000002f, pvars->unk_334 * 0.017453292f * 0.020000001f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 4;
        pvars->damage.health = 4.0f;
    }
    pvars->damage.aim_height = 0.75f;
    pvars->damage.team = 2;
    pvars->damage.hit_sound = 1;
    pvars->damage.life_state = 1;
    pvars->damage.suckable = 0;
    pvars->damage.riftable = 0;
    if (pvars->map_path_index != -1) {
        vu0_v4 *path = (vu0_v4 *)map_path_table[pvars->map_path_index];
        vu0_v4 up;
        vu0_v4 along;
        vu0_v4 across;
        moby->position = path[1];
        *(vu0_q *)&up = 0;
        up.z = 1.0f;
        if (pvars->unk_32E == 0) vec_sub_ba(&along, &path[*(s32 *)path], &path[1]);
        else vec_sub_ab(&along, &path[1], &path[*(s32 *)path]);
        vec3_cross(&across, &along, &up);
        moby->rotation.z = fast_atan2(across.x, across.y);
        pvars->rot = moby->rotation;
    }
    pvars->damage.swallowed = 0;
    pvars->damage.infected = 0;
    pvars->unk_32C = 0;
    pvars->unk_330 = 0;
    if (pvars->unk_240 > 0) {
        SmallCarrierInitIface *iface = class_vtable_get_kind0(0x19E1, 0x6C);
        pvars->unk_240 = -1;
        if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 0);
        pvars->unk_24E = 7;
        pvars->unk_24F = 2;
        iface->unk_00(moby);
    } else {
        moby_set_state(moby, 1, 0);
    }
    return 0;
}
/* localdecomp:end func_L01_003BD9A8 */

/* localdecomp:start func_L01_003BDC88 */
typedef struct {
    /* 0x00 */ void (*unk_00)(void *);
    /* 0x04 */ void (*unk_04)(void *);
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ void (*unk_10)(void *);
} SmallCarrierRemoveIface;
typedef struct {
    /* 0x000 */ char unk_00[0x240];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ char p1[0xE0];
    /* 0x324 */ s32 moby_index;
    /* 0x328 */ s32 moby_group_index;
} SmallCarrierRemoveVars;
extern u8 *moby_array;
__asm__(".extern D_L01_001E001C, 16");
extern u8 *moby_array_sda;
__asm__(".extern D_001E001C_sda, 4");
__asm__(".extern D_001E0058_sda, 4");
extern s32 moby_group_is_empty(s32);
extern s32 moby_group_is_pooled(s32);
extern void moby_remove(void *);
/* Releases the carrier with its pilot and group: through the class 0x19E1 interface when pvars
   +0x240 is set, otherwise by removing each moby. SmallCarrierUpdateView non-zero flag calls the interface's second
   hook for the carrier. */
void small_carrier_remove(struct Moby *moby, int flag) {
    SmallCarrierRemoveVars *pvars = (SmallCarrierRemoveVars *)moby->pvar;
    SmallCarrierRemoveIface *iface;
    s16 *member;
    if (pvars->unk_240) {
        iface = class_vtable_get_kind0(0x19E1, 0x6C);
        if (pvars->moby_index != -1) {
            iface->unk_10(moby_array + (pvars->moby_index << 8));
            pvars->moby_index = -1;
        }
        if (pvars->moby_group_index != -1) {
            if (moby_group_is_pooled(pvars->moby_group_index)) {
                while (!moby_group_is_empty(pvars->moby_group_index)) {
                    iface->unk_10(moby_array + ((*moby_groups[pvars->moby_group_index] & 0x7FFF) << 8));
                }
                pvars->moby_group_index = -1;
            } else {
                member = moby_groups[pvars->moby_group_index];
                while ((pvars->moby_group_index & 0xFF) != 0xFF && pvars->moby_group_index <= moby_group_total && member && (member[-1] >= 0 || member == moby_groups[pvars->moby_group_index])) {
                    u8 *rider = moby_array + ((*(u16 *)member & 0x7FFF) << 8);
                    if (!rider) break;
                    iface->unk_10(rider);
                    member++;
                }
                pvars->moby_group_index = -1;
            }
        }
        iface->unk_00(moby);
        if (flag) iface->unk_04(moby);
    } else {
        if (pvars->moby_index != -1) moby_remove(moby_array_sda + (pvars->moby_index << 8));
        if (pvars->moby_group_index != -1) {
            member = moby_groups[pvars->moby_group_index];
            while ((pvars->moby_group_index & 0xFF) != 0xFF && pvars->moby_group_index <= moby_group_total && member && (member[-1] >= 0 || member == moby_groups[pvars->moby_group_index])) {
                u8 *rider = moby_array + ((*(u16 *)member & 0x7FFF) << 8);
                if (!rider) break;
                moby_remove(rider);
                member++;
            }
        }
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003BDC88 */
