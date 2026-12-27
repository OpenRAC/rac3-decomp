#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d67b4.h"
#include "names/levels/single/d_l01_001d67c0.h"
#include "names/levels/single/d_l01_001d7c50.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001dfc4c.h"
#include "names/levels/single/d_l01_001dfe80.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001e29e0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/levels/single/d_l01_00236b90.h"
#include "names/levels/single/d_l01_00237800.h"
#include "names/variants/levels/shared/enemies/tyhrranoid_saucer_update.h"
#include "structs/spline.h"
#include "pvars/shared_enemies.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_enemies_records.h"
#include "structs/pad.h"
#include "structs/sound.h"
#include "structs/globals_enemies.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/enemies_types.h"
#include "structs/effects_types.h"
#include "structs/hero_types.h"
#include "structs/cuboid.h"
#include "pvars/shared_gameplay.h"
#include "structs/particle.h"
#include "structs/enemy.h"
#include "structs/shared_gameplay_records.h"

typedef struct {
    u8 pad0[576];
    s32 unk_240;
    u8 pad244[284];
    s32 ids[10];
    u8 pad388[32];
    s32 unk_3A8;
} SaucerRemoveVars;
typedef struct {
    int unk_00;
    int unk_04;
    u8 pad[0x10];
} S_3A9AC0a;
typedef struct {
    int unk_00;
    int unk_04;
    u8 pad[0x28];
} S_3A9AC0b;
typedef struct {
    u8 pad[0x24];
    int n;
    S_3A9AC0b *p;
    u8 pad2[4];
} S_3A9AC0c;
typedef struct {
    u8 pad[8];
    int unk_08;
    S_3A9AC0a *unk_0C;
    u8 pad2[0x34 - 0x10];
    int unk_34;
    S_3A9AC0c *unk_38;
} CarrierRiderJointConfig;
typedef struct {
    u8 pad[0x64];
    TyhrranoidSaucerUpdateView *m;
    CarrierRiderJointConfig *d;
    u8 pad2[0xBA0 - 0x6C];
    u8 unk_BA0[0xC48 - 0xBA0];
    int unk_C48;
    u8 pad3[0xD1C - 0xC4C];
    int unk_D1C;
} S_3A9AC0o;


/* localdecomp:start func_L01_003A4970 */
#include "vu0.h"
extern u8 story_flags[];
extern u8 sound_slots_base[];
extern s32 level_current;
extern u8 zero_vector[8];
extern struct ShapeGroupTable *shape_group_table;
extern u8 *moby_array_veldin;
extern u8 *level_cuboids_l01;
extern u8 *map_path_table[];
extern s32 tyhrranoid_saucer_height_ease_frames;
__asm__(".extern D_L01_001DE2B8, 4");
extern s32 tyhrranoid_saucer_common_update(struct Moby *);
extern void tyhrranoid_saucer_remove(struct Moby *, s32);
extern void tyhrranoid_saucer_on_killed(struct Moby *);
extern void tyhrranoid_saucer_post_update(struct Moby *);
extern struct MuzzleFlashRecord *muzzle_flash_spawn(struct MuzzleFlashParent *, GatlingVec4 *, GatlingVec4 *, f32);
extern u8 *tyhrranoid_saucer_shot_spawn(struct Moby *, vu0_q *, vu0_q *, int, f32);
extern struct Moby *explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 timer_tick(s32 *);
extern s32 timer_tick_short(s32 *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(u8 *, GatlingVec4 *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern SaucerHandlerVtable *class_vtable_get_kind0(s32, s32);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(TyhrranoidSaucerUpdateView *, int, int);
extern f32 cosine_ease(f32, f32, f32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 moby_class_change(void *, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void approach_eased(void *, void *, f32, f32, f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(struct Moby *);
extern s32 point_in_shape_group(void *, s32);
extern void walker_step_facing_point(void *, void *);
extern void walker_step(void *, void *, f32);
extern void walker_step_in_place_yaw(void *, f32);
extern s32 walker_turn_towards(void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void walker_set_path(void *, void *, s32, s32);
extern void moby_sounds_stop(TyhrranoidSaucerUpdateView *, int);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);


#define GRP(i) (&D_L01_001DFC4C->recs[i])

/*
 * Per-frame update of the Tyhrranoid saucer. After the common checks it first picks what to do
 * next from the substate, then runs the current state: following paths, moving between cuboids,
 * dropping the Tyhrranoids it carries and firing shots.
 */
void tyhrranoid_saucer_update(struct Moby *moby) {
    struct TyhrranoidSaucerVars *pvars = moby->pvar;
    s32 damage_flags;
    s32 st;
    s32 h;
    s32 may_start;
    struct Moby *watched_moby;
    struct DamageRecord *health;
    s32 *path;
    f32 distance;
    f32 angle;
    f32 radius;
    s32 drop_path_index;
    s32 i;
    u8 *cuboid;
    s32 k;
    vu0_v4 *goal;
    vu0_v4 *pos;
    SaucerDropVtable *handler;
    struct SoundSlot *sound_slot;
    s32 *passengers;
    s32 j;
    struct MobyClass *o;

    if (tyhrranoid_saucer_common_update(moby) != 0) {
        tyhrranoid_saucer_remove(moby, 1);
        return;
    }
    if (story_flags[0x7C] != 0 && pvars->unk_3C4 == 0) {
        if (moby_class_change(moby, 0x1F08, 0x18AD) != 0) {
            moby->oclass = 0x18AD;
            pvars->unk_3C4 = 1;
        }
    } else if ((level_current == 0xD || level_current == 0x10 || level_current == 0x1D || level_current == 0xC || level_current == 0x45) && pvars->unk_3C4 == 0 && story_flags[0x7C] == 0) {
        pvars->unk_3C4 = 1;
        moby_class_change(moby, 0x1EDA, 0x18AD);
        moby->oclass = 0x18AD;
    }
    damage_flags = 1;
    if (pvars->damage.infected != 0) damage_flags = 0x10001;
    if (pvars->sound == -1 || (sound_slot = (sound_slots_base + pvars->sound * 0x80), sound_slot->owner != moby) || sound_slot->state == 0) {
        pvars->sound = moby_play_sound(1, 4, moby);
    }
    /* Choose the next state from the substate (+0x95) and the level settings copied into pvars. */
    switch (moby->behavior) {
    case 0:
        if (moby_substate_entered(moby) != 0 && pvars->timer_2E6 == 0) {
            pvars->timer_2E6 = (rand_int(0, 0x1E) * 5 + 2) / 6;
        }
        if (pvars->unk_344 != 0) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop((TyhrranoidSaucerUpdateView *)moby, 1);
        }
        may_start = 0;
        h = pvars->unk_39C;
        if (h == -1) {
            may_start = 1;
        } else {
            watched_moby = moby_array_veldin + h * 0x100;
            health = moby_damage_record(watched_moby);
            if (watched_moby == 0 || watched_moby->state == 0xFE || watched_moby->state == 0xFD || (health != 0 && health->health <= 0.0f)) {
                may_start = 1;
            }
        }
        if (pvars->group != 0xFF && moby_group_count(pvars->group, -1, 1) != 0) {
            may_start = 0;
        }
        if (pvars->target_info.valid == 1 && timer_tick_short((s32 *)&pvars->timer_2E6) != 0 && may_start != 0) {
            if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 8);
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 6, 3);
            if (pvars->unk_344 != 0) {
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xE, -1);
            } else if (pvars->map_path_index != -1) {
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 8, -1);
            } else if (pvars->drop_path_index_348 != -1) {
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 9, -1);
            } else if (pvars->drop_path_index_34C != -1) {
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 9, -1);
            } else if (pvars->unk_314 != -1) {
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xA, -1);
            } else if (pvars->rec_index != -1 && shape_group_table->recs[pvars->rec_index].unk_12 != 0) {
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xB, -1);
            }
        } else if (pvars->unk_2E8 != 0 && pvars->timer_2E6 <= 0) {
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 4, 2);
            pvars->unk_2E8 = 0;
            if (pvars->timer_2E0 < 0xFA) {
                pvars->timer_2E0 = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->target_info.valid == 1) {
            if (pvars->unk_314 != -1) {
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xA, -1);
                if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 8);
            } else if (pvars->rec_index != -1 && shape_group_table->recs[pvars->rec_index].unk_12 != 0) {
                if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 8);
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xB, -1);
            } else {
                if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 8);
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 6, 3);
            }
        }
        break;
    case 2:
        if (pvars->target_info.valid == 1) {
            if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 8);
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 6, 3);
        } else if (pvars->timer_2E0 == 0) {
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 1, 0);
        }
        break;
    case 3:
        if (pvars->target_info.valid != 1 && moby_substate_entered(moby) == 0 && moby->state != 8) {
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 5, 2);
            if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 8);
            pvars->timer_2E0 = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 4:
        k = enemy_knockback_update(moby, &pvars->reaction);
        if ((k & 1) || pvars->damage.health <= 0.0f) {
            h = pvars->sound;
            if (h != -1) {
                struct SoundSlot *e4 = (sound_slots_base + h * 128);
                if (e4->owner == moby && e4->state != 0) {
                    sound_stop(h);
                }
            }
            pvars->sound = -1;
            moby_play_sound(2, 0, moby);
            tyhrranoid_saucer_on_killed(moby);
            explosion_spawn(&moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 0, 1, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            tyhrranoid_saucer_remove(moby, 1);
            return;
        }
        if (k & 2) {
            if (pvars->target_info.valid == 1) {
                if (pvars->unk_314 == -1) {
                    if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 8);
                    moby_set_state((TyhrranoidSaucerUpdateView *)moby, 6, 3);
                } else if (pvars->rec_index != -1 && shape_group_table->recs[pvars->rec_index].unk_12 != 0) {
                    if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 8);
                    moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xB, -1);
                } else {
                    moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xA, -1);
                    if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 8);
                }
            } else {
                if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 8);
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 4, 2);
                pvars->timer_2E0 = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    /* Run the current state (+0x20). */
    switch (moby->state) {
    case 1:
        walker_step_in_place_yaw(moby, moby->rotation.z);
        k = moby->anim_flags;
        k &= 2;
        if (k && (pvars->unk_310 == 0 || pvars->path_index != -1)) {
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 2, -1);
            if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 8);
            if (pvars->path_index != -1) {
                path = (s32 *)map_path_table[pvars->path_index];
                distance = vec_distance_xy(&moby->position, ((SplinePath *) path)->points);
                if (vec_distance_xy(&moby->position, (u8 *)path + *path * 0x10) < distance) {
                    walker_set_path(moby, path, 0, *path - 1);
                } else {
                    walker_set_path(moby, path, *path - 1, 0);
                }
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 3, -1);
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            pvars->walker.flags |= 0x400;
            walker_set_params(moby, 0.00240000011f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        }
        if (walker_follow_path_by_index(moby, pvars->path_index) != 0) {
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 0xC);
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 1, -1);
        }
        break;
    case 2:
        k = moby_state_entered(moby);
        goal = &pvars->point4;
        if (k != 0) {
            angle = rand_angle();
            radius = rand_range(9.0f, 11.0f);
            qzero(&pvars->point4);
            pvars->point4.x = fast_cos(angle) * radius;
            pvars->point4.y = fast_sin(angle) * radius;
            vec_add_ab(&pvars->point4, &pvars->point4, &pvars->point2);
            if (pvars->zone_304 != -1 && point_in_shape_group(goal, pvars->zone_304) == 0) {
                pvars->point4 = pvars->point2;
            }
            pvars->timer_30C = rand_int(0x2BC, 0x33E);
            walker_set_params(moby, 0.00120000006f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        }
        walker_step(moby, goal, moby->rotation.z);
        angle_approach(&moby->rotation.z, fast_atan2(pvars->point4.x - moby->position.x, pvars->point4.y - moby->position.y),
            &pvars->goal, 0.00251327432f, 0.00125663716f, 0.0349065885f, 0);
        if (pvars->unk_398 >= 0.0f) {
            approach_eased(&moby->position.z, &pvars->goal, raycast_down_height_front(&moby->position, 0, 0, 0.5f) + pvars->unk_398,
                0.0100530973f, 0.0100530973f, 0.251327425f);
        }
        if (vec_distance_xy(&moby->position, goal) < 0.75f) {
            angle = rand_angle();
            radius = rand_range(9.0f, 11.0f);
            qzero(&pvars->point4);
            pvars->point4.x = fast_cos(angle) * radius;
            pvars->point4.y = fast_sin(angle) * radius;
            vec_add_ab(&pvars->point4, &pvars->point4, &pvars->point2);
            if (pvars->zone_304 != -1 && point_in_shape_group(goal, pvars->zone_304) == 0) {
                pvars->point4 = pvars->point2;
            }
        }
        if (timer_tick(&pvars->timer_30C) != 0) {
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 0xC);
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 1, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.00240000011f, 0.160000011f, 0.0100530973f, 0.251327425f);
        }
        walker_step_facing_point(moby, &pvars->point2);
        if (vec_distance_xy(&moby->position, &pvars->point2) < 0.75f) {
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 1, -1);
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 8);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.00720000034f, pvars->unk_390 * 0.0200000014f, 0.0100530973f, 0.251327425f);
            path = (s32 *)map_path_table[pvars->map_path_index];
            distance = vec_distance_xy(&moby->position, ((SplinePath *) path)->points);
            if (vec_distance_xy(&moby->position, (u8 *)path + *path * 0x10) < distance) {
                walker_set_path(moby, path, 0, 0);
            } else {
                walker_set_path(moby, path, *path - 1, 0);
            }
            pvars->walker.flags |= 0x400;
        }
        if (walker_follow_path_by_index(moby, pvars->map_path_index) != 0 || vec_distance_xy(&moby->position, &pvars->target_info.position) < 5.0f) {
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 6, -1);
            if (pvars->path_index != -1) moby_set_state((TyhrranoidSaucerUpdateView *)moby, 3, 1);
            if (pvars->unk_314 != -1) {
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xA, -1);
            } else if (pvars->rec_index != -1 && shape_group_table->recs[pvars->rec_index].unk_12 != 0) {
                if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 8);
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xB, -1);
            }
            pvars->walker.flags &= ~0x400;
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.00240000011f, 0.160000011f, 0.0111701079f, 0.314159274f);
            *(vu0_q *)&pvars->point3 = *(vu0_q *)&((Cuboid *)(level_cuboids_l01 + (shape_group_table->recs[pvars->rec_index].list[0] << 7)))->position;
            for (i = 0; i < shape_group_table->recs[pvars->rec_index].unk_12; i++) {
                cuboid = level_cuboids_l01 + shape_group_table->recs[pvars->rec_index].list[i] * 0x80;
                distance = vec_distance_xy(cuboid + 0x30, &pvars->target_info.position);
                if ((vec_distance_xy(&pvars->point3, &pvars->target_info.position) < distance || vec_distance_xy(&moby->position, &pvars->point3) < 2.0f)
                    && 2.0f < vec_distance_xy(&moby->position, cuboid + 0x30)) {
                    *(vu0_q *)&pvars->point3 = *(vu0_q *)&((Cuboid *)cuboid)->position;
                }
            }
        }
        if (pvars->unk_398 >= 0.0f) {
            approach_eased(&moby->position.z, &pvars->goal, raycast_down_height_front(&moby->position, 0, 0, 0.5f) + pvars->unk_398,
                0.0100530973f, 0.0100530973f, 0.251327425f);
        }
        if (vec_distance_xy(&moby->position, &pvars->point3) < 1.0f) {
            walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
            if (angle_between(moby->rotation.z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.279252678f) {
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xC, -1);
                if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 8);
            }
        } else {
            walker_step_facing_point(moby, &pvars->point3);
        }
        break;
    case 9:
        drop_path_index = pvars->drop_path_index_348;
        if (drop_path_index == -1) drop_path_index = pvars->drop_path_index_34C;
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.00720000034f, 0.160000011f, 0.0100530973f, 0.251327425f);
            path = (s32 *)map_path_table[drop_path_index];
            distance = vec_distance_xy(&moby->position, ((SplinePath *) path)->points);
            if (vec_distance_xy(&moby->position, (u8 *)path + *path * 0x10) < distance) {
                walker_set_path(moby, path, 0, 0);
            } else {
                walker_set_path(moby, path, *path - 1, 0);
            }
            pvars->walker.flags |= 0x400;
        }
        if (walker_follow_path_by_index(moby, drop_path_index) != 0) {
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 6, -1);
            if (pvars->path_index != -1) moby_set_state((TyhrranoidSaucerUpdateView *)moby, 3, 1);
            if (pvars->unk_314 != -1) {
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xA, -1);
            } else if (pvars->rec_index != -1 && shape_group_table->recs[pvars->rec_index].unk_12 != 0) {
                if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 8);
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xB, -1);
            }
            pvars->walker.flags &= ~0x400;
        }
        /* Each time the drop timer expires, set down the next carried Tyhrranoid (class 0x16BD)
           at the saucer's position. */
        if (pvars->timer_358 != -1 && timer_tick(&pvars->timer_358) != 0) {
            j = pvars->drop_path_index_348;
            if (j == -1) {
                k = pvars->counter;
                if (k < 10) {
                    passengers = (s32 *)pvars->unk_360;
                    if (*(s32 *)((u8 *)passengers + (k << 2)) != j) {
                        GatlingVec4 drop_position;
                        GatlingVec4 tmp;
                        handler = (SaucerDropVtable *)class_vtable_get_kind0(0x16BD, 4);
                        o = moby_array_veldin + *(s32 *)((u8 *)passengers + (pvars->counter << 2)) * 0x100;
                        tmp.q = 0;
                        tmp.f[0] = moby->position.x;
                        tmp.f[1] = moby->position.y;
                        tmp.f[2] = moby->position.z;
                        tmp.f[3] = moby->position.w;
                        drop_position = tmp;
                        handler->unk_00(o, &drop_position);
                        *(s32 *)((u8 *)passengers + (pvars->counter << 2)) = j;
                    }
                    pvars->counter++;
                }
            }
            pvars->timer_358 = pvars->unk_35C;
        } else if (pvars->cuboid_index != -1 && point_in_cuboid(&moby->position, pvars->cuboid_index, 0) != 0) {
            pvars->timer_358 = pvars->unk_35C;
        } else if (pvars->cuboid_index2 != -1 && point_in_cuboid(&moby->position, pvars->cuboid_index2, 0) != 0) {
            pvars->timer_358 = -1;
        }
        break;
    case 10: {
        SaucerCuboid rec;
        f32 z;
        rec = ((SaucerCuboid *)level_cuboids_l01)[pvars->unk_314];
        if (vec_distance_xy(&moby->position, &rec.pos) < 0.5f) {
            walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
            if (angle_between(moby->rotation.z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.314159274f) {
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xC, -1);
                if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 8);
            }
        } else {
            walker_step_facing_point(moby, &rec.pos);
            if (pvars->unk_398 >= 0.0f) {
                approach_eased(&moby->position.z, &pvars->goal, raycast_down_height_front(&moby->position, 0, 0, 0.5f) + pvars->unk_398, 0.0100530973f, 0.0100530973f, 0.251327425f);
            } else {
                approach_eased(&moby->position.z, &pvars->goal, rec.pos.z, 0.0100530973f, 0.0100530973f, 0.251327425f);
            }
        }
        break;
    }
    case 6:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.00240000011f, 0.160000011f, 0.0100530973f, 0.251327425f);
        }
        walker_step_facing_point(moby, &pvars->target_info.position);
        if (pvars->unk_398 >= 0.0f) {
            approach_eased(&moby->position.z, &pvars->goal, raycast_down_height_front(&moby->position, 0, 0, 0.5f) + pvars->unk_398,
                0.0100530973f, 0.0100530973f, 0.251327425f);
        }
        if (vec_distance_xy(&moby->position, &pvars->target_info.position) < 12.0f) {
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xC, -1);
            if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.00240000011f, 0.160000011f, 0.0100530973f, 0.251327425f);
        }
        walker_step_facing_point(moby, &pvars->target_info.position);
        if (vec_distance_xy(&moby->position, &pvars->target_info.position) < 8.0f) {
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xC, -1);
            if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            pvars->timer = 4;
        }
        if (pvars->unk_314 != -1) {
            SaucerCuboid rec2;
            rec2 = ((SaucerCuboid *)level_cuboids_l01)[pvars->unk_314];
            approach_eased(&moby->position.z, &pvars->goal, rec2.pos.z, 0.0100530973f, 0.0100530973f, 0.251327425f);
        }
        walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        if (anim_frame_reached(moby, 0.0f) != 0 && moby->prev_seq == 3) {
            vu0_v4 muzzle_position;
            vu0_v4 aim;
            if (!(pvars->timer & 1)) {
                moby_point_position(moby, 1, &muzzle_position);
                vec_sub_ba(&aim, &pvars->target_info.position, &muzzle_position);
                vec_set_length((u8 *)&aim, (GatlingVec4 *)&aim, 0.300000012f);
                muzzle_flash_spawn(moby, (GatlingVec4 *)&muzzle_position, (GatlingVec4 *)zero_vector, 1.0f);
                tyhrranoid_saucer_shot_spawn(moby, (vu0_q *)&aim, (vu0_q *)&muzzle_position, damage_flags, pvars->damage.damage);
            } else {
                moby_point_position(moby, 0, &muzzle_position);
                vec_sub_ba(&aim, &pvars->target_info.position, &muzzle_position);
                vec_set_length((u8 *)&aim, (GatlingVec4 *)&aim, 0.300000012f);
                muzzle_flash_spawn(moby, (GatlingVec4 *)&muzzle_position, (GatlingVec4 *)zero_vector, 1.0f);
                tyhrranoid_saucer_shot_spawn(moby, (vu0_q *)&aim, (vu0_q *)&muzzle_position, damage_flags, pvars->damage.damage);
            }
            pvars->timer--;
        }
        if ((moby->anim_flags & 2) && pvars->timer == 0 && pvars->unk_314 == -1) {
            pvars->timer_2E6 = rand_int(0x2D, 0x4B);
            if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 2);
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xD, -1);
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) {
            pvars->timer_2E6 = rand_int(0x2D, 0x4B);
        }
        if (timer_tick_short((s32 *)&pvars->timer_2E6) != 0) {
            if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 4);
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 6, -1);
            if (pvars->rec_index != -1 && shape_group_table->recs[pvars->rec_index].unk_12 != 0) {
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 0xB, -1);
            }
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            u16 n = tyhrranoid_saucer_height_ease_frames;
            o = moby->pclass;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= o->mode_flags & 0x1000;
            moby->collision = o->collision;
            pvars->timer_2E4 = n;
        }
        if (pvars->timer_2E4 == 0) {
            pvars->unk_344 = 0;
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 6, -1);
            if (pvars->drop_path_index_34C != -1) moby_set_state((TyhrranoidSaucerUpdateView *)moby, 9, -1);
        } else {
            moby->position.z = cosine_ease(pvars->point2.z + 10.0f, pvars->point2.z, (f32)pvars->timer_2E4 / (f32)tyhrranoid_saucer_height_ease_frames);
        }
        break;
    }
    tyhrranoid_saucer_post_update(moby);
}
/* localdecomp:end func_L01_003A4970 */

/* localdecomp:start func_L01_003A62F8 */

extern s32 tyhrranoid_saucer_init(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void tyhrranoid_saucer_alert_group(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
extern u8 camera_transform[];
extern s32 frame_counter;

/* Common per-frame checks for the saucer: initializes it in state 0, handles hits, infection and
   death, keeps it on the enemy roster and looks for a target every eighth frame. Returns 1 when
   it is gone and the caller should remove it, else 0. */
s32 tyhrranoid_saucer_common_update(struct Moby *moby) {
    struct TyhrranoidSaucerVars *pvars = moby->pvar;

    if (moby->state == 0) {
        if (tyhrranoid_saucer_init(moby) != 0) {
            return 1;
        }
    }
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 22;
        }
    }
    if (pvars->damage.life_state != 2) {
        if (enemy_take_hit(moby, &pvars->reaction, 0, 0, 0) != 0) {
            moby_play_sound(3, 0, moby);
            tyhrranoid_saucer_alert_group(moby);
        }
        enemy_infection_update(moby, &pvars->damage, 0);
        if (pvars->damage.swallowed == 0) {
            goto rest;
        }
        moby_play_sound(3, 0, moby);
    }
    tyhrranoid_saucer_on_killed(moby);
    return 1;
rest:
    if ((*(unsigned long *)&moby->update_dist & 0x104100000000L) != 0x4100000000L || moby->collision != 0) {
        if (0.0f < pvars->damage.health) {
            if (pvars->damage.infected != 0) {
                enemy_roster_add(moby, 5);
            } else if (level_current != 9 || (u8)(moby->behavior - 3) < 2) {
                enemy_roster_add(moby, 3);
            }
        }
    }
    if (((s16)moby->uid + 8) % 8 != frame_counter % 8) {
        return 0;
    }
    if (pvars->damage.infected != 0) {
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2D0, 0, 0, 0, 0, 3, 0, pvars->radius_2D4, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, pvars->zone_2D8, 0, 0, 0, 0, 3, 0, pvars->radius_2DC, 10.0f, 1.0f, 0, 0);
        }
    } else {
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2D0, 0, 0, 0, 0, 1, pvars->unk_3C0 != 0, pvars->radius_2D4, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, pvars->zone_2D8, 0, 0, 0, 0, 1, pvars->unk_3C0 != 0, pvars->radius_2DC, 10.0f, 1.0f, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003A62F8 */

/* localdecomp:start func_L01_003A65F0 */
/* Initializes the saucer's private data (saves its start position and yaw, sets movement, health
   and timer defaults) and enters its first state. Returns 0. */
s32 tyhrranoid_saucer_init(void *moby_arg) {
    extern f32 rand_angle(void);
    extern void walker_set_params(void *, f32, f32, f32, f32);
    extern SaucerHandlerVtable *class_vtable_get_kind0(s32, s32);
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern void tyhrranoid_saucer_park(struct Moby *);
    extern void moby_set_state(TyhrranoidSaucerUpdateView *, int, int);
    struct Moby *moby = moby_arg;
    struct TyhrranoidSaucerVars *pvars = moby->pvar;
    SaucerHandlerVtable *handler;
    moby->scale = moby->pclass->scale;
    pvars->point2 = moby->position;
    pvars->rotation_z = moby->rotation.z;
    pvars->phase = rand_angle();
    pvars->reaction.state = 0x11;
    pvars->reaction.repel = 0.15f;
    pvars->reaction.no_flinch = 1;
    pvars->reaction.death_key = 0;
    pvars->reaction.behavior = 4;
    pvars->reaction.light_hit_sequence = 4;
    pvars->reaction.heavy_hit_sequence = 4;
    pvars->walker.flags |= 4;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.light_hit_key = 2;
    pvars->reaction.heavy_hit_key = 2;
    pvars->reaction.finish_frame = 255;
    pvars->walker.radius = 1.1f;
    pvars->walker.clearance = 0.05f;
    pvars->walker.step_up = 0.5f;
    pvars->walker.step_down = 1.0f;
    pvars->walker.max_slope = 0.7853981852531433f;
    pvars->walker.turn_limit = 0.3490658402442932f;
    pvars->walker.gravity = 0.003920000046491623f;
    walker_set_params(moby, 0.002400000113993883f, 0.1600000113248825f, 0.010053097270429134f, 0.25132742524147034f);
    pvars->damage.look_distance = 20;
    pvars->damage.look_height = 14;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 4;
        pvars->damage.health = 4.0f;
    }
    pvars->damage.aim_height = 0.75f;
    pvars->damage.team = 1;
    pvars->damage.life_state = 1;
    pvars->damage.hit_sound = 0;
    pvars->damage.suckable = 0;
    pvars->unk_31C = 0;
    pvars->timer_358 = -1;
    pvars->counter = 0;
    pvars->damage.swallowed = 0;
    pvars->damage.infected = 0;
    pvars->timer_2E0 = 0;
    pvars->timer_2E4 = 0;
    pvars->unk_2E8 = 0;
    pvars->goal = 0;
    pvars->timer_30C = 0;
    if (pvars->unk_240 > 0) {
        handler = class_vtable_get_kind0(0x19E1, 0x6C);
        pvars->unk_240 = -1;
        if (moby->cur_seq) moby_anim_blend(moby, 0, 0, 0);
        pvars->unk_24E = 15;
        pvars->unk_24F = 5;
        handler->unk_00(moby);
    } else if (pvars->unk_3A8) {
        tyhrranoid_saucer_park((struct Moby *)moby);
    } else {
        moby_set_state((TyhrranoidSaucerUpdateView *)moby, 2, 0);
        if (moby->cur_seq) moby_anim_blend(moby, 0, 0, 0);
        if (pvars->unk_310) moby_set_state((TyhrranoidSaucerUpdateView *)moby, 1, -1);
        if (pvars->path_index != -1) moby_set_state((TyhrranoidSaucerUpdateView *)moby, 3, -1);
    }
    return 0;
}
/* localdecomp:end func_L01_003A65F0 */

/* localdecomp:start func_L01_003A6898 */
extern void tyhrranoid_saucer_park(struct Moby *);
extern void moby_remove(struct Moby *);
/* Removes the saucer. If it is run by class 0x19E1's handler, releases the carried Tyhrranoids
   and tells the handler (a second call when flag is set); else if the respawn field is set it is
   only hidden; otherwise the moby is deleted. */
void tyhrranoid_saucer_remove(struct Moby *moby, s32 flag) {
    SaucerRemoveVars *pvars;
    SaucerHandlerVtable *handler;
    s32 i;
    pvars = moby->pvar;
    if (pvars->unk_240 != 0) {
        handler = class_vtable_get_kind0(6625, 108);
        for (i = 0; i < 10; i++) {
            if (pvars->ids[i] != -1) {
                handler->unk_10(moby_array_veldin + pvars->ids[i] * 256);
                pvars->ids[i] = -1;
            }
        }
        handler->unk_00(moby);
        if (flag != 0) {
            handler->unk_04(moby);
        }
    } else if (pvars->unk_3A8 != 0) {
        tyhrranoid_saucer_park(moby);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003A6898 */

LINKER_REMNANT("asm/levels", func_L01_003A6988);

/* localdecomp:start func_L01_003A6990 */
extern s32 skill_point_15_kill_count;
extern s32 skill_point_21_kill_count;
extern u8 zero_vector[] __attribute__((section(".sdata")));
/* Handles the saucer's death: counts kills toward two skill points (levels 12 and 18), spawns
   the death effect unless pvar byte +0x5E is set, and records the moby as killed. */
void tyhrranoid_saucer_on_killed(struct Moby *moby) {
    extern void skill_point_award(s32);
    extern void moby_break_apart(void *, f32, f32, s32, f32, void *, s32, s32, f32, f32, s32, f32, f32, s32, s32);
    extern void moby_killed(void *, s32, s32);
    struct TyhrranoidSaucerVars *pvars = moby->pvar;
    if (level_current == 12 && (u8 *)(void *)pvars->damage.attacker != 0 && pvars->damage.weapon == 9) {
        if (++skill_point_15_kill_count >= 20) skill_point_award(15);
    } else if (level_current == 18 && (u8 *)(void *)pvars->damage.attacker != 0 && ((struct Moby *)pvars->damage.attacker)->oclass == 0x185E) {
        if (++skill_point_21_kill_count >= 20) skill_point_award(21);
    }
    if (pvars->damage.swallowed == 0) {
        moby_break_apart(moby, -1.0f, 3.0f, 0x3FFF, 6.0f, zero_vector, 2, 20, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0);
    }
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L01_003A6990 */

/* localdecomp:start func_L01_003A6AC0 */
extern f32 tyhrranoid_saucer_bob_height;
__asm__(".extern D_L01_001DE2EC, 4");
extern f32 tyhrranoid_saucer_bob_rate;
__asm__(".extern D_L01_001DE2F0, 4");
extern f32 tyhrranoid_saucer_wobble_phase_rate;
__asm__(".extern D_L01_001DE2F4, 4");
extern f32 tyhrranoid_saucer_wobble_turn_rate;
__asm__(".extern D_L01_001DE2F8, 4");
extern f32 tyhrranoid_saucer_wobble_angle;
__asm__(".extern D_L01_001DE2FC, 4");
/*
 * End-of-frame upkeep: counts down two timers, advances the frame counter, updates the joint scale
 * layer and applies the hover bob and wobble.
 */
void tyhrranoid_saucer_post_update(struct Moby *moby) {
    extern s32 timer_tick(s32 *);
    extern s32 timer_tick_short(s32 *);
    extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
    extern void moby_bob(void *, void *, void *, f32, f32, f32);
    extern void moby_wobble(void *, void *, void *, f32, f32, f32);
    struct TyhrranoidSaucerVars *pvars = moby->pvar;
    timer_tick(&pvars->timer_2E0);
    timer_tick_short((s32 *)&pvars->timer_2E4);
    if (moby->state_time < 0xFFFF) ++moby->state_time;
    joint_layer_target_scale_by_flag(moby, pvars->layer, 4, 1, 2.5f);
    moby_bob(moby, &pvars->phase, pvars->offset, tyhrranoid_saucer_bob_height, tyhrranoid_saucer_bob_rate * 0.017453292f * 0.020000001415610313f, -1.0f);
    moby_wobble(moby, pvars->phase2, pvars->turn, tyhrranoid_saucer_wobble_angle * 0.017453292f, tyhrranoid_saucer_wobble_phase_rate * 0.017453292f * 0.020000001415610313f, tyhrranoid_saucer_wobble_turn_rate * 0.017453292f * 0.020000001415610313f);
}
/* localdecomp:end func_L01_003A6AC0 */

/* localdecomp:start func_L01_003A6BB0 */
extern u16 *moby_groups_veldin[];
extern s32 moby_group_total_veldin;

/* Alerts the saucer's group: sets the alert word (pvar +0x2E8) on every member of its moby group
   with the same class. */
void tyhrranoid_saucer_alert_group(void *obj) {
    struct Moby *moby = obj;
    u16 *entry;
    struct Moby *member;

    if (moby->group == 0xFF) {
        return;
    }
    entry = moby_groups_veldin[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_total_veldin && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_groups_veldin[moby->group])) {
        member = moby_array_veldin + ((*entry & 0x7FFF) << 8);
        if (member == 0) {
            return;
        }
        if (member->oclass == moby->oclass) {
            ((struct MobyGroupFlagPvar2d8Vars *)member->pvar)->unk_2E8 = 1;
        }
        entry++;
    }
}
/* localdecomp:end func_L01_003A6BB0 */


/* localdecomp:start func_L14_0035F870 */
__asm__(".extern D_L14_001DF71C, 16");
extern u8 *moby_array_koros;
__asm__(".extern D_L14_001DF758, 4");
extern s32 moby_group_total_koros;
extern u16 *moby_groups_koros[];

/* Sets the word at pvar +0x2E0 to 1 on every member of the moby's group that has the same class
   as the moby. Probably alerts them. */
void moby_group_flag_pvar_2e0(struct Moby *moby) {
    u16 *entry;
    struct Moby *member;

    if (moby->group == 0xFF) {
        return;
    }
    entry = moby_groups_koros[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_total_koros && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_groups_koros[moby->group])) {
        member = moby_array_koros + ((*entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        if (member->oclass == moby->oclass) {
            ((struct MobyGroupFlagPvar2d8Vars *)member->pvar)->unk_2E0 = 1;
        }
        entry++;
    }
}
/* localdecomp:end func_L14_0035F870 */

/* localdecomp:start func_L02_0034C938 */
__asm__(".extern D_L02_001DE99C, 16");
extern u8 *moby_array_florana;
__asm__(".extern D_L02_001DE9D8, 4");
extern s32 moby_group_total_florana;
extern u16 *moby_groups_florana[];

/* Sets the word at pvar +0x2D8 to 1 on every member of the moby's group that has the same class
   as the moby. Probably alerts them. */
void moby_group_flag_pvar_2d8(struct Moby *moby) {
    u16 *entry;
    struct Moby *member;

    if (moby->group == 0xFF) {
        return;
    }
    entry = moby_groups_florana[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_total_florana && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_groups_florana[moby->group])) {
        member = moby_array_florana + ((*entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        if (member->oclass == moby->oclass) {
            ((struct MobyGroupFlagPvar2d8Vars *)member->pvar)->unk_2D8 = 1;
        }
        entry++;
    }
}
/* localdecomp:end func_L02_0034C938 */

/* localdecomp:start func_L01_003A6C68 */
/* Copies the level settings (path, cuboid and timer values) from the private data of another
   moby into this saucer's, and empties its ten passenger slots. */
void tyhrranoid_saucer_copy_settings(struct Moby *moby, struct Moby *source) {
    extern void moby_anim_blend(void *, s32, s32, s32);
    struct TyhrranoidSaucerCopySourceVars *source_pvars = source->pvar;
    struct TyhrranoidSaucerVars *pvars = moby->pvar;
    s32 i;
    s32 *p;
    s32 empty;
    pvars->zone_2D0 = source_pvars->unk_00;
    if (source_pvars->unk_04 > 0.0f) pvars->radius_2D4 = source_pvars->unk_04;
    pvars->zone_2D8 = source_pvars->unk_08;
    if (source_pvars->radius_2DC > 0.0f) pvars->radius_2DC = source_pvars->radius_2DC;
    pvars->map_path_index = source_pvars->map_path_index;
    pvars->path_index = source_pvars->unk_14;
    pvars->zone_304 = source_pvars->unk_18;
    pvars->unk_310 = source_pvars->unk_1C;
    pvars->unk_314 = source_pvars->unk_20;
    pvars->unk_344 = source_pvars->unk_30;
    pvars->drop_path_index_348 = source_pvars->unk_34;
    pvars->drop_path_index_34C = source_pvars->drop_path_index_34_c;
    pvars->cuboid_index = source_pvars->cuboid_index;
    pvars->cuboid_index2 = source_pvars->cuboid_index2;
    pvars->unk_35C = source_pvars->unk_48;
    pvars->rec_index = source_pvars->rec_index;
    pvars->unk_3C0 = source_pvars->unk_88;
    pvars->unk_318 = -1;
    p = (s32 *)&pvars->unk_360[36];
    empty = -1;
    i = 9;
    do {
        *p = empty;
        i--;
        p--;
    } while (i >= 0);
    if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 0);
}
/* localdecomp:end func_L01_003A6C68 */

/* localdecomp:start func_L01_003A6D78 */
/* Returns 2.0. Probably a per-class value looked up through the class's function table. */
f32 tyhrranoid_saucer_class_value_get(void) {
    return 2.0f;
}
/* localdecomp:end func_L01_003A6D78 */

/* localdecomp:start func_L01_003A6D88 */
extern void tyhrranoid_saucer_remove_003A6D88(struct Moby *o, s32 flag);
extern void tyhrranoid_saucer_remove_single(void *p);
extern void tyhrranoid_saucer_remove_single(void *);

 
/* Removes the saucer through the common removal routine, with its second flag clear. */
void tyhrranoid_saucer_remove_single(void *moby) {
    ((void (*)(void *, s32))tyhrranoid_saucer_remove_003A6D88)(moby, 0);
}
/* localdecomp:end func_L01_003A6D88 */

/* localdecomp:start func_L01_003A6DA8 */
__asm__(".extern D_L01_001E0058, 4");
typedef struct {
    u8 unk_00[0x318];
    s32 unk_318;
    u8 unk_31C[0x44];
    s32 arr[10];
} SaucerPassengerVars;
/* Records the saucer's parent moby and, for a moby group other than 255, stores up to ten group
   members as carried passengers and sets bit 1 of their flags. Group 255 empties the slots. */
void tyhrranoid_saucer_load_passengers(struct Moby *moby, u8 *parent, s32 group) {
    SaucerPassengerVars *pvars = moby->pvar;
    pvars->unk_318 = parent != 0 ? (parent - moby_array_veldin) >> 8 : -1;
    if (group != 255) {
        u16 *entry;
        struct Moby *member;
        s32 i;
        entry = moby_groups_veldin[group];
        i = 0;
        while (((u16)group & 0xFF) != 0xFF && group <= moby_group_total_veldin && entry != 0 &&
               ((s16)entry[-1] >= 0 || entry == moby_groups_veldin[group])) {
            member = (struct Moby *)(moby_array_veldin + ((*entry & 0x7FFF) << 8));
            if (member == 0) return;
            pvars->arr[i] = ((u8 *)member - moby_array_veldin) >> 8;
            i++;
            member->mode_flags |= 2;
            entry++;
        }
    } else {
        s32 j;
        s32 *a = &pvars->arr[9];
        for (j = 0; j < 10; j++) {
            *a-- = -1;
        }
    }
}
/* localdecomp:end func_L01_003A6DA8 */

/* localdecomp:start func_L01_003A6EB0 */
#include "vu0.h"
/* Puts the saucer back at its start position and yaw, makes it visible and collidable again, and
   restarts it (following its entry path if it has one). */
void tyhrranoid_saucer_respawn(struct Moby *obj) {
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern void moby_set_state(TyhrranoidSaucerUpdateView *, int, int);
    struct Moby *moby = (struct Moby *)obj;
    struct TyhrranoidSaucerVars *pvars = moby->pvar;
    struct MobyClass *model;
    s32 collision;
    pvars->damage.swallowed = 0;
    pvars->damage.sucked_in = 0;
    pvars->damage.infected = 0;
    qzero(&moby->rotation);
    model = (struct MobyClass *)moby->pclass;
    moby->scale = model->scale;
    moby->position = pvars->point2;
    moby->rotation.z = pvars->rotation_z;
    moby->mode_flags &= 0xFFBE;
    moby->mode_flags |= model->mode_flags & 0x1000;
    collision = model->collision;
    moby->mode_flags &= 0xFFFD;
    moby->collision = collision;
    if (moby->cur_seq != 2) moby_anim_blend(obj, 2, 0, 8);
    moby_set_state(obj, 6, 3);
    if (pvars->map_path_index != -1) moby_set_state(obj, 8, -1);
}
/* localdecomp:end func_L01_003A6EB0 */

/* localdecomp:start func_L01_003A6F80 */
/* Parks the saucer for later reuse: restores its health, hides it, stops all its sounds and sets
   state 16. */
void tyhrranoid_saucer_park(struct Moby *obj) {
    extern struct DamageRecord *moby_damage_record(void *);
    extern struct HitReaction *moby_reaction_vars(void *);
    extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
    extern void moby_sounds_stop(TyhrranoidSaucerUpdateView *, int);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern void sound_stop(int);
    extern void moby_set_state(TyhrranoidSaucerUpdateView *, int, int);
    struct Moby *moby = (struct Moby *)obj;
    f32 *health;
    struct HitReaction *v;
    s32 i = 0;
    moby->unk_7F = 0;
    health = moby_damage_record(moby);
    *health = (f32)((struct DamageRecord *)health)->max_health;
    v = moby_reaction_vars(moby);
    v->flags = 0;
    v->pulse.to[0] = 0;
    v->pulse.to[2] = 0;
    v->pulse.to[1] = 0;
    ((s32 (*)(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32))enemy_find_target)(moby, -1, 0, 0, 0, 0, 3, 0, 0.0f, 0.0f, 1.0f, 0, 0);
    moby->hit = 255;
    moby->mode_flags |= 0x43;
    moby->mode_flags &= 0xEFFF;
    moby->collision = 0;
    moby_sounds_stop((TyhrranoidSaucerUpdateView *)moby, 1);
    do {
        if (sound_slot_active_for_moby(moby, i) != 0) sound_stop(i);
        i++;
    } while (i < 52);
    moby_set_state((TyhrranoidSaucerUpdateView *)moby, 16, 6);
}
/* localdecomp:end func_L01_003A6F80 */

/* localdecomp:start func_L01_003A7080 */
/* Returns 1 if the saucer is parked (state 16, substate 6), else 0. */
long tyhrranoid_saucer_is_parked(struct Moby *moby) {
    long parked = 0;
    if (moby->behavior == 6) {
        s32 active = moby->state == 16;
        parked = active;
    }
    return parked;
}
/* localdecomp:end func_L01_003A7080 */

/* localdecomp:start func_L01_003A70A8 */
#include "vu0.h"
extern struct Hero hero;
extern u8 item_weapon_rows[];
extern u8 item_flags[];
extern struct WeaponRow weapon_table_l01[];
extern u8 n60_fire_rumble[];
extern struct Pad *hero_pad;
extern s32 game_mode_current;
extern s32 n60_fire_timer;
extern s32 n60_fire_count;
extern s32 n60_fire_sound_pending;
extern u8 D_L01_001DAFF0;
extern u8 camera_position[];
extern u8 camera_forward[];
extern s32 n60_muzzle_side;
__asm__(".extern D_L01_001DE360, 4");
extern s32 n60_bullet_life;
__asm__(".extern D_L01_001DE340, 4");
extern u8 n60_muzzle_offset_first[8];
__asm__(".extern D_L01_001DE300, 8");
extern u8 n60_muzzle_offset_second[8];
__asm__(".extern D_L01_001DE310, 8");

/* Returns the address of the hero's data. */
static __inline__ u8 *hero_003A70A8(void) {
    return ((u8 *)&hero);
}

/* Per-frame update of the N60: places its two muzzle points, finds a target and aims at it, and
   while the fire button is held spawns bullets with muzzle effects and rumble. */
void n60_update(struct Moby *moby) {
    extern void hero_change_state(s32, s32);
    extern void moby_anim_blend_flags(struct Moby *, s32, s32, s32, s32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern f32 vec_distance(void *, void *);
    extern f32 angle_add(f32, f32);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void target_mark_draw(void *, void *, s32);
    extern void reticle_marker_add(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 crosshair_colour(f32, f32);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim(s32);
    extern s32 rumble_start(void *, s32);
    extern void n60_bullet_spawn(struct Moby *, void *, void *, s32, s32, f32, f32);
    extern void draw_callback_add(void *, void *);
    extern void n60_muzzle_flames(struct Moby *);
    extern void n60_muzzle_draw(u8 *);
    extern void hero_fire_stop(void);
    extern s32 ammo_get(s32);
    extern void rumble_stop(s32, s32);
    extern s32 rumble_step_active(s32, s32);
    vu0_q a, b, c;
    struct N60Vars *pvars = moby->pvar;
    u8 *target;
    u8 *muzzle_a;
    s32 weapon_level;
    f32 distance;
    f32 reticle_roll;
    f32 reticle_size;
    f32 f13;

    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        n60_fire_count = 0;
        pvars->unk_58 = -1;
        moby->state = 1;
    }
    if (weapon_table_l01[item_weapon_rows[0x2F]].level >= 2) item_flags[0x2F] |= 0x20;
    if (weapon_table_l01[item_weapon_rows[0x2F]].level >= 3) item_flags[0x2F] |= 2;
    weapon_level = weapon_table_l01[item_weapon_rows[0x2F]].level;
    if (weapon_level == 2) {
        moby->bangles = 3;
    } else if (weapon_level == 1) {
        moby->bangles = 1;
    }
    if (((struct Hero *)hero_003A70A8())->state == 1) hero_change_state(0x1D, 1);
    if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2)) {
        moby_anim_blend_flags(moby, 1, 0, 2, 0);
    }
    vec_rotate_by_matrix(&a, n60_muzzle_offset_first, moby->matrix);
    vec_add_ab(&a, &a, &moby->position);
    *(vu0_q *)&pvars->pos = a;
    vec_rotate_by_matrix(&b, n60_muzzle_offset_second, moby->matrix);
    vec_add_ab(&b, &b, &moby->position);
    *(vu0_q *)&pvars->pos2 = b;
    muzzle_a = &pvars->pos;
    vec_set_length(&pvars->unk_40, &moby->matrix[1], -20.0f);
    vec_set_length(&pvars->aim, (GatlingVec4 *)(((u8 *)((struct Hero *)hero_003A70A8())->body_moby) + 0xC0), 1.0f);
    if (D_L01_001DAFF0 != 0) {
        target = gun_target(muzzle_a, &pvars->aim, 0.34906584f, 0.17453292f, 50.0f, 0.78539819f, 0.78539819f, 0);
    } else {
        target = gun_target(muzzle_a, &pvars->aim, 0.052359879f, 0.10471976f, 35.0f, 0.78539819f, 0.78539819f, 0);
    }
    if (((struct Hero *)hero_003A70A8())->lockon_target != 0) {
        ((struct Hero *)hero_003A70A8())->aimed_target = ((struct Hero *)hero_003A70A8())->lockon_target;
        target = ((struct Hero *)hero_003A70A8())->lockon_target;
    }
    if (target != 0) {
        target_mark_draw(&c, target, 0);
        vec_sub_ba(&pvars->aim, &c, &pvars->pos);
        vec_set_length(&pvars->aim, &pvars->aim, 20.0f);
        vec_add_ab(pvars, &pvars->aim, &a);
        if (((struct Hero *)hero_003A70A8())->state != 0x1D && ((struct Hero *)hero_003A70A8())->look_cam_mode == 0) {
            distance = vec_distance(camera_position, &c) / 150.0f;
            reticle_roll = angle_add(pvars->reticle_roll, 0.034906585f);
            pvars->reticle_roll = reticle_roll;
            reticle_size = fabs_asm(0.9f - distance * 0.65f);
            reticle_marker_add(0, moby, 0xFF0FFF0F, &c, 0x26, -1, 4, reticle_size, -reticle_roll, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            ((struct Hero *)hero_003A70A8())->aimed_target = target;
        }
    }
    if (((struct Hero *)hero_003A70A8())->gun_points_up != 0 && ((struct Hero *)hero_003A70A8())->state != 0x1D &&
        (((struct Hero *)hero_003A70A8())->look_cam_mode == 0 || ((struct Hero *)hero_003A70A8())->lockon_target != 0)) {
        vec_set_length(&pvars->aim, &moby->matrix[1], -20.0f);
        vec_add_ab(pvars, &pvars->aim, &a);
        ((struct Hero *)hero_003A70A8())->crosshair_phase = 0;
        ((struct Hero *)hero_003A70A8())->crosshair_alpha = 0;
    } else if (((struct Hero *)hero_003A70A8())->state == 0x1D ||
               (((struct Hero *)hero_003A70A8())->look_cam_mode != 0 && ((struct Hero *)hero_003A70A8())->lockon_target == 0)) {
        vec_set_length(&pvars->aim, (GatlingVec4 *)camera_forward, 20.0f);
        vec_add_ba(pvars, &pvars->aim, &a);
        reticle_marker_add(0, moby, crosshair_colour(0.99f, 150.0f), 0, 0x56, -1, 4, 0.75f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        ((struct Hero *)hero_003A70A8())->aimed_target = target;
    } else if (((struct Hero *)hero_003A70A8())->state == 0x1D ||
               (((struct Hero *)hero_003A70A8())->look_cam_mode != 0 && ((struct Hero *)hero_003A70A8())->lockon_target != 0)) {
        target_mark_draw(&c, target, 0);
        vec_sub_ba(&pvars->aim, &c, &pvars->pos);
        vec_set_length(&pvars->aim, &pvars->aim, 20.0f);
        vec_add_ab(pvars, &pvars->aim, &a);
        ((struct Hero *)hero_003A70A8())->crosshair_phase = 0;
        ((struct Hero *)hero_003A70A8())->crosshair_alpha = 0;
    } else if (target == 0) {
        vec_set_length(&pvars->aim, (GatlingVec4 *)(((u8 *)((struct Hero *)hero_003A70A8())->body_moby) + 0xC0), 20.0f);
        vec_add_ab(pvars, &pvars->aim, &a);
        ((struct Hero *)hero_003A70A8())->crosshair_phase = 0;
        ((struct Hero *)hero_003A70A8())->crosshair_alpha = 0;
    }
    if ((hero_003A70A8()[0x25ED] == 0 && game_mode_current == 0 && ((struct Hero *)hero_003A70A8())->item_slots[0].ticks >= 0x13 &&
         (hero_pad->held & ((struct Hero *)hero_003A70A8())->item_slots[0].fire_button) != 0) ||
        ((hero_pad->held & 8) != 0 && ((struct Hero *)hero_003A70A8())->state == 0x1D)) {
        /* the same two statements in a do { } while (0) block as the matched twin
           `hydra_charge_glow` (src/levels/shared/L01_00322F80.c); rac2 precedent for the block as a
           scheduler barrier: src/core/00124568.c cd_shutdown */
        do {
            n60_fire_count = n60_fire_count + 1;
            pvars->unk_54 = 0x11;
        } while (0);
        if (timer_tick(&n60_fire_timer) != 0) {
            if (ammo_use(-1, 1) != 0) {
                hero_fire_anim(-1);
                n60_fire_sound_pending = 1;
                pvars->unk_58 = rumble_start(n60_fire_rumble, 0);
                vec_set_length((u8 *)&c, &pvars->aim, rand_range(60.0f, 80.0f) * 0.020000001f);
                moby_play_sound(3, 0, moby);
                f13 = 0.75f;
                if (target != 0) f13 = 0.0f;
                if (n60_muzzle_side != 0) {
                    n60_bullet_spawn(moby, &pvars->pos2, &c, 0x10000, n60_bullet_life, (weapon_table_l01 + item_weapon_rows[0x2F])->damage, f13);
                    n60_muzzle_side = 0;
                } else {
                    n60_bullet_spawn(moby, &pvars->pos, &c, 0x10000, n60_bullet_life, (weapon_table_l01 + item_weapon_rows[0x2F])->damage, f13);
                    n60_muzzle_side = 1;
                }
                n60_fire_timer = 12;
                draw_callback_add(n60_muzzle_draw, moby);
                n60_muzzle_flames(moby);
            } else if ((hero_pad->pressed & ((struct Hero *)hero_003A70A8())->item_slots[0].fire_button) != 0 || n60_fire_sound_pending == 1) {
                moby_play_sound(4, 0, moby);
                n60_fire_sound_pending = 0;
            }
        }
    } else {
        s32 n;
        hero_fire_stop();
        n = pvars->unk_54;
        n60_fire_timer = 0;
        if (n <= 0) n60_fire_count = 0;
    }
    if (!((hero_pad->held & ((struct Hero *)hero_003A70A8())->item_slots[0].fire_button) != 0 && ammo_get(-1) != 0 &&
          hero_003A70A8()[0x25E9] != 0)) {
        if (pvars->unk_58 < 0) return;
        rumble_stop(pvars->unk_58, 0);
        pvars->unk_58 = -1;
    }
    if (pvars->unk_58 > 0) {
        if (rumble_step_active(pvars->unk_58 - 1, 0) == 0) {
            pvars->unk_58 = -1;
        }
    }
}
/* localdecomp:end func_L01_003A70A8 */

/* localdecomp:start func_L01_003A78E8 */
#include "vu0.h"
__asm__(".extern D_L01_001DE360_003A78E8, 4");
extern s32 n60_muzzle_side_003A78E8;
__asm__(".extern D_L01_001DE340, 4");
extern u8 *particle_type_textures[];
/* Spawns the N60's muzzle flame and glow particles at whichever muzzle fires this shot, stepping
   them forward along the gun. */
void n60_muzzle_flames(struct Moby *moby) {
    extern void vec_scale(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern s32 rand_below(s32);
    extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    GatlingVec4 pos, offset, step, point;
    f32 spread, scale;
    s32 i, r;
    struct Particle *p;
    struct N60Vars *pvars = moby->pvar;
    if (n60_muzzle_side_003A78E8) pos.q = *(vu0_q *)&pvars->pos;
    else pos.q = *(vu0_q *)&pvars->pos2;
    vec_scale(&offset, &moby->matrix[1], -0.1f);
    vec_add_ba(&pos, &pos, &offset);
    vec_scale(&step, &moby->matrix[2], 0.15f);
    vec_add_ab(&pos, &pos, &step);
    vec_scale(&step, &moby->matrix[2], -0.033333335f);
    if (n60_bullet_life) { spread = 0.15f; scale = 0.2f; }
    else { scale = 0.175f; spread = 0.1f; }
    for (i = 0; i < 9; i++) {
        point.f[0] = pos.f[0] + rand_range_signed(0.0f, spread);
        point.f[1] = pos.f[1] + rand_range_signed(0.0f, spread);
        point.f[2] = pos.f[2] + rand_range_signed(0.0f, spread);
        r = rand_below(255);
        particle_spawn_flame(&point, zero_vector, 3, 0x808080, r, 127, 127, scale * 210000.0f, scale * 210000.0f, 0.0f, 1);
        p = particle_spawn_flame(&pos, zero_vector, 3, 0x203080, r, 16, 16, 262500.0f, 262500.0f, 0.0f, 1);
        if (p) p->texture = *particle_type_textures[0xD4 / 4];
        vec_add_ab(&pos, &pos, &step);
    }
}
/* localdecomp:end func_L01_003A78E8 */

/* localdecomp:start func_L01_003A7B38 */
typedef struct {
    u8 pad_0[0x10];
    u8 muzzle_a[0x10];         /* 0x10: the muzzle when the flag is set */
    u8 muzzle_b[0x10];         /* 0x20: the muzzle otherwise */
    u8 pad_30[0x54 - 0x30];
    s32 timer;                 /* 0x54: the draw waits while it runs */
} N60MuzzleVars;

__asm__(".extern D_L01_001DE360, 4");
extern f32 rand_range(f32 a, f32 b);
extern void fx_billboard(void *p, s32 a, s32 b, s32 c, f32 d, f32 e, f32 f);

/*
 * The N60's muzzle for the frame of a shot: additive billboards of textures 49 (twice, random
 * rolls) and 11 (pushed 0.08 toward the camera), then a star of 65 at a roll of 30-60 degrees.
 */
void n60_muzzle_draw(struct Moby *gun) {
    N60MuzzleVars *vars = gun->pvar;
    if (timer_tick(&vars->timer))
        return;
    if (n60_muzzle_side) {
        fx_billboard(vars->muzzle_a, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle());
        fx_billboard(vars->muzzle_a, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle());
        fx_billboard(vars->muzzle_a, 0xB, 0x3F204090, 1, 0.6f, 0.0799999982118f, 0.0f);
        fx_billboard(vars->muzzle_a, 0x41, 0x3F909090, 1, 0.75f, 0.0f,
                      rand_range(30.0f, 60.0f) * 0.01745329238474369f);
    } else {
        fx_billboard(vars->muzzle_b, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle());
        fx_billboard(vars->muzzle_b, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle());
        fx_billboard(vars->muzzle_b, 0xB, 0x3F204090, 1, 0.6f, 0.0799999982118f, 0.0f);
        fx_billboard(vars->muzzle_b, 0x41, 0x3F909090, 1, 0.75f, 0.0f,
                      rand_range(30.0f, 60.0f) * 0.01745329238474369f);
    }
}
/* localdecomp:end func_L01_003A7B38 */

LINKER_REMNANT("asm/levels", func_L01_003A7D50);

/* localdecomp:start func_L01_003A7D70 */
extern void moby_mover_init(struct Moby *, struct MoverVars *);
extern void moby_mover_run(struct Moby *, struct MoverVars *);

/* Update routine for a moby that moves another moby: initializes it in state 0 and runs it in
   state 1. */
void moby_mover_update(struct Moby *moby) {
    struct MoverVars *pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        moby_mover_init(moby, pvars);
        break;
    case 1:
        moby_mover_run(moby, pvars);
        break;
    }
}
/* localdecomp:end func_L01_003A7D70 */

/* localdecomp:start func_L01_003A7DC0 */
#include "vu0.h"
/* functional: high. Needs the file's vu0.h/TyhrranoidSaucerUpdateView context */
__asm__(".extern D_L01_001E001C_003A7DC0, 16");
__asm__(".extern D_001D545C_003A7DC0, 4");
extern u8 *moby_array_003A7DC0;
extern s32 level_current_003A7DC0;
extern u8 progress_flags[];
extern u8 D_001BBB18[];
/* Initializes a mover: takes its target moby's position and rotation as the start pose and, if
   it was already triggered in the save data, jumps straight to the end pose. Then enters state
   1. */
void moby_mover_init(struct Moby *moby, struct MoverVars *pvars)
{
    extern void matrix_from_angles(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern f32 angle_add(f32, f32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void moby_update_bounds_003A7DC0(u8 *);
    extern void moby_set_state(TyhrranoidSaucerUpdateView *, int, int);
    vu0_v4 axis_step, offset, start_position;
    struct Moby *target;
    pvars->unk_50=-1;
    pvars->unk_54=-1;
    pvars->wanted=0;
    pvars->unk_6C=0;
    *(s32 *)&pvars->speed=0;
    pvars->unk_64=0;
    matrix_from_angles(&pvars->axis_x,&moby->rotation);
    target=(struct Moby *)(moby_array_003A7DC0+(pvars->target_index<<8));
    *(vu0_q *)&pvars->start_position=*(vu0_q *)&target->position;
    pvars->start_rotation=target->rotation;
    moby->position=target->position;
    moby->rotation=target->rotation;
    if(pvars->keep_done) {
        if ((moby->mission!=255 && (*(u8 *)((moby->mission+(level_current_003A7DC0<<4))+(s32)progress_flags) & 0x80)) ||
            (pvars->trigger_bit!=-1 && D_001BBB18[pvars->trigger_bit+(level_current_003A7DC0<<3)])) {
            pvars->wanted=1;
            pvars->unk_00=-1;
            pvars->unk_04=-1;
            if(pvars->move_x!=0 || pvars->move_y!=0 || pvars->move_z!=0) {
                vec_scale(&offset,&pvars->axis_x,pvars->move_x);
                vec_scale(&axis_step,&pvars->axis_y,pvars->move_y);
                vec_add_ab(&offset, &offset, &axis_step);
                vec_scale(&axis_step,&pvars->axis_z,pvars->move_z);
                __asm__("lqc2 $vf1, %3\n\tlqc2 $vf2, %0\n\tvadd.xyz $vf2, $vf2, $vf1\n\t"
                    "lqc2 $vf1, %4\n\tsqc2 $vf1, %1\n\tsqc2 $vf2, %0\n\t"
                    "lqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %2"
                    : "+m"(offset), "=m"(start_position), "=m"(moby->position)
                    : "m"(axis_step), "m"(pvars->start_position) : "vf1", "vf2");
                target->position=moby->position;
            }
            if(pvars->turn_x!=0 || pvars->turn_y!=0 || pvars->turn_z!=0) {
                moby->rotation.x=angle_add(pvars->start_rotation.x,pvars->turn_x*0.0174532924f);
                moby->rotation.y=angle_add(pvars->start_rotation.y,pvars->turn_y*0.0174532924f);
                moby->rotation.z=angle_add(pvars->start_rotation.z,pvars->turn_z*0.0174532924f);
                mat3_from_euler_vu0(moby->matrix,&moby->rotation);
                target->rotation=moby->rotation;
                mat3_from_euler_vu0((u8 *)target+0xC0,(u8 *)target+0xF0);
            }
            moby_update_bounds_003A7DC0((u8 *)target);
        }
    }
    moby_set_state((TyhrranoidSaucerUpdateView *)moby,1,-1);
}
/* localdecomp:end func_L01_003A7DC0 */

/* localdecomp:start func_L01_003A8048 */
extern s32 moby_is_triggered(void *);
extern void level_l01_sound_play(s32, s32, void *, s32);
extern s32 moby_mover_switch_delay;
extern struct CheckpointSavedRecord checkpoint_saved_record;
extern u8 moby_kill_counts[];

/* Works out whether the mover is activated (both linked mobys triggered, or a saved flag),
   applies the change after a delay with an optional effect call, and returns the current state.
   With saving enabled it also bumps the moby's saved counter while active. */
s32 moby_mover_update_activation(struct Moby *moby, MobyMoverVars *pvars) {
    s32 wanted = 1;
    if (pvars->moby_index != -1) {
        if (!moby_is_triggered(moby_array_veldin + (pvars->moby_index << 8))) wanted = 0;
    }
    if (pvars->moby_index2 != -1) {
        if (!moby_is_triggered(moby_array_veldin + (pvars->moby_index2 << 8))) wanted = 0;
    }
    if (pvars->unk_D4) {
        u16 h = moby->uid;
        s32 b;
        if (checkpoint_saved_record.arr[(s16)h] || (b = moby_kill_counts[((s16)h >> 1) + (level_current << 10)], (h & 1) ? (b >> 4) & 7 : b & 7)) wanted = 1;
    }
    if (pvars->wanted != wanted) {
        if (pvars->timer == 0) pvars->timer = moby_mover_switch_delay;
        if (timer_tick(&pvars->timer)) {
            s32 a, f;
            pvars->wanted = wanted;
            if (pvars->unk_0C && wanted) {
                pvars->moby_index = -1;
                pvars->moby_index2 = -1;
            }
            if (wanted) {
                a = pvars->unk_40;
                if (a < 0) goto done;
                f = pvars->unk_48;
            } else {
                a = pvars->unk_44;
                if (a < 0) goto done;
                f = pvars->unk_4C;
            }
            if (f == 0) level_l01_sound_play(a, 0, moby_array_veldin + (pvars->moby_index3 << 8), 0);
        }
    } else {
        pvars->timer = 0;
    }
done:
    if (pvars->unk_D4 && wanted) {
        u16 h = moby->uid;
        if (h & 1) {
            u8 *q = &moby_kill_counts[((s16)h >> 1) + (level_current << 10)];
            if (((*q >> 4) & 7) != 7) *q += 16;
        } else {
            u8 *q = &moby_kill_counts[((s16)h >> 1) + (level_current << 10)];
            if ((*q & 7) != 7) *q += 1;
        }
    }
    return pvars->wanted;
}
/* localdecomp:end func_L01_003A8048 */

/* localdecomp:start func_L01_003A8288 */
/* Stops the sound in slot id if it is still the one playing on this moby; -1 means none. */
static __inline__ void stop_003A8288(s32 id, struct Moby *moby) {
    extern void sound_stop(int);
    if (id != -1) {
        struct SoundSlot *entry = (struct SoundSlot *)(sound_slots_base + (id << 7));
        if (entry->owner == moby && entry->state) sound_stop(id);
    }
}
/* Run state of a mover: eases its target moby toward the start or end pose (translation along
   three axes and rotation in degrees), moves it only when the pose changed, and starts or stops
   the movement sounds. */
void moby_mover_run(struct Moby *mover, struct MoverVars *pvars) {
    extern s32 moby_mover_update_activation(struct Moby *o, MobyMoverVars *p);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec_length(void *);
    extern void approach_eased_speed(f32 *, f32, f32, f32, f32);
    extern void vec_set_length(u8 *, GatlingVec4 *, f32);
    extern f32 vec_distance(void *, void *);
    extern f32 angle_add(f32, f32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern f32 vec_distance_squared(void *, void *);
    extern void moby_update_bounds(void *);
    extern s32 sound_slot_active_for_moby(void *, s32);
    GatlingVec4 vectors[5];
    struct Moby *target;
    GatlingVec4 *origin, *position;
    s32 rotate, changed;
    f32 distance;
    vectors[0].q = *(vu0_q *)&mover->position;
    vectors[1].q = *(vu0_q *)&mover->rotation;
    moby_mover_update_activation((struct Moby *)mover, (MobyMoverVars *)pvars);
    target = moby_array_veldin + (pvars->target_index << 8);
    if (pvars->move_x != 0.0f || pvars->move_y != 0.0f || pvars->move_z != 0.0f) {
        rotate = 1;
        if (pvars->turn_x == 0.0f && pvars->turn_y == 0.0f) {
            rotate = 0;
            if (pvars->turn_z != 0.0f) rotate = 1;
        }
        origin = (GatlingVec4 *)&pvars->start_position;
        vectors[2].q = origin->q;
        if (pvars->wanted) {
            vec_scale(&vectors[4], &pvars->axis_x, pvars->move_x);
            vec_add_ba(&vectors[2], &vectors[2], &vectors[4]);
            vec_scale(&vectors[4], &pvars->axis_y, pvars->move_y);
            vec_add_ba(&vectors[2], &vectors[2], &vectors[4]);
            vec_scale(&vectors[4], &pvars->axis_z, pvars->move_z);
            vec_add_ab(&vectors[2], &vectors[2], &vectors[4]);
        }
        position = (GatlingVec4 *)&mover->position;
        vec_sub_ba(&vectors[4], &vectors[2], position);
        distance = vec_length(&vectors[4]);
        approach_eased_speed((f32 *)&pvars->speed, distance, pvars->speed_up * 0.0004000000189989805f, pvars->slow_down * 0.0004000000189989805f, pvars->max_speed * 0.020000001415610313f);
        vec_set_length((u8 *)&vectors[4], &vectors[4], pvars->speed);
        vec_add_ab(position, position, &vectors[4]);
        if (rotate) {
            f32 length, fraction;
            vectors[4].f[0] = pvars->move_x;
            vectors[4].f[1] = pvars->move_y;
            vectors[4].f[2] = pvars->move_z;
            length = vec_length(&vectors[4]);
            fraction = vec_distance(position, origin) / length;
            mover->rotation.x = angle_add(pvars->start_rotation.x, pvars->turn_x * fraction * 0.01745329238474369f);
            mover->rotation.y = angle_add(pvars->start_rotation.y, pvars->turn_y * fraction * 0.01745329238474369f);
            mover->rotation.z = angle_add(pvars->start_rotation.z, pvars->turn_z * fraction * 0.01745329238474369f);
            mat3_from_euler_vu0(mover->matrix, &mover->rotation);
        }
    } else {
        rotate = 1;
        vectors[3].q = *(vu0_q *)&pvars->start_rotation;
        if (pvars->wanted) {
            vectors[3].f[0] += pvars->turn_x;
            vectors[3].f[1] += pvars->turn_y;
            vectors[3].f[2] += pvars->turn_z;
        }
    }
    changed = 0;
    if (rotate && vec_distance_squared(&vectors[1], &mover->rotation) > 3.0461741573617473e-08f) changed = 1;
    else if (vec_distance_squared(&vectors[0], &mover->position) > 1.0000001111620804e-06f) changed = 1;
    if (changed) {
        if (target->oclass == 0x1C28 && !pvars->unk_58) {
            s32 id = pvars->sound_slot;
            struct SoundSlot *entry;
            if (id == -1 || (entry = (struct SoundSlot *)(sound_slots_base + (id << 7)), entry->owner != target) || !entry->state) {
                pvars->sound_slot = moby_play_sound(0, 4, target);
            }
        }
        target->position = mover->position;
        if (rotate) {
            target->rotation = mover->rotation;
            mat3_from_euler_vu0(target->matrix, &target->rotation);
        }
        moby_update_bounds(target);
        if (*(unsigned long *)&pvars->unk_48 == 0) return;
        if (pvars->wanted) {
            if (pvars->unk_40 >= 0 && pvars->unk_48 && !sound_slot_active_for_moby(target, pvars->unk_50)) {
                pvars->unk_50 = moby_play_sound(pvars->unk_40, 4, target);
            }
            stop_003A8288(pvars->unk_54, target);
            pvars->unk_54 = -1;
        } else {
            if (pvars->unk_44 >= 0 && pvars->unk_4C && !sound_slot_active_for_moby(target, pvars->unk_54)) {
                pvars->unk_54 = moby_play_sound(pvars->unk_44, 4, target);
            }
            stop_003A8288(pvars->unk_50, target);
            pvars->unk_50 = -1;
        }
    } else {
        stop_003A8288(pvars->unk_54, target);
        pvars->unk_54 = -1;
        stop_003A8288(pvars->unk_50, target);
        pvars->unk_50 = -1;
        stop_003A8288(pvars->sound_slot, target);
        pvars->sound_slot = -1;
    }
}
/* localdecomp:end func_L01_003A8288 */

/* localdecomp:start func_L01_003A8850 */
#include "vu0.h"
typedef struct {
    u8 header[0x40];
    s32 colors[4];
    f32 uv[8];
    u8 pad70[0x20];
} MuzzleFlashQuad;
extern s32 D_L01_001DBCA0;
__asm__(".extern D_L01_001DBCA0, 16");
extern u8 hero_gravity_down[];
extern GatlingVec4 billboard_quad_corners[];
/* Draws the muzzle flash: two textured quads facing along the moby's forward direction, with
   size and alpha chosen by its frame count. */
void muzzle_flash_draw(struct Moby *flash) {
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern s32 colour_from_floats(f32, f32, f32, f32);
    extern void vec_set_length(u8 *, GatlingVec4 *, f32);
    extern void vec3_cross(u8 *, u8 *, u8 *);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void matrix_multiply(void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec4_transform(void *, void *, void *);
    extern void fx_quad_draw(void *, s32, s32);
    extern f32 rand_angle(void);
    MuzzleFlashQuad quad;
    GatlingVec4 basis[3];
    GatlingVec4 pos;
    GatlingVec4 temp;
    GatlingVec4 rotation[3];
    GatlingVec4 *out;
    GatlingVec4 *corners;
    struct Moby *moby = (struct Moby *)flash;
    f32 angle;
    f32 scale;
    f32 alpha;
    s32 color;
    s32 i;
    s32 j;
    D_L01_001DBCA0 |= 1;
    fx_quad_setup(&quad, 0x3F, 1, 0x80);
    angle = 0.0f;
    alpha = 223.0f;
    scale = 0.8f;
    switch (flash->state_time) {
    case 1: alpha = 239.0f; scale = 0.4f; break;
    case 3: alpha = 127.0f; scale = 1.0f; break;
    case 4: alpha = 127.0f; scale = 0.75f; break;
    case 2:
    case 5: alpha = 175.0f; scale = 0.8f; break;
    }
    scale *= moby->position.w;
    color = colour_from_floats(128.0f,128.0f,128.0f,alpha);
    quad.colors[3] = color;
    quad.colors[2] = color;
    quad.colors[1] = color;
    quad.colors[0] = color;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    pos = *(GatlingVec4 *)&moby->position;
    basis[0] = *(GatlingVec4 *)&moby->matrix[0];
    vec_set_length((u8 *)&basis[0], &basis[0], 1.0f);
    vec3_cross((u8 *)&basis[1], (u8 *)&basis[0], hero_gravity_down);
    vec_set_length((u8 *)&basis[1], &basis[1], 1.0f);
    vec3_cross((u8 *)&basis[2], (u8 *)&basis[1], (u8 *)&basis[0]);
    vec_rotate_axis(&basis[0], &basis[0], &basis[2], 1.5707964f);
    vec_rotate_axis(&basis[1], &basis[1], &basis[2], 1.5707964f);
    if (angle != 0.0f) {
        temp.q = 0;
        temp.f[0] = angle;
        mat3_from_euler_vu0(rotation, &temp);
        matrix_multiply(basis, basis, rotation);
    }
    vec_scale(&temp, &basis[1], scale * -1.75f);
    vec_add_ab(&pos, &pos, &temp);
    out = (GatlingVec4 *)&quad;
    corners = billboard_quad_corners;
    i = 3;
    do {
        vec_scale(out, corners, scale + scale);
        corners++;
        vec4_transform(out, out, basis);
        out++;
    } while (--i >= 0);
    fx_quad_draw(&quad, 0, 0);
    angle = rand_angle();
    fx_quad_setup(&quad, 0x41, 1, 0x80);
    pos = *(GatlingVec4 *)&moby->position;
    basis[0] = *(GatlingVec4 *)&moby->matrix[0];
    vec_set_length((u8 *)&basis[0], &basis[0], 1.0f);
    vec3_cross((u8 *)&basis[1], (u8 *)&basis[0], hero_gravity_down);
    vec_set_length((u8 *)&basis[1], &basis[1], 1.0f);
    vec3_cross((u8 *)&basis[2], (u8 *)&basis[1], (u8 *)&basis[0]);
    if (angle != 0.0f) {
        temp.q = 0;
        temp.f[0] = angle;
        mat3_from_euler_vu0(rotation, &temp);
        matrix_multiply(basis, basis, rotation);
    }
    vec_scale(&temp, &basis[0], 0.1f);
    vec_add_ab(&pos, &pos, &temp);
    out = (GatlingVec4 *)&quad;
    j = 3;
    do {
        vec_scale(out, &billboard_quad_corners[3 - j], scale * 1.8f);
        j--;
        vec4_transform(out, out, basis);
        out++;
    } while (j >= 0);
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L01_003A8850 */

/* localdecomp:start func_L01_003A8C98 */

extern void muzzle_flash_draw(struct Moby *);
extern void draw_callback2_add(void (*)(struct Moby *), struct Moby *);

/* Update of the muzzle flash: counts frames, queues its draw and removes it after six frames. */
void muzzle_flash_update(struct Moby *flash) {
    flash->state_time++;
    draw_callback2_add(muzzle_flash_draw, flash);
    if (flash->state_time >= 7) {
        ((void (*)(struct Moby *))moby_remove)(flash);
    }
}
/* localdecomp:end func_L01_003A8C98 */

/* localdecomp:start func_L01_003A8CF0 */

extern struct Moby *moby_spawn(s32, s32);
extern void vec3_cross(u8 *, u8 *, u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 scale;
} MuzzleFlashRecordUnk68;


/* Spawns a muzzle flash (class 0x18F3) for parent at the given position and scale, oriented
   along direction, or with the parent's orientation if direction is zero. Returns the new moby,
   or 0. */
struct MuzzleFlashRecord *muzzle_flash_spawn(struct MuzzleFlashParent *parent, GatlingVec4 *position, GatlingVec4 *direction, f32 scale)
{
    GatlingVec4 position_copy;
    GatlingVec4 direction_copy;
    struct Moby *flash;
    GatlingVec4 *direction_ptr = &direction_copy;

    position_copy = *position;
    direction_copy = *direction;
    flash = moby_spawn(6387, 128);
    if (flash != 0) {
        flash->update_dist = 255;
        flash->draw_dist = 255;
        flash->in_view = 1;
        flash->state = 0;
        flash->parent = parent;
        *(vu0_q *)&flash->position = position_copy.q;
        flash->mode_flags |= 0x100;
        ((MuzzleFlashRecordUnk68 *)flash->pvar)->scale = scale;
        flash->position.w = scale;
        if (direction_ptr->f[0] != 0.0f || direction_ptr->f[1] != 0.0f || direction_ptr->f[2] != 0.0f) {
            vec_set_length(&flash->matrix[0], direction_ptr, 1.0f);
            vec3_cross(&flash->matrix[1], &flash->matrix[0], hero_gravity_down);
            vec_set_length(&flash->matrix[1], &flash->matrix[1], 1.0f);
            vec3_cross(&flash->matrix[2], &flash->matrix[1], &flash->matrix[0]);
        } else {
            flash->matrix[0] = parent->unk_C0;
            flash->matrix[1] = parent->unk_D0;
            flash->matrix[2] = parent->unk_E0;
        }
    }
    return flash;
}
/* localdecomp:end func_L01_003A8CF0 */

/* localdecomp:start func_L01_003A8E50 */
typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 tail[0x14];
} SaucerShotDamageInfo;
extern u8 *coll_hit_moby[];
/* Update of the saucer's shot: spins two particle trails around its path, moves it and tests for
   hits, damaging what it strikes. After 240 frames it expires with a blast; state 1 explodes and
   removes it. */
void tyhrranoid_saucer_shot_update(struct Moby *shot) {
    extern s32 ball_damage_pushed(void *,f32,void *,s32,f32,f32,s32,s32,s32);
    extern void moby_set_state(TyhrranoidSaucerUpdateView *,int,int);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void particle_spawn_drift(void *,void *,s32,s32,s32,s32,s32,s32,f32);
    extern void damage_info_fill(void *,void *,s32,f32,void *);
    extern void moby_list_coll_on(void);
    extern void moby_list_coll_off(void);
    extern s32 coll_line(void *,void *,s32,void *,void *);
    extern void vec_scale(void *,void *,f32);
    extern void ball_damage(void *,s32,void *,void *,f32);
    extern struct Moby *explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void tyhrranoid_saucer_shot_draw(struct Moby *);
    extern void draw_callback_add(void (*)(u8 *),struct Moby *);
    GatlingVec4 pos, direction, up, side, end;
    u8 *position;
    GatlingVec4 *effect;
    SaucerShotDamageInfo hit;
    GatlingVec4 impulse;
    SaucerShotDamageInfo hit2;
    GatlingVec4 tmp1,tmp2;
    struct TyhrranoidSaucerShotVars *pvars=shot->pvar;
    f32 spin_x,spin_y;
    s32 hit_something;
    struct Moby *other;
    if (++pvars->counter>240) {
        ball_damage_pushed(shot,0.6f,&shot->position,0x10001,pvars->damage,0.0f,0,1,0);
        moby_set_state((TyhrranoidSaucerUpdateView *)shot,1,-1);
    }
    direction.q=*(vu0_q *)&pvars->push;
    qzero(&up);
    up.f[2]=1.0f;
    vec3_cross((u8 *)&side,(u8 *)&up,(u8 *)&direction);
    vec_set_length((u8 *)&side,&side,1.0f);
    position=&shot->position;
    effect=&pos;
    qzero(&pos);
    spin_x=fast_cos(pvars->angle)*0.25f;
    spin_y=fast_sin(pvars->angle)*0.25f;
    vec_set_length((u8 *)&side,&side,spin_x);
    vec_set_length((u8 *)&up,&up,spin_y);
    {
        vu0_q qa, qb, qr, qc;
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(up));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(shot->position));
        __asm__("sqc2 %1, %0" : "=m"(tmp1) : "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
    }
    vec_add_ba(&pos,&pos,&side);
    vec_add_ba(&pos,&pos,&tmp1);
    particle_spawn_drift(effect,zero_vector,0x60202080,16,0,0,64,0,0.75f);
    qzero(&up);qzero(&pos);
    up.f[2]=1.0f;
    vec3_cross((u8 *)&side,(u8 *)&up,(u8 *)&direction);
    vec_set_length((u8 *)&side,&side,1.0f);
    vec_set_length((u8 *)&side,&side,-spin_x);
    vec_set_length((u8 *)&up,&up,-spin_y);
    {
        vu0_q qa, qb, qr, qc;
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(up));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(shot->position));
        __asm__("sqc2 %1, %0" : "=m"(tmp2) : "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
    }
    vec_add_ba(&pos,&pos,&side);
    vec_add_ab(&pos,&pos,&tmp2);
    particle_spawn_drift(effect,zero_vector,0x60202080,16,0,0,64,0,0.75f);
    pvars->angle-=0.25f;
    if(pvars->angle < -3.1415927410125732f) pvars->angle=3.1415927410125732f;
    switch(shot->state) {
    case 0:
    vec_add_ba(&end,&shot->position,(GatlingVec4 *)pvars);
        damage_info_fill(&hit,shot,(s32)((GatlingVec4 *)pvars)->f[3],pvars->damage,pvars);
        hit.oclass=(u16)shot->oclass;
        moby_list_coll_on();
        hit_something=coll_line(position,&end,0,shot,&hit);
        if(hit_something) {
            other=coll_hit_moby[0];
            if(other && other->oclass==0x186D && other->state!=2 && other->state!=5) other->state=4;
        }
        moby_list_coll_off();
        if(hit_something) {
            if(coll_hit_moby[0]) {
                if(coll_hit_moby[0]==(u8 *)(void *)pvars->parent) goto keep_moving;
                impulse.q=*(vu0_q *)&pvars->push;
                vec_scale(&impulse,&impulse,1.5f);
                impulse.f[2]=1.0f;
                impulse.f[3]=5627.9248046875f;
                damage_info_fill(&hit2,shot,(s32)((GatlingVec4 *)pvars)->f[3],pvars->damage,&impulse);
                hit2.unk_19=1;hit2.oclass=(u16)shot->oclass;hit2.unk_18=0;
                ball_damage(&shot->position,0,shot,&hit2,0.6f);
                moby_set_state((TyhrranoidSaucerUpdateView *)shot,1,-1);
                return;
            } else {
                impulse.q=*(vu0_q *)&pvars->push;
                vec_scale(&impulse,&impulse,3.0f);
                impulse.f[2]=1.0f;
                impulse.f[3]=5627.9248046875f;
                damage_info_fill(&hit2,shot,(s32)((GatlingVec4 *)pvars)->f[3],pvars->damage,&impulse);
                hit2.unk_19=1;hit2.oclass=(u16)shot->oclass;hit2.unk_18=0;
                ball_damage(&shot->position,0,shot,&hit2,0.6f);
                moby_set_state((TyhrranoidSaucerUpdateView *)shot,1,-1);
                return;
            }
        }
keep_moving:
        *(vu0_q *)&shot->position=end.q;
        vec_scale(&impulse,pvars,-0.5f);
        break;
    case 1:
        explosion_spawn(position,0,10,10,10,10,10,0,0.25f,0.0f,0.0f,2.0f,
            0,1,0,0,0,0,0x1010000,0,0x388EF7,0x63F7,0x407FFF,0x20FF,0x8FFF,0x3064FF,0x7F60A0FF,0x280000FF,0x3064FF,0);
        moby_remove((struct Moby *)shot);
        return;
    }
    draw_callback_add(tyhrranoid_saucer_shot_draw,shot);
}
/* localdecomp:end func_L01_003A8E50 */

/* localdecomp:start func_L01_003A93A0 */


extern struct Moby *moby_spawn(int, int);
extern void mat3_from_euler_vu0(void *, void *);

/* Spawns a Tyhrranoid saucer shot at pos with velocity a, carrying damage f and damage flags n,
   facing as the parent does. Returns the new moby, or 0. */
u8 *tyhrranoid_saucer_shot_spawn(struct Moby *parent, vu0_q *velocity, vu0_q *position, int damage_flags, f32 damage) {
    struct Moby *shot = moby_spawn(6390, 128);
    struct TyhrranoidSaucerShotVars *pvars;

    if (shot != 0) {
        shot->update_dist = 0xFF;
        shot->draw_dist = 0xFF;
        shot->in_view = 1;
        shot->state = 0;
        pvars = shot->pvar;
        shot->light = parent->light;
        *(vu0_q *)&shot->position = *position;
        *(vu0_q *)&pvars->push = *velocity;
        pvars->damage = damage;
        pvars->parent = parent;
        pvars->angle = rand_angle();
        shot->mode_flags |= 0x208;
        pvars->push.w = (f32)damage_flags;
        shot->rotation = parent->rotation;
        mat3_from_euler_vu0(&shot->matrix[0], &shot->rotation);
        shot->opacity = 0x80;
        shot->mode_flags |= 0x100;
        pvars->counter = 0;
    }
    return shot;
}
/* localdecomp:end func_L01_003A93A0 */

/* localdecomp:start func_L01_003A94A8 */
#include "vu0.h"
typedef struct {
    GatlingVec4 v[4];
    s32 color[4];
    f32 uv[8];
    long zero, texture, clamp, primitive;
} SaucerShotQuadPacket;
extern const f32 effectUV_003A94A8[4][2] __asm__("D_L01_001DE378") __attribute__((section(".sdata")));
/* Draw the glow and two textured quads, scrolling U in the second pass. */
void tyhrranoid_saucer_shot_draw(struct Moby *shot) {
    extern void vec3_cross(u8 *, u8 *, u8 *);
    extern f32 rand_range_signed(f32, f32);
    extern long fx_tex0(s32);
    extern void fx_quad_draw(void *, f32 *, s32);
    GatlingVec4 origin;
    SaucerShotQuadPacket packet;
    GatlingVec4 sideA, sideB, axis, endpoint, vertex, offsetVertex;
    struct TyhrranoidSaucerShotVars *pvars;
    f32 scale;
    s32 i;
    s32 j;
    f32 *textureU, *textureV;

    origin = *(GatlingVec4 *)&shot->position;
    pvars = shot->pvar;
    fx_billboard(&origin, 0x41, 0x40206080, 1, 0.75f, 0.01f, rand_angle());
    vec_set_length((u8 *)&endpoint, (GatlingVec4 *)pvars, -3.0f);
    vec_add_ab(&endpoint, &origin, &endpoint);
    scale = rand_range_signed(0.0f, 0.2f);
    vec_sub_ba(&axis, &origin, &endpoint);

    vec_sub_ab(&sideA, &origin, camera_position);
    vec_sub_ab(&sideB, &endpoint, camera_position);
    vec3_cross((u8 *)&sideA, (u8 *)&sideA, (u8 *)&axis);
    vec_set_length((u8 *)&sideA, &sideA, scale + 0.75f);
    vec3_cross((u8 *)&sideB, (u8 *)&sideB, (u8 *)&axis);
    vec_set_length((u8 *)&sideB, &sideB, scale + 0.75f);
    packet.texture = fx_tex0(0x3F);
    packet.clamp = 0xFF9000000260L;
    packet.primitive = 0x8000000048L;
    packet.zero = 0;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = 0x50206080;
    {
        textureU = &packet.uv[0];
        textureV = &packet.uv[1];
        for (i = 0; i < 4; i++) {
            textureU[i * 2] = effectUV_003A94A8[i][0];
            textureV[i * 2] = effectUV_003A94A8[i][1];
        }
    }
    /* The packet receives a copy of the vertex written by the VU. */
    vec_sub_ab(&offsetVertex, &endpoint, &sideA);
    vertex = offsetVertex;
    packet.v[0] = vertex;
    vec_add_ab(&offsetVertex, &endpoint, &sideA);
    vertex = offsetVertex;
    packet.v[1] = vertex;
    vec_sub_ab(&offsetVertex, &origin, &sideB);
    vertex = offsetVertex;
    packet.v[2] = vertex;
    vec_add_ab(&offsetVertex, &origin, &sideB);
    vertex = offsetVertex;
    packet.v[3] = vertex;
    fx_quad_draw(&packet, 0, 0);
    *(f32 *)pvars->unk_1C += 0.15f;
    if (*(f32 *)pvars->unk_1C >= 4.0f)
        *(f32 *)pvars->unk_1C -= 4.0f;
    vec_sub_ba(&axis, &origin, &endpoint);

    vec_sub_ba(&sideA, &origin, camera_position);
    vec_sub_ab(&sideB, &endpoint, camera_position);
    vec3_cross((u8 *)&sideA, (u8 *)&sideA, (u8 *)&axis);
    vec_set_length((u8 *)&sideA, &sideA, 0.15f);
    vec3_cross((u8 *)&sideB, (u8 *)&sideB, (u8 *)&axis);
    vec_set_length((u8 *)&sideB, &sideB, 0.4f);
    packet.texture = fx_tex0(0x3D);
    packet.clamp = 0xFF9000000260L;
    packet.primitive = 0x8000000048L;
    packet.zero = 0;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = 0x80202080;
    {
        for (j = 0; j < 4; j++) {
            f32 scroll = *(f32 *)pvars->unk_1C;
            textureU[j * 2] = effectUV_003A94A8[j][0] + scroll;
            textureV[j * 2] = effectUV_003A94A8[j][1];
        }
    }
    vec_sub_ab(&offsetVertex, &endpoint, &sideA);
    vertex = offsetVertex;
    packet.v[0] = vertex;
    vec_add_ab(&offsetVertex, &endpoint, &sideA);
    vertex = offsetVertex;
    packet.v[1] = vertex;
    vec_sub_ab(&offsetVertex, &origin, &sideB);
    vertex = offsetVertex;
    packet.v[2] = vertex;
    vec_add_ab(&offsetVertex, &origin, &sideB);
    vertex = offsetVertex;
    packet.v[3] = vertex;
    fx_quad_draw(&packet, 0, 0);
}
/* localdecomp:end func_L01_003A94A8 */

/* localdecomp:start func_L01_003A9928 */
/* Sets bit 1 of the moby's flags. */
void hidden_marker_6431_update(struct Moby *moby) {
    moby->mode_flags |= 2;
}
/* localdecomp:end func_L01_003A9928 */

/* localdecomp:start func_L01_003A9938 */
/* Sets bit 1 of the moby's flags. */
void hidden_marker_6432_update(struct Moby *moby) {
    moby->mode_flags = (u16) ((moby->mode_flags) | 2);
}
/* localdecomp:end func_L01_003A9938 */

/* localdecomp:start func_L01_003A9948 */
/* Sets bit 1 of the moby's flags. */
void hidden_marker_6433_update(struct Moby *moby) {
    moby->mode_flags = (u16) ((moby->mode_flags) | 2);
}
/* localdecomp:end func_L01_003A9948 */

/* localdecomp:start func_L01_003A9958 */
/* Sets bit 1 of the moby's flags. */
void hidden_marker_6435_update(struct Moby *moby) {
    moby->mode_flags = (u16) ((moby->mode_flags) | 2);
}
/* localdecomp:end func_L01_003A9958 */

/* localdecomp:start func_L01_003A9968 */
/* Sets bit 1 of the moby's flags. */
void hidden_marker_6437_update(struct Moby *moby) {
    moby->mode_flags = (u16) ((moby->mode_flags) | 2);
}
/* localdecomp:end func_L01_003A9968 */

/* localdecomp:start func_L01_003A9978 */
#include "vu0.h"
extern struct CollResult coll_result[];

/* Line test from a to b with moby-list collision on. If it hits a shield moby (class 0x186D)
   that is not in state 2 or 5, sets the shield's state to 4. Returns the test's result. */
static __inline__ s32 trace_003A9978(void *a, void *b, s32 mask, void *par, void *hit)
{
    extern void moby_list_coll_on(void);
    extern void moby_list_coll_off(void);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    s32 r;
    struct Moby *t;

    moby_list_coll_on();
    r = coll_line(a, b, mask, par, hit);
    if (r != 0) {
        t = coll_result->moby;
        if (t != 0 && t->oclass == 0x186D && t->state != 2 && t->state != 5) {
            t->state = 4;
        }
    }
    moby_list_coll_off();
    return r;
}

/* Update of a beam shot: grows its width and later fades it, extends it from the muzzle, stops
   it at what it hits and damages that, then sprays sparks at the tip and queues the beam's draw. */
void mecha_beam_update(struct Moby *beam)
{
    extern s32 refractor_clip_segment(void *, void *, void *, void *);
    extern void refractor_set_incoming_beam(void *, s32, s32, void *, void *, s32);
    extern void refractor_power_beam(void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 refractor_is_deployed(void);
    extern f32 vec_length_xy(void *);
    extern void approach_float(f32 *, f32, f32);
    extern void rand_direction(void *, f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void draw_callback_add(void (*)(u8 *), struct Moby *);
    extern void mecha_beam_draw(struct Moby *);
    vu0_v4 pos;
    vu0_q qa, qb, qr;
    vu0_v4 dir;
    vu0_v4 scratch;
    MechaBeamDamageInfo hit;
    struct MechaBeamVars *pvars;
    struct DamageRecord *o;
    struct Moby *ratchet;
    s32 lifetime;
    s32 flags;
    s32 hit_something;
    s32 i;
    s32 r;
    s32 c1, c2;
    f32 width;
    f32 width_now;
    struct Particle *particle;
    struct CollResult *e;

    beam->state_time = beam->state_time + 1;
    lifetime = 30;
    pvars = beam->pvar;
    if (pvars->damage < 2.0f) {
        lifetime = 20;
    }
    if (lifetime < beam->state_time) {
        f32 down = pvars->pos.w;
        down -= 0.015f;
        pvars->pos.w = down;
        if (down <= 0.0f) {
            moby_set_state((TyhrranoidSaucerUpdateView *)beam, 1, -1);
        }
    } else {
        width = pvars->pos.w;
        width += 0.015f;
        pvars->pos.w = width;
        if (0.4f < width) {
            pvars->pos.w = 0.4f;
        }
    }
    width_now = pvars->pos.w;
    switch (beam->state) {
    case 0:
        __asm__ __volatile__("lqc2 %0, %2\n\tlqc2 %1, %3" : "=j"(qa), "=j"(qb) : "m"(pvars->pos), "m"(pvars->push));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qr));
        if (refractor_clip_segment(&pvars->unk_20, &pos, &dir, &scratch) != 0) {
            pos = dir;
            refractor_set_incoming_beam(beam, 0, 1, &pvars->unk_20, &dir, 0x2F2020FF);
            o = moby_damage_record((u8 *)beam->parent);
            refractor_power_beam(beam, (f32)o->damage3);
        } else {
            refractor_set_incoming_beam(beam, 0, 0, zero_vector, zero_vector, 0x2F2020FF);
        }
        flags = 1;
        o = moby_damage_record((u8 *)beam->parent);
        if (o != 0 && o->infected != 0) {
            flags = 0x10000;
        }
        damage_info_fill(&hit, beam, flags, pvars->damage, pvars);
        hit.oclass = (u16)beam->oclass;
        if (refractor_is_deployed() != 0) {
            hero.body_moby->collision = 0;
        }
        hit_something = trace_003A9978(&pvars->unk_20, &pvars->pos, 0x10, (u8 *)beam->parent, &hit);
        ratchet = (u8 *)hero.body_moby;
        ratchet->collision = ratchet->pclass->collision;
        if (hit_something != 0 && coll_result->moby != 0) {
            hit_something = trace_003A9978(&pvars->unk_20, &pvars->pos, 0x12, (u8 *)beam->parent, 0);
        }
        if ((u8 *)beam->parent != 0) {
            o = moby_damage_record((u8 *)beam->parent);
            if (o != 0 && o->infected == 0) {
                damage_info_fill(&hit, beam, 0x10000, pvars->damage * 0.25f, pvars);
                hit.oclass = (u16)beam->oclass;
                trace_003A9978(&pvars->unk_20, &pvars->pos, 0x10, (u8 *)beam->parent, &hit);
            }
        }
        if (hit_something != 0) {
            e = (struct CollResult *)coll_result;
            if (fast_atan2(e->normal.z, vec_length_xy(&e->normal)) < 0.43633232f) {
                approach_float(&pos.z, e->pos.z, 0.5f);
            } else {
                pos = e->pos;
            }
        }
        pvars->pos = pos;
        pvars->pos.w = width_now;
        break;
    case 1:
        refractor_set_incoming_beam(beam, 0, 0, zero_vector, zero_vector, 0x2F2020FF);
        moby_remove((struct Moby *)beam);
        return;
    }
    pos = pvars->pos;
    pos.z -= pvars->pos.w * 0.5f;
    for (i = 1; i >= 0; i--) {
        c1 = 0x202080;
        c2 = 0x2040DD;
        if (pvars->push.w != 0.0f && level_current == 1) {
            c1 = 0x208020;
            c2 = 0x20DD40;
        }
        rand_direction(&dir, 0.20000002f, 0.26000002f);
        if (dir.z < 0.0f) {
            dir.z = -dir.z;
        }
        r = (s32)rand_range_signed(2.0f, 5.0f);
        particle = particle_spawn_sprite(&pos, &dir, 8, c1, r, 0x7F, 0x7F, rand_range(0.6f, 1.0f) * 210000.0f, 2100.0f, 0.00584f, 6);
        if (particle != 0) {
            particle->texture = *particle_type_textures[0xD4 / 4];
        }
        r = (s32)rand_range_signed(2.0f, 5.0f);
        particle = particle_spawn_sprite(&pos, &dir, 8, c2, r, 0x30, 0x30, rand_range(0.6f, 1.0f) * 210000.0f * 3.0f, 4200.0f, 0.00584f, 0);
        if (particle != 0) {
            particle->texture = *particle_type_textures[0xD4 / 4];
        }
    }
    draw_callback_add(mecha_beam_draw, beam);
}
/* localdecomp:end func_L01_003A9978 */

/* localdecomp:start func_L01_003AA018 */
#include "vu0.h"
/* Spawns a beam (class 0x1939) at position with velocity a, carrying the given damage. Returns
   the new moby, or 0. */
struct Moby *mecha_beam_spawn(struct Moby *parent, vu0_q *velocity, vu0_q *position, s32 variant, f32 damage) {
    extern struct Moby *moby_spawn(s32, s32);
    struct Moby *beam = moby_spawn(6457, 128);
    struct MechaBeamVars *pvars;
    f32 tenth;
    if (beam != 0) {
        beam->update_dist = 255;
        beam->draw_dist = 255;
        beam->in_view = 1;
        beam->state = 0;
        pvars = beam->pvar;
        tenth = 0.1f;
        beam->light = parent->light;
        *(vu0_q *)&beam->position = *position;
        *(vu0_q *)&pvars->push = *velocity;
        *(vu0_q *)&pvars->pos = *position;
        *(vu0_q *)&pvars->unk_20 = *position;
        pvars->pos.w = 1.0f;
        pvars->unk_20.w = tenth;
        beam->state_time = 0;
        *(s32 *)&beam->anim_speed = 0;
        pvars->push.w = (f32)variant;
        beam->parent = parent;
        pvars->damage = damage;
        beam->opacity = 128;
        qzero(&beam->rotation);
        beam->mode_flags |= 0x100;
    }
    return beam;
}
/* localdecomp:end func_L01_003AA018 */

/* localdecomp:start func_L01_003AA120 */
extern s32 mecha_beam_glow_texture;
extern s32 mecha_beam_texture;
extern u32 mecha_beam_red_outer_colour;
extern u32 mecha_beam_red_inner_colour;
__asm__(".extern D_L01_001DE398, 4");
__asm__(".extern D_L01_001DE39C, 4");
__asm__(".extern D_L01_001DE3A0, 4");
__asm__(".extern D_L01_001DE3A4, 4");
/* Draws a beam: two layered beam strips and glow billboards at its ends, red when its damage is
   above 3 and green otherwise. */
void mecha_beam_draw(struct Moby *beam) {
    extern void fx_beam(void *, void *, s32, s32, u32, u32, u32, u32, f32, f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 rand_angle(void);
    vu0_q a, b;
    struct MechaBeamVars2 *pvars = (struct MechaBeamVars2 *)beam->pvar;
    if (!pvars) return;
    beam->anim_speed += 0.04f;
    if (beam->anim_speed >= 4.0f) beam->anim_speed -= 4.0f;
    if (pvars->unk_30 > 3.0f) {
        u8 *r;
        u8 *s;
        f32 angle;
        f32 size0, size1, size2;
        a = *(vu0_q *)&pvars->unk_20;
        b = *(vu0_q *)&pvars->unk_10;
        fx_beam(&a, &b, mecha_beam_texture, 1, mecha_beam_red_outer_colour, mecha_beam_red_outer_colour, mecha_beam_red_outer_colour, mecha_beam_red_outer_colour, *(f32 *)&pvars->unk_10.w, 1.0f, beam->anim_speed);
        a = *(vu0_q *)&pvars->unk_20;
        b = *(vu0_q *)&pvars->unk_10;
        fx_beam(&a, &b, mecha_beam_texture, 1, mecha_beam_red_inner_colour, mecha_beam_red_inner_colour, mecha_beam_red_inner_colour, mecha_beam_red_inner_colour, pvars->unk_10.w * 0.5f, 1.0f, -beam->anim_speed);
        r = &pvars->unk_20;
        s = &pvars->unk_10;
        beam->rotation.x = angle_add(beam->rotation.x, 0.10471975803375244f);
        beam->rotation.y = angle_sub(beam->rotation.y, 0.10471975803375244f);
        fx_billboard(r, 0x31, 0x7F2020FF, 1, pvars->unk_10.w * 4.0f, 0.35f, beam->rotation.x);
        fx_billboard(r, 0x31, 0x7F2020FF, 1, pvars->unk_10.w * 4.0f, 0.35f, beam->rotation.y);
        angle = rand_angle();
        fx_billboard(r, mecha_beam_glow_texture, 0x5F2020FF, 1, pvars->unk_10.w, 0.35f, angle);
        size0 = pvars->unk_10.w * 1.5f;
        angle = rand_angle();
        fx_billboard(s, 0x39, 0xFF3020FF, 1, size0, 0.08f, angle);
        size1 = pvars->unk_10.w * 2.0f;
        angle = rand_angle();
        fx_billboard(s, 0x39, 0x4F3020FF, 1, size1, 0.08f, angle);
        size2 = pvars->unk_10.w * 2.5f;
        angle = rand_angle();
        fx_billboard(s, 0x31, 0x606040FF, 1, size2, 0.08f, angle);
    } else {
        u8 *r;
        u8 *s;
        f32 angle;
        f32 size0, size1, size2;
        a = *(vu0_q *)&pvars->unk_20;
        b = *(vu0_q *)&pvars->unk_10;
        fx_beam(&a, &b, mecha_beam_texture, 1, 0x5F20FF20, 0x5F20FF20, 0x5F20FF20, 0x5F20FF20, pvars->unk_10.w, 1.0f, beam->anim_speed);
        a = *(vu0_q *)&pvars->unk_20;
        b = *(vu0_q *)&pvars->unk_10;
        fx_beam(&a, &b, mecha_beam_texture, 1, 0x5F20FFFF, 0x5F20FFFF, 0x5F20FFFF, 0x5F20FFFF, pvars->unk_10.w * 0.5f, 1.0f, -beam->anim_speed);
        r = &pvars->unk_20;
        s = &pvars->unk_10;
        beam->rotation.x = angle_add(beam->rotation.x, 0.10471975803375244f);
        beam->rotation.y = angle_sub(beam->rotation.y, 0.10471975803375244f);
        fx_billboard(r, 0x31, 0x7F20FF20, 1, pvars->unk_10.w * 4.0f, 0.35f, beam->rotation.x);
        fx_billboard(r, 0x31, 0x7F20FF20, 1, pvars->unk_10.w * 4.0f, 0.35f, beam->rotation.y);
        angle = rand_angle();
        fx_billboard(r, mecha_beam_glow_texture, 0x5F20FF20, 1, pvars->unk_10.w, 0.35f, angle);
        size0 = pvars->unk_10.w * 1.5f;
        angle = rand_angle();
        fx_billboard(s, 0x39, 0xFF30FF20, 1, size0, 0.08f, angle);
        size1 = pvars->unk_10.w * 2.0f;
        angle = rand_angle();
        fx_billboard(s, 0x39, 0x4F30FF20, 1, size1, 0.08f, angle);
        size2 = pvars->unk_10.w * 2.5f;
        angle = rand_angle();
        fx_billboard(s, 0x31, 0x6060FF40, 1, size2, 0.08f, angle);
    }
}
/* localdecomp:end func_L01_003AA120 */

/* localdecomp:start func_L01_003AA618 */
extern u8 D_L01_001DE498[8];
__asm__(".extern D_L01_001DE498, 8");
extern u8 D_L01_001DE478[8];
__asm__(".extern D_L01_001DE478, 8");

/* Returns one of two constant tables and writes a value with it: for a1 = 0 the table at
   D_L01_001DE498 and 4, for a1 = 1 the table at D_L01_001DE478 and 28. Returns 0 otherwise. */
u8 *func_L01_003AA618(s32 a0, s32 a1, s32 *a2) {
    switch (a1) {
    case 0:
        *a2 = 4;
        return D_L01_001DE498;
    case 1:
        *a2 = 0x1C;
        return D_L01_001DE478;
    }
    return 0;
}
/* localdecomp:end func_L01_003AA618 */

/* localdecomp:start func_L01_003AA658 */
extern void rider_carrier_init(struct Moby *, struct RiderCarrierVars *);
extern s32 rig_update_body(struct Moby *, u8 *);
extern void rig_fire_muzzles(struct Moby *, u8 *);
extern void moby_set_substate(struct Moby *, s32);
extern s32 rider_carrier_start_condition(s32, struct RiderCarrierVars *);
extern void rider_carrier_attach_from_group(struct RiderCarrierAttachRecord *, CarrierGroupVars *);
extern void rider_carrier_next_waypoint(struct Moby *, struct RiderCarrierVars *);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 rider_carrier_move(struct Moby *, struct RiderCarrierVars *);
extern void rig_pulse_start(struct Moby *, u8 *);
extern s32 rig_request_group_item(struct Moby *, u8 *);
extern void rig_deploy_member(struct Moby *, u8 *, s32);
extern void rig_setup(struct Moby *, s32);
extern void rider_carrier_hover();
extern f32 angle_add(f32, f32);
extern void rig_update_lean_and_jets(struct Moby *, u8 *, void *);
extern void rig_pulse_update(struct Moby *, u8 *);
extern void rig_aim_joints(struct Moby *, u8 *);
extern void rider_carrier_place_rider(struct RiderCarrierAttachRecord *, CarrierRiderVars *);
extern struct WalkerRecord *moby_get_walker(u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ s32 unk_34;
} TyhrranoidSaucerUpdateConfig;

typedef struct {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ f32 unk_48;
} RiderCarrierVars2Unk64;



/* Update of a carrier that flies between cuboid waypoints with a rider moby on it: handles
   triggers, waits, attacks and path movement, applies the hover motion and keeps the rider in
   place. */
void rider_carrier_update(struct Moby *moby) {
    vu0_q saved[2];
    f32 dz, rx, ry;
    struct RiderCarrierVars2 *pvars = (struct RiderCarrierVars2 *)moby->pvar;
    CarrierWaypointTimers *waypoints = (CarrierWaypointTimers *)pvars;
    TyhrranoidSaucerUpdateConfig *config;
    struct WalkerRecord *walker;
    u8 *rotation;
    s32 move_result;
    if (moby->state == 0) { rider_carrier_init(moby, pvars); return; }
    if (rig_update_body(moby, (u8 *)pvars)) return;
    saved[0] = *(vu0_q *)&moby->position; saved[1] = *(vu0_q *)&moby->rotation;
    moby->position = pvars->unk_80;
    moby->rotation = pvars->unk_90;
    switch (moby->behavior) {
    case 0: case 4: break;
    case 1:
        if (moby_substate_entered(moby)) {
            moby_anim_blend(pvars->bsphere, ((struct RiderCarrierRecord *)pvars->settings)->unk_68, 0, 8);
            ((RiderCarrierVars2Unk64 *)pvars->bsphere)->unk_48 = 1.0f;
        }
        break;
    case 2:
        if (moby_substate_entered(moby)) {
            moby_anim_blend(pvars->bsphere, ((struct RiderCarrierRecord *)pvars->settings)->unk_6C, ((struct RiderCarrierRecord *)pvars->settings)->unk_78, 4);
            ((RiderCarrierVars2Unk64 *)pvars->bsphere)->unk_48 = ((struct RiderCarrierRecord *)pvars->settings)->unk_7C;
        }
        rig_fire_muzzles(moby, (u8 *)pvars); break;
    case 3:
        if (moby_substate_entered(moby)) {
            moby_anim_blend(pvars->bsphere, ((struct RiderCarrierRecord *)pvars->settings)->unk_70, 0, 8);
            ((RiderCarrierVars2Unk64 *)pvars->bsphere)->unk_48 = 1.0f;
            if (((struct RiderCarrierRecord *)pvars->settings)->unk_74 >= 0) moby_play_sound(((struct RiderCarrierRecord *)pvars->settings)->unk_74, 0, pvars->bsphere);
        }
        if ((((u8 *)pvars->bsphere))[0x60] & 2) {
            moby_set_substate(moby, 1);
            moby_anim_blend(pvars->bsphere, ((struct RiderCarrierRecord *)pvars->settings)->unk_68, 0, 0);
        }
        break;
    }
    switch (moby->state) {
    case 1:
        if (!rider_carrier_start_condition((s32)moby, pvars)) return;
        rider_carrier_attach_from_group(moby, (CarrierGroupVars *)pvars);
        moby_set_state((TyhrranoidSaucerUpdateView *)moby, 1, 1);
        pvars->x_d0_c = -1;
        rider_carrier_next_waypoint(moby, (u8 *)pvars);
        break;
    case 2:
        if (rider_carrier_start_condition((s32)moby, pvars) && timer_tick((s32 *)&pvars->timer)) {
            pvars->x_d0_c = -1;
            rider_carrier_next_waypoint(moby, (u8 *)pvars);
            pvars->unk_D18 = 0;
        }
        break;
    case 3:
        /*SND3*/if (((struct RiderCarrierRecord *)pvars->settings)->unk_64 >= 0 && !sound_slot_active_for_moby(pvars->bsphere, pvars->unk_D1C)) {
            pvars->unk_D1C = ((s32 (*)(s32, s32, void *))moby_play_sound)(((struct RiderCarrierRecord *)pvars->settings)->unk_64, 4, pvars->bsphere);
        }
        move_result = rider_carrier_move(moby, (u8 *)pvars);
        if (move_result && waypoints->unk_C90[waypoints->unk_D0C] == -1) {
            /*C3A*/if (waypoints->unk_CB0[waypoints->unk_D0C] <= 0) {
                rider_carrier_next_waypoint(moby, (u8 *)pvars);
            } else {
                moby_set_state((TyhrranoidSaucerUpdateView *)moby, 4, -1);
                pvars->timer = waypoints->unk_CB0[waypoints->unk_D0C];
            }/*C3B*/
        } else if (move_result == 2) {
            config = pvars->settings;
            rig_pulse_start(moby, (u8 *)pvars);
            moby_set_state((TyhrranoidSaucerUpdateView *)moby, 4, -1);
            pvars->timer = waypoints->unk_CB0[waypoints->unk_D0C];
            pvars->unk_CF8 = pvars->unk_6C % config->unk_34;
        }
        break;
    case 4:
        /*SND4*/if (((struct RiderCarrierRecord *)pvars->settings)->unk_64 >= 0 && !sound_slot_active_for_moby(pvars->bsphere, pvars->unk_D1C)) {
            pvars->unk_D1C = ((s32 (*)(s32, s32, void *))moby_play_sound)(((struct RiderCarrierRecord *)pvars->settings)->unk_64, 4, pvars->bsphere);
        }
        /*C4A*/if (timer_tick((s32 *)&pvars->timer)) {
            s32 n;
            if (waypoints->unk_C90[waypoints->unk_D0C] != -1 && (n = rig_request_group_item(moby, (u8 *)pvars))) {
                rig_deploy_member(moby, (u8 *)pvars, n);
                if (rig_request_group_item(moby, (u8 *)pvars)) pvars->timer = waypoints->unk_CC0[waypoints->unk_D0C];
                else pvars->timer = waypoints->unk_CD0[waypoints->unk_D0C];
            } else rider_carrier_next_waypoint(moby, (u8 *)pvars);
        }/*C4B*/
        break;
    case 5:
        /*SND5*/if (((struct RiderCarrierRecord *)pvars->settings)->unk_64 >= 0 && !sound_slot_active_for_moby(pvars->bsphere, pvars->unk_D1C)) {
            pvars->unk_D1C = ((s32 (*)(s32, s32, void *))moby_play_sound)(((struct RiderCarrierRecord *)pvars->settings)->unk_64, 4, pvars->bsphere);
        }
        /*C5A*/if (rider_carrier_move(moby, (u8 *)pvars) && pvars->unk_C5C) { rig_setup(moby, 1); return; }/*C5B*/
        break;
    case 6: break;
    }
    pvars->unk_80 = moby->position;
    rotation = &moby->rotation;
    *(vu0_q *)&pvars->unk_90 = *(vu0_q *)rotation;
    rider_carrier_hover(moby, pvars, &dz, &rx, &ry);
    moby->position.z += dz;
    moby->rotation.x = angle_add(moby->rotation.x, rx);
    moby->rotation.y = angle_add(moby->rotation.y, ry);
    mat3_from_euler_vu0(moby->matrix, rotation);
    rig_update_lean_and_jets(moby, (u8 *)pvars, saved);
    rig_pulse_update(moby, (u8 *)pvars);
    rig_aim_joints(moby, (u8 *)pvars);
    if (pvars->bsphere) {
        if (moby->state != 1) rider_carrier_place_rider(moby, (CarrierRiderVars *)pvars);
        walker = moby_get_walker(pvars->bsphere);
        __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvsub.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0"
          : "=m"(*(GatlingVec4 *)&walker->velocity)
          : "m"(*(GatlingVec4 *)&moby->position), "m"(*(GatlingVec4 *)&saved[0]) : "vf1", "vf2");
    }
}
/* localdecomp:end func_L01_003AA658 */

/* localdecomp:start func_L01_003AABB0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 point;
    /* 0x04 */ u8 pad[0x3C];
} CarrierRiderPoint;
typedef struct {
    s32 health;
    u8 pad4[12];
    s32 count;
    CarrierRiderPoint *items;
    u8 pad18[0x50];
    s32 mode;
} CarrierRiderConfig;
typedef CarrierRiderConfig *(*Get_003AABB0)(void);

typedef struct {
    /* 0x000 */ u8 pad_00[0x64];
    /* 0x064 */ u8 *unk_64;
    /* 0x068 */ void *unk_68;
    /* 0x06C */ u8 pad_6C[0xBDC];
    /* 0xC48 */ void *unk_C48;
} TyhrranoidSaucerUpdatePvars;

typedef struct {
    /* 0x000 */ u8 pad_00[0xD90];
    /* 0xD90 */ vu0_q unk_D90;
} TyhrranoidSaucerUpdatePvarsView;


/* Takes a moby on as the carrier's rider: loads the rider configuration for its class, sets its
   health, visibility and state, and computes the average offset of its listed points. */
void rider_carrier_attach(struct RiderCarrierAttachRecord *carrier, CarrierGroupVars *pvars, struct Moby *rider)
{
    extern Get_003AABB0 *class_vtable_get(s32, s32, s32);
    extern void moby_set_state(TyhrranoidSaucerUpdateView *, int, int);
    extern void rider_carrier_place_rider(struct RiderCarrierAttachRecord *, CarrierRiderVars *);
    extern void moby_joint_point_local(u8 *, s32, GatlingVec4 *);
    extern void vec_scale(void *, void *, f32);
    extern void moby_anim_cut(u8 *, s32, s32);
    extern void moby_update_bounds(void *);
    GatlingVec4 v;
    Get_003AABB0 *table;
    CarrierRiderConfig *config;
    struct RiderCarrierAttachVars *rider_pvars;
    struct MobyClass *rider_class;
    CarrierRiderPoint *item;
    s32 i;
    u16 health;
    table = class_vtable_get(rider->oclass, 3, 8);
    ((TyhrranoidSaucerUpdatePvars *)pvars)->unk_64 = rider;
    ((TyhrranoidSaucerUpdatePvars *)pvars)->unk_C48 = table;
    config = (*table)();
    ((TyhrranoidSaucerUpdatePvars *)pvars)->unk_68 = config;
    rider_class = (struct MobyClass *)rider->pclass;
    rider_pvars = rider->pvar;
    rider->mode_flags &= 0xFFBC;
    rider->mode_flags |= rider_class->mode_flags & 0x1000;
    rider->collision = rider_class->collision;
    if (carrier->unk_34 & 0x80)
        rider->mode_flags |= 0x80;
    else
        rider->mode_flags &= 0xFF7F;
    rider->pclass->kind = 5;
    rider->update_dist = carrier->update_dist;
    rider->draw_dist = carrier->draw_dist;
    rider->in_view = 1;
    moby_set_state((TyhrranoidSaucerUpdateView *)rider, 2, -1);
    rider_pvars->health2 = config->health;
    health = config->health;
    rider_pvars->unk_3E = 1;
    rider_pvars->unk_E6 = 1;
    rider_pvars->unk_E7 = 1;
    rider_pvars->unk_39 = 0;
    rider_pvars->unk_64 = 0;
    rider_pvars->unk_3F = 0;
    rider_pvars->unk_8A = 0;
    rider_pvars->unk_A8 = 0;
    rider_pvars->unk_80 = 255;
    rider_pvars->unk_B8 = 255;
    rider_pvars->unk_81 = 255;
    rider_pvars->unk_38 = 2;
    rider_pvars->unk_40 = -0.1f;
    rider_pvars->unk_58 = 30;
    rider_pvars->unk_5A = 120;
    rider_pvars->health = health;
    rider_carrier_place_rider(carrier, (CarrierRiderVars *)pvars);
    qzero(&pvars->unk_D90);
    item = config->items;
    for (i = 0; i < config->count; i++, item++) {
        moby_joint_point_local(((TyhrranoidSaucerUpdatePvars *)pvars)->unk_64, item->point, &v);
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(*(GatlingVec4 *)&((TyhrranoidSaucerUpdatePvarsView *)pvars)->unk_D90) : "m"(*(GatlingVec4 *)&((TyhrranoidSaucerUpdatePvarsView *)pvars)->unk_D90), "m"(v) : "vf1", "vf2");
    }
    vec_scale(&pvars->unk_D90, &pvars->unk_D90, 1.0f / config->count);
    moby_anim_cut(((TyhrranoidSaucerUpdatePvars *)pvars)->unk_64, config->mode, 0);
    moby_update_bounds(rider);
}
/* localdecomp:end func_L01_003AABB0 */

/* localdecomp:start func_L01_003AADB8 */
extern void rider_carrier_attach(struct RiderCarrierAttachRecord *a0, CarrierGroupVars *a1, struct Moby *a2);

/* Finds the first member in state 1 of the carrier's moby group and attaches it as the rider. */
void rider_carrier_attach_from_group(struct RiderCarrierAttachRecord *carrier, CarrierGroupVars *pvars) {
    u16 *entry;
    struct Moby *member;

    for (entry = moby_groups_veldin[pvars->group];
         (pvars->group & 0xFF) != 0xFF && pvars->group <= moby_group_total_veldin && entry != 0 &&
         ((s16)entry[-1] >= 0 || entry == moby_groups_veldin[pvars->group]);
         entry++) {
        member = moby_array_veldin + ((*entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        if (member->state == 1) {
            rider_carrier_attach(carrier, pvars, member);
            break;
        }
    }
}
/* localdecomp:end func_L01_003AADB8 */

/* localdecomp:start func_L01_003AAE80 */
#include "vu0.h"
extern f32 rider_carrier_hover_height_003AAE80,rider_carrier_turn_speed;
extern s32 rider_carrier_start_delay;

typedef struct {
    /* 0x000 */ u8 pad_00[0xC70];
    /* 0xC70 */ s32 unk_C70;
} TyhrranoidSaucerUpdatePvarsView2;

__asm__(".extern D_L01_001DE3A8_003AAE80, 4");
__asm__(".extern D_L01_001DE3D4, 4");
__asm__(".extern D_L01_001DE43C, 4");
/* Initializes the carrier: faces it along its first path, seeds the hover phases, then parks it,
   attaches a rider or starts it waiting according to the level settings. */
void rider_carrier_init(struct Moby *moby, struct RiderCarrierVars *pvars) {
 extern void spline_measure_segments(s32,s32);
 extern f32 vec_length_xy(void *);
 extern f32 fast_atan2(f32,f32);
 extern void mat3_from_euler_vu0(void *,void *);
 extern void rider_carrier_set_base_pose(struct RiderCarrierVars *,Vec4,Vec4);
 extern f32 rand_range(f32,f32);
 extern SaucerHandlerVtable *class_vtable_get_kind0(s32,s32);
 extern void rider_carrier_attach_from_group(struct RiderCarrierAttachRecord *,CarrierGroupVars *);
 extern void moby_set_state(TyhrranoidSaucerUpdateView *,int,int);
 Vec4 pos,rot;
 SaucerHandlerVtable *table;
 s32 changed=0,i;
 if(pvars->unk_50==0 || abs_asm(pvars->unk_50)==2) {
  s32 *ids=&pvars->path, *states=(s32 *)&pvars->unk_C74[12];
  for(i=0;i<4;i++) {
   if(states[i]!=-1) {
    spline_measure_segments(ids[i],0);
    changed=1;
   }
  }
  spline_measure_segments(pvars->spline_index,0);
 }
 moby->update_dist=255;
 if(moby->draw_dist<128) moby->draw_dist=128;
 if(pvars->spline_index!=-1 && !changed) {
  u8 *rotation=&moby->rotation;
  {
   u8 *target=map_path_table[pvars->spline_index];
   vec_sub_ba(&pos, (Vec4 *)(target+0x10), &moby->position);
  }
  qzero(rotation);
  moby->rotation.y=-fast_atan2(vec_length_xy(&pos),pos.v[2]);
  moby->rotation.z=fast_atan2(pos.v[0],pos.v[1]);
  mat3_from_euler_vu0(moby->matrix,rotation);
 }
 pos=*(Vec4 *)&moby->position;
 rot=*(Vec4 *)&moby->rotation;
 rider_carrier_set_base_pose(pvars,pos,rot);
 { f32 amplitude=rider_carrier_hover_height_003AAE80;
 pvars->unk_D20=0;
 pvars->unk_D1C=-1;
 pvars->x_d0_c=-1;
 pvars->unk_D00=rand_range(-amplitude,amplitude); }
 pvars->unk_D04=rand_range(0.0f,3.141592741f);
 { f32 phase=rand_range(0.0f,3.141592741f);
 f32 speed=rider_carrier_turn_speed*0.020000001415610313f;
 f32 scale;
 qzero(&pvars->goal);
 scale=pvars->scale;
 pvars->phase=phase;
 pvars->distance=speed*scale;
 pvars->unk_C44=1.0f;
 pvars->scale2=pvars->scale;
 pvars->pulse_state=0;
 pvars->unk_CFC=0.0f;
 pvars->unk_C60=0;
 pvars->unk_CEC=-1;
 pvars->owner=0;
 pvars->settings=0;
 pvars->unk_C48=0; }
 if(pvars->unk_50>0) {
  s32 i;
  table=class_vtable_get_kind0(6625,108);
  pvars->unk_50=-pvars->unk_50;
  for(i=0;i<4;i++) {
   if(((s32 *)&pvars->unk_C74[12])[i]!=-1) break;
  }
  if(i<4) {
   struct Moby *target=(struct Moby *)map_path_table[((TyhrranoidSaucerUpdatePvarsView2 *)((u8 *)pvars+(i<<2)))->unk_C70];
   pvars->start_position=target->position;
   vec_sub_ab(&pos, (Vec4 *)((u8 *)target+0x20), (Vec4 *)((u8 *)target+0x10));
   qzero(&pvars->unk_D40);
   pvars->unk_D40.y=-fast_atan2(vec_length_xy(&pos),pos.v[2]);
   pvars->unk_D40.z=fast_atan2(pos.v[0],pos.v[1]);
  } else {
   pvars->start_position=moby->position;
   pvars->unk_D40=moby->rotation;
  }
  pvars->unk_5E=6;
  pvars->unk_5F=4;
  table->unk_00(moby);
 } else if(pvars->unk_D2E) {
  rider_carrier_attach_from_group(moby,(CarrierGroupVars *)pvars);
  pvars->timer=rider_carrier_start_delay;
  pvars->unk_C44=0.0f;
  moby_set_state((TyhrranoidSaucerUpdateView *)moby,2,1);
 } else {
  moby_set_state((TyhrranoidSaucerUpdateView *)moby,1,0);
 }
}
/* localdecomp:end func_L01_003AAE80 */

/* localdecomp:start func_L01_003AB208 */


typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 pad_20[0xD0];
    /* 0xF0 */ vu0_q unk_F0;
} CarrierRiderVarsUnk64;


/* Copies the carrier's position and rotation to its rider and rebuilds the rider's basis. */
void rider_carrier_place_rider(struct RiderCarrierAttachRecord *carrier, CarrierRiderVars *pvars) {
    ((CarrierRiderVarsUnk64 *)pvars->unk_64)->unk_10 = *(vu0_q *)&carrier->unk_10;
    ((CarrierRiderVarsUnk64 *)pvars->unk_64)->unk_F0 = *(vu0_q *)&carrier->unk_F0;
    mat3_from_euler_vu0(pvars->unk_64 + 192, &carrier->unk_F0);
}
/* localdecomp:end func_L01_003AB208 */

/* localdecomp:start func_L01_003AB248 */

extern void sound_stop(int);
extern void joint_layer_reset(TyhrranoidSaucerUpdateView *, void *);

/* Lets go of the rider: stops the carrier's sound, detaches the effects placed on the rider,
   then either sets it to state 1 (when flag is set) or state 3, and clears the carrier's rider
   fields. */
void rider_carrier_release_rider(int unused, S_3A9AC0o *pvars, int flag) {
    CarrierRiderJointConfig *config = pvars->d;
    S_3A9AC0a *a;
    S_3A9AC0b *b;
    S_3A9AC0c *c;
    int i, j;
    int sound = pvars->unk_D1C;

    if (sound != -1) {
        struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + sound * 128);
        if (e->owner == pvars->m && e->state != 0) {
            sound_stop(sound);
        }
    }
    pvars->unk_D1C = -1;
    joint_layer_reset(pvars->m, pvars->unk_BA0);
    if (config->unk_08 != 0) {
        a = config->unk_0C;
        for (i = 0; i < config->unk_08; i++) {
            joint_layer_reset(pvars->m, (u8 *)pvars + (a->unk_04 * 128 + 160));
            a++;
        }
    }
    if (config->unk_34 != 0) {
        c = config->unk_38;
        for (j = 0; j < config->unk_34; j++) {
            if (c->n != 0) {
                b = c->p;
                for (i = 0; i < c->n; i++) {
                    joint_layer_reset(pvars->m, (u8 *)pvars + (b->unk_04 * 128 + 160));
                    b++;
                }
            }
            c++;
        }
    }
    pvars->m->unk_34 |= 0x41;
    pvars->m->unk_34 &= 0xEFFF;
    pvars->m->unk_98 = 0;
    moby_sounds_stop(pvars->m, 1);
    if (flag) {
        moby_set_state(pvars->m, 1, -1);
        pvars->m->unk_34 |= 2;
    } else {
        pvars->m->unk_30 = 255;
        moby_set_state(pvars->m, 3, -1);
    }
    pvars->d = 0;
    pvars->m = 0;
    pvars->unk_C48 = 0;
}
/* localdecomp:end func_L01_003AB248 */

/* localdecomp:start func_L01_003AB448 */

/* Stores the carrier's base position and rotation in its private data. */
void rider_carrier_set_base_pose(struct RiderCarrierVars *pvars, Vec4 position, Vec4 rotation) {
    *(Vec4 *)&pvars->unk_80 = position;
    *(Vec4 *)&pvars->unk_90 = rotation;
}
/* localdecomp:end func_L01_003AB448 */

/* localdecomp:start func_L01_003AB470 */
extern u8 hero_position[];

/* Returns 1 if any of the carrier's start conditions holds: hero in a set cuboid or shape group,
   a moby group down to a given count, a forced flag, a watched moby gone or dead, or a second
   group empty. */
s32 rider_carrier_start_condition(s32 moby, struct RiderCarrierVars *pvars) {
    struct Moby *watched;
    struct DamageRecord *health;

    if (pvars->cuboid_index != -1 && point_in_cuboid(hero_position, pvars->cuboid_index, 0) != 0) {
        return 1;
    }
    if (pvars->zone_C24 != -1 && point_in_shape_group(hero_position, pvars->zone_C24) != 0) {
        return 1;
    }
    if (pvars->group_D28 != -1 && moby_group_count(pvars->group_D28, -1, 0) <= pvars->unk_D2C) {
        return 1;
    }
    if (pvars->unk_D24 != 0) {
        return 1;
    }
    if (pvars->moby_index != -1) {
        watched = moby_array_veldin + (pvars->moby_index << 8);
        if (watched == 0 || watched->state == 254) {
            return 1;
        }
        if (watched->state == 253) {
            return 1;
        }
        health = moby_damage_record(watched);
        if (health != 0 && health->health <= 0.0f) {
            return 1;
        }
    }
    if (pvars->group_C2C != -1 && moby_group_count(pvars->group_C2C, -1, 1) == 0) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003AB470 */

/* localdecomp:start func_L01_003AB598 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ f32 unk_18;
} O_003AB598;
/*
 * If the moby's pvar half-word is 2 or more, copies it into out->w0; if pvar byte +0x44 is
 * nonzero, stores it as a float in out->f18.
 */
void func_L01_003AB598(struct Moby *moby, O_003AB598 *out) {
    struct ClassL01_003ab598Vars *pvars = moby->pvar;
    if (pvars->unk_34 >= 2) {
        out->unk_00 = pvars->unk_34;
    }
    if (pvars->unk_44 != 0) {
        out->unk_18 = (f32)pvars->unk_44;
    }
}
/* localdecomp:end func_L01_003AB598 */

/* localdecomp:start func_L01_003AB5D0 */
extern f32 rider_carrier_hover_ramp_step __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE440, 4");
extern f32 rider_carrier_hover_rate __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3AC, 4");
extern f32 rider_carrier_hover_height __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3A8, 4");
extern f32 rider_carrier_tilt_angle __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3B8, 4");
extern f32 rider_carrier_tilt_rate_first __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3BC, 4");
extern f32 rider_carrier_tilt_rate_second __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3C0, 4");
extern f32 rider_carrier_sway_phase __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3B0, 4");
extern f32 rider_carrier_sway_angle __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3B4, 4");
/* Computes the carrier's hover motion for this frame: a height offset and two tilt angles from
   three advancing phases, scaled by a strength that ramps up to 1 outside state 2. */
void rider_carrier_hover(struct Moby *moby, CarrierHoverState *pvars, f32 *height_offset, f32 *tilt_x, f32 *tilt_y) {
    extern f32 angle_add(f32, f32);
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    f32 degrees_to_radians;
    f32 seconds_per_frame;
    if (moby->state == 2) {
        *height_offset = 0;
        *tilt_x = 0;
        *tilt_y = 0;
    } else if (pvars->strength < 1.0f) {
        pvars->strength += rider_carrier_hover_ramp_step;
        if (pvars->strength > 1.0f)
            pvars->strength = 1.0f;
    }
    degrees_to_radians = 0.01745329238474369f;
    seconds_per_frame = 0.020000001415610313f;
    pvars->a = angle_add(pvars->a, rider_carrier_hover_rate * degrees_to_radians * seconds_per_frame);
    *height_offset = fast_sin(pvars->a) * rider_carrier_hover_height * pvars->strength;
    { f32 sb = fast_sin(pvars->b);
      f32 sc = fast_sin(pvars->c);
      *tilt_x = rider_carrier_tilt_angle * sb * sc * 1.5f * pvars->strength; }
    { f32 sb = fast_sin(pvars->b);
      f32 cc = fast_cos(pvars->c);
      *tilt_y = rider_carrier_tilt_angle * sb * cc * pvars->strength; }
    pvars->b = angle_add(pvars->b, rider_carrier_tilt_rate_first * degrees_to_radians * seconds_per_frame);
    pvars->c = angle_add(pvars->c, rider_carrier_tilt_rate_second * degrees_to_radians * seconds_per_frame);
    *tilt_y += fast_sin(pvars->a + rider_carrier_sway_phase) * rider_carrier_sway_angle * pvars->strength;
}
/* localdecomp:end func_L01_003AB5D0 */

/* localdecomp:start func_L01_003AB790 */
extern struct CheckpointLiveRecord checkpoint_live_record;
typedef struct {
    /* 0x000 */ u8 pad[0xC70];
    /* 0xC70 */ s32 path[4];
    /* 0xC80 */ s32 ids[4];
} CarrierWaypointList;
extern u8 level_progress_flags_copy[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3C4,4");
extern f32 rider_carrier_path_snap_distance __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 distance;
} TyhrranoidSaucerUpdatePath;

/* Advances the carrier to its next waypoint and sets up the path to it. With none left it heads
   out on its exit path or, without one, counts itself as killed in the save data and enters
   state 5. */
void rider_carrier_next_waypoint(struct Moby *moby, struct RiderCarrierVars *pvars) {
    extern void rig_pulse_stop(struct Moby *,u8 *);
    extern void moby_set_state(TyhrranoidSaucerUpdateView *,int,int);
    extern f32 vec_distance(void *,void *);
    extern void vec_set_length(u8 *,GatlingVec4 *,f32);
    GatlingVec4 tmp, tmp2;
    s32 waypoint, no_more_waypoints;
    struct RiderCarrierNextWaypointPath *path; u8 *cuboid;
    f32 distance;
    rig_pulse_stop(moby,(u8 *)pvars);
    waypoint=pvars->x_d0_c+1;
    while(waypoint<4 && ((CarrierWaypointList *)pvars)->ids[waypoint]==-1) waypoint++;
    no_more_waypoints=waypoint==4;
    if(no_more_waypoints) {
        if(pvars->spline_index==-1) {
            if(pvars->unk_C5C && !(moby->bolt_source&0x80)) {
            u16 h=moby->uid;
            if(h&1) {
                u8 *q=&moby_kill_counts[((s16)h>>1)+(level_current<<10)];
                if(((*q>>4)&7)!=7) *q+=16;
            } else {
                u8 *q=&moby_kill_counts[((s16)h>>1)+(level_current<<10)];
                if((*q&7)!=7) *q+=1;
            }
            checkpoint_live_record.arr[((s16)moby->uid)]=moby->mission+2;
            if(moby->mission==255 || (!(*(u8 *)((s32)(u8)moby->mission+(s32)level_progress_flags_copy)&0x80) && (progress_flags[(u8)moby->mission+(level_current<<4)]&0x80)))
                checkpoint_saved_record.arr[((s16)moby->uid)]=moby->mission+2;
            }
            moby_set_state((TyhrranoidSaucerUpdateView *)moby,5,-1);
            return;
        }
        if(!pvars->unk_C54 && pvars->unk_C5C && !(moby->bolt_source&0x80)) {
            u16 h=moby->uid;
            if(h&1) {
                u8 *q=&moby_kill_counts[((s16)h>>1)+(level_current<<10)];
                if(((*q>>4)&7)!=7) *q+=16;
            } else {
                u8 *q=&moby_kill_counts[((s16)h>>1)+(level_current<<10)];
                if((*q&7)!=7) *q+=1;
            }
            checkpoint_live_record.arr[((s16)moby->uid)]=moby->mission+2;
            if(moby->mission==255 || (!(*(u8 *)((s32)(u8)moby->mission+(s32)level_progress_flags_copy)&0x80) && (progress_flags[(u8)moby->mission+(level_current<<4)]&0x80)))
                checkpoint_saved_record.arr[((s16)moby->uid)]=moby->mission+2;
        }
        pvars->path_index=pvars->spline_index;
        pvars->scale2=pvars->unk_C68;
    } else {
        pvars->x_d0_c=waypoint;
        pvars->path_index=((CarrierWaypointList *)pvars)->path[waypoint];
        pvars->scale2=pvars->scale;
    }
    path=(struct RiderCarrierNextWaypointPath *)map_path_table[pvars->path_index];
    if(vec_distance(&moby->position,(u8 *)path+0x10)<rider_carrier_path_snap_distance) {
        *(s32 *)&pvars->seg=0;
        pvars->unk_D60=path->unk_10;
        distance=-1.0f;
    } else {
        pvars->seg=-1.0f;
        pvars->unk_D60=moby->position;
        distance=vec_distance(&moby->position,(u8 *)path+0x10);
    }
    pvars->unk_D60.w=distance;
    if(no_more_waypoints) {
        moby_set_state((TyhrranoidSaucerUpdateView *)moby,5,-1);
        if(pvars->unk_C54) {
            distance=vec_distance((u8 *)path+0x10,(u8 *)path+(*(s32 *)path<<4));
            ((TyhrranoidSaucerUpdatePath *)((u8 *)path+((*(s32 *)path-1)<<4)))->distance=distance;
            pvars->unk_D70=path->unk_10;
            pvars->unk_D70.w=path->unk_10.w;
            pvars->unk_D80=path->unk_20;
            pvars->unk_D80.w=path->unk_20.w;
        } else {
            u8 *last=(u8 *)((*(s32 *)path<<4)+(s32)path);
            vec_sub_ba(&tmp,last,last-16);
            vec_set_length((u8 *)&tmp,&tmp,0.1f);
            ((TyhrranoidSaucerUpdatePath *)((u8 *)path+((*(s32 *)path-1)<<4)))->distance=0.1f;
            {
                vu0_q qb, qa;
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(tmp));
                vec_copy(&tmp2,&tmp);
                last=(u8 *)((*(s32 *)path<<4)+(s32)path);
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)last));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
                __asm__("sqc2 %1, %0" : "=m"(pvars->unk_D70) : "j"(qa));
            }
            pvars->unk_D70.w=0.1f;
            __asm__ __volatile__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "=m"(pvars->unk_D80) : "m"(pvars->unk_D70),"m"(tmp2) : "vf1","vf2");
            pvars->unk_D80.w=0.1f;
        }
    } else {
        moby_set_state((TyhrranoidSaucerUpdateView *)moby,3,-1);
        cuboid=level_cuboids_l01+(((CarrierWaypointList *)pvars)->ids[waypoint]<<7);
        *(vu0_q *)&pvars->unk_D70=*(vu0_q *)&((Cuboid *)cuboid)->position;
        distance=vec_distance(cuboid+0x30,(u8 *)path+(*(s32 *)path<<4));
        ((TyhrranoidSaucerUpdatePath *)((u8 *)path+((*(s32 *)path-1)<<4)))->distance=distance;
        vec_set_length((u8 *)pvars+0xD80,(GatlingVec4 *)cuboid,10.0f);
        vec_add_ba((u8 *)pvars+0xD80,(u8 *)pvars+0xD80,cuboid+0x30);
        pvars->unk_D70.w=vec_distance((u8 *)pvars+0xD80,cuboid+0x30);
        pvars->unk_D80.w=5.0f;
    }
}
/* localdecomp:end func_L01_003AB790 */

/* localdecomp:start func_L01_003ABD10 */
/* Returns value unchanged for a looping carrier in state 5; otherwise returns it as filtered by
   `level_spline_length_get` for the current path and position. */
f32 rider_carrier_path_speed(struct Moby *moby, struct RiderCarrierVars *pvars, f32 value) {
    extern f32 level_spline_length_get(s32, s32, f32, f32, f32);
    if (moby->state == 5 && pvars->unk_C54 != 0) return value;
    return level_spline_length_get(pvars->path_index, 1, pvars->unk_D60.w, pvars->seg, value);
}
/* localdecomp:end func_L01_003ABD10 */

/* localdecomp:start func_L01_003ABD60 */
/* Moves a path position (segment index plus fraction) forward by distance, using each segment's
   length, and writes the segment it lands in to index. Negative positions are on the lead-in
   segment before the first point. Returns the new position. */
f32 spline_l01_advance(struct RiderCarrierVars *pvars, CarrierPath *path, s32 *index, f32 position, f32 distance) {
    f32 step;
    f32 ratio;
    f32 remaining = 1.0f;
    while (0.0f < remaining) {
        if (position < 0.0f) {
            *index = -1;
            step = (distance / pvars->unk_D60.w) * remaining;
            if (position + step >= 0.0f) {
                *index = 0;
                ratio = (0.0f - position) / step;
                remaining -= ratio * remaining;
                position = 0.0f;
            } else {
                position += step;
                remaining = 0.0f;
            }
        } else {
            s32 seg = (s32)position;
            f32 offset;
            *index = seg;
            step = (distance / path->pts[seg].v[3]) * remaining;
            offset = position + step - (f32)seg;
            if (offset >= 1.0f && seg < path->count - 1) {
                ratio = (step - (offset - 1.0f)) / step;
                position += step * ratio;
                remaining -= ratio * remaining;
                *index = (s32)position;
            } else {
                position += step;
                remaining = 0.0f;
            }
        }
    }
    return position;
}
/* localdecomp:end func_L01_003ABD60 */

/* localdecomp:start func_L01_003ABE88 */
/* Copies a 16-byte vector. */
static __inline__ void copy_003ABE88(Vec4 *dst, Vec4 *src) {
    *(vu0_q *)dst = *(vu0_q *)src;
}
/* Interpolates a point at fraction t of path segment index into out, using the carrier's own
   points for the lead-in before the path and the extension after it. */
void rider_carrier_path_point(struct RiderCarrierVars *pvars, CarrierPathPoints *path, s32 index, void *out, f32 t) {
    extern void vec3_lerp(void *, void *, void *, f32);
    Vec4 a;
    Vec4 b;
    s32 n = path->count;
    if (index >= n) {
        copy_003ABE88(&a, &pvars->unk_D70);
        copy_003ABE88(&b, &pvars->unk_D80);
    } else if (index == n - 2) {
        copy_003ABE88(&a, &(((CarrierPathPoints *)((index << 4) + (s32)path))->a[0]));
        copy_003ABE88(&b, &(((CarrierPathPoints *)((index << 4) + (s32)path))->b[0]));
    } else if (index == n - 1) {
        b = *(Vec4 *)&pvars->unk_D70;
        a = ((CarrierPathPoints *)((index << 4) + (s32)path))->a[0];
    } else {
        if (index < 0) {
            a = *(Vec4 *)&pvars->unk_D60;
        } else {
            a = ((CarrierPathPoints *)((index << 4) + (s32)path))->a[0];
        }
        b = ((CarrierPathPoints *)((index << 4) + (s32)path))->b[0];
    }
    vec3_lerp(out, &a, &b, t);
}
/* localdecomp:end func_L01_003ABE88 */

/* localdecomp:start func_L01_003ABF48 */
#include "vu0.h"
extern f32 rider_carrier_lean_step_limit;
__asm__(".extern D_L01_001DE418, 4");
extern f32 rider_carrier_lean_roll_gain;
__asm__(".extern D_L01_001DE41C, 4");
extern f32 rider_carrier_lean_pitch_gain;
__asm__(".extern D_L01_001DE420, 4");
extern f32 vec_length(GatlingVec4 *);
extern f32 vec3_dot(GatlingVec4 *, u8 *);

/* Turns the moby's movement since the previous position (clamped in length) into two lean angles
   by projecting it on its axes. */
void rider_carrier_lean_from_motion(u8 *obj, s32 unused, GatlingVec4 *previous_position, f32 *roll, f32 *pitch) {
    GatlingVec4 q = *previous_position;
    GatlingVec4 v;
    f32 t;

    vec_sub_ab(&v, obj + 0x10, &q);
    t = vec_length(&v);
    if (rider_carrier_lean_step_limit < t) {
        vec_set_length((u8 *)&v, &v, rider_carrier_lean_step_limit);
    }
    *roll = vec3_dot(&v, obj + 0xD0) * rider_carrier_lean_roll_gain;
    *pitch = vec3_dot(&v, obj + 0xC0) * rider_carrier_lean_pitch_gain;
}
/* localdecomp:end func_L01_003ABF48 */

/* localdecomp:start func_L01_003AC000 */
#include "vu0.h"
__asm__(".extern D_L01_001DE3C4, 4");
__asm__(".extern D_L01_001DE3C8, 4");
extern f32 rider_carrier_max_speed;
__asm__(".extern D_L01_001DE3D0, 4");
extern f32 rider_carrier_alignment_gain;
__asm__(".extern D_L01_001DE3D4, 4");
extern f32 rider_carrier_turn_speed;
__asm__(".extern D_L01_001DE3D8, 4");
extern f32 rider_carrier_max_accel;
__asm__(".extern D_L01_001DE3DC, 4");
extern f32 rider_carrier_turn_accel;
__asm__(".extern D_L01_001DE3E0, 4");
extern f32 rider_carrier_look_ahead_factor;
__asm__(".extern D_L01_001DE3E4, 4");
extern f32 rider_carrier_look_ahead_max;
__asm__(".extern D_L01_001DE3E8, 4");
extern f32 rider_carrier_look_ahead_min;
__asm__(".extern D_L01_001DE3EC, 4");
extern f32 rider_carrier_aim_tolerance;
__asm__(".extern D_L01_001DE3F0, 4");
extern f32 rider_carrier_pitch_limit;
__asm__(".extern D_L01_001DE3F4, 4");
extern f32 rider_carrier_pitch_accel;
__asm__(".extern D_L01_001DE3F8, 4");
extern f32 rider_carrier_pitch_speed;
__asm__(".extern D_L01_001DE3FC, 4");
extern f32 rider_carrier_yaw_accel;
__asm__(".extern D_L01_001DE400, 4");
extern f32 rider_carrier_yaw_speed;
__asm__(".extern D_L01_001DE404, 4");
extern f32 rider_carrier_roll_limit;
__asm__(".extern D_L01_001DE408, 4");
extern f32 rider_carrier_roll_speed;
__asm__(".extern D_L01_001DE40C, 4");
extern f32 rider_carrier_roll_accel;
__asm__(".extern D_L01_001DE410, 4");
extern f32 rider_carrier_bank_gain;
extern f32 rider_carrier_path_speed(struct Moby *object, struct RiderCarrierVars *state, f32 value);
extern f32 spline_l01_advance(struct RiderCarrierVars *object, CarrierPath *path, s32 *index, f32 position, f32 distance);
extern void rider_carrier_path_point(struct RiderCarrierVars *object, CarrierPathPoints *points, s32 index, void *out, f32 t);
extern void rider_carrier_lean_from_motion_003AC000(struct Moby *obj, s32 unused, GatlingVec4 *a2, f32 *out1, f32 *out2);

/* Moves the carrier along its path with eased speed and steers its rotation. Returns 0 while on
   the way, 1 at the end but not yet turned to match the waypoint cuboid, and 2 once arrived and
   aligned. */
s32 rider_carrier_move(struct Moby *moby, struct RiderCarrierVars *pvars) {
    extern f32 vec_length_xy(void *);
    extern f32 vec_distance(void *, void *);
    GatlingVec4 dir;
    GatlingVec4 pos;
    GatlingVec4 rot;
    GatlingVec4 look_point;
    GatlingVec4 d2;
    f32 tmp;
    s32 seg;
    CarrierPath *path;
    Cuboid *cuboid;
    f32 target_speed;
    f32 g;
    f32 h;
    f32 dot;
    f32 look_ahead;
    f32 max_speed;
    f32 acceleration;
    f32 k;
    f32 fraction;
    s32 result;
    s32 at_end;

    path = (CarrierPath *)map_path_table[pvars->path_index];
    cuboid = level_cuboids_l01 + (((CarrierMoveState *)pvars)->unk_C80[((CarrierMoveState *)pvars)->unk_D0C] << 7);
    pos.q = *(vu0_q *)&moby->position;
    target_speed = rider_carrier_path_speed(moby, pvars, rider_carrier_max_speed * pvars->scale2);
    if (pvars->seg < 0.0f) {
        vec_sub_ba(&dir, &path->pts[0], &pvars->unk_D60);
    } else {
        seg = pvars->seg;
        if (seg == path->count - 1) {
            vec_sub_ba(&dir, &pvars->unk_D70, &path->pts[seg]);
        } else {
            vec_sub_ba(&dir, &path->pts[seg + 1], &path->pts[seg]);
        }
    }
    vec_set_length((u8 *)&dir, &dir, 1.0f);
    dot = vec3_dot(&dir, moby->matrix);
    if (dot <= 0.0f) {
        max_speed = rider_carrier_turn_speed;
        acceleration = rider_carrier_turn_accel;
    } else {
        dot = dot * rider_carrier_alignment_gain;
        if (1.0f < dot) {
            dot = 1.0f;
        }
        max_speed = rider_carrier_turn_speed + (rider_carrier_max_speed - rider_carrier_turn_speed) * dot;
        acceleration = rider_carrier_turn_accel + (rider_carrier_max_accel - rider_carrier_turn_accel) * dot;
    }
    /* Dead clamp: dot is not read again, so flow deletes both stores, jump2 the empty branch and
     * flow2 the compare (all after register allocation). Until then the compare keeps dot live
     * across the dot <= 0 arm, so dot conflicts with sp there and global.c gives sp $f5 (retail);
     * without it sp shares dot's $f4. Its two extra insns also lengthen path's life, which puts
     * the C54 arm's path + 0x10 ahead of path in priority (retail's $s1/$s2). No live form gives
     * either: retail reads $f4 nowhere after this point, and with the default loaded before the
     * test cse1 reuses it for the else arm's `rider_carrier_turn_speed` (retail reloads it). Precedents: rac2
     * src/pal/levels/06_notak/L06_00405FA8-hz.c (velocity[2] = 0.0f, a dead store giving a value
     * the use that shapes allocation) and the sibling `shuttle_fly_path` (dead clamp of the call
     * result). The bound is arbitrary: 1.0f, 0.0f and -1.0f fail only because cse/gcse share the
     * constant with later code (k + 1.0f, tmp = 0.0f, -1.0f). */
    dot = (2.0f < dot) ? 2.0f : dot;
    k = pvars->scale2;
    max_speed = max_speed * k;
    acceleration = acceleration * (((k + 1.0f) + k) * 0.33333334f);
    tmp = 0.0f;
    approach_eased(&tmp, &pvars->distance, target_speed, acceleration * 0.00040000002f, acceleration * 0.00040000002f, max_speed * 0.020000001f);
    result = 0;
    fraction = spline_l01_advance((u8 *)pvars, path, &seg, pvars->seg, pvars->distance);
    pvars->seg = fraction;
    at_end = 0;
    if (seg >= path->count - 1) {
        seg = path->count - 1;
        at_end = 1;
    }
    g = fraction;
    fraction = fraction - seg;
    if (at_end && 1.0f <= fraction) {
        if (moby->state == 5 && pvars->unk_C54 != 0) {
            if (vec_distance(&moby->position, &path->pts[0]) < rider_carrier_path_snap_distance) {
                pvars->seg = pvars->seg - (f32)(path->count - 1);
                *(vu0_q *)&pvars->unk_D60 = *(vu0_q *)&path->pts[0];
                pvars->unk_D60.w = -1.0f;
            } else {
                pvars->seg = pvars->seg - (f32)path->count;
                pvars->unk_D60 = moby->position;
                pvars->unk_D60.w = vec_distance(&moby->position, &path->pts[0]);
            }
            seg = pvars->seg;
            fraction = pvars->seg - seg;
        } else {
            result = 2;
            fraction = 1.0f;
            pvars->seg = g - pvars->distance / path->pts[seg].v[3];
        }
    }
    rider_carrier_path_point(pvars, (CarrierPathPoints *)path, seg, &moby->position, fraction);
    if (pvars->unk_C4C != 0 && pvars->target_info.valid == 1) {
        vec_sub_ba(&dir, &pvars->target_info.position, &moby->position);
        rider_carrier_lean_from_motion_003AC000(moby, (s32)pvars, &pos, &rot.f[0], &rot.f[1]);
        rot.f[1] = angle_add(rot.f[1], -fast_atan2(vec_length_xy(&dir), dir.f[2]));
        if (rider_carrier_pitch_limit * 0.017453292f < rot.f[1]) {
            rot.f[1] = rider_carrier_pitch_limit * 0.017453292f;
        } else if (rot.f[1] < -(rider_carrier_pitch_limit * 0.017453292f)) {
            rot.f[1] = -(rider_carrier_pitch_limit * 0.017453292f);
        }
        rot.f[2] = fast_atan2(dir.f[0], dir.f[1]);
    } else {
        if (moby->state == 5 && pvars->unk_C58 != 0) {
            rider_carrier_lean_from_motion_003AC000(moby, (s32)pvars, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = angle_add(rot.f[0], cuboid->angles.x);
            if (rider_carrier_pitch_limit * 0.017453292f < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit * 0.017453292f;
            } else if (rot.f[1] < -(rider_carrier_pitch_limit * 0.017453292f)) {
                rot.f[1] = -(rider_carrier_pitch_limit * 0.017453292f);
            }
            rot.f[1] = angle_add(rot.f[1], cuboid->angles.y);
            rot.f[2] = moby->rotation.z;
        } else if (moby->state != 5 && seg >= path->count - ((CarrierMoveState *)pvars)->unk_CA0[((CarrierMoveState *)pvars)->unk_D0C]) {
            rider_carrier_lean_from_motion_003AC000(moby, (s32)pvars, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = -rot.f[0];
            rot.f[1] = -rot.f[1];
            rot.f[0] = angle_add(rot.f[0], cuboid->angles.x);
            if (rider_carrier_pitch_limit * 0.017453292f < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit * 0.017453292f;
            } else if (rot.f[1] < -(rider_carrier_pitch_limit * 0.017453292f)) {
                rot.f[1] = -(rider_carrier_pitch_limit * 0.017453292f);
            }
            rot.f[1] = angle_add(rot.f[1], cuboid->angles.y);
            rot.f[2] = cuboid->angles.z;
        } else if (((0.0f < pvars->unk_D60.w && seg == -1) || (pvars->unk_D60.w < 0.0f && seg == 0)) && !(moby->state == 5 && pvars->path == -1 && seg == -1)) {
            rider_carrier_lean_from_motion_003AC000(moby, (s32)pvars, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = angle_add(rot.f[0], cuboid->angles.x);
            if (rider_carrier_pitch_limit * 0.017453292f < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit * 0.017453292f;
            } else if (rot.f[1] < -(rider_carrier_pitch_limit * 0.017453292f)) {
                rot.f[1] = -(rider_carrier_pitch_limit * 0.017453292f);
            }
            rot.f[1] = angle_add(rot.f[1], cuboid->angles.y);
            rot.f[2] = moby->rotation.z;
        } else {
            look_ahead = pvars->distance * rider_carrier_look_ahead_factor;
            if (rider_carrier_look_ahead_max < look_ahead) {
                look_ahead = rider_carrier_look_ahead_max;
            } else if (look_ahead < rider_carrier_look_ahead_min) {
                look_ahead = rider_carrier_look_ahead_min;
            }
            h = spline_l01_advance((u8 *)pvars, path, &seg, pvars->seg, look_ahead);
            seg = h;
            rider_carrier_path_point(pvars, (CarrierPathPoints *)path, seg, &look_point, h - seg);
            vec_sub_ab(&d2, &look_point, &moby->position);
            rot.f[0] = 0.0f;
            rot.f[1] = -fast_atan2(vec_length_xy(&d2), d2.f[2]);
            if (rider_carrier_pitch_limit * 0.017453292f < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit * 0.017453292f;
            } else if (rot.f[1] < -(rider_carrier_pitch_limit * 0.017453292f)) {
                rot.f[1] = -(rider_carrier_pitch_limit * 0.017453292f);
            }
            rot.f[2] = fast_atan2(d2.f[0], d2.f[1]);
        }
    }
    angle_approach(&moby->rotation.y, rot.f[1], &pvars->goal.y, rider_carrier_pitch_accel * 0.017453292f * 0.00040000002f,
                      rider_carrier_pitch_accel * 0.017453292f * 0.00040000002f, rider_carrier_pitch_speed * 0.017453292f * 0.020000001f, 0);
    angle_approach(&moby->rotation.z, rot.f[2], &pvars->goal.z, rider_carrier_yaw_accel * 0.017453292f * 0.00040000002f,
                      rider_carrier_yaw_accel * 0.017453292f * 0.00040000002f, rider_carrier_yaw_speed * 0.017453292f * 0.020000001f, 0);
    rot.f[0] = angle_add(rot.f[0], pvars->goal.z * pvars->distance * rider_carrier_bank_gain);
    if (rider_carrier_roll_limit * 0.017453292f < rot.f[0]) {
        rot.f[0] = rider_carrier_roll_limit * 0.017453292f;
    } else if (rot.f[0] < -(rider_carrier_roll_limit * 0.017453292f)) {
        rot.f[0] = -(rider_carrier_roll_limit * 0.017453292f);
    }
    angle_approach(&moby->rotation, rot.f[0], &pvars->goal, rider_carrier_roll_accel * 0.017453292f * 0.00040000002f,
                      rider_carrier_roll_accel * 0.017453292f * 0.00040000002f, rider_carrier_roll_speed * 0.017453292f * 0.020000001f, 0);
    rot.q = *(vu0_q *)&cuboid->angles;
    if (result == 2) {
        if (rider_carrier_aim_tolerance < fabs_asm(angle_between(moby->rotation.x, rot.f[0]))
            || rider_carrier_aim_tolerance < fabs_asm(angle_between(moby->rotation.y, rot.f[1]))
            || rider_carrier_aim_tolerance < fabs_asm(angle_between(moby->rotation.z, rot.f[2]))) {
            result = 1;
        }
    }
    return result;
}
/* localdecomp:end func_L01_003AC000 */
