#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    f32 roll;       /* 0x10: grows by 1 degree a frame */
    u8 pad14[0x10];
    s32 tracer;     /* 0x24: draws the tracer */
    f32 flown;      /* 0x28: u */
} N60Draw_003DFF48;

typedef struct {
    f32 u;
    f32 v;
} UV_003DFD68;
typedef struct {
    vu0_v4 p[4];
    s32 c[4];
    UV_003DFD68 uv[4];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} Q_003DFD68;

typedef struct { u8 p0[0x10]; vu0_v4 pos; u8 p20[0x48]; vu0_v4 *vel; } M_003E0360;
typedef struct { u8 p0[1]; u8 b1; u8 p2[0xEE]; } T_003E0360;

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    s128 velocity;
    f32 phase;
    s32 ticks;
    s32 owner;
    f32 damage;
    s32 flags;
    s32 x24;
    s32 x28;
} BulletVars_003DF890;

/* localdecomp:start func_L09_003DF890 */
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_004AA7E8(u8 *a0, s32 a1);
extern f32 func_00382538(void);

/* Spawns a vehicle bullet (class 0x1B4E) at pos with the given velocity, damage and damage flags
   on behalf of owner, hidden from normal drawing. Returns it, or 0 if no moby is free. */
u8 *func_L09_003DF890(s32 owner, s128 *pos, s128 *velocity, f32 damage, s32 flags)
{
    u8 *bullet = func_003C24B0(0x1B4E, 0x80);
    BulletVars_003DF890 *vars;
    if (bullet != 0) {
        s32 opaque = 0xFF;
        bullet[0x20] = 0;
        *(u16 *)(bullet + 0x32) = opaque;
        bullet[0x30] = opaque;
        vars = *(BulletVars_003DF890 **)(bullet + 0x68);
        *(s128 *)(bullet + 0x10) = *pos;
        vars->velocity = *velocity;
        vars->flags = flags;
        vars->owner = owner;
        vars->phase = func_00382538();
        vars->damage = damage;
        vars->ticks = 0;
        vars->x28 = 0;
        *(void **)(bullet + 0x98) = 0;
        *(u16 *)(bullet + 0x34) = (*(u16 *)(bullet + 0x34) | 0x41) & ~0x1000;
        func_L01_004AA7E8(bullet, 1);
    }
    return bullet;
}
/* localdecomp:end func_L09_003DF890 */

/* localdecomp:start func_L09_003DF968 */
#include "vu0.h"
typedef struct {
    vu0_v4 dir;
    s32 owner;
    u8 pad14[4];
    u8 b18, b19;
    s16 classid;
    s32 flags;
    u8 pad24[0xC];
} Hit_003DF968;
typedef struct {
    vu0_v4 velocity;
    f32 phase;
    s32 ticks;
    u8 *owner;
    f32 damage;
    s32 flags;
    s32 tracer;
    f32 flown;
} Vars_003DF968;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x68-0x21];
    Vars_003DF968 *vars;
    u8 pad6C[0xAA-0x6C];
    u16 classid;
} Moby_003DF968;
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_003D4D00(void *, s32, void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern f32 *func_00382348(void *);
extern void func_L09_003E0140(f32 *);
extern void func_003C2880(void *);
extern s32 func_0038DC20(void *, f32);
extern void func_L01_00404A10(void *, void *);
extern void func_L09_003DFF48(u8 *);
extern void func_L09_003E0360(M_003E0360 *, vu0_v4 *, vu0_v4 *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_L09_001E98C0[];

/* a vector assignment: one 16-byte lq/sq copy */
static __inline__ void copy_003DF968(vu0_v4 *d, vu0_v4 *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Update of the vehicle bullet: moves it, removes it outside the level, and on hitting something
   damages the area, throws sparks and removes it, counting a kill for the owning vehicle so its
   gunner can react. */
void func_L09_003DF968(u8 *moby) {
    Moby_003DF968 *bullet = (Moby_003DF968 *)moby;
    vu0_v4 prev_pos;
    vu0_v4 pos;
    Hit_003DF968 hit;
    Vars_003DF968 *vars = bullet->vars;
    u8 *victim;
    u8 *owner;
    f32 *record;
    switch (bullet->state) {
    case 0:
        copy_003DF968(&prev_pos, &bullet->pos);
        vec_add_ba(&bullet->pos, &vars->velocity, &bullet->pos);
        if (bullet->pos.x < 2.0f || bullet->pos.x > 1021.0f ||
            bullet->pos.y < 2.0f || bullet->pos.y > 1021.0f ||
            bullet->pos.z < 2.0f || bullet->pos.z > 1021.0f) {
            func_003C2880(moby);
            return;
        }
        vars->ticks += 1;
        if (func_003D3CB0(&prev_pos, moby+0x10, 0, moby, 0)) {
            copy_003DF968(&bullet->pos, (vu0_v4 *)(D_L09_001E98C0 + 0x20));
            bullet->state = 1;
            copy_003DF968(&pos, &vars->velocity);
            func_0038CE20(&pos, &pos, 0.5f);
            pos.w = 5627.925f;
            func_L01_00446760(&hit, moby, vars->flags, vars->damage, &pos);
            hit.owner = (s32)vars->owner;
            hit.b19 = 1;
            hit.classid = bullet->classid;
            hit.b18 = 0;
            victim = *(u8 **)(D_L09_001E98C0 + 0x18);
            if (victim != 0) {
                if (*(s16 *)(victim+0xAA) == 0x18BE || *(s16 *)(victim+0xAA) == 0x1ADE ||
                    *(s16 *)(victim+0xAA) == 0 || victim == vars->owner) {
                    vec_add_ab(&bullet->pos, &vars->velocity, &bullet->pos);
                    bullet->state = 0;
                    break;
                }
            }
            if (victim != 0) {
                owner = vars->owner;
                if (owner != 0 && *(s16 *)(owner+0xAA) == 0x1A17) {
                    record = func_00382348(victim);
                    if (record != 0 && record[0] <= vars->damage) {
                        u8 *owner_vars = *(u8 **)(vars->owner + 0x68);
                        *(u16 *)(owner_vars+0x78E) += 1;
                    }
                }
                func_003D4D00(D_L09_001E98C0 + 0x20, 0, moby, &hit, 1.0f);
            } else {
                func_003D4D00(D_L09_001E98C0 + 0x20, 0, moby, &hit, 0.6f);
            }
            func_L09_003E0140((f32 *)(moby + 0x10));
            func_003C2880(moby);
            return;
        }
        break;
    case 1:
        func_0038CF68(vars, vars, -0.1f);
        vec_add_ba(&pos, moby+0x10, vars);
        func_L01_003303B8(&pos, 0, 5, 2, 2, 2, 2, 0, 0.14f, 0.0f, 0.0f, 0.0f,
            0, 1, 0, 0, 1, 0, 0x01010000, 0, 0x399EF7, 0x93F7, 0x409FFF, 0x90FF,
            0x9FFF, 0x3094FF, 0x7F205F7F, 0x28005F7F, 0x30DFFF, 0);
        func_003C2880(moby);
        return;
    }
    copy_003DF968(&pos, &bullet->pos);
    pos.w = 0.5f;
    if (func_0038DC20(&pos, 96.0f) > 0) {
        func_L01_00404A10(func_L09_003DFF48, moby);
        copy_003DF968(&hit.dir, &bullet->pos);
        func_L09_003E0360((M_003E0360 *)moby, &hit.dir, &prev_pos);
    }
}
/* localdecomp:end func_L09_003DF968 */

/* localdecomp:start func_L09_003DFD68 */
#include "vu0.h"


extern u8 D_L09_001E2B00[];
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_003D2DA0(void *, void *, s32);

/* Draws the bullet's tracer: a textured quad stretched back along its velocity and turned toward
   the camera, with a random width and length each frame. */
void func_L09_003DFD68(u8 *bullet) {
    vu0_v4 matrix[4];
    Q_003DFD68 quad;
    vu0_v4 back;
    u8 *velocity = *(u8 **)(bullet + 0x68);
    f32 half_width;
    f32 length;
    s32 i;

    half_width = func_003824E0(0.45f, 0.7f);
    length = func_003824E0(4.0f, 4.5f);
    func_0038CF68(&matrix[0], velocity, 1.0f);
    vec_sub_ba(&matrix[1], &D_L09_001E2B00[0], bullet + 0x10);
    func_0038CE90(&matrix[2], &matrix[1], &matrix[0]);
    func_0038CF68(&matrix[2], &matrix[2], half_width);
    func_0038CF68(&matrix[0], &matrix[0], length);
    matrix[0].w = 0.0f;
    matrix[1].w = 0.0f;
    matrix[2].w = 0.0f;
    func_003D93B0(&quad, 0x3F, 0, 0x80);
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        qzero(&quad.p[i]);
        quad.p[i].x = i < 2 ? 0.0f : 1.0f;
        quad.p[i].y = 0.0f;
        quad.p[i].z = (i & 1) ? 1.0f : -1.0f;
        quad.p[i].w = 1.0f;
        quad.c[i] = 0x7FFFFFFF;
    }
    func_0038CF68(&back, velocity, -3.7f);
    vec_add_ba(&matrix[3], &back, bullet + 0x10);
    matrix[3].w = 1.0f;
    func_003D2DA0(&quad, matrix, 0);
}
/* localdecomp:end func_L09_003DFD68 */

/* localdecomp:start func_L09_003DFF48 */
/* rac3 src/levels/shared/L01_0035BF48.c: func_L01_0035C8D0, matched on master */


extern f32 func_0038DAB8(f32 a, f32 b);
extern void func_003D9508(u8 *pos, s32 texture, u32 colour, s32 blend, f32 half, f32 push, f32 roll);
extern f32 func_00382538(void);
extern f32 func_0038CEA8(void *);
extern void func_L09_003DFD68(u8 *bullet);

/* n60_bullet_draw: an N60 Storm bullet in flight, additive: three stars (57) rolling at -1.5,
   0.5 and 2.5 times its roll, two yellow flames (49) at +-0.5 times it, a glow (47) at a new
   roll each frame; with the tracer, it starts once the bullet has flown 2 u. */
void func_L09_003DFF48(u8 *bullet)
{
    N60Draw_003DFF48 *vars = *(N60Draw_003DFF48 **)(bullet + 0x68);
    u8 *pos;

    pos = bullet + 0x10;
    /* 1 degree a frame */
    vars->roll = func_0038DAB8(vars->roll, 0.017453292f);
    /* grey 0x7F at alpha 0x20 */
    func_003D9508(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, func_0038DAB8(-vars->roll * 1.5f, 0.0f));
    func_003D9508(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, vars->roll * 0.5f);
    func_003D9508(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, func_0038DAB8(vars->roll * 2.5f, 0.0f));
    /* yellow (0xFF, 0xFF, 0) at alpha 0x10 */
    func_003D9508(pos, 0x31, 0x1000FFFF, 1, 0.5f, 0.08f, vars->roll * 0.5f);
    func_003D9508(pos, 0x31, 0x1000FFFF, 1, 0.5f, 0.08f, vars->roll * -0.5f);
    /* grey at alpha 0x50 */
    func_003D9508(pos, 0x2F, 0x507F7F7F, 1, 0.2f, 0.08f, func_00382538());
    if (vars->tracer != 0) {
        vars->flown += func_0038CEA8(vars);
        if (vars->flown > 2.0f) {
            func_L09_003DFD68(bullet);
        }
    }
}
/* localdecomp:end func_L09_003DFF48 */

/* localdecomp:start func_L09_003E0140 */
#include "vu0.h"

extern f32 func_0038D160(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 D_L09_001E2B00[];

/* Throws eight sparks from the point, fanned toward the camera's side. */
void func_L09_003E0140(f32 *hit_pos) {
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 vel[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 camera_yaw;
    f32 r;
    f32 pitch;
    f32 yaw;
    s32 n;
    s32 i;
    f32 size;

    vec_sub_ab(to_camera, D_L09_001E2B00, hit_pos);
    camera_yaw = func_0038D160(to_camera[0], to_camera[1]);
    for (i = 0; i < 8; i++) {
        r = func_003824E0(0.5f, 1.0f);
        n = func_L01_00443A18(1.0f, 2.0f);
        size = func_003824E0(0.05f, 0.2f) * 210000.0f;
        pitch = func_003824E0(0.0f, 1.3962634f);
        yaw = func_0038DAB8(camera_yaw, func_L01_00443A18(0.0f, 1.3962634f));
        func_00382760(vel, 0.1f * 0.2f * r, yaw, pitch);
        pos[0] = hit_pos[0] + func_L01_00443A18(0.0f, 0.1f);
        pos[1] = hit_pos[1] + func_L01_00443A18(0.0f, 0.1f);
        pos[2] = hit_pos[2] + func_L01_00443A18(0.0f, 0.1f);
        func_L01_0046A610(pos, vel, 25, 127, 0x7F7F7F, n, func_003824E0(0.05f, 0.2f) * 210000.0f, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}
/* localdecomp:end func_L09_003E0140 */

/* localdecomp:start func_L09_003E0360 */
#include "vu0.h"

extern f32 D_L09_001DF074;
__asm__(".extern D_L09_001DF074, 4");
extern u8 D_001425C0[];
extern T_003E0360 D_L09_002C5E40[];
extern u8 *D_L09_00220018[];
extern u8 *D_L09_002200EC[];
extern u8 D_001A4EC0[];
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_0013D3E0(void);
extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_00382468(s32);
extern void func_003C4C18(f32 *, f32);
extern u8 *func_L01_00465738(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
/* Leaves a trail behind the bullet: ten glowing sprites spaced along this frame's path, blue or
   orange at random, and one fire puff. */
void func_L09_003E0360(M_003E0360 *bullet, vu0_v4 *head, vu0_v4 *tail) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 drift;
    vu0_v4 trail_pos;
    vu0_v4 step;
    vu0_v4 v60;
    vu0_v4 *vel;
    f32 distance;
    f32 spark_size;
    s32 n;
    s32 i;
    spark_size = D_L09_001DF074 * 210000.0f;
    a = *head;
    vel = bullet->vel;
    b = *tail;
    distance = func_0038CEA8(vel);
    n = (s32)(distance / 0.1f);
    trail_pos = b;
    vec_sub_ab(&step, &a, &b);
    func_0038CF68(&step, &step, distance / (f32)n);
    for (i = 0; i < 10; i++) {
        s32 life = (s32)func_L01_00443A18(1.0f, 3.0f);
        s32 r;
        s32 size;
        s32 color;
        u8 *p;
        u8 v;
        T_003E0360 *e;
        T_003E0360 *e2;
        f32 s = func_003824E0(0.1f, 0.3f) * 0.020000001f;
        func_0038CE20(&drift, D_001A4EC0, -s);
        r = func_00382498(6, 0xC);
        if (func_0013D3E0() & 2) {
            size = 0x40;
            color = 0x306FFF;
            e = &D_L09_002C5E40[D_001425C0[0x2F]];
            if (e->b1 == 0) color = 0xFFFF;
        } else {
            size = 0x60;
            color = 0x2020FF;
            e2 = &D_L09_002C5E40[D_001425C0[0x2F]];
            if (e2->b1 == 0) color = 0x207F7F;
        }
        p = func_L01_004713C8(&trail_pos, &drift, (r * 5 + 2) / 6, color, life, size, 0, spark_size, spark_size * 0.05f, 0.0f, 0);
        vec_add_ab(&trail_pos, &trail_pos, &step);
        if (p != 0) {
            if (func_00382468(2))
                p[2] = D_L09_00220018[0x184 / 4][4];
            else
                p[2] = D_L09_00220018[0x184 / 4][5];
            p[3] = (size == 0x40) ? 0x48 : 0x44;
        }
    }
    {
        s32 color;
        s32 x;
        u8 *p;
        func_0038CE20(&v60, vel, -0.040000003f);
        color = 0x7F80DFFF;
        func_003C4C18(&v60.x, 0.120000005f);
        v60.z += 0.060000002f;
        if (func_00382468(2)) color = 0x7F407FFF;
        x = func_00382498(8, 0x11);
        p = func_L01_00465738(&bullet->pos, &v60, color, 0xFF, x, 0, -1, -1, 0, 94500.0f);
        if (p != 0) {
            *(f32 *)(p + 0x2C) = 0.0024f;
            p[2] = *D_L09_002200EC[0];
        }
    }
}
/* localdecomp:end func_L09_003E0360 */
