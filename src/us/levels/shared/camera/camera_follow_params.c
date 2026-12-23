#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003E6120 (src/levels/shared/L01_003E5700.c). */
#include "common.h"
#include "vu0.h"
extern void camera_set_height(s32, f32, f32);
extern void camera_look_springs_h(s32, f32, f32);


/* localdecomp:start func_L01_003E42C0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E6120;

typedef struct {
    u8 pad0[0x100];
    f32 f100;
    f32 f104;
    u8 pad108[0x1A0 - 0x108];
    s32 w1A0;
} CameraHeroPad;

typedef struct {
    u8 pad0[0x40];
    u8 pos[0x10];
    u8 pad50[0xF0 - 0x50];
    u8 *wF0;
    s32 wF4;
    s32 wF8;
    s32 wFC;
    s32 w100;
    s32 w104;
    u8 pad108[0x11C - 0x108];
    s32 w11C;
    u8 pad120[0x126 - 0x120];
    s16 h126;
    u8 pad128[0x12B - 0x128];
    u8 b12B;
    u8 pad12C[0x134 - 0x12C];
    CameraHeroPad *p134;
    u8 pad138[0x144 - 0x138];
    s32 w144;
    f32 f148;
    u8 pad14C[0x2B0 - 0x14C];
} CameraHeroData;

typedef struct {
    u8 pad0[0x108];
    f32 f108[6];
    u8 pad120[0x144 - 0x120];
    struct {
        u8 *w144;
        s32 w148;
    } s144;
    u8 pad14C[4];
    CameraHeroData st;
    void (*fn400)(s32);
    u8 pad404[0x460 - 0x404];
} Ent_003E6120;

typedef struct {
    u8 pad0[0xD0];
    f32 fD0;
    u8 padD4[0x104 - 0xD4];
    f32 f104;
    u8 pad108[0x110 - 0x108];
    f32 f110;
    s32 w114;
} P60_003E6120;

typedef struct {
    u8 pad0[0x4E];
    s16 h4E;
} P210_003E6120;

typedef struct {
    u8 pad0[0x3C];
    f32 f3C;
    u8 pad40[4];
    f32 f44;
} Q210_003E6120;

typedef struct {
    s32 w0;
    u8 pad4[0xC];
    s32 w10;
} P260_003E6120;

typedef struct {
    u8 pad0[0x12];
    s16 h12;
    s16 h14;
    s16 h16;
    u8 pad18[0x130 - 0x18];
    f32 f130;
} Cam_003E6120;

typedef struct {
    s16 h0;
    s16 h2;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
} C20_003E6120;

typedef struct {
    u8 pad0[0x70];
    Cam_003E6120 *cam;
    u8 pad74[0x94 - 0x74];
    s32 player;
} Obj_003E6120;

extern Ent_003E6120 camera_transform_us[];
extern s32 D_L01_001DF890_003E42C0[] __attribute__((section(".sdata")));
extern s32 level_custom_gravity_us;
__asm__(".extern D_L01_001D673C, 16");
extern f32 camera_arm_drag_blends[] __attribute__((section(".sdata")));
extern s32 ball_touched_mobys_us[];
extern f32 D_L01_001DF6A8;
extern s32 D_L01_001DF6C4;
extern f32 D_L01_001DF6C8_003E42C0;
extern f32 D_L01_001DF6CC;
extern f32 D_L01_001DF6D0;
extern f32 D_L01_001DF6D4;
extern f32 D_L01_001DF6D8;
extern f32 D_L01_001DF6DC;
extern f32 D_L01_001DF6EC;
extern f32 D_L01_001DF6F0;
__asm__(".extern D_L01_001DF6A8, 4");
__asm__(".extern D_L01_001DF6C4, 4");
__asm__(".extern D_L01_001DF6C8_003E42C0, 4");
__asm__(".extern D_L01_001DF6CC, 4");
__asm__(".extern D_L01_001DF6D0, 4");
__asm__(".extern D_L01_001DF6D4, 4");
__asm__(".extern D_L01_001DF6D8, 4");
__asm__(".extern D_L01_001DF6DC, 4");
__asm__(".extern D_L01_001DF6EC, 4");
__asm__(".extern D_L01_001DF6F0, 4");
typedef struct {
    u8 pad0[0x1430];
    u8 *target;
} Hero_003E6120;
extern Hero_003E6120 hero_us;

extern s32 camera_volumes_update(s32 player);
extern void camera_set_distance(s32 player, s32 both, f32 distance, f32 gain);
extern void camera_set_height(s32 player, f32 height, f32 gain);
extern void camera_set_look_height(s32 idx, s32 flag, f32 a, f32 b);
extern void camera_follow_snap(s32 player, s32 a);
extern void camera_set_arm_drag(s32 player, s32 a);
extern void camera_look_springs_h(s32 player, f32 spring, f32 damping);
extern void camera_look_springs_v(s32 player, f32 spring, f32 damping);
extern void camera_no_push_back(s32 player);
extern void camera_look_blend_on(s32 player);
extern void camera_set_collision_mask(s32 player, s32 a);
extern void camera_set_arm_sweep(s32 player, f32 x, f32 y, f32 z);
extern void camera_steer_at(s32 player, void *direction, f32 speed, f32 a);
extern void camera_lock_on_turn(s32 player, void *direction, f32 speed, f32 a);
extern s32 func_003CF790(void *centre, f32 radius, s32 kinds, void *skip, s32 extra);
extern s32 func_00388398(void *);
extern s32 func_003883C8(s16 *count);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00389468(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern u8 *func_0037E0B8(s32);

static __inline__ u8 state_003E6120(u8 *m)
{
    return m[0x20];
}

void camera_follow_params_us(Obj_003E6120 *a)
{
    s32 player = a->player;
    Ent_003E6120 *ent = &camera_transform_us[player];
    CameraHeroData *st = &ent->st;
    u8 *cam = (u8 *)a->cam;
    P60_003E6120 *p60 = (P60_003E6120 *)(cam + 0x60);
    P210_003E6120 *p210 = (P210_003E6120 *)(cam + 0x210);
    P260_003E6120 *p260 = (P260_003E6120 *)(cam + 0x260);
    s32 flag = 0;
    s32 camvol;
    s32 i;
    f32 t;
    f32 v[4] __attribute__((aligned(16)));
    f32 sum;
    void *pos;
    s32 n;
    s32 k;
    Ent_003E6120 *e;
    Ent_003E6120 *e2;

    if (st->b12B == 2) {
        if (p260->w10 < 2) {
            camera_set_look_height(player, 0, D_L01_001DF6D4 * 0.75f, 0.005f);
            camera_set_distance(player, 1, D_L01_001DF6D8 * 0.75f, 0.003f);
            camera_set_height(player, D_L01_001DF6DC * 0.75f, 0.003f);
            if (*(s32 *)((u8 *)ent + 0x454) < 2) {
                f32 t1, t2, t3;
                u8 *e1D0 = (u8 *)ent + 0x1D0;
                u8 *c1 = (u8 *)a->cam;
                u8 *dd = c1 + 0x180;
                u8 *c2;
                u8 *s210;
                C20_003E6120 *c20;
                t1 = D_L01_001DF6D8 * 0.75f;
                t2 = D_L01_001DF6DC * 0.75f;
                t3 = D_L01_001DF6D4 * 0.75f;
                *(f32 *)(dd + 0x2C) = t1;
                *(f32 *)(dd + 0x30) = t2;
                p60->fD0 = t3;
                camera_follow_snap(player, 1);
                c2 = (u8 *)a->cam;
                func_003886E8(v, e1D0, -*(f32 *)(dd + 0x30));
                c20 = (C20_003E6120 *)(c2 + 0x20);
                s210 = c2 + 0x210;
                vec_add_ab(cam + 0xB0, (u8 *)ent + 0x190, v);
                vec_sub_ab(c1 + 0x180, (u8 *)a + 0x30, cam + 0xB0);
                *(V4_003E6120 *)(c1 + 0x190) = *(V4_003E6120 *)(c1 + 0x180);
                func_003886E8(v, e1D0, -p60->fD0);
                vec_add_ab(cam + 0xA0, (u8 *)ent + 0x190, v);
                *(V4_003E6120 *)(cam + 0x110) = *(V4_003E6120 *)(cam + 0xA0);
                *(V4_003E6120 *)(cam + 0xC0) = *(V4_003E6120 *)(cam + 0x60) = *(V4_003E6120 *)((u8 *)ent + 0x190);
                *(V4_003E6120 *)c2 = *(V4_003E6120 *)((u8 *)a + 0x30);
                *(V4_003E6120 *)(c2 + 0x230) = *(V4_003E6120 *)((u8 *)a + 0x30);
                *(s32 *)(s210 + 0x30) = 0;
                c20->f14 = 0.0f;
                c20->f4 = p60->fD0;
                c20->f8 = *(f32 *)(dd + 0x30);
                c20->h2 = 0;
                c20->f18 = c20->f14;
                c20->f10 = c20->f14;
                c20->fC = c20->f14;
            }
        }
        camera_no_push_back(player);
        {
            Q210_003E6120 *q = (Q210_003E6120 *)((u8 *)a->cam + 0x210);
            q->f3C = D_L01_001DF6F0 * 0.75f;
            q->f44 = D_L01_001DF6EC * 0.75f;
        }
    }
    camvol = camera_volumes_update(player);
    if (st->w100 == 0x81 || st->w100 == 0x7D || st->w100 == 0x7E || st->w100 == 0x7F || st->w100 == 0x50) {
        p210->h4E = 1;
    }
    if (st->w11C == 0 || p60->w114 != 0) {
        t = p60->f110;
        if (t > 2.0f) {
            t = 2.0f;
        }
        p60->f104 = (D_L01_001DF6A8 - 0.002f) * (t * 0.5f) + 0.002f;
        if (st->w11C != 0) {
            func_00388398(&p60->w114);
        } else {
            p60->w114 = 15;
        }
    }
    if (st->w104 == 0x1E) {
        a->cam->f130 = 0.75f;
        camera_look_springs_v(player, 0.04f, 0.2f);
    }
    if (st->wFC == 0xD && st->w144 != 0) {
        f32 ang = func_00389380(st->f148, 3.1415927f);
        v[0] = func_00388960(ang);
        v[1] = func_00388978(ang);
        v[2] = 0.0f;
        camera_steer_at(player, v, 0.20943952f, v[2]);
        camera_look_blend_on(player);
    }
    if (st->w104 == 0x11) {
        p60->fD0 = 0.25f;
        camera_set_height(player, 0.5f, 0.003f);
        D_L01_001DF890_003E42C0[player] = 0xB4;
    } else {
        camera_set_collision_mask(player, 0x14);
        D_L01_001DF890_003E42C0[player] = 0x94;
    }
    if (st->w104 == 5 && level_custom_gravity_us == 0) {
        P60_003E6120 *q60;
        flag = 1;
        q60 = (P60_003E6120 *)((u8 *)a->cam + 0x60);
        if (st->b12B == 1 && camvol == -1) {
            q60->fD0 = 0.25f;
            camera_set_height(player, 1.5f, 0.003f);
        } else {
            q60->fD0 = 0.25f;
            camera_set_height(player, 2.5f, 0.003f);
        }
    }
    if (st->w104 == 0x10) {
        p60->fD0 = 0.25f;
    }
    if (st->b12B == 1) {
        if (p260->w0 == 0 && camvol == -1) {
            camera_set_distance(player, 1, D_L01_001DF6CC, 0.003f);
            if (flag == 0) {
                p60->fD0 = D_L01_001DF6C8_003E42C0;
                camera_set_height(player, D_L01_001DF6D0, 0.003f);
            }
        }
        *(f32 *)((u8 *)a->cam + 0x24C) = 0.6f;
    }
    if (ent->fn400 != 0) {
        ent->fn400(player);
    }
    e = &camera_transform_us[player];
    if (e->s144.w144 != 0) {
        if (p260->w10 < 2) {
            if (state_003E6120(e->s144.w144) == 0xFE || state_003E6120(e->s144.w144) == 0xFD) {
                e->s144.w144 = 0;
            } else {
                if (__builtin_fabsf(st->p134->f100) >= 0.3f || __builtin_fabsf(st->p134->f104) >= 0.3f) {
                    e->s144.w148 = 0x280;
                }
                e2 = &camera_transform_us[player];
                if (e2->s144.w148 >= 0x191) {
                    func_00388398(&camera_transform_us[player].s144.w148);
                    if (e2->s144.w148 < 0x191) {
                        e2->s144.w148 = 0;
                    }
                } else {
                    e2->s144.w148 = e2->s144.w148 + 1;
                    if (e2->s144.w148 >= 0x191) {
                        e2->s144.w148 = 0x190;
                    }
                    camera_lock_on_turn(player, e2->s144.w144 + 0x10, (f32)e2->s144.w148 / 400.0f * 1.5707964f, 0.0f);
                    camera_look_blend_on(player);
                    camera_look_springs_h(player, 0.03f, 0.2f);
                }
            }
        }
    }
    if (hero_us.target != 0) {
        if ((s8)(hero_us.target)[0x20] >= 0) {
            e = &camera_transform_us[player];
            e->s144.w148 = e->s144.w148 + 1;
            if (e->s144.w148 >= 0x191) {
                e->s144.w148 = 0x190;
            }
            camera_lock_on_turn(player, hero_us.target + 0x10, (f32)e->s144.w148 / 400.0f * 1.5707964f, 0.0f);
            camera_look_blend_on(player);
            camera_look_springs_h(player, 0.03f, 0.2f);
        }
    }
    e = &camera_transform_us[player];
    if (e->s144.w144 == 0 && hero_us.target == 0) {
        e->s144.w148 = 0;
    }
    if (st->w100 == 0x86) {
        camera_look_blend_on(player);
        camera_look_springs_h(player, 1.0f, 1.0f);
        camera_look_springs_v(player, 0.06f, 0.2f);
        camera_no_push_back(player);
    }
    if (st->w100 == 0x80) {
        camera_look_springs_h(player, 0.04f, 0.2f);
        camera_steer_at(player, st->wF0 + 0xC0, 0.7853982f, 0.017453292f);
        camera_set_distance(player, 0, 3.0f, 0.003f);
        camera_set_arm_sweep(player, -1.0f, -1.0f, 0.18f);
        camera_no_push_back(player);
    }
    if (p260->w10 < 2 && st->w100 != 0x86 && st->w100 != 0x80 &&
        (st->w100 == 0x83 || st->w100 == 0x87 || st->h126 != 0) && (st->p134->w1A0 & 3) != 0) {
        camera_set_arm_drag(player, 0);
        pos = st->pos;
        camera_look_blend_on(player);
        camera_look_springs_h(player, 0.04f, 0.2f);
        {
            Cam_003E6120 *c = a->cam;
            c->h16 = 0;
            c->h12 = 0;
            c->h14 = 0;
        }
    } else if (st->w104 == 0x25) {
        camera_set_arm_drag(player, 0);
        pos = st->pos;
        camera_look_blend_on(player);
        camera_look_springs_h(player, 0.005f, 0.025f);
        {
            Cam_003E6120 *c = a->cam;
            c->h16 = 0;
            c->h12 = 0;
            c->h14 = 0;
        }
    } else {
        pos = st->pos;
        if (D_L01_001DF6C4 != 0) {
            Cam_003E6120 *c = a->cam;
            f32 t;
            sum = 0.0f;
            for (i = 0; i < 4; i++) {
                v[i] = func_00389468(ent->f108[i + 1], ent->f108[i + 2]);
                sum += v[i];
            }
            sum *= 0.25f;
            t = sum * 5.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            t = 1.0f - t;
            if (t < 0.3f) {
                c->h12 = 0x20;
            }
            if (c->h12 != 0) {
                if (func_003883C8(&c->h12)) {
                    c->h14 = 0x2d;
                }
                camera_look_blend_on(player);
                c->h16 = c->h16 + 1;
                if (c->h16 >= 0x1f) {
                    c->h16 = 0x1e;
                }
                camera_look_springs_h(player, (f32)c->h16 / 30.0f * (0.04f - 0.015f) + 0.015f, 0.2f);
                camera_arm_drag_blends[player] = 0.0f;
            } else if (c->h14 != 0) {
                func_003883C8(&c->h14);
                camera_arm_drag_blends[player] = (f32)c->h14 / 45.0f * -0.85f + 0.85f;
                c->h16 = 0;
            } else {
                c->h16 = 0;
                camera_arm_drag_blends[player] = 0.85f;
            }
        }
    }
    p260->w10 = 0;
    n = func_003CF790(pos, 15.0f, 1, st->wF0, 0);
    if (n > 0) {
        for (k = 0; k < n; k++) {
            u8 *o = func_0037E0B8(ball_touched_mobys_us[k]);
            if (o != 0 && (f32)o[0xD] != 0.0f) {
                p260->w10 = 1;
                break;
            }
        }
    }
}
/* localdecomp:end func_L01_003E42C0 */
