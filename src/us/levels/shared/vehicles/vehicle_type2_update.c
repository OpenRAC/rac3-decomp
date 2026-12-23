#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* declared by functions of L39_0052BCA8.c, which this file was cut from */
extern void moby_set_state(void *, s32, s32);

/* NTSC-U counterpart of func_L39_0052BDB8 (src/levels/shared/L39_0052BDB8.c). */
/* localdecomp:start func_L39_0052B850 */
#include "vu0.h"
__asm__(".extern D_L39_002412A0, 16");
__asm__(".extern D_L39_0024ABC0, 8");
__asm__(".extern D_L39_0024ABD0, 8");
__asm__(".extern D_L39_0024ABE0, 4");
extern s32 *mp_local_player_count_us;
extern u8 hero_value_decode_table_us[];
__asm__(".extern D_L39_0024AC00, 16");
__asm__(".extern D_L39_0024AC10, 16");
__asm__(".extern D_L39_00242AB0, 16");
extern vu0_v4 D_L39_0024AC00 __attribute__((section(".sdata")));
extern vu0_v4 D_L39_0024AC10 __attribute__((section(".sdata")));
extern vu0_v4 zero_vector_mp_us __attribute__((section(".sdata")));
extern u8 vehicle_type2_camera_eye_offset_us[] __attribute__((section(".sdata")));
extern vu0_v4 D_L39_0024ABD0[] __attribute__((section(".sdata")));
extern f32 vehicle_type0_bolt_lifetime;
typedef struct {
    u8 pad0[0xA4];
    u8 bA4[4];
} PlayerCameraOptions;
extern PlayerCameraOptions mp_player_settings_us;
typedef struct {
    u8 p0[0x34];
    s32 (*f34)(void *, s32, s32, s32, s32);
} HeroVtable;
typedef struct {
    u8 p0[0x10];
    vu0_v4 v10;
    u8 p20[0x25B];
    u8 b27B;
} HeroCamera;
typedef struct {
    s32 f0;
    u8 p4[0x10];
    HeroVtable *f14;
    u8 p18[0x88];
    vu0_v4 vA0;
    vu0_v4 vB0;
    u8 pC0[0x11C2];
    u16 u1282;
    u8 p1284[0x760];
    u8 b19E4;
    u8 p19E5[0x1];
    u8 b19E6;
    u8 p19E7[0x2D];
    u8 b1A14;
    u8 p1A15[0xAB4];
    u8 b24C9;
    u8 p24CA[0x66];
    HeroCamera *f2530;
    u8 p2534[0x10];
    s32 f2544;
} Type2Driver;
typedef struct {
    u8 p0[0xBC];
    u8 bBC;
} D_0052BDB8;
typedef struct {
    u8 p0[0xB0];
    vu0_v4 vB0;
    u8 pC0[0x144];
    f32 f204;
    f32 f208;
    u8 p20C[0x24];
    vu0_v4 v230;
    u8 p240[0x4];
    f32 f244;
    f32 f248;
    u8 p24C[0x4];
    vu0_v4 v250;
    vu0_v4 v260;
    u8 p270[0x18];
    u8 b288[16];
    f32 f298;
    u8 p29C[0x34];
    D_0052BDB8 *f2D0;
    u8 p2D4[0x4];
    Type2Driver *f2D8;
    u8 p2DC[0x1C];
    u32 f2F8;
} Type2Vehicle;
typedef struct {
    u8 pad0;
    u8 active;
    u8 pad2[0xE];
    vu0_v4 transform;
    vu0_v4 scale;
    u8 pad30[0x10];
    vu0_v4 rotation;
    vu0_v4 speed;
    vu0_v4 target;
    f32 factor;
    u8 pad74[4];
    void *owner;
} JointState_0052BDB8;

/* The camera initializer writes this complete 0x150-byte record. */
typedef struct {
    u8 pad0[0x30];
    vu0_v4 position;
    u8 pad40[0x4C];
    s32 f28C;
    u8 pad90[0x20];
    f32 f2B0;
    f32 f2B4;
    f32 f2B8;
    u8 padBC[4];
    vu0_v4 v2C0;
    vu0_v4 v2D0;
    s16 s2E0;
    s16 s2E2;
    void (*f2E4)(void *);
    u8 padE8[0x38];
    f32 f320;
    f32 f324;
    u8 pad128[4];
    s32 f32C;
    u8 pad130[8];
    s32 f338;
    u8 pad13C[4];
    vu0_v4 position140;
} CameraState_0052BDB8;

typedef struct {
    f32 *f0;
    u8 p4[0x6C];
    f32 f70;
    s16 s74;
    u8 p76[0x8];
    u8 b7E;
    u8 p7F[0x1];
    f32 f80;
    u8 p84[0x1E];
    u8 bA2;
    u8 pA3[0x1D];
    Type2Driver *fC0;
    u8 pC4[0xC];
    JointState_0052BDB8 jointD0;
    JointState_0052BDB8 joint150;
    u8 pad1D0[0x10];
    f32 f1E0;
    u8 p1E4[0x4];
    f32 f1E8;
    u8 p1EC[0x8];
    s32 f1F4;
    Type2Vehicle *f1F8;
    s32 f1FC;
    CameraState_0052BDB8 camera;
} Type2VehiclePvars;
typedef struct {
    u8 p0[0x10];
    vu0_v4 v10;
    u8 b20;
    u8 p21[0x3];
    u8 *f24;
    u8 p28[0x8];
    u8 b30;
    u8 p31[0x1];
    s16 s32;
    u16 u34;
    u8 p36[0x2C];
    u8 b62;
    u8 p63[0x5];
    Type2VehiclePvars *f68;
    u8 p6C[0x24];
    Type2Vehicle *f90;
    u8 p94[0x2A];
    u8 bBE;
    u8 pBF[0x1];
    vu0_v4 transform[3];
    vu0_v4 vF0;
} Type2VehicleMoby;

typedef union { u8 b[8]; u32 w[2]; vu0_v4 v; } HeroValueBuf;

static __inline__ u32 Dec_0052BDB8(u8 *q, HeroValueBuf *buf) {
    u32 r;
    s32 n;
    s32 m;
    s32 k;
    s32 i;
    u8 *d;

    if (*q == 0) {
        r = 0;
    } else {
        n = *q;
        m = n + 1;
        k = ((s32)q - n) & 7;
        d = buf->b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        buf->w[0] ^= (u32)q;
        buf->w[1] ^= buf->w[0];
        r = buf->w[1];
    }
    return r;
}

static __inline__ s32 IsState_0052BDB8(Type2Driver *p, u32 st, HeroValueBuf *buf) {
    u8 r;

    if (p->f2530 != 0) {
        r = 0;
        if (p->f2530->b27B != 0 && (Dec_0052BDB8(&p->b19E4, buf) ^ st) == 0) {
            r |= 1;
        }
    } else {
        r = 0;
    }
    return r;
}
extern void func_003BD360(s32);
extern f32 height_above_ground(void *, void *, void *);
extern void func_L39_00619A68(u32, s32);
extern void vehicle_type2_reset(void *);
extern void vehicle_class_register(s32, void (*)(void *), s32, s32, s32, s32, s32, s32);
extern Type2Vehicle *vehicle_create(s32, void *, u32, s32, s32, f32);
extern s32 hero_local_index(void *);
extern void func_003888C8(void *, void *, void *);
extern void fps_cam_init_us(CameraState_0052BDB8 *, vu0_q *, s32, f32, f32);
extern void camera_scripted_set_mp(s32, void *, void *, s32, s32, s32);
extern f32 func_00388770(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 func_003BEC60(f32 *, f32 *, f32, f32, f32, f32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 moby_state_entered(void *);
extern f32 vec_move_towards(f32, u8 *, u8 *);
extern f32 angle_spring(f32 *, f32 *, s32, f32, f32, f32, f32);
extern void joint_layer_drive(void *, JointState_0052BDB8 *, void *, f32, f32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, f32, f32, s32, s32, f32, f32, f32, f32, f32);
extern void moby_aim_point_mp(u8 *, u8 *, void *);
extern s32 func_003894A0(s32, s32, f32);
extern f32 func_003887C8(void *, void *);
extern void vehicle_guber_event_new(void *, s32, u16, s32);
extern void vehicle_spawn_smoke(void *, void *);
extern void sound_stop_mp(s32);
extern void vehicle_type2_release_driver(void *);
/* Retail supplies a mode in a1. This callback only reads the object. */
extern void vehicle_type2_camera_update(void *, s32);
extern void vehicle_type2_animate(void *);
extern void vehicle_type2_fire(void *);
extern void vehicle_type2_seat_driver(void *);
extern void mp_auto_aim_search(void *);
extern u8 mp_sound_state_us[];

void func_L39_0052B850(Type2VehicleMoby *o) {
    Type2VehiclePvars *st = o->f68;
    Type2Vehicle *g = st->f1F8;
    Type2Driver *p;
    vu0_v4 vc;
    HeroValueBuf tm;
    vu0_v4 vb;

    if (st->bA2 == 1) {
        func_003BD360((s32)o);
        return;
    }
    p = 0;
    if (g != 0) {
        p = g->f2D8;
        if (p != 0) {
            st->fC0 = p;
        }
    }
    if (*mp_local_player_count_us >= 2) {
        o->b62 = 1;
    }
    switch (o->b20) {
    case 0: {
        Type2VehiclePvars *t = o->f68;
        t->f0 = &t->f70;
        o->u34 |= 0x5020;
        t->s74 = 0x32;
        t->b7E = 3;
        t->f70 = 50.0f;
        t->f80 = 2.0f;
        o->f24[0x46] = 5;
        height_above_ground(&o->v10, o, &o->v10);
        o->bBE &= 0xE7;
        func_L39_00619A68((u32)o, -1);
        vehicle_class_register(2, vehicle_type2_reset, 0, 0, 0, 0, 0, 0);
        g = vehicle_create(2, o, 0xFFFFFFFF, 3600, 0x17100008, 2.0f);
        t->f1F8 = g;
        o->f90 = g;
        o->s32 = 0x1FF;
        o->b30 = 0xFF;
        vehicle_type2_reset(o);
        moby_set_state(o, 1, -1);
        break;
    }
    case 1:
    case 5:
        if (o->b20 == 1) {
            if (hero_local_index(g->f2D8) >= 0) {
                func_003888C8(&tm.v, &D_L39_0024AC00, o->transform);
                vec_add_ab(&tm.v, &tm.v, &o->v10);
                p->f14->f34(p, 0x8F, 1, 0, 1);
                st->f1FC = p->b24C9;
                camera_scripted_set_mp(p->b24C9, p->f2530, &p->f2530->v10, 3, 0x3C, 0);
                func_003888C8(&vb, vehicle_type2_camera_eye_offset_us, o->transform);
                vec_add_ba(&vb, &vb, &o->v10);
                fps_cam_init_us(&st->camera, (vu0_q *)&vb, (s32)o, o->vF0.z, 0.0f);
                st->camera.s2E0 = 1;
                if (mp_player_settings_us.bA4[g->f2D8->f2544] == 0) {
                    st->camera.s2E0 = 9;
                }
                st->camera.f2B4 = 1.0471976f;
                st->camera.f2B8 = -0.87266463f;
                st->camera.v2D0.y = vehicle_type0_bolt_lifetime * 0.017453292f;
                st->camera.f320 = 120.0f;
                st->camera.f324 = func_00388770(D_L39_0024ABD0);
                st->camera.s2E2 = p->u1282;
                st->camera.f32C = p->b24C9;
                st->camera.f338 = p->f2544;
                st->camera.f2E4 = mp_auto_aim_search;
                st->camera.v2C0 = D_L39_0024ABD0[0];
                st->camera.v2D0 = zero_vector_mp_us;
                moby_set_state(o, 2, -1);
                break;
            } else {
                if (g->f2D8 != 0) {
                    *(vu0_q *)&g->v250 = *(vu0_q *)&o->v10;
                    func_003888C8(&vc, &D_L39_0024AC10, o->transform);
                    vec_add_ab(&g->v250, &g->v250, &vc);
                    *(vu0_q *)&g->v260 = *(vu0_q *)&o->vF0;
                    g->f2D8->f14->f34(g->f2D8, 0x8F, 1, 0, 1);
                    moby_set_state(o, 3, -1);
                }
            }
        }
        if (fabs_asm(o->v10.z - g->f298 + 1.0f) > 0.01f) {
            func_003BEC60(&o->v10.z, &st->f1E8, g->f298 - 1.0f, 0.00055555557f, 0.00055555557f, 0.033333335f);
        }
        break;
    case 2:
        if (moby_state_entered(o) != 0) {
            moby_play_sound_mp(3, 0, o);
            st->f1E0 = 0;
        }
        func_003BEC60(&o->v10.z, &st->f1E8, g->f298, 0.0016666667f, 0.0016666667f, 0.100000009f);
        if (g->f2D8 == 0 || (u8)IsState_0052BDB8(g->f2D8, 0x31, &tm)) {
            if (g->f2D8 != 0 && (u8)IsState_0052BDB8(g->f2D8, 0x31, &tm) && g->f2D8->b1A14 != 0) {
                vehicle_guber_event_new(g, g->f2D8->f0, 4, -1);
            }
            vehicle_type2_release_driver(o);
            moby_set_state(o, 1, -1);
            if (st->f1F4 != -1) {
                u8 *e = mp_sound_state_us + st->f1F4 * 128;
                if (*(void **)(e + 0xDC) == o && e[0xD0] != 0) {
                    sound_stop_mp(st->f1F4);
                }
            }
            st->f1F4 = -1;
        } else {
            vehicle_type2_camera_update(o, 0);
            vehicle_type2_animate(o);
            vehicle_type2_fire(o);
            vehicle_type2_seat_driver(o);
            if (fabs_asm(o->v10.z - g->f298) <= st->f1E8) {
                moby_set_state(o, 4, -1);
            }
        }
        break;
    case 3:
        vec_move_towards(0.033333335f, (u8 *)&o->v10, (u8 *)&g->vB0);
        angle_spring(&o->vF0.z, (f32 *)g->b288, 0, g->f208, 0.025f, 0.15f, 0.052359883f);
        if (g->f2D8 == 0) {
            moby_set_state(o, 1, -1);
        } else {
            func_003888C8(&tm.v, &D_L39_0024AC00, o->transform);
            vec_add_ab(&tm.v, &tm.v, &o->v10);
            *(vu0_q *)&g->v250 = *(vu0_q *)&tm.v;
            *(vu0_q *)&g->f2D8->vA0 = *(vu0_q *)&tm.v;
            *(vu0_q *)&g->v260 = *(vu0_q *)&o->vF0;
            *(vu0_q *)&g->f2D8->vB0 = *(vu0_q *)&o->vF0;
        }
        st->jointD0.target.z = g->f204;
        st->joint150.target.z = g->f204;
        joint_layer_drive(o, &st->jointD0, (void *)2, 0.01f, 0.15f);
        joint_layer_drive(o, &st->joint150, (void *)3, 0.01f, 0.15f);
        break;
    case 4:
        if (g->f2D0->bBC == 10) break;
        if (st->camera.f2B0 >= 0.9f) {
            f32 t;
            f32 f;
            u32 c;
            reticle_marker_add(st->f1FC, o, 0x600F0FFF, 0, 0x21, 1.0f, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            moby_aim_point_mp((u8 *)st->camera.f28C, (u8 *)&tm.v, 0);
            t = (st->camera.f2B0 - 0.9f) / (1.0f - 0.9f);
            if (t > 1.0f) {
                t = 1.0f;
            } else if (t < 0.0f) {
                t = 0.0f;
            }
            c = func_003894A0(0xFF0FFFFF, 0xFF0F0FFF, t);
            f = func_003887C8(&st->camera.position, &tm.v);
            reticle_marker_add(st->f1FC, o, c, &tm.v, 0x26, fabs_asm(0.9f - f / 150.0f * 0.65f), 0.0f, -1, 4,
                              90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            reticle_marker_add(st->f1FC, o, 0x600FFF0F, 0, 0x21, 1.0f, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
        if (g->f2D8 == 0 || (u8)IsState_0052BDB8(g->f2D8, 0x31, &tm) || (Dec_0052BDB8(&g->f2D8->b19E6, &tm) ^ 0x14) == 0) {
            if (g->f2D8 != 0 && g->f2D8->b1A14 != 0 &&
                ((u8)IsState_0052BDB8(g->f2D8, 0x31, &tm) || (Dec_0052BDB8(&g->f2D8->b19E6, &tm) ^ 0x14) == 0)) {
                vehicle_guber_event_new(g, g->f2D8->f0, 4, -1);
            }
            vehicle_type2_release_driver(o);
            moby_set_state(o, 1, -1);
            if (st->f1F4 != -1) {
                u8 *e = mp_sound_state_us + st->f1F4 * 128;
                if (*(void **)(e + 0xDC) == o && e[0xD0] != 0) {
                    sound_stop_mp(st->f1F4);
                }
            }
            st->f1F4 = -1;
        } else {
            vehicle_type2_camera_update(o, 1);
            vehicle_type2_animate(o);
            vehicle_type2_fire(o);
            vehicle_type2_seat_driver(o);
            *(vu0_q *)&g->v230 = *(vu0_q *)&o->v10;
            g->f248 = o->vF0.z;
            g->f244 = st->f1E0;
            g->f2F8 |= 0x800;
        }
        break;
    case 6:
    case 7:
        break;
    }
    vehicle_spawn_smoke(g, o);
}
/* localdecomp:end func_L39_0052B850 */
