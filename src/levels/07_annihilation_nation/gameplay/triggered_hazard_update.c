#include "common.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003A70B0 */
s32 func_L07_003BAC00(s32, s32);
void func_L01_004450F0(void *, s32, s32);

/* Update of a triggered arena object: it waits for its controller's trigger, initializes itself
   to state 1 and moves to state 2 once it has a key. */
void func_L07_003A70B0(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 state;

    if (moby[0x20] != 0) {
        if (*(s32 *)(vars + 0x74) != 0) {
            if (func_L07_003BAC00(*(s32 *)(vars + 0x74), *(s32 *)(vars + 0x70)) == 0) {
                return;
            }
        }
    }
    state = moby[0x20];
    if (state != 1) {
        if (state >= 2) {
            return;
        }
        if (state != 0) {
            return;
        }
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0x40;
        moby[0x31] = 0;
        *(s32 *)(vars + 0x74) = 0;
        *(s32 *)(vars + 0x70) = -1;
        func_L01_004450F0(moby, 1, -1);
    } else {
        if (*(s32 *)(vars + 0x70) != -1) {
            func_L01_004450F0(moby, 2, -1);
        }
    }
}
/* localdecomp:end func_L07_003A70B0 */

/* localdecomp:start func_L07_003A7178 */
typedef int u128_t __attribute__((mode(TI)));

/* Places an idle triggered object at a position and gives it its controller and key, saving
   where it was. Returns 0 if it is already in use. */
s32 func_L07_003A7178(u8 *moby, u128_t *position, s32 controller, s32 key) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if (*(s32 *)(vars + 0x70) != -1) {
        return 0;
    }
    moby[0x30] = 0x40;
    *(s16 *)(moby + 0x32) = 0x40;
    moby[0x31] = 1;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    *(u128_t *)(vars + 0x80) = *(u128_t *)(moby + 0x10);
    *(u128_t *)(moby + 0x10) = *position;
    *(s32 *)(vars + 0x70) = key;
    *(s32 *)(vars + 0x74) = controller;
    *(s32 *)(vars + 0x6C) |= 1;
    return 1;
}
/* localdecomp:end func_L07_003A7178 */

/* localdecomp:start func_L07_003A71E8 */
typedef int Q_003A71E8 __attribute__((mode(TI)));
extern u8 D_L07_001D66B0[] __attribute__((section(".sdata")));
extern void func_L01_004450F0(void *, s32, s32);
/* Switches a triggered object off: moves it back to its saved position, clears the key and
   returns it to state 0. */
void func_L07_003A71E8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(vars + 0x70) != -1) {
        *(Q_003A71E8 *)(moby + 0x10) = *(Q_003A71E8 *)(vars + 0x80);
        *(Q_003A71E8 *)(vars + 0x80) = *(Q_003A71E8 *)D_L07_001D66B0;
        *(s32 *)(vars + 0x70) = -1;
        func_L01_004450F0(moby, 0, -1);
    }
}
/* localdecomp:end func_L07_003A71E8 */

/* localdecomp:start func_L07_003A7238 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A7238;
typedef int Q_003A7238 __attribute__((mode(TI)));
extern s32 func_0038CB00(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L07_003A75E0(void *);
extern void func_L01_00404808(void *, void *);
extern void func_L07_003A7E88(void *);
extern void func_L07_003A7C10(void *);

/* Update of a whip-like rope moby: in state 3 eases its end point to the target it was given,
   blends between shape presets, simulates the rope, queues its drawing and runs a hit check when
   one was requested. */
void func_L07_003A7238(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    V4_003A7238 step;

    switch (moby[0x20]) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        if (func_0038CB00(vars + 0x2B8) != 0) {
            *(Q_003A7238 *)(vars + 0x130) = **(Q_003A7238 **)(vars + 0x2B4);
        } else {
            vec_sub_ba(&step, *(void **)(vars + 0x2B4), vars + 0x2A0);
            func_0038CE20(&step, &step, 1.0f / (f32)*(s16 *)(vars + 0x2B8));
            vec_add_ab(vars + 0x2A0, vars + 0x2A0, &step);
            *(Q_003A7238 *)(vars + 0x130) = *(Q_003A7238 *)(vars + 0x2A0);
        }
        break;
    }
    if (*(s32 *)(vars + 0x290) != *(s32 *)(vars + 0x294)) {
        (*(u16 *)(moby + 0x96))++;
        if (1.0f <= (f32)*(u16 *)(moby + 0x96) * *(f32 *)(vars + 0x29C)) {
            *(s32 *)(vars + 0x290) = *(s32 *)(vars + 0x294);
        }
    }
    func_L07_003A75E0(moby);
    func_L01_00404808(func_L07_003A7E88, moby);
    if (vars[0x2BC] != 0) {
        func_L07_003A7C10(moby);
        vars[0x2BC] = 0;
    }
}
/* localdecomp:end func_L07_003A7238 */

/* localdecomp:start func_L07_003A7378 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Q_003A7378;
typedef struct P_003A7378 {
    u8 pad[0x280];
    Q_003A7378 vector;
    u8 pad290[8];
    f32 f298;
    u8 pad29c[0x2BA-0x29C];
    u8 f2BA, f2BB, f2BC;
} P_003A7378;
extern struct Moby *func_003C24B0(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_0044FD88(struct Moby *, struct Moby *, s32, s32);
extern void func_003C7C38(void *);
extern void func_L07_003A7558(struct Moby *);
/* Spawns a whip (class 0x1980) on one of the owner's joints with a vector parameter, damage and
   a float parameter, and lays out its rope. Returns the moby, or 0 if none was free. */
struct Moby *func_L07_003A7378(struct Moby *owner, u8 joint, Q_003A7378 *vector, u8 damage, f32 scale) {
    Q_003A7378 copy = *vector;
    struct Moby *whip = func_003C24B0(0x1980, 0x2C0);
    P_003A7378 *vars;
    if (whip) {
        struct MobyClass *moby_class = whip->pclass;
        whip->pad_30[0] = 0xFF;
        whip->draw_dist = owner->draw_dist;
        whip->scale = moby_class->scale * 0.3f;
        whip->mode_flags |= 0x100;
        vars = whip->pvar;
        func_L01_004450F0(whip, 0, 0);
        whip->parent = owner;
        func_L01_0044FD88(owner, whip, joint, 0);
        whip->mode_flags &= ~2;
        vars->f2BB = damage;
        vars->f2BA = joint;
        vars->f2BC = 0;
        vars->vector = copy;
        vars->f298 = scale;
        func_003C7C38(whip);
        func_L07_003A7558(whip);
    }
    return whip;
}
/* localdecomp:end func_L07_003A7378 */

/* localdecomp:start func_L07_003A7488 */
typedef struct { u8 pad[0x294]; void *f294; u8 pad2[4]; f32 f29C; } S_003A7488;
extern s32 D_L07_001DE350_sda;
extern s32 D_L07_001DE370_sda;
extern s32 D_L07_001DE390_sda;
extern s32 D_L07_001DE3B0_sda;
__asm__(".extern D_L07_001DE350_sda, 4");
__asm__(".extern D_L07_001DE370_sda, 4");
__asm__(".extern D_L07_001DE390_sda, 4");
__asm__(".extern D_L07_001DE3B0_sda, 4");
extern void func_L01_004450F0(void *, s32, s32);

/* Changes the whip's state, and so its shape preset, blending to it over the given number of
   frames. Does nothing if it is already in that state. */
void func_L07_003A7488(u8 *moby, s32 state, s32 frames) {
    S_003A7488 *vars;

    if (state == moby[0x20]) {
        return;
    }
    vars = *(S_003A7488 **)(moby + 0x68);
    vars->f29C = 1.0f / (f32)frames;
    switch (state) {
    case 0:
        vars->f294 = &D_L07_001DE350_sda;
        break;
    case 1:
        vars->f294 = &D_L07_001DE370_sda;
        break;
    case 2:
        vars->f294 = &D_L07_001DE390_sda;
        break;
    case 4:
        vars->f294 = &D_L07_001DE3B0_sda;
        break;
    }
    func_L01_004450F0(moby, state, -1);
}
/* localdecomp:end func_L07_003A7488 */

/* localdecomp:start func_L07_003A7540 */
/* Asks the whip to check for hits on its next update. */
void func_L07_003A7540(void *moby) {
    if (moby != 0) {
        *(s8 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x2BC) = 1;
    }
}
/* localdecomp:end func_L07_003A7540 */

/* localdecomp:start func_L07_003A7558 */
typedef int Q_003A7558 __attribute__((mode(TI)));
typedef struct {
    Q_003A7558 points[20];
    Q_003A7558 previous[20];
    u8 pad280[0x10];
    f32 *current;
    f32 *target;
    u8 pad298[0x22];
    u8 joint;
} State_003A7558;
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
__asm__(".extern D_L07_001DE350_sda, 4");
/* Lays the whip's 20 rope points out straight from its owner's joint, with no velocity, using
   the first shape preset. */
void func_L07_003A7558(struct Moby *moby) {
    Q_003A7558 matrix[4];
    Q_003A7558 segment;
    Q_003A7558 origin;
    State_003A7558 *vars = moby->pvar;
    Q_003A7558 *point;
    s32 count;
    func_003C2EC0(moby->parent, vars->joint, matrix);
    origin = matrix[3];
    vars->points[0] = origin;
    vars->previous[0] = origin;
    func_0038CF68(&segment, matrix, *(f32 *)&D_L07_001DE350_sda);
    point = &vars->points[1];
    count = 18;
    do {
        vec_add_ab(point, point - 1, &segment);
        count--;
        point[20] = *point;
        point++;
    } while (count >= 0);
    vars->target = (f32 *)&D_L07_001DE350_sda;
    vars->current = (f32 *)&D_L07_001DE350_sda;
}
/* localdecomp:end func_L07_003A7558 */

/* localdecomp:start func_L07_003A75E0 */
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 b14;
    u8 b15;
    u8 b16;
    u8 b17;
} R_003A75E0;
extern s32 D_L07_001DE3D0_sda;
__asm__(".extern D_L07_001DE3D0_sda, 4");
extern f32 D_L07_001DE3D8_sda;
__asm__(".extern D_L07_001DE3D8_sda, 4");
extern void func_L07_003A7AC0(R_003A75E0 *, f32, void *, void *);
extern void func_L07_003A79F0_003A75E0(void *, void *, s32, s32, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_L01_0040E4C0(void *);

/* Simulates one frame of the rope: holds the first points rigid along the joint, moves the rest
   with damping and gravity, keeps neighbors at segment length and keeps points off the floor and
   away from the owner. */
void func_L07_003A75E0(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *vars = *(u8 **)(moby + 0x68);
    R_003A75E0 shape;
    vu0_v4 gravity;
    vu0_v4 t;
    vu0_v4 p;
    vu0_v4 d;
    vu0_v4 e;
    u8 *pp;
    u8 *w;
    s32 a;
    s32 i;
    s32 j;
    s32 jj;
    s32 k;
    s32 m;
    f32 distance_squared;
    f32 f20;
    f32 x;
    vu0_v4 *q;
    vu0_v4 *q2;
    vu0_v4 *p3;

    func_L07_003A7AC0(&shape, (f32)*(u16 *)(moby + 0x96) * *(f32 *)(vars + 0x29C), *(void **)(vars + 0x290), *(void **)(vars + 0x294));
    if (*(u16 *)(moby + 0x96) < (D_L07_001DE3D0_sda * 5 + 2) / 6) {
        shape.f8 = D_L07_001DE3D8_sda;
    }
    *(vu0_q *)&t = 0;
    t.z = shape.f4;
    w = vars + 0x280;
    gravity = t;
    func_L01_0044FD88(*(struct Moby **)(moby + 0xB8), moby_ptr, vars[0x2BA], 0);
    *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) & 0xFFFD;
    *(vu0_q *)vars = *(vu0_q *)(moby + 0x10);
    *(vu0_q *)(vars + 0x140) = *(vu0_q *)(moby + 0x10);
    func_0038CF68(&t, moby + 0xC0, shape.f0);
    pp = (u8 *)&p;
    for (a = 1; a < shape.b15; a++) {
        vec_add_ab(vars + a * 16, vars + a * 16 - 16, &t);
        *(vu0_q *)(vars + a * 16 + 0x140) = *(vu0_q *)(vars + a * 16);
    }
    q = (vu0_v4 *)vars + shape.b15;
    q2 = (vu0_v4 *)vars + (shape.b15 + 20);
    for (j = shape.b15; j < 20; j++, q++, q2++) {
        p = *q;
        vec_sub_ba(&d, q, q2);
        func_0038CE20(&d, &d, shape.f8);
        vec_add_ab(q, q, &d);
        vec_add_ab(q, q, &gravity);
        *(vu0_q *)q2 = *(vu0_q *)&p;
    }
    for (k = 0; k < shape.b14; k++) {
        for (p3 = (vu0_v4 *)vars, jj = 0; jj < 19; p3++, jj++) {
            m = 1;
            if (shape.b17 != 0 && jj + 1 < 20) {
                for (;;) {
                    s32 ok;
                    f32 dist = (f32)m * shape.f0;
                    func_L07_003A79F0_003A75E0(p3, p3 + m, jj >= shape.b15, jj + m >= shape.b15, dist * dist);
                    m++;
                    ok = (jj + m < 20);
                    if (m > shape.b17 || !ok) {
                        break;
                    }
                }
            }
        }
    }
    func_0038D000(pp, w, *(u8 **)(moby + 0xB8) + 0xC0);
    vec_add_ab(&p, &p, *(u8 **)(moby + 0xB8) + 0x10);
    for (q = (vu0_v4 *)vars, i = 0; i < 20; i++, q++) {
        f32 minz = shape.fC + *(f32 *)(vars + 0x298);
        if (q->z < minz) {
            q->z = minz;
        }
        if (i < shape.b16) {
            continue;
        }
        vec_sub_ab(&d, &p, q);
        f20 = shape.f10 * shape.f10;
        distance_squared = func_L01_0040E4C0(&d);
        x = f20 / (distance_squared + f20) - 0.5f;
        if (0.0f < x) {
            func_0038CE20(&e, &d, x + x);
            vec_sub_ab(q, q, &e);
        }
        if (!(q->z < p.z)) {
            continue;
        }
        d.z = 0.0f;
        distance_squared = func_L01_0040E4C0(&d);
        x = f20 / (distance_squared + f20) - 0.5f;
        if (0.0f < x) {
            func_0038CE20(&e, &d, x + x);
            vec_sub_ab(q, q, &e);
        }
    }
}
/* localdecomp:end func_L07_003A75E0 */

/* localdecomp:start func_L07_003A79F0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A79F0;
extern f32 func_L01_0040E4C0(void *);
extern void func_0038CE20(void *, void *, f32);

/* Pulls two rope points towards the given squared rest length, moving whichever ends are marked
   as free. */
void func_L07_003A79F0(V4_003A79F0 *first, V4_003A79F0 *second, s32 move_first, s32 move_second, f32 rest_squared) {
    V4_003A79F0 delta;

    vec_sub_ab(&delta, second, first);
    rest_squared = rest_squared / (func_L01_0040E4C0(&delta) + rest_squared);
    func_0038CE20(&delta, &delta, rest_squared - 0.5f);
    if (move_first != 0) {
        vec_sub_ab(first, first, &delta);
    }
    if (move_second != 0) {
        vec_add_ab(second, second, &delta);
    }
}
/* localdecomp:end func_L07_003A79F0 */
