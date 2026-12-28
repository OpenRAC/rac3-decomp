#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"

/* NTSC-U version of `hero_l04_ground_probe`. Constants changed from PAL to NTSC-U: 100 -> 120. */
/* localdecomp:start func_L04_004FA8C0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    u8 *moby;          /* 0x18 */
    s32 count;         /* 0x1C */
    vu0_v4 pos;        /* 0x20 */
    u8 pad30[0x10];
    vu0_v4 normal;     /* 0x40 */
} S_4FE9E0;

typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;        /* 0x80 */
    u8 pad90[0x20];
    vu0_v4 unk_B0;        /* 0xB0 */
    u8 padC0[0x1C4];
    f32 radius;          /* 0x284 */
    u8 pad288[0x38];
    vu0_v4 ground_normal;       /* 0x2C0 */
    vu0_v4 water_surface_normal;       /* 0x2D0 */
    vu0_v4 down;       /* 0x2E0 */
    vu0_v4 ground_point;       /* 0x2F0 */
    vu0_v4 last_ground;       /* 0x300 */
    vu0_v4 gravity_dir_override;       /* 0x310 */
    f32 unk_320[2];       /* 0x320 */
    f32 unk_328[2];       /* 0x328 */
    f32 unk_330[2];       /* 0x330 */
    f32 ground_z;          /* 0x338 */
    f32 ground_clearance;          /* 0x33C */
    f32 ground_slope;          /* 0x340 */
    f32 ground_pitch;          /* 0x344 */
    f32 ground_roll;          /* 0x348 */
    f32 downhill_yaw;          /* 0x34C */
    f32 water_height;          /* 0x350 */
    f32 quicksand_height;          /* 0x354 */
    s32 in_water_frames;          /* 0x358 */
    u8 *ground_moby;          /* 0x35C */
    s32 ground_frames;          /* 0x360 */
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
} H_4FE9E0;

extern struct Hero hero_us;
extern S_4FE9E0 D_L04_001E9600_004FA8C0;
extern s32 level_current_us;
extern s32 D_L04_001D673C_004FA8C0;

extern s32 func_L01_004E5540_004FA8C0(void);
extern void func_L01_004EB918_004FA8C0(vu0_v4 *out, vu0_v4 *low, s32 mode, f32 height, f32 depth);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 func_L01_003FC760_004FA8C0(void);
extern s32 collision_hit_material_us(void);
extern f32 surface_height_at_us(void *, void *);
extern s32 moby_is_class_500_to_540_us(void *);
extern u8 *moby_damage_record_us(void *);
extern u8 *moby_moving_collision_us(u8 *);
extern f32 func_L01_0044E300_004FA8C0(void *);
extern f32 vec_distance_us(void *, void *);
extern void func_0012FE98(void *, void *);
extern f32 func_L01_0050D870_004FA8C0(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec3_dot_us(void *, void *);
extern s32 func_L01_004FC388_004FA8C0(s32, s32);
extern f32 approach_float_us(f32 *, f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void func_L01_004F02A0_004FA8C0(void *, void *);
extern void func_L01_0050D060_004FA8C0(void *target, f32 magnitude, f32 angle, s32 add_position, f32 height);

/* Probes the ground under the hero each frame: records the floor material, height above ground,
   normal, slope, water height and ground moby, updates the down direction, and probes both sides
   for foot tilt. */
void hero_l04_ground_probe_us(void) {
    vu0_v4 low;
    vu0_v4 out;
    vu0_v4 d;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 e;
    vu0_v4 f;
    f32 dist;
    f32 scale;
    s32 st;
    s32 i;
    struct HeroL04GroundProbeRecord *p;

    hero_us.air_frames++;
    qzero(&hero_us.ground_point);
    hero_us.frames_off_any++;
    hero_us.ground_normal.z = 1.0f;
    hero_us.ground_clearance = 32.0f;
    hero_us.ground_normal.x = 0.0f;
    hero_us.ground_normal.y = 0.0f;
    hero_us.ground_slope = 0.0f;
    hero_us.ground_z = 0.0f;
    hero_us.on_no_walk_moby = 0;
    hero_us.ground_moby = 0;
    if (hero_us.in_water_frames != 0) {
        hero_us.in_water_frames++;
    }
    dist = hero_us.radius * 2.2f;
    if (hero_us.state_type == 2) {
        dist = hero_us.radius * 2.9f;
    }
    if (func_L01_004E5540_004FA8C0()) {
        dist = 0.0f;
    }
    func_L01_004EB918_004FA8C0(&out, &low, 1, dist, -48.0f);
    if (coll_line_us(&out, &low, 2, hero_us.body_moby, 0)) {
        hero_us.ground_sound_class = func_L01_003FC760_004FA8C0();
        if (D_L04_001E9600_004FA8C0.moby != 0) {
            hero_us.ground_sound_class = 0;
            if (level_current_us == 2) {
                if (((struct Moby *)D_L04_001E9600_004FA8C0.moby)->oclass == 0x18C6) hero_us.ground_sound_class = 2;
                if (((struct Moby *)D_L04_001E9600_004FA8C0.moby)->oclass == 0x18AF) hero_us.ground_sound_class = 2;
            }
            if (level_current_us == 5) {
                if (((struct Moby *)D_L04_001E9600_004FA8C0.moby)->oclass == 0x1607) hero_us.ground_sound_class = 2;
                if (((struct Moby *)D_L04_001E9600_004FA8C0.moby)->oclass == 0x1681) hero_us.ground_sound_class = 2;
                if (((struct Moby *)D_L04_001E9600_004FA8C0.moby)->oclass == 0x15F7) hero_us.ground_sound_class = 2;
                if (((struct Moby *)D_L04_001E9600_004FA8C0.moby)->oclass == 0x16BB) hero_us.ground_sound_class = 3;
            }
            if (level_current_us == 8) {
                if (((struct Moby *)D_L04_001E9600_004FA8C0.moby)->oclass == 0x1A44) hero_us.ground_sound_class = 2;
            }
            if (level_current_us == 10) {
                if (((struct Moby *)D_L04_001E9600_004FA8C0.moby)->oclass == 0x1645) hero_us.ground_sound_class = 3;
                if (((struct Moby *)D_L04_001E9600_004FA8C0.moby)->oclass == 0x162E) hero_us.ground_sound_class = 1;
            }
            if (level_current_us == 21) {
                if (((struct Moby *)D_L04_001E9600_004FA8C0.moby)->oclass == 0x1BA9) hero_us.ground_sound_class = 3;
            }
        }
        hero_us.ground_type = collision_hit_material_us();
        if (hero_us.ground_type == 0) {
            hero_us.water_height = surface_height_at_us(&D_L04_001E9600_004FA8C0.pos, &hero_us.water_surface_normal);
            if (hero_us.pos.z < hero_us.water_height && hero_us.in_water_frames <= 0) {
                hero_us.in_water_frames = 1;
            }
            if (!coll_line_us(&out, &low, 0x24, hero_us.body_moby, 0)) goto end;
            hero_us.ground_sound_class = func_L01_003FC760_004FA8C0();
        }
        if (hero_us.ground_type == 3) {
            hero_us.quicksand_height = D_L04_001E9600_004FA8C0.pos.z;
            out.z = D_L04_001E9600_004FA8C0.pos.z - 0.01f;
            if (!coll_line_us(&out, &low, 4, hero_us.body_moby, 0)) goto end;
        }
        if (hero_us.ground_type == 11) {
            hero_us.quicksand_height = D_L04_001E9600_004FA8C0.pos.z;
        } else {
            if (D_L04_001E9600_004FA8C0.moby != 0) {
                if (moby_is_class_500_to_540_us(D_L04_001E9600_004FA8C0.moby)) hero_us.on_no_walk_moby = 1;
                p = moby_damage_record_us(D_L04_001E9600_004FA8C0.moby);
                if (p != 0 && (p->unk_1E & 8)) hero_us.on_no_walk_moby = 1;
                p = moby_moving_collision_us(D_L04_001E9600_004FA8C0.moby);
                if (p != 0 && (p->unk_3C & 8)) hero_us.on_no_walk_moby = 1;
            }
            if (D_L04_001E9600_004FA8C0.count > 0) {
                *(vu0_q *)&hero_us.ground_point = *(vu0_q *)&D_L04_001E9600_004FA8C0.pos;
                hero_us.ground_z = D_L04_001E9600_004FA8C0.pos.z;
                if (D_L04_001D673C_004FA8C0) {
                    hero_us.ground_z = func_L01_0044E300_004FA8C0(&D_L04_001E9600_004FA8C0.pos);
                }
                hero_us.ground_clearance = vec_distance_us(&hero_us.pos, &hero_us.ground_point);
                hero_us.ground_moby = D_L04_001E9600_004FA8C0.moby;
                func_0012FE98(&hero_us.ground_normal, &D_L04_001E9600_004FA8C0.normal);
                hero_us.ground_slope = func_L01_0050D870_004FA8C0(&D_L04_001E9600_004FA8C0.normal);
                hero_us.downhill_yaw = fast_atan2_us(D_L04_001E9600_004FA8C0.normal.x, D_L04_001E9600_004FA8C0.normal.y);
                vec_sub_ba(&d, &hero_us.ground_point, &hero_us.pos);
                if (0.0f < vec3_dot_us(&d, &hero_us.ground_normal)) {
                    hero_us.ground_clearance = -hero_us.ground_clearance;
                }
                if (hero_us.ground_clearance < 0.02f) {
                    hero_us.frames_off_any = 0;
                    if (hero_us.ground_slope <= DEG_TO_RAD(50.0f) || hero_us.gravity_mode != 0) {
                        hero_us.air_frames = 0;
                        hero_us.last_landed_moby = D_L04_001E9600_004FA8C0.moby;
                    }
                }
            }
        }
    }
end:
    if (hero_us.pos.z > hero_us.water_height) {
        hero_us.in_water_frames = 0;
    }
    if (hero_us.air_frames != 0) {
        hero_us.ground_frames = 0;
    } else {
        hero_us.ground_frames++;
        hero_us.last_ground = hero_us.ground_point;
        if (func_L01_004FC388_004FA8C0(0x38, 0x78) == 0) {
            hero_us.sink_jump_count = 0;
        }
    }
    qzero(&hero_us.down);
    switch (hero_us.gravity_mode) {
    case 0:
        hero_us.down.z = -1.0f;
        break;
    case 1:
        if (hero_us.gravity_dir_override.w != 0.0f) {
            approach_float_us(&hero_us.gravity_dir_override.w, 0.0f, 1.0f);
            *(vu0_q *)&hero_us.down = *(vu0_q *)&hero_us.gravity_dir_override;
            vec_scale_us(&hero_us.ground_normal, &hero_us.down, -1.0f);
        } else {
            *(vu0_q *)&hero_us.down = *(vu0_q *)&hero_us.ground_normal;
            vec_scale_us(&hero_us.down, &hero_us.down, -1.0f);
        }
        break;
    case 2:
        scale = -1.0f;
        if (0.0f < hero_us.gravity_point.w) {
            scale = 1.0f;
        }
        vec_sub_ab(&hero_us.down, &hero_us.gravity_point, &hero_us.pos);
        vec_set_length_us(&hero_us.down, &hero_us.down, scale);
        break;
    }
    hero_us.ground_pitch = 0.0f;
    hero_us.ground_roll = 0.0f;
    hero_us.foot_roll_left = 0.0f;
    hero_us.foot_roll_right = 0.0f;
    hero_us.foot_pitch_left = 0.0f;
    hero_us.foot_pitch_right = 0.0f;
    hero_us.foot_height_left = 0.0f;
    hero_us.foot_height_right = 0.0f;
    if (hero_us.ground_clearance < 0.25f) {
        st = hero_us.state_type;
        if (st == 0 || st == 12 || st == 9 || st == 7 || (st == 4 && hero_us.landed_frames != 0) || st == 1) {
            func_L01_004F02A0_004FA8C0(&hero_us.ground_normal, &d);
            if (-DEG_TO_RAD(45.0f) < d.y && d.y < DEG_TO_RAD(45.0f)) {
                hero_us.ground_pitch = d.y;
            }
            if (-DEG_TO_RAD(45.0f) < d.x && d.x < DEG_TO_RAD(45.0f)) {
                hero_us.ground_roll = d.x;
            }
            for (i = 0; i < 2; i++) {
                dist = DEG_TO_RAD(90.0f);
                if (i == 1) {
                    dist = -dist;
                }
                func_L01_0050D060_004FA8C0(&a, 0.2f, dist, 1, 0.45f);
                func_L01_0050D060_004FA8C0(&b, 0.2f, dist, 1, -0.45f);
                if (coll_line_us(&a, &b, 0x22, hero_us.body_moby, 0)) {
                    if (D_L04_001D673C_004FA8C0) {
                        (*(H_4FE9E0 *)&hero_us).unk_320[i] = func_L01_0044E300_004FA8C0(&D_L04_001E9600_004FA8C0.pos) - func_L01_0044E300_004FA8C0(&hero_us.ground_point);
                    } else {
                        (*(H_4FE9E0 *)&hero_us).unk_320[i] = D_L04_001E9600_004FA8C0.pos.z - hero_us.ground_z;
                    }
                    if (0.4f < fabs_asm((*(H_4FE9E0 *)&hero_us).unk_320[i])) {
                        (*(H_4FE9E0 *)&hero_us).unk_320[i] = 0.0f;
                    }
                    func_0012FE98(&f, &D_L04_001E9600_004FA8C0.normal);
                    func_L01_004F02A0_004FA8C0(&f, &e);
                    if (-DEG_TO_RAD(45.0f) < e.y && e.y < DEG_TO_RAD(45.0f)) {
                        (*(H_4FE9E0 *)&hero_us).unk_328[i] = e.y;
                    }
                    if (-DEG_TO_RAD(45.0f) < e.x && e.x < DEG_TO_RAD(45.0f)) {
                        (*(H_4FE9E0 *)&hero_us).unk_330[i] = e.x;
                    }
                } else {
                    (*(H_4FE9E0 *)&hero_us).unk_320[i] = 0.0f;
                    (*(H_4FE9E0 *)&hero_us).unk_328[i] = hero_us.ground_pitch;
                    (*(H_4FE9E0 *)&hero_us).unk_330[i] = hero_us.ground_roll;
                }
            }
        }
    }
}
/* localdecomp:end func_L04_004FA8C0 */
