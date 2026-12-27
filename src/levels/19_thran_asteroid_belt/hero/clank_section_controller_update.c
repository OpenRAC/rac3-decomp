#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/variants/levels/19_thran_asteroid_belt/hero/clank_section_controller_update.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/veldin_records.h"
#include "structs/globals_hero.h"
#include "structs/hero_types.h"
#include "structs/cuboid.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L19_003C6708 */


extern s32 game_mode_thran;
extern s32 game_mode_pending_thran;
extern s32 D_L19_001E6470[];
extern u8 *moby_array_003C6708;
extern u8 *cuboids_003C6708;
extern u8 hero_position[];
extern struct Hero hero;
extern u8 thran_clank_section_entered[];
extern u8 thran_clank_section_completed[];
extern u8 hero_body_kind[];
extern u32 D_00142C54[];
extern s32 D_001A8000[];
extern s32 level_current;
extern u8 progress_flags[];
extern u8 camera_position[];
extern u16 D_L19_001DF42C[] __attribute__((section(".sdata")));
extern s16 *moby_groups[];
extern s32 moby_group_total;
extern f32 screen_fade_level;
__asm__(".extern D_L19_001DEA34, 4");
__asm__(".extern D_L19_001DEA38, 4");
__asm__(".extern D_L19_001DEA3C, 4");
__asm__(".extern D_L19_001DEA40, 4");
__asm__(".extern D_L19_001DEA44, 4");
extern f32 clank_section_marker_z;
extern f32 clank_section_marker_y;
extern f32 clank_section_marker_x;
extern f32 D_L19_001DEA40;
extern s32 clank_section_camera_started;

extern s32 level_chunk_is_current_at(void *);
extern void moby_remove(void *);
extern void clank_section_controller_init(); /* defined later in this file with an H_6F18 * parameter */
extern s32 point_in_cuboid(void *, s32, s32);
extern void objectives_refresh_all(void);
extern void moby_set_state(void *, s32, s32);
extern void clank_section_start(struct Moby *);
extern void clank_section_moby_place_thran(void *, void *, void *);
extern void moby_sounds_stop(void *, s32);
extern void help_show(s32, s32);
extern void *camera_volume_add(s32, s32);
extern void func_L16_00402D30(s32, void *);
extern void camera_volume_remove(s32, void *);
extern s32 moby_is_triggered(void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_end_current(s32, s32);
extern void hero_move_to(void *, s32, f32);
extern f32 approach_float(void *, f32, f32);
extern void progress_flag_set(s32);
extern void clank_section_finish(struct Moby *);


/* Update of the controller of what is probably a Clank section. It waits for the hero to enter a
   cuboid, switches him to Clank, then drives a barrier moby, a camera volume, a scripted camera
   over a moby group and a progress flag, and finally switches back. */
void clank_section_controller_update(struct Moby *moby) {
    vu0_v4 group_center;
    vu0_v4 camera_angles;
    ClankSectionControllerUpdateView *pvars;
    struct Moby *m;
    u8 *p;
    s16 *group_entry;
    f32 count;
    s32 all_in_state_2;

    pvars = moby->pvar;
    if (!level_chunk_is_current_at(&moby->position)) {
        return;
    }
    if ((u32)(game_mode_thran - 1) < 2 || game_mode_pending_thran == 1 || game_mode_pending_thran == 2) {
        if (D_L19_001E6470[0] == 1) {
            m = moby_array_003C6708 + (pvars->moby_index4 << 8);
            if (m) {
                moby_remove(m);
            }
        }
        return;
    }
    switch (moby->state) {
    case 0:
        clank_section_controller_init(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (point_in_cuboid(hero_position, pvars->cuboid_index2, 0) || hero_position[0x2564] == 1) {
            thran_clank_section_entered[0] = 1;
            objectives_refresh_all();
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (hero_body_kind[0] != 1) {
            clank_section_start(moby);
        }
        clank_section_moby_place_thran(moby_array_003C6708 + (pvars->moby_index << 8), cuboids_003C6708 + (pvars->cuboid_index << 7) + 0x30, cuboids_003C6708 + (pvars->cuboid_index << 7) + 0x70);
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (D_00142C54[0] & 0x800000) {
            if ((((ClankSectionControllerUpdateMobyArray *)(&((struct Moby *)moby_array_003C6708)[pvars->moby_index]))->unk_30 & ((unsigned long)0x8208 << 29)) == ((unsigned long)0x8200 << 23)
                && ((struct Moby *)moby_array_003C6708)[pvars->moby_index].collision == 0) {
                ((struct Moby *)moby_array_003C6708)[pvars->moby_index].mode_flags &= 0xFFBE;
                ((struct Moby *)moby_array_003C6708)[pvars->moby_index].mode_flags |= ((struct ClankSectionControllerRecord *)*(u8 **)&((struct Moby *)moby_array_003C6708)[pvars->moby_index].pclass)->unk_44 & 0x1000;
                ((struct Moby *)moby_array_003C6708)[pvars->moby_index].collision = ((struct ClankSectionControllerRecord *)*(u8 **)&((struct Moby *)moby_array_003C6708)[pvars->moby_index].pclass)->collision;
                ((struct Moby *)moby_array_003C6708)[pvars->moby_index].mode_flags &= 0xFFFD;
            }
            m = moby_array_003C6708 + (pvars->moby_index4 << 8);
            if (m && m->state != 0xFE && m->state != 0xFD) {
                moby_remove(m);
            }
        } else {
            if ((((ClankSectionControllerUpdateMobyArray *)(&((struct Moby *)moby_array_003C6708)[pvars->moby_index]))->unk_30 & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23)
                || ((struct Moby *)moby_array_003C6708)[pvars->moby_index].collision != 0) {
                ((struct Moby *)moby_array_003C6708)[pvars->moby_index].mode_flags |= 0x41;
                ((struct Moby *)moby_array_003C6708)[pvars->moby_index].mode_flags &= 0xEFFF;
                ((struct Moby *)moby_array_003C6708)[pvars->moby_index].collision = 0;
                moby_sounds_stop(&((struct Moby *)moby_array_003C6708)[pvars->moby_index], 1);
                ((struct Moby *)moby_array_003C6708)[pvars->moby_index].mode_flags |= 2;
            }
        }
        if (point_in_cuboid(hero_position, pvars->cuboid_index5, 0)) {
            if (++pvars->counter2 > 1000) {
                if (D_001A8000[0] >= 0) {
                    help_show(0xB85, 0x28);
                }
                pvars->counter2 = 0;
            }
            if (pvars->marker == 0) {
                pvars->marker = camera_volume_add(0, 5);
            }
            if (pvars->marker != 0) {
                pvars->marker->z = clank_section_marker_z;
                pvars->marker->y = clank_section_marker_y;
                pvars->marker->x = clank_section_marker_x;
                func_L16_00402D30(0, pvars->marker);
            }
        } else if (pvars->marker) {
            camera_volume_remove(0, pvars->marker);
            pvars->marker = 0;
        }
        if (point_in_cuboid(hero_position, pvars->unk_3C, 0)) {
            ((struct HeroPosition *)hero_position)->unk_19DC = D_L19_001DEA40;
        } else {
            ((struct HeroPosition *)hero_position)->unk_19DC = 0.0f;
        }
        ((ClankSectionMobyUnk68 *)*(u8 **)&((struct Moby *)moby_array_003C6708)[pvars->unk_28].pvar)->unk_0C = moby_is_triggered(moby_array_003C6708 + (pvars->moby_index3 << 8));
        D_L19_001DF42C[0]++;
        if (pvars->cuboid_index4 >= 0 && point_in_cuboid(hero_position, pvars->cuboid_index4, 0)) {
            if (!clank_section_camera_started) {
                if (++pvars->counter > 25) {
                    camera_scripted_set(0, camera_position, camera_position + 0x10, 0, 0, 0);
                    camera_scripted_set_position(0, cuboids_003C6708 + (pvars->cuboid_array_thran_index << 7) + 0x30);
                    clank_section_camera_started = 1;
                    pvars->cuboid_index4 = -1;
                }
            } else {
                pvars->moby_group = -1;
                pvars->cuboid_index4 = -1;
            }
        }
        if (clank_section_camera_started && pvars->moby_group >= 0) {
            qzero(&group_center);
            count = 0.0f;
            all_in_state_2 = 1;
            group_entry = moby_groups[pvars->moby_group];
            while ((pvars->moby_group & 0xFF) != 0xFF && pvars->moby_group <= moby_group_total && group_entry
                   && (group_entry[-1] >= 0 || group_entry == moby_groups[pvars->moby_group])) {
                u8 *member = moby_array_003C6708 + ((*(u16 *)group_entry & 0x7FFF) << 8);
                if (!member) {
                    break;
                }
                vec_add_ab(&group_center, &group_center, member + 0x10);
                count += 1.0f;
                group_entry++;
                if (member[0x20] != 2) {
                    all_in_state_2 = 0;
                }
            }
            vec_scale(&group_center, &group_center, 1.0f / count);
            camera_angles.x = 0.0f;
            camera_angles.y = -fast_atan2(vec_distance_xy(cuboids_003C6708 + (pvars->cuboid_array_thran_index << 7) + 0x30, &group_center),
                                   group_center.z - ((Cuboid *)cuboids_003C6708)[pvars->cuboid_array_thran_index].position.z);
            camera_angles.z = fast_atan2(group_center.x - ((Cuboid *)cuboids_003C6708)[pvars->cuboid_array_thran_index].position.x, group_center.y - ((Cuboid *)cuboids_003C6708)[pvars->cuboid_array_thran_index].position.y);
            camera_scripted_set_angles(0, &camera_angles);
            if (all_in_state_2) {
                struct Hero *ratchet = &hero;
                ratchet->rot.z = fast_atan2(group_center.x - ratchet->pos.x, group_center.y - ratchet->pos.y);
                camera_end_current(0, 2);
                pvars->moby_group = -1;
            }
        }
        if (moby_is_triggered(moby_array_003C6708 + (pvars->moby_index2 << 8))) {
            moby_set_state(moby, 4, -1);
        }
        if ((progress_flags[pvars->flag + (level_current << 4)] & 0x80) && point_in_cuboid(hero_position, pvars->cuboid_index3, 0)) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby->state_time == 50) {
            hero_move_to(cuboids_003C6708 + (pvars->cuboid_array_thran_index2 << 7) + 0x30, 0, ((Cuboid *)cuboids_003C6708)[pvars->cuboid_array_thran_index2].angles.z);
        }
        if (moby->state_time >= 101) {
            approach_float(&screen_fade_level, 1.0f, 0.35f);
        }
        if (moby->state_time >= 151) {
            progress_flag_set(pvars->flag);
            thran_clank_section_completed[0] = 1;
            objectives_refresh_all();
            clank_section_finish(moby);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (moby->state_time < 0xFFFF) {
        ++moby->state_time;
    }
}
/* localdecomp:end func_L19_003C6708 */

/* localdecomp:start func_L19_003C6F18 */
typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ s16 unk_46;
} ClankSectionTimerVars;

/* Clears the camera volume pointer and the two timers in the controller's pvars. */
void clank_section_controller_init(struct Moby *moby) {
    ClankSectionTimerVars *pvars = moby->pvar;
    pvars->unk_40 = 0;
    pvars->unk_44 = 0;
    pvars->unk_46 = 0;
}
/* localdecomp:end func_L19_003C6F18 */

/* localdecomp:start func_L19_003C6F30 */
#include "vu0.h"

s32 hero_teleport_003C6F30(s32, s32, s32, s32);  /* extern */
extern s32 cuboids_003C6F30;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
__asm__(".extern D_L19_001DF71C_003C6F30, 16");
extern u8 *moby_array_003C6F30;
extern void hero_set_character(s32, s32, void *);
extern void moby_set_triggered(void *, s32);
extern void hero_move_to_003C6F30(void *, s32, f32);
extern s32 D_L19_001DBC94_003C6F30;

/* Starts the section: makes the hero Clank at the moby in pvars+0, teleports him to the cuboid
   in pvars+8, clears the trigger on the moby in pvars+0x20 and sends him one unit forward along
   the cuboid's yaw. */
void clank_section_start(struct Moby *moby) {
    struct ClankSectionVars *pvars = moby->pvar;
    s32 cuboid;
    u32 flag_bit;
    vu0_v4 goal;

    hero_set_character(1, 0x3F, moby_array_003C6F30 + (pvars->moby_index << 8));
    cuboid = cuboids_003C6F30 + (pvars->cuboid_index << 7);
    hero_teleport_003C6F30(cuboid + 0x30, cuboid + 0x70, -1, 1);
    moby_set_triggered(moby_array_003C6F30 + (pvars->moby_index2 << 8), 0);
    goal.x = fast_cos(((Cuboid *)cuboids_003C6F30)[pvars->cuboid_index].angles.z);
    goal.y = fast_sin(((Cuboid *)cuboids_003C6F30)[pvars->cuboid_index].angles.z);
    goal.z = 0;
    vec_add_ab(&goal, &goal, (void *)((pvars->cuboid_index << 7) + cuboids_003C6F30 + 0x30));
    hero_move_to_003C6F30(&goal, 1, ((Cuboid *)cuboids_003C6F30)[pvars->cuboid_index].angles.z);
    flag_bit = D_00142C54[0] & 0x800000;
    D_L19_001DBC94_003C6F30 = flag_bit != 0;
}
/* localdecomp:end func_L19_003C6F30 */

/* localdecomp:start func_L19_003C7058 */
/* m2c3 */
s32 level_chunk_load(s32, s32);            /* extern */
s32 hero_restore_character(s32);                     /* extern */
s32 hero_teleport(s32, s32, s32, s32);  /* extern */
s32 hero_change_to_idle(s32);                     /* extern */
extern s32 D_001DF800;

/* Ends the section: restores the hero's character, loads level chunk 0, teleports him to the
   cuboid in pvars+0x1C and puts him in his idle state. */
void clank_section_finish(struct Moby *moby) {
    s32 cuboid;
    struct ClankSectionVars *pvars;

    pvars = (moby->pvar);
    hero_restore_character(0);
    level_chunk_load(0, 0);
    cuboid = D_001DF800 + ((pvars->unk_1C) << 7);
    hero_teleport(cuboid + 0x30, cuboid + 0x70, -1, 1);
    hero_change_to_idle(0);
}
/* localdecomp:end func_L19_003C7058 */

/* localdecomp:start func_L19_003C70C0 */
extern s32 moby_state_entered(void *);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 timer_tick(void *);
extern void moby_play_sound(s32, s32, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_class_bangles(void *, u16 *, s32 *);
extern u8 *debris_moby_spawn(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void particle_spawn_snowflake(void *, s32, void *, f32);
extern u8 *particle_spawn_fading_puff(void *, void *, f32);
extern f32 approach_eased(void *, void *, f32, f32, f32, f32);
extern void moby_record_motion(void *, void *, void *, void *);
extern void platform_debris_update(u8 *);
extern s32 hero_ground_moby[];
extern u8 D_001D66F0[8];
extern s32 frame_counter;
extern f32 coll_hit_point_z[];
extern struct GameCameras game_cameras;
__asm__(".extern D_L19_001DEA48, 4");
__asm__(".extern D_L19_001DEA4C, 4");
__asm__(".extern D_L19_001DEA50, 4");
__asm__(".extern D_L19_001DEA54, 4");
__asm__(".extern D_L19_001DEA58, 4");
__asm__(".extern D_L19_001DEA5C, 4");
__asm__(".extern D_L19_001DEA60, 4");
__asm__(".extern D_L19_001DEA64, 4");
__asm__(".extern D_L19_001DEA68, 4");
__asm__(".extern D_L19_001DEA6C, 4");
extern f32 floating_platform_rest_depth;
extern f32 floating_platform_stood_on_depth;
extern f32 floating_platform_bob_range;
extern f32 floating_platform_hit_offset;
extern f32 floating_platform_waterline_offset;
extern f32 floating_platform_overshoot_limit;
extern s32 floating_platform_splash_count;
extern f32 floating_platform_splash_radius;
extern f32 floating_platform_shake_strength;
extern s32 floating_platform_debris_count;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} ClankSectionControllerUpdateSpawned;


/* Update of what is probably a floating platform that hangs from supports. Once the hero enters
   its trigger cuboid the supports break off one by one, then it drops to its rest height,
   splashing where it crosses the height in pvars+0x74, and from then on bobs there, sitting
   lower while the hero stands on it. Its movement is passed to `moby_record_motion` (probably to carry
   riders). */
void floating_platform_update(struct Moby *moby) {
    vu0_v4 old_pos;
    vu0_v4 point;
    vu0_v4 velocity;
    vu0_v4 velocity2;
    u16 bangle_mask;
    s32 bangle_count;
    struct FloatingPlatformVars *pvars;
    struct GameCameras *shake;
    u8 *spawned;
    s32 under_water;
    s32 i;
    s32 j;
    s32 k;
    s32 was_under_water;
    s32 was_stood_on;
    s32 entered;
    f32 angle;
    f32 radius;
    f32 speed;
    f32 yaw;

    if (level_chunk_is_current_at(&moby->position) == 0) {
        return;
    }
    old_pos = moby->position;
    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        pvars->timer = -1;
        pvars->vel_x = 0.0f;
        pvars->unk_88 = 0;
        moby->rotation.z = rand_angle();
        moby->bangles = 0;
        pvars->timer2 = (pvars->timer2 * 5 + 2) / 6;
        if (pvars->cuboid_index >= 0) {
            moby_set_state(moby, 1, -1);
        } else {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            velocity = moby->position;
            moby->bangles = 0xFF;
            point = moby->position;
            velocity.z = velocity.z + 100.0f;
            if (coll_line(&point, &velocity, 2, moby, 0) != 0) {
                moby->position.z = coll_hit_point_z[0] + floating_platform_hit_offset;
            }
        }
        if (pvars->unk_88 == 0) {
            if (pvars->timer < 0) {
                if ((frame_counter & 7) == (((s32)moby >> 8) & 7)) {
                    if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) != 0) {
                        pvars->timer = pvars->timer2;
                        shake = &game_cameras;
                        if (shake->timer < pvars->timer) {
                            shake->unk_20 = floating_platform_shake_strength;
                            shake->timer = pvars->timer;
                            shake->unk_2C = 0;
                        }
                    }
                }
            }
            if (pvars->timer > 0) {
                moby_class_bangles(moby, &bangle_mask, &bangle_count);
                for (i = 0; i < bangle_count; i++) {
                    if (pvars->timer - 1 == pvars->timer2 * i / bangle_count) {
                        spawned = debris_moby_spawn(moby, 1, moby->oclass, i, &moby->position, &moby->rotation, D_001D66F0, 0xFF, 0.0f, 10.0f, 0xB4, 0, 0x80);
                        ((struct Moby *) spawned)->update = platform_debris_update;
                        moby->bangles = moby->bangles & ~(1 << i);
                    }
                }
                j = 0;
                while (j < floating_platform_debris_count) {
                    j++;
                    yaw = rand_angle();
                    dir_from_angles(&point, 1.0f, yaw, rand_angle());
                    vec_add_ab(&point, &point, &moby->position);
                    qzero(&velocity);
                    velocity.z = -0.020000001f;
                    velocity.w = 1.0f;
                    particle_spawn_snowflake(&point, 0, &velocity, 10.0f);
                }
                timer_tick(&pvars->timer);
            }
            if (pvars->timer == 0) {
                moby_play_sound(0, 0, moby);
                pvars->unk_88 = 1;
                pvars->target = pvars->unk_74 - floating_platform_rest_depth;
            }
        } else {
            was_under_water = moby->position.z + floating_platform_waterline_offset < pvars->unk_74;
            approach_eased(&moby->position.z, &pvars->vel_x, pvars->target, 0.004f, 0.008f, 2.0000002f);
            under_water = moby->position.z + floating_platform_waterline_offset < pvars->unk_74;
            if (under_water != 0) {
                if (was_under_water == 0) {
                    moby_play_sound(1, 0, moby);
                }
                for (k = 0; k < floating_platform_splash_count; k++) {
                    angle = rand_angle();
                    radius = rand_range(floating_platform_splash_radius * 0.5f, floating_platform_splash_radius);
                    point.x = fast_cos(angle) * radius;
                    point.y = fast_sin(angle) * radius;
                    point.z = 0.0f;
                    vec_add_ab(&point, &point, &moby->position);
                    point.z = pvars->unk_74;
                    angle = angle + rand_range(-0.17453292f, 0.17453292f);
                    speed = -pvars->vel_x * rand_range(0.2f, 0.5f);
                    velocity.x = fast_cos(angle) * speed;
                    velocity.y = fast_sin(angle) * speed;
                    velocity.z = 0.0f;
                    velocity.z = -pvars->vel_x * rand_range(0.2f, 0.5f);
                    velocity.w = 0.5f;
                    vec_scale(&velocity2, &velocity, 0.5f);
                    velocity2.z = 0.0f;
                    velocity2.w = 0.75f;
                    spawned = particle_spawn_fading_puff(&point, &velocity, rand_range(0.25f, 0.75f));
                    if (spawned != 0) {
                        ((ClankSectionControllerUpdateSpawned *)spawned)->unk_04 = 0x50908080;
                    }
                }
            }
            if (fabs_asm(moby->position.z - pvars->target) < 0.0001f) {
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        was_stood_on = pvars->was_stood_on;
        pvars->was_stood_on = hero_ground_moby[0] == (s32)moby;
        was_stood_on = was_stood_on != 0;
        entered = moby_state_entered(moby);
        if (entered != 0 || pvars->was_stood_on != was_stood_on || fabs_asm(moby->position.z - pvars->target) < 0.0001f) {
            pvars->target = pvars->unk_74 - (pvars->was_stood_on != 0 ? floating_platform_stood_on_depth : floating_platform_rest_depth);
            pvars->target = pvars->target + rand_range(-floating_platform_bob_range, floating_platform_bob_range);
        }
        approach_eased(&moby->position.z, &pvars->vel_x, pvars->target, 0.00012000001f, 0.00012000001f, 0.20000002f);
        if (moby->position.z < pvars->target - floating_platform_overshoot_limit) {
            if (pvars->vel_x < 0.0f) {
                pvars->vel_x = 0.0f;
            }
        }
        break;
    }
    vec_sub_ab(&point, &moby->position, &old_pos);
    moby_record_motion(pvars->unk_30, &point, &moby->rotation, &moby->rotation);
}
/* localdecomp:end func_L19_003C70C0 */
