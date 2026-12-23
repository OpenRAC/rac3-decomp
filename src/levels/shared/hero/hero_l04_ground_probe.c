#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_l04_ground_probe.h"

/* localdecomp:start func_L04_004FE9E0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    u8 *moby;          /* 0x18 */
    s32 count;         /* 0x1C */
    vu0_v4 pos;        /* 0x20 */
    u8 pad30[0x10];
    vu0_v4 normal;     /* 0x40 */
} MarcadiaGroundProbeHit;

typedef struct {
    u8 pad0[0x80];
    vu0_v4 v80;        /* 0x80 */
    u8 pad90[0x20];
    vu0_v4 vB0;        /* 0xB0 */
    u8 padC0[0x1C4];
    f32 f284;          /* 0x284 */
    u8 pad288[0x38];
    vu0_v4 v2C0;             /* 0x2C0 */
    vu0_v4 v2D0;             /* 0x2D0 */
    vu0_v4 v2E0;             /* 0x2E0 */
    vu0_v4 v2F0;             /* 0x2F0 */
    vu0_v4 v300;             /* 0x300 */
    vu0_v4 v310;             /* 0x310 */
    f32 f320[2];             /* 0x320 */
    f32 f328[2];             /* 0x328 */
    f32 f330[2];             /* 0x330 */
    f32 f338;                /* 0x338 */
    f32 ground_clearance; /* 0x33C */
    f32 ground_slope;        /* 0x340 */
    f32 f344;                /* 0x344 */
    f32 f348;                /* 0x348 */
    f32 f34C;                /* 0x34C */
    f32 water_height;        /* 0x350 */
    f32 f354;                /* 0x354 */
    s32 i358;                /* 0x358 */
    u8 *ground_moby;         /* 0x35C */
    s32 ground_frames;       /* 0x360 */
    u8 pad364[6];
    s16 h36A;          /* 0x36A */
    s16 h36C;          /* 0x36C */
    s16 h36E;          /* 0x36E */
    u8 pad370[0xFC];
    u8 b46C;           /* 0x46C */
    u8 pad46D[0x783];
    u8 *pBF0;          /* 0xBF0 */
    u8 padBF4[0x87C];
    s16 h1470;         /* 0x1470 */
    u8 pad1472[0xD];
    u8 b147F;          /* 0x147F */
    u8 pad1480[0x6F0];
    s32 i1B70;         /* 0x1B70 */
    u8 pad1B74[0xA4C];
    void *p25C0;       /* 0x25C0 */
    u8 pad25C4[8];
    s32 i25CC;         /* 0x25CC */
    u8 pad25D0[0x24];
    u8 b25F4;          /* 0x25F4 */
} MarcadiaGroundProbeHero;

extern MarcadiaGroundProbeHero hero;
extern MarcadiaGroundProbeHit coll_hit_result;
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
    u8 *p;

    hero.h36E++;
    qzero(&hero.v2F0);
    hero.h36C++;
    hero.v2C0.z = 1.0f;
    hero.ground_clearance = 32.0f;
    hero.v2C0.x = 0.0f;
    hero.v2C0.y = 0.0f;
    hero.ground_slope = 0.0f;
    hero.f338 = 0.0f;
    hero.h36A = 0;
    hero.ground_moby = 0;
    if (hero.i358 != 0) {
        hero.i358++;
    }
    depth = hero.f284 * 2.2f;
    if (hero.i25CC == 2) {
        depth = hero.f284 * 2.9f;
    }
    if (hero_hand_blocks_firing()) {
        depth = 0.0f;
    }
    hero_vertical_probe_points(&line_start, &line_end, 1, depth, -48.0f);
    if (coll_line(&line_start, &line_end, 2, hero.p25C0, 0)) {
        hero.b147F = coll_hit_footstep_set();
        if (coll_hit_result.moby != 0) {
            hero.b147F = 0;
            if (level_current == 2) {
                if (*(s16 *)(coll_hit_result.moby + 0xAA) == 0x18C6) hero.b147F = 2;
                if (*(s16 *)(coll_hit_result.moby + 0xAA) == 0x18AF) hero.b147F = 2;
            }
            if (level_current == 5) {
                if (*(s16 *)(coll_hit_result.moby + 0xAA) == 0x1607) hero.b147F = 2;
                if (*(s16 *)(coll_hit_result.moby + 0xAA) == 0x1681) hero.b147F = 2;
                if (*(s16 *)(coll_hit_result.moby + 0xAA) == 0x15F7) hero.b147F = 2;
                if (*(s16 *)(coll_hit_result.moby + 0xAA) == 0x16BB) hero.b147F = 3;
            }
            if (level_current == 8) {
                if (*(s16 *)(coll_hit_result.moby + 0xAA) == 0x1A44) hero.b147F = 2;
            }
            if (level_current == 10) {
                if (*(s16 *)(coll_hit_result.moby + 0xAA) == 0x1645) hero.b147F = 3;
                if (*(s16 *)(coll_hit_result.moby + 0xAA) == 0x162E) hero.b147F = 1;
            }
            if (level_current == 21) {
                if (*(s16 *)(coll_hit_result.moby + 0xAA) == 0x1BA9) hero.b147F = 3;
            }
        }
        hero.h1470 = collision_hit_material();
        if (hero.h1470 == 0) {
            hero.water_height = surface_height_at(&coll_hit_result.pos, &hero.v2D0);
            if (hero.v80.z < hero.water_height && hero.i358 <= 0) {
                hero.i358 = 1;
            }
            if (!coll_line(&line_start, &line_end, 0x24, hero.p25C0, 0)) goto end;
            hero.b147F = coll_hit_footstep_set();
        }
        if (hero.h1470 == 3) {
            hero.f354 = coll_hit_result.pos.z;
            line_start.z = coll_hit_result.pos.z - 0.01f;
            if (!coll_line(&line_start, &line_end, 4, hero.p25C0, 0)) goto end;
        }
        if (hero.h1470 == 11) {
            hero.f354 = coll_hit_result.pos.z;
        } else {
            if (coll_hit_result.moby != 0) {
                if (moby_is_class_500_to_540(coll_hit_result.moby)) hero.h36A = 1;
                p = moby_damage_record(coll_hit_result.moby);
                if (p != 0 && (*(u16 *)(p + 0x1E) & 8)) hero.h36A = 1;
                p = moby_moving_collision(coll_hit_result.moby);
                if (p != 0 && (*(s32 *)(p + 0x3C) & 8)) hero.h36A = 1;
            }
            if (coll_hit_result.count > 0) {
                *(vu0_q *)&hero.v2F0 = *(vu0_q *)&coll_hit_result.pos;
                hero.f338 = coll_hit_result.pos.z;
                if (level_custom_gravity) {
                    hero.f338 = gravity_height_at(&coll_hit_result.pos);
                }
                hero.ground_clearance = vec_distance(&hero.v80, &hero.v2F0);
                hero.ground_moby = coll_hit_result.moby;
                func_0012FE98(&hero.v2C0, &coll_hit_result.normal);
                hero.ground_slope = hero_frame_angle_from_up(&coll_hit_result.normal);
                hero.f34C = fast_atan2(coll_hit_result.normal.x, coll_hit_result.normal.y);
                vec_sub_ba(&delta, &hero.v2F0, &hero.v80);
                if (0.0f < vec3_dot(&delta, &hero.v2C0)) {
                    hero.ground_clearance = -hero.ground_clearance;
                }
                if (hero.ground_clearance < 0.02f) {
                    hero.h36C = 0;
                    if (hero.ground_slope <= 0.87266463f || hero.b25F4 != 0) {
                        hero.h36E = 0;
                        hero.pBF0 = coll_hit_result.moby;
                    }
                }
            }
        }
    }
end:
    if (hero.v80.z > hero.water_height) {
        hero.i358 = 0;
    }
    if (hero.h36E != 0) {
        hero.ground_frames = 0;
    } else {
        hero.ground_frames++;
        hero.v300 = hero.v2F0;
        if (hero_was_in_state_within(0x38, 0x64) == 0) {
            hero.i1B70 = 0;
        }
    }
    qzero(&hero.v2E0);
    switch (hero.b25F4) {
    case 0:
        hero.v2E0.z = -1.0f;
        break;
    case 1:
        if (hero.v310.w != 0.0f) {
            approach_float(&hero.v310.w, 0.0f, 1.0f);
            *(vu0_q *)&hero.v2E0 = *(vu0_q *)&hero.v310;
            vec_scale(&hero.v2C0, &hero.v2E0, -1.0f);
        } else {
            *(vu0_q *)&hero.v2E0 = *(vu0_q *)&hero.v2C0;
            vec_scale(&hero.v2E0, &hero.v2E0, -1.0f);
        }
        break;
    case 2:
        scale = -1.0f;
        if (0.0f < hero.vB0.w) {
            scale = 1.0f;
        }
        vec_sub_ab(&hero.v2E0, &hero.vB0, &hero.v80);
        vec_set_length(&hero.v2E0, &hero.v2E0, scale);
        break;
    }
    hero.f344 = 0.0f;
    hero.f348 = 0.0f;
    hero.f330[0] = 0.0f;
    hero.f330[1] = 0.0f;
    hero.f328[0] = 0.0f;
    hero.f328[1] = 0.0f;
    hero.f320[0] = 0.0f;
    hero.f320[1] = 0.0f;
    if (hero.ground_clearance < 0.25f) {
        state_type = hero.i25CC;
        if (state_type == 0 || state_type == 12 || state_type == 9 || state_type == 7 || (state_type == 4 && hero.b46C != 0) || state_type == 1) {
            hero_local_tilt_angles(&hero.v2C0, &delta);
            if (-0.7853982f < delta.y && delta.y < 0.7853982f) {
                hero.f344 = delta.y;
            }
            if (-0.7853982f < delta.x && delta.x < 0.7853982f) {
                hero.f348 = delta.x;
            }
            for (i = 0; i < 2; i++) {
                depth = 1.5707964f;
                if (i == 1) {
                    depth = -depth;
                }
                hero_point_in_front(&side_start, 0.2f, depth, 1, 0.45f);
                hero_point_in_front(&side_end, 0.2f, depth, 1, -0.45f);
                if (coll_line(&side_start, &side_end, 0x22, hero.p25C0, 0)) {
                    if (level_custom_gravity) {
                        hero.f320[i] = gravity_height_at(&coll_hit_result.pos) - gravity_height_at(&hero.v2F0);
                    } else {
                        hero.f320[i] = coll_hit_result.pos.z - hero.f338;
                    }
                    if (0.4f < fabs_asm(hero.f320[i])) {
                        hero.f320[i] = 0.0f;
                    }
                    func_0012FE98(&side_normal, &coll_hit_result.normal);
                    hero_local_tilt_angles(&side_normal, &side_tilt);
                    if (-0.7853982f < side_tilt.y && side_tilt.y < 0.7853982f) {
                        hero.f328[i] = side_tilt.y;
                    }
                    if (-0.7853982f < side_tilt.x && side_tilt.x < 0.7853982f) {
                        hero.f330[i] = side_tilt.x;
                    }
                } else {
                    hero.f320[i] = 0.0f;
                    hero.f328[i] = hero.f344;
                    hero.f330[i] = hero.f348;
                }
            }
        }
    }
}
/* localdecomp:end func_L04_004FE9E0 */
