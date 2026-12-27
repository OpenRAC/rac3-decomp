#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_l04_ground_probe.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L04_004FE9E0 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;        /* 0x80 */
    u8 pad90[0x20];
    vu0_v4 unk_B0;        /* 0xB0 */
    u8 padC0[0x1C4];
    f32 radius;          /* 0x284 */
    u8 pad288[0x38];
    vu0_v4 ground_normal;             /* 0x2C0 */
    vu0_v4 water_surface_normal;             /* 0x2D0 */
    vu0_v4 down;             /* 0x2E0 */
    vu0_v4 ground_point;             /* 0x2F0 */
    vu0_v4 last_ground;             /* 0x300 */
    vu0_v4 gravity_dir_override;             /* 0x310 */
    f32 unk_320[2];             /* 0x320 */
    f32 unk_328[2];             /* 0x328 */
    f32 unk_330[2];             /* 0x330 */
    f32 ground_z;                /* 0x338 */
    f32 ground_clearance; /* 0x33C */
    f32 ground_slope;        /* 0x340 */
    f32 ground_pitch;                /* 0x344 */
    f32 ground_roll;                /* 0x348 */
    f32 downhill_yaw;                /* 0x34C */
    f32 water_height;        /* 0x350 */
    f32 quicksand_height;                /* 0x354 */
    s32 in_water_frames;                /* 0x358 */
    u8 *ground_moby;         /* 0x35C */
    s32 ground_frames;       /* 0x360 */
    u8 pad364[6];
    s16 unk_36A;          /* 0x36A */
    s16 frames_off_any;          /* 0x36C */
    s16 air_frames;          /* 0x36E */
    u8 pad370[0xFC];
    u8 landed_frames;           /* 0x46C */
    u8 pad46D[0x783];
    u8 *last_landed_moby;          /* 0xBF0 */
    u8 padBF4[0x87C];
    s16 ground_type;         /* 0x1470 */
    u8 pad1472[0xD];
    u8 ground_sound_class;          /* 0x147F */
    u8 pad1480[0x6F0];
    s32 unk_1B70;         /* 0x1B70 */
    u8 pad1B74[0xA4C];
    void *body_moby;       /* 0x25C0 */
    u8 pad25C4[8];
    s32 state_type;         /* 0x25CC */
    u8 pad25D0[0x24];
    u8 unk_25F4;          /* 0x25F4 */
} MarcadiaGroundProbeHero;

extern struct Hero hero;
extern struct CollResult coll_hit_result;
extern s32 level_current;
extern s32 level_custom_gravity;

extern s32 hero_hand_blocks_firing(void);
extern void hero_vertical_probe_points(vu0_v4 *out, vu0_v4 *low, s32 mode, f32 height, f32 depth);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_hit_footstep_set(void);
extern s32 collision_hit_material(void);
extern f32 surface_height_at(void *, void *);
extern s32 moby_is_class_500_to_540(void *);
extern u8 *moby_damage_record(void *);
extern u8 *moby_moving_collision(u8 *);
extern f32 gravity_height_at(void *);
extern f32 vec_distance(void *, void *);
extern void func_0012FE98(void *, void *);
extern f32 hero_frame_angle_from_up(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec3_dot(void *, void *);
extern s32 hero_was_in_state_within(s32, s32);
extern f32 approach_float(f32 *, f32, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void hero_local_tilt_angles(void *, void *);
extern void hero_point_in_front(void *target, f32 magnitude, f32 angle, s32 add_position, f32 height);

/* Probes the ground under the hero each frame: records the floor material, height above ground,
   normal, slope, water height and ground moby, updates the down direction, and probes both sides
   for foot tilt. */
void hero_l04_ground_probe(void) {
    vu0_v4 line_end;
    vu0_v4 line_start;
    vu0_v4 delta;
    vu0_v4 side_start;
    vu0_v4 side_end;
    vu0_v4 side_tilt;
    vu0_v4 side_normal;
    f32 depth;
    f32 scale;
    s32 state_type;
    s32 i;
    struct HeroL04GroundProbeRecord *p;

    hero.air_frames++;
    qzero(&hero.ground_point);
    hero.frames_off_any++;
    hero.ground_normal.z = 1.0f;
    hero.ground_clearance = 32.0f;
    hero.ground_normal.x = 0.0f;
    hero.ground_normal.y = 0.0f;
    hero.ground_slope = 0.0f;
    hero.ground_z = 0.0f;
    hero.on_no_walk_moby = 0;
    hero.ground_moby = 0;
    if (hero.in_water_frames != 0) {
        hero.in_water_frames++;
    }
    depth = hero.radius * 2.2f;
    if (hero.state_type == 2) {
        depth = hero.radius * 2.9f;
    }
    if (hero_hand_blocks_firing()) {
        depth = 0.0f;
    }
    hero_vertical_probe_points(&line_start, &line_end, 1, depth, -48.0f);
    if (coll_line(&line_start, &line_end, 2, hero.body_moby, 0)) {
        hero.ground_sound_class = coll_hit_footstep_set();
        if (coll_hit_result.moby != 0) {
            hero.ground_sound_class = 0;
            if (level_current == 2) {
                if (coll_hit_result.moby->oclass == 0x18C6) hero.ground_sound_class = 2;
                if (coll_hit_result.moby->oclass == 0x18AF) hero.ground_sound_class = 2;
            }
            if (level_current == 5) {
                if (((struct Moby *)coll_hit_result.moby)->oclass == 0x1607) hero.ground_sound_class = 2;
                if (((struct Moby *)coll_hit_result.moby)->oclass == 0x1681) hero.ground_sound_class = 2;
                if (((struct Moby *)coll_hit_result.moby)->oclass == 0x15F7) hero.ground_sound_class = 2;
                if (((struct Moby *)coll_hit_result.moby)->oclass == 0x16BB) hero.ground_sound_class = 3;
            }
            if (level_current == 8) {
                if (((struct Moby *)coll_hit_result.moby)->oclass == 0x1A44) hero.ground_sound_class = 2;
            }
            if (level_current == 10) {
                if (((struct Moby *)coll_hit_result.moby)->oclass == 0x1645) hero.ground_sound_class = 3;
                if (((struct Moby *)coll_hit_result.moby)->oclass == 0x162E) hero.ground_sound_class = 1;
            }
            if (level_current == 21) {
                if (((struct Moby *)coll_hit_result.moby)->oclass == 0x1BA9) hero.ground_sound_class = 3;
            }
        }
        hero.ground_type = collision_hit_material();
        if (hero.ground_type == 0) {
            hero.water_height = surface_height_at(&coll_hit_result.pos, &hero.water_surface_normal);
            if (hero.pos.z < hero.water_height && hero.in_water_frames <= 0) {
                hero.in_water_frames = 1;
            }
            if (!coll_line(&line_start, &line_end, 0x24, hero.body_moby, 0)) goto end;
            hero.ground_sound_class = coll_hit_footstep_set();
        }
        if (hero.ground_type == 3) {
            hero.quicksand_height = coll_hit_result.pos.z;
            line_start.z = coll_hit_result.pos.z - 0.01f;
            if (!coll_line(&line_start, &line_end, 4, hero.body_moby, 0)) goto end;
        }
        if (hero.ground_type == 11) {
            hero.quicksand_height = coll_hit_result.pos.z;
        } else {
            if ((u8 *)coll_hit_result.moby != 0) {
                if (moby_is_class_500_to_540((u8 *)coll_hit_result.moby)) hero.on_no_walk_moby = 1;
                p = moby_damage_record((u8 *)coll_hit_result.moby);
                if (p != 0 && (p->unk_1E & 8)) hero.on_no_walk_moby = 1;
                p = moby_moving_collision((u8 *)coll_hit_result.moby);
                if (p != 0 && (p->unk_3C & 8)) hero.on_no_walk_moby = 1;
            }
            if (coll_hit_result.surface > 0) {
                *(vu0_q *)&hero.ground_point = *(vu0_q *)&coll_hit_result.pos;
                hero.ground_z = coll_hit_result.pos.z;
                if (level_custom_gravity) {
                    hero.ground_z = gravity_height_at(&coll_hit_result.pos);
                }
                hero.ground_clearance = vec_distance(&hero.pos, &hero.ground_point);
                hero.ground_moby = (u8 *)coll_hit_result.moby;
                func_0012FE98(&hero.ground_normal, &coll_hit_result.normal);
                hero.ground_slope = hero_frame_angle_from_up(&coll_hit_result.normal);
                hero.downhill_yaw = fast_atan2(coll_hit_result.normal.x, coll_hit_result.normal.y);
                vec_sub_ba(&delta, &hero.ground_point, &hero.pos);
                if (0.0f < vec3_dot(&delta, &hero.ground_normal)) {
                    hero.ground_clearance = -hero.ground_clearance;
                }
                if (hero.ground_clearance < 0.02f) {
                    hero.frames_off_any = 0;
                    if (hero.ground_slope <= 0.87266463f || hero.gravity_mode != 0) {
                        hero.air_frames = 0;
                        hero.last_landed_moby = (u8 *)coll_hit_result.moby;
                    }
                }
            }
        }
    }
end:
    if (hero.pos.z > hero.water_height) {
        hero.in_water_frames = 0;
    }
    if (hero.air_frames != 0) {
        hero.ground_frames = 0;
    } else {
        hero.ground_frames++;
        hero.last_ground = hero.ground_point;
        if (hero_was_in_state_within(0x38, 0x64) == 0) {
            hero.sink_jump_count = 0;
        }
    }
    qzero(&hero.down);
    switch (hero.gravity_mode) {
    case 0:
        hero.down.z = -1.0f;
        break;
    case 1:
        if (hero.gravity_dir_override.w != 0.0f) {
            approach_float(&hero.gravity_dir_override.w, 0.0f, 1.0f);
            *(vu0_q *)&hero.down = *(vu0_q *)&hero.gravity_dir_override;
            vec_scale(&hero.ground_normal, &hero.down, -1.0f);
        } else {
            *(vu0_q *)&hero.down = *(vu0_q *)&hero.ground_normal;
            vec_scale(&hero.down, &hero.down, -1.0f);
        }
        break;
    case 2:
        scale = -1.0f;
        if (0.0f < hero.gravity_point.w) {
            scale = 1.0f;
        }
        vec_sub_ab(&hero.down, &hero.gravity_point, &hero.pos);
        vec_set_length(&hero.down, &hero.down, scale);
        break;
    }
    hero.ground_pitch = 0.0f;
    hero.ground_roll = 0.0f;
    hero.foot_roll_left = 0.0f;
    hero.foot_roll_right = 0.0f;
    hero.foot_pitch_left = 0.0f;
    hero.foot_pitch_right = 0.0f;
    hero.foot_height_left = 0.0f;
    hero.foot_height_right = 0.0f;
    if (hero.ground_clearance < 0.25f) {
        state_type = hero.state_type;
        if (state_type == 0 || state_type == 12 || state_type == 9 || state_type == 7 || (state_type == 4 && hero.landed_frames != 0) || state_type == 1) {
            hero_local_tilt_angles(&hero.ground_normal, &delta);
            if (-0.7853982f < delta.y && delta.y < 0.7853982f) {
                hero.ground_pitch = delta.y;
            }
            if (-0.7853982f < delta.x && delta.x < 0.7853982f) {
                hero.ground_roll = delta.x;
            }
            for (i = 0; i < 2; i++) {
                depth = 1.5707964f;
                if (i == 1) {
                    depth = -depth;
                }
                hero_point_in_front(&side_start, 0.2f, depth, 1, 0.45f);
                hero_point_in_front(&side_end, 0.2f, depth, 1, -0.45f);
                if (coll_line(&side_start, &side_end, 0x22, hero.body_moby, 0)) {
                    if (level_custom_gravity) {
                        (*(MarcadiaGroundProbeHero *)&hero).unk_320[i] = gravity_height_at(&coll_hit_result.pos) - gravity_height_at(&hero.ground_point);
                    } else {
                        (*(MarcadiaGroundProbeHero *)&hero).unk_320[i] = coll_hit_result.pos.z - hero.ground_z;
                    }
                    if (0.4f < fabs_asm((*(MarcadiaGroundProbeHero *)&hero).unk_320[i])) {
                        (*(MarcadiaGroundProbeHero *)&hero).unk_320[i] = 0.0f;
                    }
                    func_0012FE98(&side_normal, &coll_hit_result.normal);
                    hero_local_tilt_angles(&side_normal, &side_tilt);
                    if (-0.7853982f < side_tilt.y && side_tilt.y < 0.7853982f) {
                        (*(MarcadiaGroundProbeHero *)&hero).unk_328[i] = side_tilt.y;
                    }
                    if (-0.7853982f < side_tilt.x && side_tilt.x < 0.7853982f) {
                        (*(MarcadiaGroundProbeHero *)&hero).unk_330[i] = side_tilt.x;
                    }
                } else {
                    (*(MarcadiaGroundProbeHero *)&hero).unk_320[i] = 0.0f;
                    (*(MarcadiaGroundProbeHero *)&hero).unk_328[i] = hero.ground_pitch;
                    (*(MarcadiaGroundProbeHero *)&hero).unk_330[i] = hero.ground_roll;
                }
            }
        }
    }
}
/* localdecomp:end func_L04_004FE9E0 */
