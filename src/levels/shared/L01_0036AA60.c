#include "common.h"

/* declarations of src/levels/shared/L01_00363E68.c that these functions use (the file was cut here) */
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038CE90(void *, void *, void *);
extern void func_003D2DA0(void *, s32, s32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_365E28;
extern void func_00382760(V4_365E28 *v, f32 a, f32 b, f32 c);
typedef int s128 __attribute__((mode(TI)));
extern void func_0038CE20(s128 *, s128 *, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038CAD0(void *);

/* localdecomp:start func_L01_0036AA60 */
#include "vu0.h"
typedef struct {
    u8 p0[0x10]; s128 pos; u8 state; u8 p21[15];
    u8 opacity; u8 mode; u16 distance; u16 flags; u8 p36[0x32];
    void *data;
} Moby_0036AA60;
typedef struct {
    s128 pos; u8 p10[0x10]; s128 velocity; s32 p30;
    s32 arg; s32 time; f32 step; u8 p40[0x10]; s128 target; f32 value;
} Data_0036AA60;
Moby_0036AA60 *func_L01_0036AA60(s128 *a, s128 *b, s128 *c, s32 arg, f32 value) {
    extern Moby_0036AA60 *func_003C24B0(s32, s32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_0036B440(void *);
    s128 v;
    s128 *position;
    Moby_0036AA60 *m;
    Data_0036AA60 *d;
    m = func_003C24B0(0x1862, 0x80);
    if (m) {
        d = m->data;
        position = &m->pos;
        m->opacity = 255;
        m->state = 0;
        m->distance = 255;
        m->mode = 1;
        m->flags |= 0x41;
        func_0038CF68(&d->velocity, b, 0.16000001f);
        d->pos = *a;
        m->pos = *c;
        func_0038CF68(&v, &d->velocity, -1.5f);
        vec_add_ab(&d->target, a, &v);
        d->value = value;
        d->arg = arg;
        d->step = 0.083333336f;
        d->time = 12;
        func_L01_0036B440(position);
    }
    return m;
}

/* localdecomp:end func_L01_0036AA60 */

/* localdecomp:start func_L01_0036AB88 */
#include "vu0.h"
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
extern u8 *D_L01_0022116C[];
extern u8 *D_L01_00221098_0036AB88[];
void func_L01_0036AB88(u8 *obj) {
    extern void func_003C5180(void *, void *, s32);
    extern s32 func_L01_004CB2D8(void);
    extern void func_L01_004CAB30(void *, void *);
    extern s32 func_0038CAD0(void *);
    extern void func_003C2880(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_00382468(s32);
    extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_L01_0036B078(u8 *);
    extern void func_L01_00404A10(void (*)(u8 *), u8 *);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    vu0_v4 samples[3];
    vu0_v4 head, point;
    u8 *state = *(u8 **)(obj + 0x68);
    u8 *particle;
    s32 rotation, count, i;
    f32 t, angle, size;
    samples[0] = *(vu0_v4 *)(obj + 0x10);
    func_003C5180(obj + 0x10, &samples[1], 1);
    samples[2] = *(vu0_v4 *)(obj + 0x10);
    if (func_L01_004CB2D8()) {
        func_L01_004CAB30(obj + 0x10, obj + 0x10);
        func_L01_004CAB30(state + 0x50, state + 0x50);
        func_L01_004CAB30(state, state);
    }
    if (obj[0x20] == 0) {
        vec_add_ab(state + 0x50, state + 0x50, state + 0x20);
        if (func_0038CAD0(state + 0x38)) {
            func_003C2880(obj);
            return;
        }
        func_0038CF68(&head, state + 0x20, -0.5f);
        vec_add_ba(&head, obj + 0x10, &head);
        rotation = func_00382468(255);
        particle = func_L01_0046FB40(&head, D_L01_001D66B0, 2, 0x202080, rotation, 32, 16, 420000.0f, 420000.0f, 0.0f, 2);
        if (particle) particle[2] = *D_L01_0022116C[0];
        rotation = (rotation + 128) % 255;
        particle = func_L01_0046FB40(&head, D_L01_001D66B0, 2, 0x204080, rotation, 32, 16, 420000.0f, 420000.0f, 0.0f, 2);
        if (particle) particle[2] = *D_L01_0022116C[0];
        func_L01_00404A10(func_L01_0036B078, obj);
        for (i = 1; i >= 0; i--) {
            s32 spin;
            f32 len;
            t = func_003824E0(0.0f, 1.0f);
            func_0038CDF8(&point, state, &head, t);
            spin = func_00382468(255);
            angle = -(*(f32 *)(state + 0x60) * 180.0f / 3.1415927410125732f);
            size = 1.8f - angle * 0.01f * 5.0f;
            count = (s32)(t * 20.0f - angle);
            if (count >= 10) count = 9;
            else if (count <= 1) count = 2;
            point.x += func_L01_00443A18(0.0f, 0.04f);
            point.y += func_L01_00443A18(0.0f, 0.04f);
            point.z += func_L01_00443A18(0.0f, 0.04f);
            len = size * 0.2f * 210000.0f;
            count = (count * 5 + 2) / 6;
            angle = angle * 5.0f * 0.0004000000189989805f;
            { u8 *spark = func_L01_0046FB40(&point, state + 0x20, count, 0xFF1010, spin, 48, 0, size * 210000.0f, len, angle, 2);
            if (spark) spark[2] = *D_L01_00221098_0036AB88[91]; }
            size *= 0.5f;
            len = size * 0.2f * 210000.0f;
            { u8 *spark = func_L01_0046FB40(&point, state + 0x20, count, 0x808080, spin, 48, 0, size * 210000.0f, len, angle, 2);
            if (spark) spark[2] = *D_L01_00221098_0036AB88[91]; }
        }
    }
    if (*(f32 *)(obj + 0x10) < 2.0f || *(f32 *)(obj + 0x10) > 1021.0f ||
        *(f32 *)(obj + 0x14) < 2.0f || *(f32 *)(obj + 0x14) > 1021.0f ||
        *(f32 *)(obj + 0x18) < 2.0f || *(f32 *)(obj + 0x18) > 1021.0f) func_003C2880(obj);
}
/* localdecomp:end func_L01_0036AB88 */

/* localdecomp:start func_L01_0036B078 */
#include "vu0.h"
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) V_0036B078;
typedef struct { V_0036B078 pos[4]; u32 color[4]; float uv[8]; u8 tail[0x20]; } R_0036B078;
extern s32 D_L01_001DD800, D_L01_001DD804;
__asm__(".extern D_L01_001DD804, 4");
extern V_0036B078 D_L01_001E29C0;
void func_L01_0036B078(u8 *m) {
    extern void func_003D93B0(void *, s32, s32, s32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CF68_0036B078(void *, void *, float);
    extern void func_003D2DA0(void *, s32, s32);
    R_0036B078 r;
    V_0036B078 diff, delta, end, side, tmp;
    u8 *p = *(u8 **)(m+0x68);
    float alpha;
    s32 i;
    if (!m || m[0x20] == 0xFE || m[0x20] == 0xFD || !p) return;
    alpha = (float)*(s32 *)(p+0x38) * *(float *)(p+0x3C);
    func_003D93B0(&r,D_L01_001DD800,0,128);
    r.color[0] = r.color[1] = ((s32)(alpha*64.0f)<<24)|0x4080FF;
    r.color[2] = r.color[3] = ((s32)(alpha*64.0f)<<24)|0x909090;
    r.uv[0]=0; r.uv[1]=0; r.uv[2]=0; r.uv[3]=1;
    r.uv[4]=1; r.uv[5]=0; r.uv[6]=1; r.uv[7]=1;
    for (i=0;i<4;i++) {
        r.uv[i*2] += *(float *)(p+0x30);
        if (r.uv[i*2]>=7.0f) r.uv[i*2]-=7.0f;
    }
    *(float *)(p+0x30)+=0.1f;
    if (*(float *)(p+0x30)>=4.0f) *(float *)(p+0x30)-=4.0f;
    vec_sub_ab(&diff, (V_0036B078 *)(m+0x10), &D_L01_001E29C0);
    vec_sub_ba(&delta, (V_0036B078 *)(p+0x50), (V_0036B078 *)(m+0x10));
    func_0038CE20((s128 *)&delta,(s128 *)&delta,0.5f);
    vec_add_ba(&end, (V_0036B078 *)(m+0x10), &delta);
    func_0038CE90(&side,&diff,&delta);
    func_0038CF68_0036B078(&side,&side,1.4f);
    vec_add_ba(&(r.pos[0]), (V_0036B078 *)(m+0x10), &side);
    vec_sub_ab(&(r.pos[1]), (V_0036B078 *)(m+0x10), &side);
    func_0038CF68_0036B078(&side,&side,0.6f);
    vec_add_ba(&(r.pos[2]), &end, &side);
    vec_sub_ab(&(r.pos[3]), &end, &side);
    func_003D2DA0(&r,0,0);
    r.color[0]=r.color[2]; r.color[1]=r.color[3];
    r.color[2]=r.color[3]=0x804020;
    r.pos[0]=r.pos[2]; r.pos[1]=r.pos[3];
    vec_add_ba(&(r.pos[2]), &(r.pos[2]), &delta);
    vec_add_ab(&(r.pos[3]), &(r.pos[3]), &delta);
    func_003D2DA0(&r,0,0);
    func_003D93B0(&r,D_L01_001DD804,1,128);
    r.uv[0]=0; r.uv[1]=0; r.uv[2]=0; r.uv[3]=1;
    r.uv[4]=1; r.uv[5]=0;
    r.color[0]=r.color[1]=((s32)(alpha*64.0f)<<24)|0x40FF;
    r.uv[6]=1; r.uv[7]=1;
    r.color[2]=r.color[3]=0x40FF;
    func_0038CF68_0036B078(&side,&side,0.6f);
    vec_add_ba(&(r.pos[0]), (V_0036B078 *)(m+0x10), &side);
    __asm__("lqc2 $vf1,%1\n\tsqc2 $vf1,%0" : "=m"(tmp) : "m"(*(V_0036B078 *)(m+0x10)) : "vf1");
    vec_sub_ab(&(r.pos[1]), (V_0036B078 *)(m+0x10), &side);
    __asm__("lqc2 $vf2, %1\n\tlqc2 $vf1, %2\n\tvadd.xyz $vf1, $vf2, $vf1\n\tsqc2 $vf1, %0" : "=m"(end) : "m"(tmp), "m"(delta) : "vf1", "vf2");
    vec_add_ba(&end, &end, &delta);
    vec_add_ab(&(r.pos[2]), &end, &side);
    vec_sub_ab(&(r.pos[3]), &end, &side);
    func_003D2DA0(&r,0,0);
}
/* localdecomp:end func_L01_0036B078 */

/* localdecomp:start func_L01_0036B440 */
#include "vu0.h"
extern f32 func_0038D160(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

void func_L01_0036B440(V4_365E28 *origin) {
    V4_365E28 delta, velocity, position;
    f32 angle, speed, tilt, yaw;
    f32 life;
    s32 type, i;

    vec_sub_ab(&delta, &D_L01_001E29C0, origin);
    angle = func_0038D160(delta.x, delta.y);
    for (i = 14; i >= 0; i--) {
        speed = func_003824E0(0.5f, 1.0f);
        type = func_L01_00443A18(1.0f, 2.0f);
        func_003824E0(0.05f, 0.2f);
        life = 210000.0f;
        tilt = func_003824E0(0.0f, 1.3962634f);
        yaw = func_0038DAB8(angle, func_L01_00443A18(0.0f, 1.3962634f));
        func_00382760(&velocity, speed * 0.020000001415610313f, yaw, tilt);
        position.x = origin->x + func_L01_00443A18(0.0f, 0.1f);
        position.y = origin->y + func_L01_00443A18(0.0f, 0.1f);
        position.z = origin->z + func_L01_00443A18(0.0f, 0.1f);
        func_L01_0046A610(&position, &velocity, 25, 127, 0x7F7F7F, type,
            func_003824E0(0.05f, 0.2f) * life, 500.0f, 1.0f, 0.0f, 2.0f);
    }
}
/* localdecomp:end func_L01_0036B440 */
