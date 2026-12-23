#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    f32 f18;
} S_33BDC8;
typedef void (*Fn_33CA98)(u8 *);


/* localdecomp:start func_L01_0033E0C8 */
typedef struct {
    f32 pos[4], second[4], origin[4], attached[4];
    f32 angle[3], velocity[3], scale[3];
    f32 angle2[3], velocity2[3], scale2[3];
    s32 timer, kind;
    u8 *owner;
    s32 remaining, duration, finished;
} Effect_0033E0C8;
#include "vu0.h"
/* Draws one energy arc: lays 25 points along a cubic curve from the arc's start to its end, with
   the two orbit offsets as control points, jitters each one randomly and draws the ribbon. It is
   brighter while the arc's timer is 6 or more. */
void func_L01_0033E0C8(u8 *owner, void *arc_data) {
    extern void func_L01_00445208_0033E0C8(void *, void *, void *, void *, void *, f32);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68_0033E0C8(void *, void *, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_0033E2D0_0033E0C8(void *, s32, void *, s32);
    Effect_0033E0C8 *arc = (Effect_0033E0C8 *)arc_data;
    vu0_q points[25];
    vu0_v4 control_start, control_end, jitter;
    vu0_q *point = points;
    s32 i;
    for (i = 0; i < 24; i++, point++) {
        /* both ends go into VU0 registers first; the "j" class has only vf1 and vf2, so the second
           is spilled to the stack around the first sum (retail's sqc2/lqc2 at sp+0x1C0) */
        vu0_q start_q, end_q, control_start_q, control_end_q;
        __asm__("lqc2 %0, %1" : "=j"(start_q) : "m"(*(vu0_v4 *)arc->origin));
        __asm__("lqc2 %0, %1" : "=j"(end_q) : "m"(*(vu0_v4 *)arc->attached));
        *(vu0_q *)&control_start = *(vu0_q *)arc->pos;
        *(vu0_q *)&control_end = *(vu0_q *)arc->second;
        __asm__("lqc2 %0, %1" : "=j"(control_start_q) : "m"(*(vu0_v4 *)&control_start));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(control_start_q) : "j"(control_start_q), "j"(start_q));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&control_start) : "j"(control_start_q));
        __asm__("lqc2 %0, %1" : "=j"(control_end_q) : "m"(*(vu0_v4 *)&control_end));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(control_end_q) : "j"(control_end_q), "j"(end_q));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&control_end) : "j"(control_end_q));
        func_L01_00445208_0033E0C8(point, arc->origin, arc->attached, &control_start, &control_end, (f32)i / 23.0f);
        jitter.w = 0.0f;
        jitter.x = func_003824E0(-1.0f, 1.0f);
        jitter.y = func_003824E0(-1.0f, 1.0f);
        jitter.z = func_003824E0(-1.0f, 1.0f);
        func_0038CF68_0033E0C8(&jitter, &jitter, 0.075f);
        vec_add_ab(point, point, &jitter);
    }
    if (arc->timer >= 6) func_L01_0033E2D0_0033E0C8(owner, func_00382498(64, 128), points, 25);
    else func_L01_0033E2D0_0033E0C8(owner, func_00382498(0, 64), points, 25);
}
/* localdecomp:end func_L01_0033E0C8 */

/* localdecomp:start func_L01_0033E290 */
/* Overwrites the last of a list of points with a straight extrapolation of the two before it. */
void func_L01_0033E290(vu0_v4 *points, s32 count) {
    vu0_v4 step;

    vec_sub_ab(&step, &points[count - 2], &points[count - 3]);
    vec_add_ab(&points[count - 1], &points[count - 2], &step);
}
/* localdecomp:end func_L01_0033E290 */


/* localdecomp:start func_L01_0033E2D0 */
extern f32 D_L01_001E29C0_0033E2D0[];
/* Draws a camera-facing ribbon through the points as two quad strips, a narrow core and a wider
   dimmer glow, with the texture coordinates advancing by a third per segment. brightness is the
   blend strength; the glow uses a third of it. */
void func_L01_0033E2D0(s32 unused, s32 brightness, f32 (*points)[4], s32 count) {
    extern unsigned long func_00389598(s32);
    extern void func_L01_0033E290(vu0_v4 *, s32);
    extern void func_L01_0033E040_0033E2D0(f32 *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern void func_0038CE90(f32 *, f32 *, f32 *);
    extern void func_0038D028(f32 *, f32 *, f32 *);
    extern void func_003D2DA0(f32 *, s32, s32);
    f32 core_quad[36] __attribute__((aligned(16)));
    f32 glow_quad[36] __attribute__((aligned(16)));
    f32 direction[4] __attribute__((aligned(16)));
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 side[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 core_half[4] __attribute__((aligned(16)));
    f32 glow_half[4] __attribute__((aligned(16)));
    s32 i;
    s32 edge_color = 0x8000FF00;
    unsigned long texture;
    f32 u, v;
    f32 u_step;
    texture = func_00389598(43);
    *(unsigned long *)(core_quad + 28) = 0;
    *(unsigned long *)(core_quad + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(core_quad + 34) = ((unsigned long)(u32)brightness << 32) | 104;
    *(s32 *)(core_quad + 17) = 0x7FFFFFFF;
    *(s32 *)(core_quad + 16) = 0x7FFFFFFF;
    *(unsigned long *)(core_quad + 30) = texture;
    texture = func_00389598(43);
    *(unsigned long *)(glow_quad + 28) = 0;
    *(unsigned long *)(glow_quad + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(glow_quad + 34) = ((unsigned long)(u32)(brightness / 3) << 32) | 104;
    *(unsigned long *)(glow_quad + 30) = texture;
    *(vu0_q *)core_half = 0;
    *(vu0_q *)glow_half = 0;
    core_half[2] = 0.05f;
    glow_half[2] = 0.2f;
    *(s32 *)(core_quad + 17) = edge_color;
    *(s32 *)(glow_quad + 16) = edge_color;
    core_half[3] = 1.0f; glow_half[3] = 1.0f;
    func_L01_0033E290((vu0_v4 *)points, count);
    func_L01_0033E040_0033E2D0(core_quad);
    func_L01_0033E040_0033E2D0(glow_quad);
    core_quad[20]=0.0f; core_quad[21]=0.0f; core_quad[22]=0.0f; core_quad[23]=1.0f;
    core_quad[24]=1.0f; core_quad[25]=0.0f; core_quad[26]=1.0f; core_quad[27]=1.0f;
    glow_quad[20]=0.0f; glow_quad[21]=0.0f; glow_quad[22]=0.0f; glow_quad[23]=1.0f;
    glow_quad[24]=0.33f; glow_quad[25]=0.0f; glow_quad[26]=0.33f; glow_quad[27]=1.0f;
    vec_sub_ba(direction, points[1], points[0]);
    func_0038CF68(direction, direction, 1.0f);
    vec_sub_ab(to_camera, (f32 *)&D_L01_001E29C0_0033E2D0, points[0]);
    func_0038CE90(side, to_camera, direction);
    func_0038CF68(side, side, 1.0f);
    func_0038CE90(to_camera, direction, side);
    *(vu0_q *)pos = *(vu0_q *)points[0];
    *(vu0_q *)core_quad = *(vu0_q *)core_half;
    func_0038CE20(core_quad + 4, core_quad, -1.0f);
    func_0038D028(core_quad, core_quad, direction);
    func_0038D028(core_quad + 4, core_quad + 4, direction);
    *(vu0_q *)glow_quad = *(vu0_q *)glow_half;
    func_0038CE20(glow_quad + 4, glow_quad, -1.0f);
    func_0038D028(glow_quad, glow_quad, direction);
    func_0038D028(glow_quad + 4, glow_quad + 4, direction);
    for (i = 1; i < count - 1; i++) {
        *(vu0_q *)(core_quad + 8) = *(vu0_q *)core_half;
        func_0038CE20(core_quad + 12, core_quad + 8, -1.0f);
        *(vu0_q *)(glow_quad + 8) = *(vu0_q *)glow_half;
        func_0038CE20(glow_quad + 12, glow_quad + 8, -1.0f);
        vec_sub_ab(direction, points[i + 1], points[i]);
        func_0038CF68(direction, direction, 1.0f);
        vec_sub_ab(to_camera, (f32 *)&D_L01_001E29C0_0033E2D0, points[i]);
        func_0038CE90(side, to_camera, direction);
        func_0038CF68(side, side, 1.0f);
        func_0038CE90(to_camera, direction, side);
        *(vu0_q *)pos = *(vu0_q *)points[i];
        func_0038D028(core_quad + 8, core_quad + 8, direction);
        func_0038D028(core_quad + 12, core_quad + 12, direction);
        func_0038D028(glow_quad + 8, glow_quad + 8, direction);
        u_step = 0.33f;
        func_0038D028(glow_quad + 12, glow_quad + 12, direction);
        *(s32 *)(core_quad + 19) = 0x7F7F7F7F;
        *(s32 *)(core_quad + 18) = 0x7F7F7F7F;
        *(s32 *)(glow_quad + 19) = edge_color;
        *(s32 *)(glow_quad + 18) = edge_color;
        func_003D2DA0(core_quad, 0, 0);
        func_003D2DA0(glow_quad, 0, 0);
        u = i * u_step;
        v = u + u_step;
        if (u >= 1.0f) { u -= 1.0f; v -= 1.0f; }
        glow_quad[20] = u; glow_quad[24] = v; glow_quad[22] = u; glow_quad[26] = v;
        *(vu0_q *)core_quad = *(vu0_q *)(core_quad + 8);
        *(vu0_q *)(core_quad + 4) = *(vu0_q *)(core_quad + 12);
        *(vu0_q *)glow_quad = *(vu0_q *)(glow_quad + 8);
        *(vu0_q *)(glow_quad + 4) = *(vu0_q *)(glow_quad + 12);
    }
}
/* localdecomp:end func_L01_0033E2D0 */

LINKER_REMNANT("asm/levels", func_L01_0033E758);

/* localdecomp:start func_L01_0033E760 */
typedef struct {
    u8 pad0[4];
    s16 life_frames;
    s16 flight_frames;
    s16 charge_frames;
    s16 brake_frames;
    f32 spin_x;
    f32 spin_y;
    s32 timer14;
    u8 pad18[8];
    vu0_v4 brake_velocity;
    vu0_v4 velocity;
} P_0033E760;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 mode_flags;
    u8 pad36[0x68 - 0x36];
    P_0033E760 *p;
    u8 pad6C[0xAA - 0x6C];
    s16 oclass;
    u8 padAC[0xF0 - 0xAC];
    f32 rot_x;
    f32 rot_y;
} M_0033E760;
typedef struct {
    u8 pad0[0x1200];
    M_0033E760 *obj;
    u8 pad1204[0x25C0 - 0x1204];
    void *target;
    u8 pad25C4[0x25E4 - 0x25C4];
    u8 b25E4;
    u8 b25E5;
    u8 pad25E6[0x25F0 - 0x25E6];
    u8 b25F0;
} H_0033E760;
extern H_0033E760 D_001A4BE0_0033E760;
extern vu0_v4 D_001A4EC0_0033E760;
extern u8 D_L01_001D66B0_0033E760[8];
extern vu0_v4 D_L01_001EAA30[];
extern f32 D_L01_001DD024;
extern s32 D_L01_001DD02C;
extern s32 D_L01_001DD03C;
extern s32 D_L01_001DD040;
extern f32 D_L01_001DD044;
extern f32 D_L01_001DD048;
extern M_0033E760 *D_L01_001DD04C;
__asm__(".extern D_L01_001DD024, 4");
__asm__(".extern D_L01_001DD02C, 4");
__asm__(".extern D_L01_001DD03C, 4");
__asm__(".extern D_L01_001DD040, 4");
__asm__(".extern D_L01_001DD044, 4");
__asm__(".extern D_L01_001DD048, 4");
__asm__(".extern D_L01_001DD04C, 4");
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern f32 func_0038CE68(void *, void *);

/* Update of a thrown orb. It flies under gravity, bouncing off the world, then brakes to a stop;
   only one orb at a time may then charge, pushing outward as a shrinking or growing sphere while
   effects gather, and finally it bursts and is removed. It is also removed if its life runs out
   or it leaves the level bounds. */
void func_L01_0033E760(M_0033E760 *moby) {
    extern void func_003C5278(void *, void *, void *, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_L01_0033ED30();
    extern s32 func_0038CB00(void *);
    extern void func_L01_00340248(void *);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern void func_L01_003402E8(void *);
    extern void func_L01_00404A10(void *, void *);
    extern void func_L01_0033F530(void *);
    extern void func_003C2880(void *);
    extern void func_L01_0033F1F0(void *);
    extern void func_L01_0033F388(void *);
    extern void func_L01_0033EF90(u8 *);
    extern void func_0038CAD0(void *);
    extern void func_L01_0033EE50(u8 *);
    extern void func_L01_0044AF78(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32,
                                  s32, s32, s32, s32, s32, s32, s32, s32, s32);
    vu0_v4 burst_dir;
    P_0033E760 *vars = moby->p;

    if ((D_001A4BE0_0033E760.obj == 0 || D_001A4BE0_0033E760.obj->oclass != 0xC0) && moby->state == 0) goto destroy;
    if (D_001A4BE0_0033E760.b25E4 && moby->state == 0) { func_003C2880(moby); return; }
    if ((D_001A4BE0_0033E760.b25E5 || D_001A4BE0_0033E760.b25F0) && moby->state == 0) moby->mode_flags |= 0x41;
    else moby->mode_flags &= 0xFFBE;
    switch (moby->state) {
    /* States: 1 flying, 2 braking, 3 charging, 90 spent. */
    case 1:
        burst_dir = moby->pos;
        vec_add_ab(&moby->pos, &moby->pos, &vars->velocity);
        func_003C5278(&moby->pos, &vars->velocity, &vars->velocity, D_L01_001DD024 * 0.00040000002f);
        moby->rot_x = func_0038DAB8(moby->rot_x, vars->spin_x);
        moby->rot_y = func_0038DAB8(moby->rot_y, vars->spin_y);
        func_L01_0033ED30(moby);
        if (func_0038CB00(&vars->life_frames)) goto destroy;
        if (moby->pos.x < 2.0f || moby->pos.x > 1021.0f || moby->pos.y < 2.0f || moby->pos.y > 1021.0f
            || moby->pos.z < 2.0f || moby->pos.z > 1021.0f) goto destroy;
        if (func_0038CE68(&D_001A4EC0_0033E760, &vars->velocity) > 0.0f && func_0038CB00(&vars->flight_frames)) {
            moby->state = 2;
            vars->charge_frames = (D_L01_001DD02C * 5 + 2) / 6;
            vars->brake_frames = (D_L01_001DD03C * 5 + 2) / 6;
            vars->brake_velocity = vars->velocity;
            func_L01_00340248(moby);
        }
        break;
    case 2:
        func_0038CDF8(&vars->velocity, D_L01_001D66B0_0033E760, &vars->brake_velocity,
                      (f32)vars->brake_frames / (f32)((D_L01_001DD03C * 5 + 2) / 6));
        vec_add_ba(&moby->pos, &moby->pos, &vars->velocity);
        moby->rot_x = func_0038DAB8(moby->rot_x, vars->spin_x);
        moby->rot_y = func_0038DAB8(moby->rot_y, vars->spin_y);
        func_L01_003402E8(moby);
        func_L01_00404A10(func_L01_0033F530, moby);
        if (func_L01_003FB640(&moby->pos, 0, D_001A4BE0_0033E760.target, 0.25f)) moby->pos = D_L01_001EAA30[0];
        if (moby->pos.x < 2.0f || moby->pos.x > 1021.0f || moby->pos.y < 2.0f || moby->pos.y > 1021.0f
            || moby->pos.z < 2.0f || moby->pos.z > 1021.0f) {
destroy:
            func_003C2880(moby);
            return;
        }
        if (func_0038CB00(&vars->brake_frames) && D_L01_001DD04C == 0) {
            moby->state = 3;
            vars->timer14 = (D_L01_001DD040 * 5 + 2) / 6;
            D_L01_001DD04C = moby;
            func_L01_0033F1F0(moby);
        }
        break;
    case 3:
        moby->rot_x = func_0038DAB8(moby->rot_x, vars->spin_x);
        moby->rot_y = func_0038DAB8(moby->rot_y, vars->spin_y);
        func_L01_003402E8(moby);
        func_L01_0033F388(moby);
        if (vars->charge_frames >= 50) func_L01_0033EF90((u8 *)moby);
        func_L01_00404A10(func_L01_0033F530, moby);
        func_0038CAD0(&vars->timer14);
        if (vars->timer14) {
            f32 radius = D_L01_001DD048 + (D_L01_001DD044 - D_L01_001DD048)
                * ((f32)vars->timer14 / (f32)((D_L01_001DD040 * 5 + 2) / 6));
            if (func_L01_003FB640(&moby->pos, 2, D_001A4BE0_0033E760.target, radius)) moby->pos = D_L01_001EAA30[0];
        }
        func_L01_0033EE50((u8 *)moby);
        if (func_0038CB00(&vars->charge_frames)) {
            qzero(&burst_dir);
            func_L01_0044AF78(moby, &burst_dir, &moby->pos, 0.0f, 0.0f, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f,
                              5, 2, 4, -1, 1, 5, -1, 0, 0x1010001);
            D_L01_001DD04C = 0;
            moby->state = 90;
        }
        break;
    case 90:
        func_003C2880(moby);
        break;
    }
}
/* localdecomp:end func_L01_0033E760 */

LINKER_REMNANT("asm/levels", func_L01_0033ED28);

/* localdecomp:start func_L01_0033ED30 */
typedef struct {
    u8 pad0[0xB0];
    vu0_v4 vB0;
    u8 padC0[0x25C0 - 0xC0];
    u8 *x25C0;
} H_33ED30;
typedef struct {
    u8 pad0[0x30];
    vu0_v4 velocity;
} M_33ED30;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 v10;
    u8 pad20[0x68 - 0x20];
    M_33ED30 *p68;
} O_33ED30;
extern H_33ED30 D_001A4BE0;
extern vu0_v4 D_L01_001EAA30[];
extern s32 D_L01_001D673C;
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_0040E790(void *, void *, void *);

/* Keeps a flying moby out of the world: if its sphere overlaps something it is pushed out and
   its velocity reflected off the surface, leaving the vertical part unchanged. With
   D_L01_001D673C set, vertical means toward the point at hero+0xB0 rather than the z axis. */
void func_L01_0033ED30(O_33ED30 *moby) {
    vu0_v4 up;
    vu0_v4 vertical;
    vu0_v4 horizontal;
    M_33ED30 *vars;
    f32 saved_z;
    f32 up_speed;

    vars = moby->p68;
    if (func_L01_003FB640(&moby->v10, 0, D_001A4BE0.x25C0, 0.25f) != 0) {
        *(vu0_q *)&moby->v10 = *(vu0_q *)&D_L01_001EAA30[0];
        if (D_L01_001D673C != 0) {
            vec_sub_ab(&up, &D_001A4BE0.vB0, &moby->v10);
            func_0038CF68(&up, &up, 1.0f);
            up_speed = func_0038CE68(&up, &vars->velocity);
            func_0038CE20(&vertical, &up, up_speed);
            vec_sub_ab(&horizontal, &vars->velocity, &vertical);
            func_L01_0040E790(&vars->velocity, &horizontal, &D_L01_001EAA30[1]);
            vec_add_ab(&vars->velocity, &vars->velocity, &vertical);
        } else {
            saved_z = vars->velocity.z;
            vars->velocity.z = 0.0f;
            func_L01_0040E790(&vars->velocity, &vars->velocity, &D_L01_001EAA30[1]);
            vars->velocity.z = saved_z;
        }
    }
}
/* localdecomp:end func_L01_0033ED30 */

/* localdecomp:start func_L01_0033EE50 */
#include "vu0.h"

typedef struct {
    vu0_v4 v;
    u8 *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    s32 w1C;
    s32 w20;
} S_33EE50_0033EE50;

extern s32 D_L01_001DFB40_0033EE50;
extern s32 D_001A71A0[];
extern f32 D_L01_001DD020_0033EE50;
__asm__(".extern D_L01_001DD020_0033EE50, 4");
extern u8 *D_L01_001E0028_0033EE50;
__asm__(".extern D_L01_001E0028_0033EE50, 4");
extern s32 func_003D4D00(void *, s32, f32, s32, S_33EE50_0033EE50 *);
extern f32 func_0038CF00(void *, void *);
extern void func_L01_002F8F10_0033EE50(u8 *, u8 *);

/* Every other frame, damages whatever a ball around the moby touches. It then walks the list at
   D_L01_001E0028 and calls func_L01_002F8F10, which is empty, for each nearby entry whose class
   byte at +0x46 is 0x13. */
void func_L01_0033EE50(u8 *moby) {
    S_33EE50_0033EE50 damage;
    u8 *entry;

    if (!(D_L01_001DFB40_0033EE50 & 1)) return;
    qzero(&damage.v);
    damage.flags = 0x10000;
    damage.b18 = 8;
    damage.h1A = *(u16 *)(moby + 0xAA);
    damage.v.w = 5627.9248f;
    damage.owner = moby;
    damage.b19 = 0;
    damage.w1C = 0;
    damage.w20 = 0;
    func_003D4D00(moby + 0x10, 0, D_L01_001DD020_0033EE50, D_001A71A0[0], &damage);
    if (!(D_L01_001DFB40_0033EE50 & 1)) return;
    for (entry = D_L01_001E0028_0033EE50; entry != 0; entry = *(u8 **)(entry + 0x28)) {
        if (entry[0x20] == 0xFE) return;
        if (entry[0x20] == 0xFD) return;
        if (entry != 0 && *(u8 **)(entry + 0x24) != 0 && (*(u8 **)(entry + 0x24))[0x46] == 0x13) {
            if (func_0038CF00(entry + 0x10, moby + 0x10) < D_L01_001DD020_0033EE50) {
                func_L01_002F8F10_0033EE50(entry, moby);
            }
        }
    }
}
/* localdecomp:end func_L01_0033EE50 */

/* localdecomp:start func_L01_0033EF90 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0033EF90;
extern V4_0033EF90 D_L01_001E29C0_0033EF90;
extern u8 D_L01_001D66B0_0033EF90[8];
__asm__(".extern D_L01_001D66B0_0033EF90, 16");
extern f32 D_L01_001DD05C;
extern s32 D_L01_001DD060;
extern s32 D_L01_001DD064;
extern f32 D_L01_001DD068;
extern f32 D_L01_001DD06C;
extern u32 D_L01_001DD070;
extern u32 D_L01_001DD074;
__asm__(".extern D_L01_001DD05C, 4");
__asm__(".extern D_L01_001DD060, 4");
__asm__(".extern D_L01_001DD064, 4");
__asm__(".extern D_L01_001DD068, 4");
__asm__(".extern D_L01_001DD06C, 4");
__asm__(".extern D_L01_001DD070, 4");
__asm__(".extern D_L01_001DD074, 4");
extern f32 func_00382538(void);
extern void func_0038D890(void *, void *, void *, f32);
extern s32 func_00382468(s32);
extern void func_0038CF68_0033EF90(void *, void *, f32);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);

/* Spawns a smoke particle at a random point on a camera-facing circle around the moby, moving
   inward, and one time in three a second still particle just behind the moby from the camera. */
void func_L01_0033EF90(u8 *moby) {
    V4_0033EF90 radius_vec;
    V4_0033EF90 to_camera;
    V4_0033EF90 offset;
    V4_0033EF90 spawn_pos;
    V4_0033EF90 velocity;
    s32 spin;
    s32 frames;
    u8 *particle;
    u8 *still_vars;
    u8 *smoke_vars;

    *(vu0_q *)&radius_vec = 0;
    radius_vec.z = D_L01_001DD068;
    vec_sub_ab(&to_camera, &D_L01_001E29C0_0033EF90, moby + 0x10);
    func_0038D890(&offset, &radius_vec, &to_camera, func_00382538());
    vec_add_ba(&spawn_pos, moby + 0x10, &offset);
    spin = func_00382468(16);
    if (func_00382468(2)) {
        spin = -spin;
    }
    frames = (D_L01_001DD064 * 5 + 2) / 6;
    func_0038CF68_0033EF90(&velocity, &offset, -(D_L01_001DD068 / (f32)frames * 1.2f));
    particle = func_L01_004669B0(&spawn_pos, 0.5f, 1.0f, 0.99f, D_L01_001DD05C * 210000.0f, spin, &velocity, D_L01_001DD060, 0);
    if (particle != 0) {
        *(s16 *)(particle + 0xA) = frames;
        smoke_vars = particle + 0x20;
        *(s32 *)(smoke_vars + 4) = 3;
        smoke_vars[0xA] = 0x7F;
        smoke_vars[0xB] = particle[0xA];
    }
    if (func_00382468(3) == 0) {
        func_0038CF68_0033EF90(&to_camera, &to_camera, -0.5f);
        vec_add_ab(&spawn_pos, moby + 0x10, &to_camera);
        particle = func_L01_004669B0(&spawn_pos, 0.1f, 1.0f, 0.8f, D_L01_001DD06C * 210000.0f, spin, D_L01_001D66B0_0033EF90, (D_L01_001DD070 & 0xFFFFFF) | (D_L01_001DD074 << 24), 0);
        if (particle != 0) {
            *(s16 *)(particle + 0xA) = 50;
            particle[3] = 0x44;
            still_vars = particle + 0x20;
            *(s32 *)(still_vars + 4) = 3;
            still_vars[0xA] = (u8)D_L01_001DD074;
            still_vars[0xB] = particle[0xA];
        }
    }
}
/* localdecomp:end func_L01_0033EF90 */
