#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef int s128_3D41E8 __attribute__((mode(TI)));
typedef struct {
    u8 p0[0x3C4];
    s16 x3C4;
    s16 x3C6;
    u8 p3C8[8];
    u8 x3D0;
    u8 x3D1;
    u8 x3D2;
    u8 p3D3;
    f32 x3D4;
    f32 x3D8;
    f32 x3DC;
    u8 p3E0[0xC];
    s32 x3EC;
} V_3D41E8;
typedef struct {
    u8 p0[0x10];
    s128_3D41E8 x10;
    u8 p20[3];
    u8 x23;
    u8 p24[0xC];
    u8 x30;
    u8 x31;
    u16 x32;
    u16 x34;
    u8 p36[0x32];
    V_3D41E8 *x68;
    u8 p6C[0x10];
    u16 x7C;
    u8 p7E[0x42];
    u8 xC0[1];
} M_3D41E8;
typedef struct {
    u8 pad0[0x40];
    u8 mtx[0x15];
    u8 alpha;
    u8 pad56[0x60 - 0x56];
} Elem_003D4478;
typedef struct {
    Elem_003D4478 elem[10];
    u8 pad[0x3C4 - 0x3C0];
    s16 h3C4;
    s16 h3C6;
    u8 pad3C8[0x3D0 - 0x3C8];
    u8 mode;
    u8 pad3D1;
    u8 count;
    u8 pad3D3[0x3D8 - 0x3D3];
    f32 w;
    f32 h;
    u8 pad3E0[0x3EC - 0x3E0];
    u32 color;
} Hdr_003D4478;
typedef struct {
    f32 v[4][4];
    u32 color[4];
    f32 uv[8];
    u8 pad[0x20];
} Quad_003D4478;
typedef struct {
    u8 pad[0x68];
    Hdr_003D4478 *data;
} Moby_003D4478;
typedef int u128_3D6FB0 __attribute__((mode(TI)));
struct M_3D6FB0;
typedef struct { struct M_3D6FB0 *arr[15]; s16 h3C; u8 p3E[2]; f32 f40; f32 f44; u8 b48; u8 b49; u8 b4A; u8 b4B; } V_3D6FB0;
typedef struct M_3D6FB0 {
    u8 p0[0x10]; u128_3D6FB0 pos; u8 p20[0x10];
    u8 b30; u8 b31; s16 h32; u8 p34[0x34]; V_3D6FB0 *w68;
} M_3D6FB0;

/* localdecomp:start func_L01_003D0D48 */
#include "vu0.h"
#include "structs/hero.h"
typedef struct {u8 pad0[0x86]; s16 mode;} Camera_003D0D48;
typedef struct {u8 pad0[0x33C]; f32 speed; u8 pad340[0x35C-0x340]; s32 locked;} Hero_003D0D48;
typedef struct {u8 pad0[0x50]; s32 active; f32 distance,blend; u8 pad5C[0x140-0x5C]; vu0_v4 target,pad150,offset,rotation;} State_003D0D48;
extern Camera_003D0D48 *D_L01_001E2A90[];
extern vu0_v4 D_L01_001E2A40_003D0D48[2];
extern struct Hero D_001A4BE0;
extern u8 D_001A4C60[];
extern f32 D_L01_001DF288,D_L01_001DF28C,D_L01_001DF290,D_L01_001DF294,D_L01_001DF298,D_L01_001DF29C,D_L01_001DF2A0,D_L01_001DF2A4,D_L01_001DF2A8,D_L01_001DF2AC,D_L01_001DF2B0,D_L01_001DF2B4,D_L01_001DF2B8;
__asm__(".extern D_L01_001DF288, 4");
__asm__(".extern D_L01_001DF28C, 4");
__asm__(".extern D_L01_001DF290, 4");
__asm__(".extern D_L01_001DF294, 4");
__asm__(".extern D_L01_001DF298, 4");
__asm__(".extern D_L01_001DF29C, 4");
__asm__(".extern D_L01_001DF2A0, 4");
__asm__(".extern D_L01_001DF2A4, 4");
__asm__(".extern D_L01_001DF2A8, 4");
__asm__(".extern D_L01_001DF2AC, 4");
__asm__(".extern D_L01_001DF2B0, 4");
__asm__(".extern D_L01_001DF2B4, 4");
__asm__(".extern D_L01_001DF2B8, 4");
void func_L01_003D0D48(u8 *obj,State_003D0D48 *state,s32 enabled) {
    extern void func_L01_003EB438(s32,void *,void *,s32,s32,s32);
    extern void func_L01_003EB5E0(s32,s32);
    extern void func_L01_003D22A8(void *);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *,void *,f32);
    extern f32 func_0038CE68(void *,void *);
    extern void func_0038CE20(void *,void *,f32);
    extern void func_0038CDF8(void *,void *,void *,f32);
    extern f32 func_0038DB00(f32,f32);
    extern f32 func_0038DAB8(f32,f32);
    extern void func_L01_003EB350(s32,void *);
    extern void func_L01_003EB3C0(s32,void *);
    vu0_v4 diff,forward,right,up,position,rotation;
    f32 side,angle,blend,height,distance,projection;
    if(state->active && D_L01_001E2A90[0]->mode!=5) state->active=0;
    if(state->active!=enabled) {
        if(enabled) {
            func_L01_003EB438(0,&D_L01_001E2A40_003D0D48[0],&D_L01_001E2A40_003D0D48[1],1,0,0);
            vec_sub_ab(&state->offset,&D_L01_001E2A40_003D0D48[0],D_001A4C60);
            state->rotation= D_L01_001E2A40_003D0D48[1];
            state->blend=0;
            func_L01_003D22A8(obj);
        } else func_L01_003EB5E0(0,1);
        state->active=enabled;
        return;
    }
    if((*(Hero_003D0D48 *)&D_001A4BE0).speed<D_L01_001DF2A8 && !(*(Hero_003D0D48 *)&D_001A4BE0).locked) {
        blend=0;
        angle=D_L01_001DF2B4*0.01745329238474369f;
        side=D_L01_001DF2B0;
        height=D_L01_001DF2AC;
    } else if((*(Hero_003D0D48 *)&D_001A4BE0).speed<D_L01_001DF2A4 && !(*(Hero_003D0D48 *)&D_001A4BE0).locked) {
        blend=((*(Hero_003D0D48 *)&D_001A4BE0).speed-D_L01_001DF2A8)/(D_L01_001DF2A4-D_L01_001DF2A8);
        angle=(D_L01_001DF2B4+(D_L01_001DF290-D_L01_001DF2B4)*blend)*0.01745329238474369f;
        side=D_L01_001DF2B0+(D_L01_001DF28C-D_L01_001DF2B0)*blend;
        height=D_L01_001DF2AC+(D_L01_001DF288-D_L01_001DF2AC)*blend;
    } else {
        if(state->blend<1.0f) {
            f32 x,step;
            func_L01_003D22A8(obj);
            x=D_L01_001DF2B8;
            step=(1.0f-state->blend)*((x*0.6743000149726868f+x*0.436599999666214f*x)-x*0.10989999771118164f*x*x);
            if(step<0.002f) step=0.002f;
            state->blend+=step;
            if(state->blend>1.0f) state->blend=1.0f;
            angle=D_L01_001DF290*0.01745329238474369f;
            blend=state->blend;
            side=D_L01_001DF28C;
            height=D_L01_001DF288;
        } else {
            func_L01_003D22A8(obj);
            blend=1.0f;
            angle=D_L01_001DF290*0.01745329238474369f;
            side=D_L01_001DF28C;
            height=D_L01_001DF288;
        }
    }
    vec_sub_ba(&diff,&state->target,D_001A4C60);
    { f32 len=func_0038CEA8(&diff);
    func_0038CF68(&diff,&diff,1.0f);
    distance=len/state->distance*blend; }
    { f32 forward_amount=func_0038CE68(&diff,obj+0xC0)*distance;
    if(forward_amount<0.0f) func_0038CE20(&forward,obj+0xC0,side+forward_amount*D_L01_001DF294);
    else func_0038CE20(&forward,obj+0xC0,side+forward_amount*D_L01_001DF298); }
    { f32 right_amount=func_0038CE68(&diff,obj+0xD0)*distance;
    if(right_amount>=0.0f) func_0038CE20(&right,obj+0xD0,right_amount*D_L01_001DF29C);
    else func_0038CE20(&right,obj+0xD0,right_amount*D_L01_001DF2A0); }
    func_0038CE20(&up,obj+0xE0,height);
    vec_add_ba(&position,&forward,&right);
    vec_add_ab(&position,&position,&up);
    if(state->blend<1.0f) func_0038CDF8(&position,&state->offset,&position,state->blend);
    vec_add_ab(&position,&position,D_001A4C60);
    qzero(&rotation);
    rotation.y=angle;
    rotation.z=*(f32 *)(obj+0xF8);
    if(state->blend<1.0f) {
        projection=func_0038DB00(rotation.x,state->rotation.x);
        rotation.x=func_0038DAB8(state->rotation.x,projection*state->blend);
        projection=func_0038DB00(rotation.y,state->rotation.y);
        rotation.y=func_0038DAB8(state->rotation.y,projection*state->blend);
        projection=func_0038DB00(rotation.z,state->rotation.z);
        rotation.z=func_0038DAB8(state->rotation.z,projection*state->blend);
    }
    func_L01_003EB350(0,&position);
    func_L01_003EB3C0(0,&rotation);
}
/* localdecomp:end func_L01_003D0D48 */

/* localdecomp:start func_L01_003D1210 */
#include "vu0.h"
extern u8 D_001A4C60[];
__asm__(".extern D_L01_001E0058, 4");
extern f32 D_L01_001DF268;
__asm__(".extern D_L01_001DF268, 4");
extern s32 D_L01_001E0058;
extern u16 *D_L01_0021DE20[];
extern u8 *D_L01_001E001C_003D1210;
extern s32 D_L01_001DFB40;
typedef struct {
    u8 pad0[8];
    void (*set)(u8 *, void *);
    void (*get)(u8 *, void *);
} Table_003D1210;
typedef struct { u8 pad0[8]; s32 (*test)(u8 *); } Filter_003D1210;
typedef struct { u8 pad0[0x2C]; s32 group; f32 blend; u8 pad34[12]; s32 filter; u8 pad44[16]; f32 radius; u8 pad58[0x64]; s32 timers[30]; f32 old_radius; u8 pad138[8]; vu0_v4 position, previous; } State_003D1210;
void func_L01_003D1210(u8 *object, State_003D1210 *state) {
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(vu0_v4 *, vu0_v4 *, f32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern void *func_L01_0043B568(s32, s32, s32);
    extern s32 func_00382498(s32, s32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_L01_0040E570(void *, void *);
    vu0_v4 delta, correction, forward, base, current, output, jitter;
    f32 strength;
    f32 angle;
    Table_003D1210 *table;
    Filter_003D1210 *filter;
    u16 *p;
    u8 *m;
    s32 index;
    s32 group;
    vec_sub_ab(&delta, D_001A4C60, &state->position);
    delta.z = 0;
    {
        f32 dist = func_0038CEA8(&delta);
        f32 radius = state->radius;
        if (dist > radius) {
            dist -= radius;
            func_0038CF68(&correction, &delta, dist);
            vec_sub_ab(D_001A4C60 + 0x80, D_001A4C60 + 0x80, &correction);
        } else if (dist > radius * D_L01_001DF268) {
            f32 falloff;
            dist -= radius * D_L01_001DF268;
            falloff = dist / (radius * (1.0f - D_L01_001DF268));
            dist = dist * falloff * falloff;
            func_0038CF68(&correction, &delta, dist);
            vec_sub_ab(D_001A4C60 + 0x80, D_001A4C60 + 0x80, &correction);
        }
    }
    vec_sub_ba(&delta, &state->position, &state->previous);
    delta.z = 0;
    vec_add_ab(D_001A4C60 + 0x80, D_001A4C60 + 0x80, &delta);
    {
        f32 radius = state->radius;
        f32 ratio = radius / radius;
        state->old_radius = radius;
        *(u128_t *)&state->previous = *(u128_t *)&state->position;
        vec_sub_ba(&delta, &state->position, D_001A4C60);
        func_0038CE20((f32 *)&delta, (f32 *)&delta, 1.0f - ratio);
    }
    vec_sub_ab(D_001A4C60 + 0x80, D_001A4C60 + 0x80, &delta);
    if (state->group == -1) return;
    table = func_L01_0043B568(0x1B78, 0, 16);
    func_0038CE20((f32 *)&forward, (f32 *)(object + 0xC0), 4.0f);
    vec_add_ba(&forward, &forward, D_001A4C60);
    {
        f32 blend = state->blend;
        if (blend < 0.45f) {
            *(u128_t *)&base = *(u128_t *)&forward;
        } else if (blend < 0.95f) {
            func_0038CDF8(&base, &forward, &state->position, (blend - 0.45f) * 2.0f);
        } else {
            *(u128_t *)&base = *(u128_t *)&state->position;
        }
    }
    p = D_L01_0021DE20[state->group];
    index = 0;
    while ((u8)(group = state->group) != 0xFF && group <= D_L01_001E0058 && p != 0 && ((s16)p[-1] >= 0 || p == D_L01_0021DE20[group])) {
    m = D_L01_001E001C_003D1210 + ((*p & 0x7FFF) << 8);
    if (m == 0) return;
    if (m[0x20] == 0xFE) {
        index++;
        goto next;
    }
    if (m[0x20] == 0xFD) {
        index++;
        goto next;
    }
    if (state->filter != -1) {
        filter = func_L01_0043B568(*(s16 *)(m + 0xAA), 1, 0x1C);
        if (filter == 0 || filter->test(m) != 0) goto next;
    }
    if (state->timers[index] == 0) {
        *(u128_t *)&output = *(u128_t *)&base;
        state->timers[index] = D_L01_001DFB40 + func_00382498(12, 25);
    } else if (state->blend > 0.99f) {
        *(u128_t *)&output = *(u128_t *)&base;
    } else if (state->timers[index] < D_L01_001DFB40) {
        table->get(m, &current);
        if (state->blend > 0.95f)
            strength = 1.0f - (state->blend - 0.95f) / 0.05f;
        else
            strength = 1.0f;
        vec_sub_ab(&jitter, &base, &current);
        func_0038CE20((f32 *)&jitter, (f32 *)&jitter, 1.0f + func_003824E0(-0.2f, 0.3f) * strength);
        vec_add_ab(&output, &current, &jitter);
        strength *= func_003824E0(0.25f, 2.0f);
        angle = func_00382538();
        jitter.x = func_0038D098(angle) * strength;
        jitter.y = func_0038D0B0(angle) * strength;
        jitter.z = 0.0f;
        vec_add_ab(&output, &output, &jitter);
        output.z = base.z;
        state->timers[index] = D_L01_001DFB40 + func_00382498(37, 100);
    } else if (state->timers[index] - 80 < D_L01_001DFB40 && func_L01_0040E570(&current, &base) > 64.0f) {
        table->get(m, &current);
        if (state->blend > 0.95f)
            strength = 1.0f - (state->blend - 0.95f) / 0.05f;
        else
            strength = 1.0f;
        vec_sub_ab(&jitter, &base, &current);
        func_0038CE20((f32 *)&jitter, (f32 *)&jitter, 1.0f + func_003824E0(0.1f, 0.4f) * strength);
        vec_add_ab(&output, &current, &jitter);
        strength *= func_003824E0(0.5f, 2.5f);
        angle = func_00382538();
        jitter.x = func_0038D098(angle) * strength;
        jitter.y = func_0038D0B0(angle) * strength;
        jitter.z = 0.0f;
        vec_add_ab(&output, &output, &jitter);
        output.z = base.z;
        state->timers[index] = D_L01_001DFB40 + func_00382498(67, 133);
    } else {
    skip:
        index++;
        goto next;
    }
    table->set(m, &output);
    index++;
next:
    p++;
    }
}
/* localdecomp:end func_L01_003D1210 */

/* localdecomp:start func_L01_003D1848 */
f32 func_L01_00446630(s32, s32, s32, void *);
extern u8 D_001A4C60[];
extern s32 D_L01_001E0100;

void func_L01_003D1848(s32 arg0, void *arg1) {
    f32 temp_f0;
    f32 temp_f2;

    temp_f0 = func_L01_00446630(arg1 + 0x140, D_L01_001E0100 + ((*(s32 *)arg1) << 7) + 0x30, D_L01_001E0100 + ((*(s32 *)((u8 *)arg1 + 4)) << 7) + 0x30, D_001A4C60);
    temp_f2 = *(f32 *)((u8 *)arg1 + 8);
    *(f32 *)((u8 *)arg1 + 0x30) = temp_f0;
    *(f32 *)((u8 *)arg1 + 0x54) = (f32) (temp_f2 + (((*(f32 *)((u8 *)arg1 + 0xC)) - temp_f2) * temp_f0));
}
/* localdecomp:end func_L01_003D1848 */

/* localdecomp:start func_L01_003D18C0 */
extern void func_L01_003D1E30_003D18C0(void);
extern void func_L01_003D2300(void *);
extern void func_L01_00404A10(void *, s32);

void func_L01_003D18C0(s32 a0, s32 *a1) {
    if (a1[4] >= 0) {
        func_L01_003D1E30_003D18C0();
        func_L01_00404A10(func_L01_003D2300, a0);
    }
}
/* localdecomp:end func_L01_003D18C0 */

/* localdecomp:start func_L01_003D1900 */
__asm__(".extern D_L01_001DF2E0, 4");
__asm__(".extern D_L01_001DF2E4, 4");
__asm__(".extern D_L01_001DF2E8, 4");
__asm__(".extern D_L01_001DF2EC, 4");
__asm__(".extern D_L01_001DF2F0, 4");
__asm__(".extern D_L01_001DF2F4, 4");
typedef struct Particle_003D1900 {
    f32 pos[4];
    f32 size, age, angle, spin, scale;
    s32 color;
    struct Particle_003D1900 *next;
} Particle_003D1900;
extern f32 D_L01_001DF2E0;
extern f32 D_L01_001DF2E4;
extern f32 D_L01_001DF2E8;
extern f32 D_L01_001DF2EC;
extern f32 D_L01_001DF2F0;
extern f32 D_L01_001DF2F4;
u8 *func_L01_003D1900(u8 *obj, u8 *state, f32 *pos, f32 scale) {
    extern f32 func_00382538(void);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    Particle_003D1900 *p = *(Particle_003D1900 **)(state + 0x138);
    if (p == 0) return 0;
    *(Particle_003D1900 **)(state + 0x138) = p->next;
    *(u128_t *)p = *(u128_t *)pos;
    p->angle = func_00382538();
    p->spin = func_L01_00443A18(D_L01_001DF2E0 * 0.017453292f * 0.020000001f, D_L01_001DF2E4 * 0.017453292f * 0.020000001f);
    p->size = func_003824E0(D_L01_001DF2E8, D_L01_001DF2EC);
    p->scale = func_003824E0(D_L01_001DF2F0, D_L01_001DF2F4) * scale;
    p->age = 0.0f;
    p->color = func_0038DBD8(*(s32 *)(state + 0x14), *(s32 *)(state + 0x18), func_003824E0(p->age, 1.0f));
    if (*(Particle_003D1900 **)(state + 0x13C)) {
        Particle_003D1900 *q = *(Particle_003D1900 **)(state + 0x13C);
        if (p->pos[2] < q->pos[2]) {
            p->next = q;
            *(Particle_003D1900 **)(state + 0x13C) = p;
        } else {
            while (q->next && q->next->pos[2] < p->pos[2]) q = q->next;
            p->next = q->next;
            q->next = p;
        }
    } else {
        *(Particle_003D1900 **)(state + 0x13C) = p;
        p->next = 0;
    }
    return (u8 *)p;
}
/* localdecomp:end func_L01_003D1900 */

/* localdecomp:start func_L01_003D1A50 */
#include "vu0.h"
typedef struct { u8 pad[0x14]; f32 life; } Particle_003D1A50;
extern s32 D_L01_001DF2DC;
extern f32 D_L01_001DF300;
extern s32 D_L01_001DFB40;
__asm__(".extern D_L01_001DF2DC, 4");
__asm__(".extern D_L01_001DF300, 4");
void func_L01_003D1A50(u8 *obj,u8 *state) {
    extern void func_0038CE20(void *,void *,f32);
    extern f32 func_003824E0(f32,f32);
    extern f32 func_0038DAB8(f32,f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern u8 *func_L01_003D1900(u8 *,u8 *,f32 *,f32);
    vu0_v4 point,offset;
    f32 r,angle;
    s32 i;
    Particle_003D1A50 *p;
    s32 delay;
    if(*(s32 *)(state+0x10)<0) return;
    if(*(f32 *)(state+0x30)<1.0f) {
        qzero(&offset);
        func_0038CE20(&offset,obj+0xC0,-5.0f);
        offset.z-=5.0f;
    }
    for(i=0;i<D_L01_001DF2DC;) {
        r=func_003824E0(0.0f,1.0f);
        r=(1.0f-r*r*r)* *(f32 *)(state+0x54)*2.0f+5.0f;
        angle=func_0038DAB8(*(f32 *)(obj+0xF8),func_003824E0(-0.9599310756f,0.9599310756f));
        point.x=func_0038D098(angle)*r;
        point.y=func_0038D0B0(angle)*r;
        point.z=0.0f;
        vec_add_ba(&point,&point,state+0x140);
        point.z+=func_003824E0(-12.0f,2.0f);
        if(*(f32 *)(state+0x30)<1.0f) vec_add_ab(&point,&point,&offset);
        p=(Particle_003D1A50 *)func_L01_003D1900(obj,state,(f32 *)&point,1.0f);
        if(!p) break;
        i++;
        p->life=1.0f;
    }
    delay=D_L01_001DFB40+((s32)D_L01_001DF300*5+2)/6;
    *(f32 *)(state+0x20)=12.0f;
    *(s32 *)(state+0x1C)=delay;
}
/* localdecomp:end func_L01_003D1A50 */

/* localdecomp:start func_L01_003D1C60 */
#include "vu0.h"
__asm__(".extern D_L01_001DF334, 4");
__asm__(".extern D_L01_001DF32C, 4");
__asm__(".extern D_L01_001DF330, 4");
__asm__(".extern D_L01_001DF338, 4");
__asm__(".extern D_L01_001DF33C, 4");
__asm__(".extern D_L01_001DF300, 4");
extern s32 D_L01_001E0100;
extern f32 D_L01_001DF334;
extern f32 D_L01_001DF32C;
extern f32 D_L01_001DF330;
extern f32 D_L01_001DF338;
extern f32 D_L01_001DF33C;
extern f32 D_L01_001DF300;
extern s32 D_L01_001DFB40;
void func_L01_003D1C60(u8 *obj, u8 *state)
{
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern u8 *func_L01_003D1900(u8 *, u8 *, f32 *, f32);
    f32 pos[4], base[4];
    f32 r, radius, angle;
    s32 i;
    u8 *p;
    if(*(s32 *)(state+0x10)<0) return;
    func_0038CE20(base,(f32 *)(obj+0xD0),D_L01_001DF334);
    vec_add_ab(base,base,(void *)((*(s32 *)(state+0x64)<<7)+D_L01_001E0100+0x30));
    for(i=0;i<160;i++) {
        r=func_003824E0(0.05f,1.0f);
        radius=(1.0f-r*r*r)**(f32 *)(state+0x54)*2.0f+5.0f;
        r=func_003824E0(D_L01_001DF32C*0.017453292f,D_L01_001DF330*0.017453292f);
        angle=func_0038DAB8(*(f32 *)(obj+0xF8),r);
        pos[0]=func_0038D098(angle)*radius;
        pos[1]=func_0038D0B0(angle)*radius;
        pos[2]=0.0f;
        pos[2]+=func_003824E0(D_L01_001DF338,D_L01_001DF33C);
        vec_add_ab(pos,pos,base);
        p=func_L01_003D1900(obj,state,pos,1.0f);
        if(p==0) break;
        *(f32 *)(p+0x14)=1.0f;
    }
    *(s32 *)(state+0x1C)=D_L01_001DFB40+(((s32)D_L01_001DF300*5+2)/6);
    *(f32 *)(state+0x20)=12.0f;
}
/* localdecomp:end func_L01_003D1C60 */

/* localdecomp:start func_L01_003D1E30 */
#include "vu0.h"
typedef struct { u8 pad[0x25C4]; s32 state; } Hero_003D1E30;
extern Hero_003D1E30 D_001A4BE0_003D1E30;
extern vu0_v4 D_L01_001E2A40_003D1E30;
extern s32 D_L01_001DFB40;
extern s32 D_L01_001E0100;
extern f32 D_L01_001DF2F8, D_L01_001DF300_003D1E30, D_L01_001DF304, D_L01_001DF308;
extern f32 D_L01_001DF30C, D_L01_001DF310, D_L01_001DF314, D_L01_001DF318, D_L01_001DF31C;
__asm__(".extern D_L01_001DF2F8, 4");
__asm__(".extern D_L01_001DF300_003D1E30, 4");
__asm__(".extern D_L01_001DF304, 4");
__asm__(".extern D_L01_001DF308, 4");
__asm__(".extern D_L01_001DF30C, 4");
__asm__(".extern D_L01_001DF310, 4");
__asm__(".extern D_L01_001DF314, 4");
__asm__(".extern D_L01_001DF318, 4");
__asm__(".extern D_L01_001DF31C, 4");
void func_L01_003D1E30(u8 *m, u8 *d) {
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_0038CE20_003D1E30(void *, void *, f32);
    extern u8 *func_L01_003D1900_003D1E30(u8 *, u8 *, f32 *, f32);
    vu0_v4 p, v;
    u8 *prev = 0;
    u8 *node = *(u8 **)(d + 0x13C);
    f32 t, fr, speed, radius, f;
    s32 delay;
    while (node) {
        if (*(f32 *)(node + 8) > D_L01_001E2A40_003D1E30.z) {
            if (prev) *(u8 **)(prev + 0x28) = *(u8 **)(node + 0x28);
            else *(u8 **)(d + 0x13C) = *(u8 **)(node + 0x28);
            *(u8 **)(node + 0x28) = *(u8 **)(d + 0x138);
            *(u8 **)(d + 0x138) = node;
            if (prev) node = *(u8 **)(prev + 0x28);
            else node = *(u8 **)(d + 0x13C);
        } else {
            *(f32 *)(node + 0x18) = func_0038DAB8(*(f32 *)(node + 0x18), *(f32 *)(node + 0x1C));
            if (*(f32 *)(node + 0x14) < 1.0f) {
                *(f32 *)(node + 0x14) += D_L01_001DF2F8;
                if (*(f32 *)(node + 0x14) > 1.0f) *(f32 *)(node + 0x14) = 1.0f;
            }
            prev = node;
            node = *(u8 **)(node + 0x28);
        }
    }
    if (D_001A4BE0_003D1E30.state != 0xB0) return;
    if (D_L01_001DFB40 < *(s32 *)(d + 0x1C)) return;
    t = *(f32 *)(d + 0x30);
    if (t > D_L01_001DF310) return;
    if (t < D_L01_001DF30C) {
        fr = t / D_L01_001DF30C;
        delay = ((s32)(D_L01_001DF300_003D1E30 + (D_L01_001DF304 - D_L01_001DF300_003D1E30) * fr) * 5 + 2) / 6;
    } else {
        fr = (t - D_L01_001DF30C) / (D_L01_001DF310 - D_L01_001DF30C);
        delay = ((s32)(D_L01_001DF304 + (D_L01_001DF308 - D_L01_001DF304) * fr) * 5 + 2) / 6;
    }
    speed = D_L01_001DF318 + (D_L01_001DF31C - D_L01_001DF318) * fr;
    *(s32 *)(d + 0x1C) = D_L01_001DFB40 + delay;
    if (*(f32 *)(d + 0x20) < 40.0f) {
        *(f32 *)(d + 0x20) += 0.5f;
        if (*(f32 *)(d + 0x20) > 40.0f) *(f32 *)(d + 0x20) = 40.0f;
    }
    f = func_003824E0(0.0f, 1.0f);
    radius = (1.0f - f*f*f)*10.0f + 5.0f;
    p.x = func_0038D098(func_00382538()) * radius;
    p.y = func_0038D0B0(func_00382538()) * radius;
    p.z = 0.0f;
    vec_add_ba(&p, &p, &D_L01_001E2A40_003D1E30);
    p.z -= func_003824E0(*(f32 *)(d + 0x20), *(f32 *)(d + 0x20) + 8.0f);
    func_0038CE20_003D1E30(&v, m + 0xC0, 8.0f);
    vec_add_ab(&p, &v, &p);
    if (*(f32 *)((*(s32 *)(d + 4) << 7) + D_L01_001E0100 + 0x38) + D_L01_001DF314 < p.z)
        func_L01_003D1900_003D1E30(m, d, (f32 *)&p, speed);
}
/* localdecomp:end func_L01_003D1E30 */

/* localdecomp:start func_L01_003D2158 */
extern s32 D_0016C580[];
extern u8 D_L01_0023ACC0[];
extern u8 D_L01_001D98B0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D98C0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D98D0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D98E0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D98F0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D9900[] __attribute__((section(".sdata")));
extern u8 D_L01_001D9910[] __attribute__((section(".sdata")));
extern f32 D_L01_001D9920;
__asm__(".extern D_L01_001D9920, 16");
void func_L01_003D2158(s32 unused, u8 *state) {
    extern void func_0038D308(void *, void *);
    extern void func_0038CB78(s32, s32, s32);
    extern void func_L01_0043A430(void *, s32, s32);
    extern void func_0038D750(void *, s32, f32);
    extern void func_003C6680(void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *);
    u8 *row = (u8 *)D_L01_001E0100 + (*(s32 *)(state + 0x64) << 7);
    *(u128_t *)((u8 *)D_0016C580[0] + 0x10) = *(u128_t *)(row + 0x30);
    *(u128_t *)((u8 *)D_0016C580[0] + 0xF0) = *(u128_t *)(row + 0x70);
    func_0038D308((u8 *)D_0016C580[0] + 0xC0, (u8 *)D_0016C580[0] + 0xF0);
    if (*(s32 *)(state + 0x60)) {
        func_0038CB78((s32)(state + 0x70), 0, 0x40);
        func_L01_0043A430((void *)D_0016C580[0], 0, (s32)(state + 0x70));
        func_0038D750(state + 0x80, 1, -1.3962634f);
    }
    D_L01_001D9920 = *(f32 *)((u8 *)D_0016C580[0] + 0x18);
    func_003C6680((void *)D_0016C580[0], D_L01_0023ACC0, 0, 0,
                 D_L01_001D98E0, D_L01_001D98F0, D_L01_001D98B0, D_L01_001D9910,
                 D_L01_001D9900, D_L01_001D98C0, D_L01_001D98D0);
}
/* localdecomp:end func_L01_003D2158 */

/* localdecomp:start func_L01_003D2278 */
extern s32 D_0016C580[];
extern void func_003C2C98(s32, void *);

void func_L01_003D2278(s32 a0, u8 *a1) {
    if (*(s32 *)(a1 + 96)) {
        func_003C2C98(D_0016C580[0], a1 + 112);
    }
}
/* localdecomp:end func_L01_003D2278 */

/* localdecomp:start func_L01_003D22A8 */
extern s32 D_L01_001DF320;
__asm__(".extern D_L01_001DF320, 4");
extern s32 D_001A4E18[];
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
void func_L01_003D22A8(void *obj) {
    D_001A4E18[0] = (D_L01_001DF320 * 5 + 2) / 6;
    func_L01_00452560(0, 5, 0, 1, 0, 0, 0);
}
/* localdecomp:end func_L01_003D22A8 */



/* localdecomp:start func_L01_003D2300 */
typedef struct Node_003D2300 {
    f32 x, y, z, padC;
    f32 radius;
    f32 alpha;
    f32 angle;
    f32 pad1C;
    f32 scale;
    u32 color;
    struct Node_003D2300 *next;
} Node_003D2300;
typedef struct { u8 pad[0x10]; u8 *texture; u8 pad14[0x128]; Node_003D2300 *head; } Vars_003D2300;
extern f32 D_L01_001DF2FC_003D2300;
__asm__(".extern D_L01_001DF2FC_003D2300, 4");
extern f32 D_L01_001DF340_003D2300[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DF340_003D2300, 4");
extern f32 D_L01_001DF360_003D2300[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DF360_003D2300, 4");
extern f32 D_L01_001DF344_003D2300[] __attribute__((section(".sdata")));
extern f32 D_L01_001DF364_003D2300[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2300[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2304[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2308[] __attribute__((section(".sdata")));
extern u32 D_L01_001E2330[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2340[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2344[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2A40[];
/* Draws each node of the list as a quad: radius-scaled cos/sin axes at the node's angle and a
   quarter turn later, its alpha faded out when D_L01_001E2A40[2] (the camera's z) is less than
   D_L01_001DF2FC_003D2300 u above the node. */
void func_L01_003D2300(void *moby) {
    extern void func_003A9440(long, unsigned long);
    extern long func_00389598(void *);
    extern void func_0038C750(void);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_003D3A24(s32, void *, void *, void *, s32);
    Vars_003D2300 *vars = *(Vars_003D2300 **)((u8 *)moby + 0x68);
    Node_003D2300 *node;
    f32 a[4], b[4];
    f32 dz, fade, angle;
    u32 color;
    s32 i;
    func_003A9440(8, 0);
    func_003A9440(20, 0xFF9000000260UL);
    func_003A9440(71, 0x513F1);
    func_003A9440(6, func_00389598(vars->texture + 0x64));
    func_003A9440(66, 0x8000000044UL);
    func_0038C750();
    for (i = 0; i < 4; i++) {
        D_L01_001E2340[i * 2] = D_L01_001DF340_003D2300[i * 2];
        D_L01_001E2344[i * 2] = D_L01_001DF344_003D2300[i * 2];
    }
    for (node = vars->head; node != 0; node = node->next) {
        dz = D_L01_001E2A40[2] - node->z;
        if (dz < D_L01_001DF2FC_003D2300) {
            fade = dz / D_L01_001DF2FC_003D2300;
            if (fade < 0.01f) continue;
        } else {
            fade = 1.0f;
        }
        color = node->color + ((s32)(node->scale * node->alpha * fade * 127.0f) << 24);
        a[0] = func_0038D098(node->angle) * node->radius;
        a[1] = func_0038D0B0(node->angle) * node->radius;
        a[2] = 0.0f;
        angle = func_0038DAB8(node->angle, 1.5707964f);
        b[0] = func_0038D098(angle) * node->radius;
        b[1] = func_0038D0B0(angle) * node->radius;
        b[2] = 0.0f;
        for (i = 0; i < 4; i++) {
            D_L01_001E2330[i] = color;
            D_L01_001E2300[i * 3] = node->x + a[0] * D_L01_001DF360_003D2300[i * 2] + b[0] * D_L01_001DF364_003D2300[i * 2];
            D_L01_001E2304[i * 3] = node->y + a[1] * D_L01_001DF360_003D2300[i * 2] + b[1] * D_L01_001DF364_003D2300[i * 2];
            D_L01_001E2308[i * 3] = node->z;
        }
        func_003D3A24(4, D_L01_001E2300, D_L01_001E2330, D_L01_001E2340, 1);
    }
    func_003A9440(71, 0x5360B);
}
/* localdecomp:end func_L01_003D2300 */

/* localdecomp:start func_L01_003D25D8 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero D_001A4BE0;
extern s32 D_L01_001E0100;
extern f32 D_L01_001E2A40[];
extern f32 D_L01_001DF380;
__asm__(".extern D_L01_001DF380, 4");
extern f32 D_L01_001DF384;
__asm__(".extern D_L01_001DF384, 4");
extern f32 D_L01_001DF388;
__asm__(".extern D_L01_001DF388, 4");
extern f32 D_L01_001DF38C;
__asm__(".extern D_L01_001DF38C, 4");
extern f32 D_L01_001DF390;
__asm__(".extern D_L01_001DF390, 4");
extern f32 D_L01_001DF394;
__asm__(".extern D_L01_001DF394, 4");
extern f32 D_L01_001DF398;
__asm__(".extern D_L01_001DF398, 4");
extern f32 D_L01_001DF39C;
__asm__(".extern D_L01_001DF39C, 4");
extern f32 D_L01_001DF3A0;
__asm__(".extern D_L01_001DF3A0, 4");
extern f32 D_L01_001DF3A4;
__asm__(".extern D_L01_001DF3A4, 4");
extern f32 D_L01_001DF3A8;
__asm__(".extern D_L01_001DF3A8, 4");
extern f32 D_L01_001DF3AC;
__asm__(".extern D_L01_001DF3AC, 4");
extern f32 D_L01_001DF3B0;
__asm__(".extern D_L01_001DF3B0, 4");
extern f32 D_L01_001DF3B4;
__asm__(".extern D_L01_001DF3B4, 4");

void func_L01_003D25D8(u8 *obj,u8 *state,void *target)
{
    extern f32 func_0038CED8(void *);
    extern f32 func_0038D160(f32,f32);
    extern f32 func_0038DBA0(f32,f32);
    extern f32 func_0038DAB8(f32,f32);
    extern void func_0038D308(void *,void *);
    extern void func_0038CF68(void *,void *,f32);
    extern void func_0038CE20(f32 *,f32 *,f32);
    extern f32 func_003824E0(f32,f32);
    extern f32 func_L01_00443A18(f32,f32);
    extern void *func_L01_0043B568(s32,s32,s32);
    vu0_v4 pos,rot,vel,matrix[3],delta,angles,hero;
    f32 floor,angle,pitch,spread,limit;
    floor=*(f32 *)((*(s32 *)(state+4)<<7)+D_L01_001E0100+0x38)+*(f32 *)(state+0x3C);
    if(target==D_001A4BE0.hero_moby && *(s32 *)(state+0x5C)!=-1) {
        vec_sub_ba(&delta,(void *)((*(s32 *)(state+0x5C)<<7)+D_L01_001E0100+0x30),&D_001A4BE0.pos);
        pitch=func_0038D160(func_0038CED8(&delta),delta.z);
        angle=func_0038DBA0(D_L01_001E2A40[5],-pitch);
        if(D_L01_001DF39C*0.017453292f<angle) {
            qzero(&angles);
            angles.y=func_0038DAB8(D_L01_001E2A40[5],D_L01_001DF39C);
            angles.z=func_0038D160(delta.x,delta.y);
            func_0038D308(matrix,&angles);
            *(u128_t *)&delta=*(u128_t *)matrix;
        }
        func_0038CF68(&delta,&delta,D_L01_001DF398);
        vec_add_ba(&pos,&delta,&D_001A4BE0.pos);
        spread=func_003824E0(D_L01_001DF3A0*0.017453292f,D_L01_001DF3A4*0.017453292f);
        limit=D_L01_001DF39C*0.017453292f;
        if(limit*0.3f<angle) spread*= (angle-limit*0.3f)/(limit*0.7f);
    } else {
        func_0038CE20((f32 *)&pos,(f32 *)(obj+0xC0),func_003824E0(D_L01_001DF380,D_L01_001DF384));
        pitch=func_L01_00443A18(D_L01_001DF388,D_L01_001DF38C);
        if(target==D_001A4BE0.hero_moby) pitch*=0.25f;
        func_0038CE20((f32 *)&delta,(f32 *)(obj+0xD0),pitch);
        __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf2, $vf2, $vf1\n\tlqc2 $vf1, %3\n\tsqc2 $vf1, %1\n\tsqc2 $vf2, %0\n\tlqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "+m"(pos), "=m"(hero) : "m"(delta), "m"(D_001A4BE0.pos) : "vf1","vf2");
        if(target && target!=D_001A4BE0.hero_moby)
            pos.z-=func_003824E0(D_L01_001DF390,D_L01_001DF394)*0.5f;
        else pos.z-=func_003824E0(D_L01_001DF390,D_L01_001DF394);
        if(target==D_001A4BE0.hero_moby)
            spread=func_003824E0(D_L01_001DF3A0*0.017453292f,D_L01_001DF3A4*0.017453292f);
        else spread=func_003824E0(D_L01_001DF3A8*0.017453292f,D_L01_001DF3AC*0.017453292f);
    }
    if(pos.z<floor) {
        if(D_001A4BE0.pos.z-floor<64.0f) return;
        if(target==D_001A4BE0.hero_moby && D_L01_001DF398*0.3f<floor-pos.z) return;
        pos.z=floor;
    }
    qzero(&rot);
    rot.y=spread;
    if(target)
        rot.z=func_0038DAB8(*(f32 *)(obj+0xF8),func_003824E0(D_L01_001DF3B0*0.017453292f,D_L01_001DF3B4*0.017453292f));
    else
        rot.z=func_0038DAB8(*(f32 *)(obj+0xF8),(func_003824E0(D_L01_001DF3B0*0.017453292f,D_L01_001DF3B4*0.017453292f)+3.1415927f)*0.5f);
    func_0038D308(matrix,&rot);
    func_0038CE20((f32 *)&vel,(f32 *)matrix,0.36f);
    (*(s32 (**)(void *,void *,void *,void *,f32))func_L01_0043B568(7556,0,4))(obj,target,&pos,&vel,(f32)*(s32 *)(state+0x48));
}
/* localdecomp:end func_L01_003D25D8 */

/* localdecomp:start func_L01_003D2A18 */
extern s32 D_001A71A0 __attribute__((section(".data")));
typedef struct {
    u8 pad0[0x30];
    f32 t;              /* 0x30 */
    u8 pad1[4];         /* 0x34 */
    s32 sel;            /* 0x38 */
    u8 pad2[0xB4];      /* 0x3C */
    f32 times[4];       /* 0xF0 */
    s32 values[4];      /* 0x100 */
} S_003D2A18;

void func_L01_003D2A18(void *obj, void *sv) {
    S_003D2A18 *s = sv;
    extern s32 func_0038CAD0(s32 *);
    s32 i;

    if (s->sel == 0) {
        if (s->t < s->times[0]) return;
        if (s->times[3] < s->t) return;
    } else if (!func_0038CAD0(&s->sel)) {
        return;
    }
    func_L01_003D25D8(obj, (u8 *)s, (void *)D_001A71A0);
    for (i = 1; i < 4; i++) {
        if (s->t < s->times[i]) {
            f32 lower = s->times[i - 1];
            s32 base = s->values[i - 1];
            s32 delta = s->values[i] - base;
            s32 value = (s32)((f32)delta * ((s->t - lower) / (s->times[i] - lower))) + base;
            s->sel = (value * 5 + 2) / 6;
            break;
        }
    }
}
/* localdecomp:end func_L01_003D2A18 */

/* localdecomp:start func_L01_003D2B50 */
typedef struct { u8 pad[8]; s32 (*test)(u8 *); } Callbacks_003D2B50;
extern u16 *D_L01_0021DE20[];
extern u8 *D_L01_001E001C[] __attribute__((section(".sdata")));
extern u8 *D_L01_001E001C_003D2B50;
extern s32 D_L01_001E0058;
__asm__(".extern D_L01_001E0058, 4");
__asm__(".extern D_L01_001E001C_003D2B50, 4");
static inline s32 state_003D2B50(u8 *m) { return m[0x20]; }
void func_L01_003D2B50(void *owner, void *state)
{
    extern Callbacks_003D2B50 *func_L01_0043B568(s32, s32, s32);
    extern s32 func_0038CAD0(s32 *);
    extern void func_L01_00446BC8(u8 *, void *, s32, u8 *, f32);
    extern void func_L01_003D25D8(u8 *, u8 *, void *);
    u8 *s=state;
    u16 *p=D_L01_0021DE20[*(s32 *)(s+0x2C)];
    s32 count=0;
    s32 index;
    f32 *thresholds;
    s32 child_index;
    u8 *child;
    s32 status;
    u8 *m;
    Callbacks_003D2B50 *vt;
    for (; (*(s32 *)(s+0x2C)&255)!=255 && *(s32 *)(s+0x2C)<=D_L01_001E0058 && p &&
         ((s16)p[-1]>=0 || p==D_L01_0021DE20[*(s32 *)(s+0x2C)]); p++) {
        m=(u8 *)((s32)D_L01_001E001C[0]+((*p&0x7FFF)<<8));
        if (!m) break;
        status=state_003D2B50(m);
        if (status==254) continue;
        if (status==253) continue;
        if (*(s32 *)(s+0x40)!=-1) {
            vt=func_L01_0043B568(*(s16 *)(m+0xAA),1,28);
            if (!vt || vt->test(m)) continue;
        }
        count++;
    }
    *(s32 *)(s+0xE8)=count;
    if (!count || count<=*(s32 *)(s+0xE4)) return;
    if (*(s32 *)(s+0xEC)!=0 && !func_0038CAD0((s32 *)(s+0xEC)) &&
        (*(s32 *)(s+0xEC)>=22 || *(f32 *)(s+0x30)<*(f32 *)(s+0xE0))) return;
    thresholds=(f32 *)(s+0xD0);
    index=5-*(s32 *)(s+0xE8);
    if (*(f32 *)(s+0x30)<*(f32 *)((s32)thresholds+(index<<2))) {
        *(s32 *)(s+0xEC)=5;
        return;
    }
    goto dispatch;
kill_child:
    child=D_L01_001E001C_003D2B50+(child_index<<8);
    func_L01_00446BC8(child,owner,0x10001,child+0x10,9999.0f);
    return;
dispatch:
    if ((index<4 && *(f32 *)((s32)thresholds+((index+1)<<2))<=*(f32 *)(s+0x30)) || 0.95f<*(f32 *)(s+0x30)) {
        for (p=D_L01_0021DE20[*(s32 *)(s+0x2C)]; (*(s32 *)(s+0x2C)&255)!=255 &&
             *(s32 *)(s+0x2C)<=D_L01_001E0058 && p &&
             ((s16)p[-1]>=0 || p==D_L01_0021DE20[*(s32 *)(s+0x2C)]); p++) {
            m=(u8 *)((s32)D_L01_001E001C[0]+((*p&0x7FFF)<<8));
            if (!m) return;
            status=state_003D2B50(m);
        if (status==254) continue;
        if (status==253) continue;
            if (*(s32 *)(s+0x40)!=-1) {
                vt=func_L01_0043B568(*(s16 *)(m+0xAA),1,28);
                if (!vt || vt->test(m)) continue;
            }
            child_index=*(s32 *)(*(u8 **)(m+0x68)+0x50);
            if (child_index!=-1) goto kill_child;
        }
    } else {
        for (p=D_L01_0021DE20[*(s32 *)(s+0x2C)]; (*(s32 *)(s+0x2C)&255)!=255 &&
             *(s32 *)(s+0x2C)<=D_L01_001E0058 && p &&
             ((s16)p[-1]>=0 || p==D_L01_0021DE20[*(s32 *)(s+0x2C)]); p++) {
            m=(u8 *)((s32)D_L01_001E001C[0]+((*p&0x7FFF)<<8));
            if (!m) break;
            status=state_003D2B50(m);
        if (status==254) continue;
        if (status==253) continue;
            if (*(s32 *)(s+0x40)!=-1) {
                vt=func_L01_0043B568(*(s16 *)(m+0xAA),1,28);
                if (!vt || vt->test(m)) continue;
            }
            func_L01_003D25D8(owner,state,m);
            break;
        }
        *(s32 *)(s+0xEC)=67;
    }
}
/* localdecomp:end func_L01_003D2B50 */

/* localdecomp:start func_L01_003D2F58 */
typedef struct { u8 pad[0x30]; f32 time; u8 pad34[0x44-0x34]; s32 timer; u8 pad48[0x110-0x48]; f32 times[4]; s32 values[4]; } State_003D2F58;
void func_L01_003D2F58(void *obj, void *arg) {
    extern s32 func_0038CAD0(s32 *);
    extern void func_L01_003D25D8(u8 *, u8 *, void *);
    State_003D2F58 *state = arg;
    s32 i;
    if (state->timer == 0) {
        if (state->time < state->times[0]) return;
        if (state->time > state->times[3]) return;
    } else {
        if (!func_0038CAD0(&state->timer)) return;
    }
    func_L01_003D25D8(obj, (u8 *)state, 0);
    for (i = 1; i < 4; i++) {
        if (state->time < state->times[i]) {
            s32 n = (s32)((f32)(state->values[i] - state->values[i-1]) *
                ((state->time - state->times[i-1]) / (state->times[i] - state->times[i-1]))) + state->values[i-1];
            state->timer = (n * 5 + 2) / 6;
            break;
        }
    }
}
/* localdecomp:end func_L01_003D2F58 */

/* localdecomp:start func_L01_003D3090 */
extern void func_L01_003D2A18(void *, void *);
extern void func_L01_003D2B50(void *, void *);
extern void func_L01_003D2F58(void *, void *);

void func_L01_003D3090(void *a0, u8 *a1) {
    if (*(s32 *)(a1 + 52) != 0) {
        func_L01_003D2A18(a0, a1);
        func_L01_003D2B50(a0, a1);
        func_L01_003D2F58(a0, a1);
    }
}
/* localdecomp:end func_L01_003D3090 */

/* localdecomp:start func_L01_003D30E8 */
int func_L01_003D30E8(u8 *a) {
    u8 *p = *(u8 **)(a + 104);
    return *(s32 *)(p + 232) > *(s32 *)(p + 228);
}
/* localdecomp:end func_L01_003D30E8 */

/* localdecomp:start func_L01_003D3100 */
typedef struct {
    u8 p0[0xB0];
    s32 xB0;
    u8 pB4[0x168 - 0xB4];
    u8 x168[0x18];
    s32 x180;
    u8 p184[4];
    s32 x188;
} P_003D3100;
typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 p21[0x21];
    u8 x42;
    u8 p43[5];
    f32 x48;
    u8 p4C[0x14];
    u8 x60;
    u8 p61[7];
    P_003D3100 *p68;
    u8 p6C[0x10];
    s16 x7C;
    u8 p7E[0x42];
    vu0_v4 xC0;
    u8 pD0[0x20];
    vu0_v4 xF0;
} M_003D3100;
typedef struct { u8 p0[0x18]; void *w18; u8 p1C[4]; vu0_v4 v20; } T_003D3100;
typedef struct { u8 p0[1]; u8 b1; u8 p2[0xEE]; } R_003D3100;
extern T_003D3100 D_L01_001EAA00;
extern R_003D3100 D_L01_002C5600[];
extern u8 D_001425C0[];
extern void *D_L01_001DAFEC;
extern s32 D_L01_001D6740;
extern s32 D_L01_001D673C;
extern void func_0038D570(void *, void *);
extern void func_003C48A8(void *, void *);
extern void func_L01_0044C638(void *, s32, void *, void *, void *, void *);
extern void func_0038D308(void *, void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_0038CAD0(s32 *);
extern void func_L01_003D42D0(void *);
extern f32 func_0038D160(f32, f32);
extern void func_L01_004471A8(void *, f32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_003D3CF8(u8 *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_L01_004455E8(void *, f32, f32, void *, f32, f32);
extern f32 func_0038CF38(void *, void *);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern void func_0038CF68_003D3100(vu0_v4 *, vu0_v4 *, f32);
extern s32 func_L01_0045A898(void *, void *, f32);
extern void func_003C3DA0(void *, void *, s32, s32, f32);
extern s32 func_003D5630(void);
extern void func_L01_00451290(void *, void *, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
typedef struct { u8 p0[0x368]; s16 mode; } Hero_003D3100;

void func_L01_003D3100(M_003D3100 *obj)
{
    P_003D3100 *p = obj->p68;
    vu0_v4 a, b;
    f32 angle, r;
    s32 m;

    if (obj->state != 0 && D_L01_001DAFEC != 0) {
        f32 mtx[16];
        {
        func_0038D570(mtx, &obj->xC0);
        func_003C48A8(mtx, &a);
        func_L01_0044C638(obj, (s32)D_L01_001DAFEC, &obj->pos, &a, &obj->pos, &b);
        func_0038D308(&obj->xC0, &b);
        obj->xF0 = b;
        }
    }
    m = func_L01_00447490(obj, 0x8010000, 0);
    if (func_0038CAD0(&p->x188) || m) {
        func_L01_003D42D0(obj);
    }
    if (((R_003D3100 *)((u8 *)D_L01_002C5600 + D_001425C0[0x8F] * 0xF0))->b1 >= 2) {
        obj->x7C = 3;
    }
    angle = func_0038D160(obj->pos.x - D_001A4BE0.pos.x, obj->pos.y - D_001A4BE0.pos.y);
    if (((Hero_003D3100 *)&D_001A4BE0)->mode == 0 && D_L01_001D673C == 0) {
        func_L01_004471A8(obj, 0.4f);
    }
    switch (obj->state) {
    case 0:
        func_L01_004450F0((u8 *)obj, 1, -1);
        break;
    case 1:
        if (obj->x60 & 2) {
            r = func_003824E0(0.0f, 100.0f);
            if (0.0f <= r && r < 20.0f) func_003C3A10(obj, 0, 0, 8);
            if (20.0f <= r && r < 40.0f) func_003C3A10(obj, 1, 0, 8);
            if (40.0f <= r && r < 100.0f) func_003C3A10(obj, 2, 0, 8);
        }
        if (func_L01_0044E1B8(obj, 15.0f) && obj->x42 == 2) {
            u8 n = ((R_003D3100 *)((u8 *)D_L01_002C5600 + D_001425C0[0x8F] * 0xF0))->b1;
            if (n != 0) {
                if (n < 4) {
                    func_003A52A0(0, 0, obj);
                    func_L01_003D3CF8((u8 *)obj);
                }
            }
        }
        if (obj->x42 == 2) {
            func_L01_004455E8(obj, func_0038DAB8(obj->xF0.z, 3.1415927f), 0.0004886922f, p->x168, 0.0006283186f, 0.03141593f);
        }
        if (func_0038CF38(&obj->pos, D_001A4C60) < 2.0f && D_L01_001D6740 == 0 && D_L01_001D673C == 0) {
            func_L01_004450F0((u8 *)obj, 2, -1);
            func_003C3A10(obj, 3, 0, 8);
            obj->x48 = 0.75f;
        }
        if (func_0038CAD0(&p->x180) && D_L01_001D6740 == 0 && D_L01_001D673C == 0) {
            if (func_00382468(2)) {
                func_L01_004450F0((u8 *)obj, 5, -1);
                p->x180 = (func_00382498(400, 600) * 5 + 2) / 6;
                func_003C3A10(obj, 3, 0, 8);
                obj->x48 = 0.75f;
            } else {
                func_L01_004450F0((u8 *)obj, 6, -1);
                p->x180 = (func_00382498(180, 360) * 5 + 2) / 6;
                func_003C3A10(obj, 4, 0, 8);
            }
        }
        break;
    case 6:
        if (obj->x60 & 2) {
            func_003C3A10(obj, 4, 0, 8);
        }
        if (func_0038CAD0(&p->x180)) {
            func_L01_004450F0((u8 *)obj, 1, -1);
            p->x180 = (func_00382498(120, 600) * 5 + 2) / 6;
            func_003C3A10(obj, func_00382468(2), 0, 8);
        }
        break;
    case 5:
        if (obj->x60 & 2) {
            func_003C3A10(obj, 3, 0, 8);
            obj->x48 = 0.75f;
        }
        if (func_0038CF38(&obj->pos, D_001A4C60) < 2.0f) {
            func_L01_004450F0((u8 *)obj, 2, -1);
            obj->x48 = 0.1f;
            func_003C3A10(obj, 3, 0, 8);
        }
        if (func_0038CAD0(&p->x180)) {
            func_L01_004450F0((u8 *)obj, 1, -1);
            p->x180 = (func_00382498(400, 600) * 5 + 2) / 6;
        }
        {
            vu0_v4 c;
            func_L01_004455E8(obj, func_0038DAB8(obj->xF0.z, func_003824E0(-45.0f, 45.0f) * 0.017453292f), 0.00020943953f, p->x168, 0.0006283186f, 0.015707964f);
            func_0038CF68_003D3100(&b, &obj->xC0, 10.0f);
            vec_add_ba(&a, &obj->pos, &b);
            c = obj->pos;
            func_L01_0045A898(obj, &a, obj->xF0.z);
            if (p->xB0 >= 10) {
                func_L01_004455E8(obj, func_0038DAB8(obj->xF0.z, 3.1415927f), 0.00055850536f, p->x168, 0.0006283186f, 0.015707964f);
            }
        }
        break;
    case 2:
        if (func_0038CF38(&obj->pos, D_001A4C60) < 2.0f) {
            vu0_v4 c;
            func_L01_004455E8(obj, func_0038DAB8(obj->xF0.z, func_003824E0(-30.0f, 30.0f) * 0.017453292f), 0.00020943953f, p->x168, 0.0006283186f, 0.015707964f);
            func_0038CF68_003D3100(&b, &obj->xC0, 10.0f);
            vec_add_ba(&a, &obj->pos, &b);
            c = obj->pos;
            func_L01_0045A898(obj, &a, obj->xF0.z);
            if (p->xB0 >= 10) {
                func_L01_004455E8(obj, func_0038DAB8(obj->xF0.z, 3.1415927f), 8.377581e-05f, p->x168, 0.0006283186f, 0.015707964f);
            } else if (func_0038DBA0(angle, obj->xF0.z) > 0.5235988f) {
                func_L01_004455E8(obj, angle, 0.00055850536f, p->x168, 0.0006283186f, 0.015707964f);
            }
        } else {
            obj->x48 = 1.0f;
            func_L01_004450F0((u8 *)obj, 1, -1);
        }
        break;
    case 9:
        func_003C3DA0(&obj->pos, &obj->pos, 0, 0, 0.5f);
        {
            s32 mode = func_003D5630();
            if (mode > 0 && mode != 10 && mode != 7 && D_L01_001D6740 == 0) {
                func_L01_003D42D0(obj);
                return;
            }
        }
        func_L01_004450F0((u8 *)obj, 8, -1);
        break;
    case 4:
        {
            vu0_v4 d, e, f;
            func_L01_00451290(obj, &d, 0);
            func_0038CF68_003D3100(&d, &d, 4.0f);
            vec_add_ba(&e, &obj->pos, &d);
            func_0038CF68_003D3100(&d, &d, -1.0f);
            vec_add_ba(&f, &obj->pos, &d);
            if (func_003D3CB0(&f, &e, 0, obj, 0) && D_L01_001EAA00.w18 != D_001A4BE0.hero_moby) {
                obj->pos = D_L01_001EAA00.v20;
            }
        }
        {
            s32 mode = func_003D5630();
            if (mode > 0 && mode != 10 && mode != 7 && D_L01_001D6740 == 0) {
                func_L01_003D42D0(obj);
                return;
            }
        }
        if (D_L01_001D673C != 0) {
            func_L01_004450F0((u8 *)obj, 8, -1);
        } else {
            func_L01_004450F0((u8 *)obj, 0, -1);
        }
        if (obj->x60 & 2) {
            r = func_003824E0(0.0f, 100.0f);
            if (0.0f <= r && r < 20.0f) func_003C3A10(obj, 0, 0, 8);
            if (20.0f <= r && r < 40.0f) func_003C3A10(obj, 1, 0, 8);
            if (40.0f <= r && r < 100.0f) func_003C3A10(obj, 2, 0, 8);
        }
        if (func_L01_0044E1B8(obj, 15.0f) && obj->x42 == 2) {
            u8 n = ((R_003D3100 *)((u8 *)D_L01_002C5600 + D_001425C0[0x8F] * 0xF0))->b1;
            if (n != 0) {
                if (n < 4) {
                    func_003A52A0(0, 0, obj);
                    func_L01_003D3CF8((u8 *)obj);
                }
            }
        }
        if (func_0038CAD0(&p->x188)) {
            func_L01_003D42D0(obj);
            return;
        }
        break;
    case 7:
    case 8:
        if (obj->x60 & 2) {
            r = func_003824E0(0.0f, 100.0f);
            if (0.0f <= r && r < 20.0f) func_003C3A10(obj, 0, 0, 8);
            if (20.0f <= r && r < 40.0f) func_003C3A10(obj, 1, 0, 8);
            if (40.0f <= r && r < 100.0f) func_003C3A10(obj, 2, 0, 8);
        }
        if (func_L01_0044E1B8(obj, 15.0f) && obj->x42 == 2) {
            u8 n = ((R_003D3100 *)((u8 *)D_L01_002C5600 + D_001425C0[0x8F] * 0xF0))->b1;
            if (n != 0) {
                if (n < 4) {
                    func_003A52A0(0, 0, obj);
                    func_L01_003D3CF8((u8 *)obj);
                }
            }
        }
        if (func_0038CAD0(&p->x188)) {
            func_L01_003D42D0(obj);
            return;
        }
        break;
    }
    if (D_L01_001D6740 == 0 && D_L01_001D673C == 0) {
        vu0_v4 t;
        s32 mode;
        t = obj->pos;
        t.z += 0.5f;
        obj->pos.z = func_003C3D30(&t, 0, 0, 0.5f);
        mode = func_003D5630();
        if (mode > 0 && mode != 10 && mode != 7 && mode != 2 && D_L01_001D6740 == 0) {
            func_L01_003D42D0(obj);
        }
    }
}
/* localdecomp:end func_L01_003D3100 */

/* localdecomp:start func_L01_003D3CF8 */
#include "vu0.h"
void func_L01_003D3CF8(u8 *obj)
{
    extern void func_L01_004C7D98(u8 *, f32 *);
    extern void func_0038CF68(vu0_v4 *, vu0_v4 *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_00382760(void *, f32, f32, f32);
    extern void func_0038D000(void *, void *, void *);
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_003D6218(void *, void *, s32, s32, s32);
    vu0_v4 basis[3], perp, velocity, pos;
    u8 *state = *(u8 **)(obj + 0x68);
    f32 heading, elevation, speed;
    u8 *spawn;
    func_L01_004C7D98(obj + 0x10, (f32 *)&basis[2]);
    perp.x = basis[2].z;
    perp.y = basis[2].z;
    perp.z = -(basis[2].x + basis[2].y);
    func_0038CF68(&basis[0], &perp, 1.0f);
    func_0038CE90(&basis[1], &basis[0], &basis[2]);
    basis[0].w = basis[1].w = basis[2].w = 0.0f;
    speed = func_003824E0(160.0f, 200.0f);
    heading = func_0038DAB8(*(f32 *)(obj + 0xF8), speed * 0.017453292f);
    elevation = func_003824E0(0.17453292f, 0.87266463f);
    speed = func_003824E0(2.0f, 5.0f);
    func_00382760(&velocity, speed * 0.020000001f, heading, elevation);
    velocity.w = 0.0f;
    func_0038D000(&velocity, &velocity, basis);
    *(s32 *)(state + 0x18C) = (func_00382498(60, 120) * 5 + 2) / 6;
    func_L01_004C7D98(obj + 0x10, (f32 *)&pos);
    func_0038CF68(&pos, &pos, 0.75f);
    vec_add_ba(&pos, obj + 0x10, &pos);
    spawn = func_L01_003D6218(&pos, &velocity, 0, 0, 0);
    if (spawn != 0) *(s32 *)(spawn + 0xB8) = *(s32 *)(obj + 0xB8);
}
/* localdecomp:end func_L01_003D3CF8 */

/* localdecomp:start func_L01_003D3EE0 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero D_001A4BE0;
typedef struct {u8 pad[0x368];s16 mode;} Hero_003D3EE0;
extern s32 D_L01_001D6740_003D3EE0;
__asm__(".extern D_L01_001D6740_003D3EE0, 16");
extern s32 D_L01_001D673C_003D3EE0;
__asm__(".extern D_L01_001D673C_003D3EE0, 16");
extern vu0_v4 D_L01_001E29C0_003D3EE0;
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern s32 D_L01_001D67B0_003D3EE0;
__asm__(".extern D_L01_001D67B0_003D3EE0, 16");
extern s32 D_L01_001D67B0;
u8 *func_L01_003D3EE0(u8 *src) {
    extern u8 *func_003C24B0(s32,s32);
    extern f32 func_003824E0(f32,f32);
    extern s32 func_00382498(s32,s32);
    extern f32 func_00382538(void);
    extern void func_0038D570(void *,void *);
    extern void func_003C48A8(void *,void *);
    extern s32 func_003D5630(void);
    extern void func_0038CF68(vu0_v4 *,vu0_v4 *,f32);
    extern void func_0038CE90(void *,void *,void *);
    extern void func_L01_0045BD78(void *,f32,f32,f32,f32);
    extern void func_L01_003D4788(s32 *);
    extern u8 *func_00382348(void *);
    extern void func_L01_00459C50(s32);
    extern void func_L01_004443E8(void *,s32,s32);
    extern void func_003C2880(u8 *);
    extern void func_003C7C38(void *);
    union {f32 matrix[16];vu0_v4 row[4];} work;
    f32 matrix2[16];
    u8 *m=func_003C24B0(0x1BC3,0x200);
    u8 *p,*link;
    if(m) {
        m[0x30]=127;
        *(s16 *)(m+0x32)=127;
        m[0x31]=1;
        p=*(u8 **)(m+0x68);
        *(f32 *)(m+0x48)=func_003824E0(0.85f,1.15f);
        *(f32 *)(m+0x2C)=*(f32 *)(*(u8 **)(m+0x24)+0x24)*0.9f;
        *(u16 *)(m+0x34)|=0x20;
        *(vu0_q *)(m+0x10)=*(vu0_q *)(src+0x10);
        if(D_L01_001D6740_003D3EE0 || D_L01_001D673C_003D3EE0) {
            func_0038D570(work.matrix,src+0xC0);
            func_003C48A8(work.matrix,m+0xF0);
        } else if(func_003D5630()==2 || ((Hero_003D3EE0 *)&D_001A4BE0)->mode) {
            u8 *rot=m+0xF0;
            work.row[0]=*(vu0_v4 *)(src+0xE0);
            func_0038CF68(&work.row[0],&work.row[0],-1.0f);
            vec_sub_ba(&work.row[1],&D_L01_001E29C0_003D3EE0,src+0x10);
            func_0038CF68(&work.row[1],&work.row[1],1.0f);
            func_0038CE90(&work.row[1],&work.row[1],&work.row[0]);
            func_0038CE90(&work.row[2],&work.row[1],&work.row[0]);
            *(vu0_q *)(m+0xC0)=*(vu0_q *)&work.row[2];
            *(vu0_q *)(m+0xD0)=*(vu0_q *)&work.row[1];
            *(vu0_q *)(m+0xE0)=*(vu0_q *)&work.row[0];
            *(vu0_q *)(m+0xF0)=*(vu0_q *)(src+0x10);
            func_0038D570(matrix2,m+0xC0);
            func_003C48A8(matrix2,rot);
        } else {
            qzero(m+0xF0);
            *(f32 *)(m+0xF8)=func_00382538();
        }
        *(s16 *)(p+0x166)=0;
        *(s16 *)(p+0x164)=func_00382498(100,250);
        *(s32 *)(p+0x180)=500;
        *(s32 *)(p+0x184)=25;
        *(s32 *)(p+0x188)=375;
        *(s32 *)(p+0x16C)=0;
        if(((Hero_003D3EE0 *)&D_001A4BE0)->mode) m[0x20]=7;
        else if(D_L01_001D673C_003D3EE0) {
            m[0x20]=9;
            *(s32 *)(p+0x188)=1083;
        } else {
            *(s32 *)(p+0x188)=1167;
            m[0x20]=4;
        }
        *(u8 **)p=p+0x120;
        p[0x129]=1;
        *(u8 **)(p+0x1C)=p+0x30;
        *(f32 *)(p+0x64)=0.5f;
        *(f32 *)(p+0x34)=0.25f;
        *(f32 *)(p+0x30)=0.45f;
        *(f32 *)(p+0x60)=2.094395160675049f;
        *(f32 *)(p+0x5C)=0.003920000046491623f;
        *(f32 *)(p+0x38)=0.75f;
        *(f32 *)(p+0x3C)=1.0f;
        *(f32 *)(p+0x40)=1.5707963705062866f;
        func_L01_0045BD78(m,0.000800000037997961f,0.015000000596046448f,0.005026548635214567f,0.25132742524147034f);
        func_L01_003D4788((s32 *)m);
        *(s32 *)(m+0x98)=*(s32 *)(*(u8 **)(m+0x24)+0x10);
        *(f32 *)(p+0x178)=4.0f;
        *(s32 *)(p+0x170)=-1;
        link=func_00382348(src);
        if(link)link[0x17]=143;
        if(D_001D545C==5 && *(s16 *)(src+0xAA)==0x19DB) {
            s32 n=D_L01_001D67B0_003D3EE0+1;
            D_L01_001D67B0=n;
            if(n>=15)func_L01_00459C50(7);
        }
        if(*(u16 *)(m+0x34)&0x1000)func_L01_004443E8(src,0,3);
        if(link && link[0xE]==1)link[0xE]=2;
        else func_003C2880(src);
        func_003C7C38(m);
    }
    return m;
}
/* localdecomp:end func_L01_003D3EE0 */

/* localdecomp:start func_L01_003D42D0 */
#include "vu0.h"
extern s32 D_L01_001DDB8C;
extern vu0_v4 D_L01_001E2880[];
void func_L01_003D42D0(void *arg) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern void func_00382760(void *, f32, f32, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_004668A0(void *, void *, s32, s32, s32, f32);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_L01_004749C8(void *, void *, s32);
    extern void func_L01_003D6158(M_3D41E8 *, s32, s32, s32, s32, f32, f32);
    extern void func_L01_003002A8(void *, void *, void *);
    extern void func_L01_003D4750(void *);
    extern void func_003C2880(u8 *);
    vu0_v4 v, pos;
    s32 i, j, k;
    f32 a, r, b;
    f32 a_0, r_1;
    u8 *obj = arg;
    if (obj) func_003A52A0(1, 0, obj);
    for (i = 0; i < 25 - D_L01_001DDB8C; i++) {
        r = func_003824E0(0.0f, 0.37f);
        a = func_00382538();
        b = func_00382538();
        func_00382760(&pos, r, a, b);
        pos.z += func_003824E0(0.35f, 0.6f);
        vec_add_ba(&pos, &pos, obj + 0x10);
        r = func_003824E0(0.0030000002589076757f, 0.024000002071261406f);
        a = func_00382538();
        b = func_00382538();
        func_00382760(&v, r, a, b);
        func_L01_004668A0(&pos, &v, 0x4F7F7F7F, 0x202020, func_00382498(25, 47), 150000.0f);
    }
    for (j = 0; j < 30 - D_L01_001DDB8C; j++) {
        a = func_0038D160(D_L01_001E2880[20].x - *(f32 *)(obj + 0x10), D_L01_001E2880[20].y - *(f32 *)(obj + 0x14));
        func_L01_00443A18(1.0f, 2.0f);
        v.x = *(f32 *)(obj + 0x10) + func_L01_00443A18(0.0f, 0.15f);
        v.y = *(f32 *)(obj + 0x14) + func_L01_00443A18(0.0f, 0.15f);
        v.z = *(f32 *)(obj + 0x18) + func_L01_00443A18(0.0f, 0.15f);
        r = func_003824E0(3.0f, 7.0f);
        b = func_L01_00443A18(0.0f, 2.6179938316345215f);
        r *= 0.020000001415610313f;
        a = func_0038DAB8(a, b);
        pos.x = func_0038D098(a) * r;
        pos.y = func_0038D0B0(a) * r;
        pos.z = 0.0f;
        pos.z = func_003824E0(5.0f, 10.0f) * 0.020000001415610313f;
        func_L01_004749C8(&v, &pos, 142);
    }
    func_L01_003D6158((M_3D41E8 *)obj, 78, 79, 10, 1, 1.5f, 1.2f);
    for (k = 9; k >= 0; k--) {
        r = func_003824E0(0.0f, 0.35f);
        a_0 = func_00382538();
        b = func_00382538();
        func_00382760(&pos, r, a_0, b);
        pos.z += 0.25f;
        vec_add_ba(&pos, &pos, obj + 0x10);
        r_1 = func_003824E0(0.06000000238418579f, 0.12000000476837158f);
        a = func_00382538();
        func_00382760(&v, r_1, a, 1.2217304706573486f);
        v.z = func_003824E0(3.0f, 5.0f) * 0.020000001415610313f;
        func_L01_003002A8(obj, &pos, &v);
    }
    D_L01_001DDB8C--;
    func_L01_003D4750(obj);
    func_003C2880(obj);
}
/* localdecomp:end func_L01_003D42D0 */

/* localdecomp:start func_L01_003D4718 */
extern s32 D_L01_001E2360[1];

int func_L01_003D4718(void)
{
    int i = 0;
    s32 *p = D_L01_001E2360;

    for (; i < 12; i++, p++) {
        if (*p == 0)
            return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_003D4718 */

/* localdecomp:start func_L01_003D4750 */
extern s32 D_L01_001E2360[1];
void func_L01_003D4750(void *arg) {
    int i = 0;
    s32 *p = D_L01_001E2360;
    for (; i < 12; i++, p++) {
        if (*p == (s32)arg) {
            *p = 0;
            return;
        }
    }
}
/* localdecomp:end func_L01_003D4750 */

/* localdecomp:start func_L01_003D4788 */
extern s32 func_L01_003D4718(void);
extern void func_L01_003D42D0(void *);
extern void func_L01_003D4750(void *);
extern s32 func_00382468(s32);

void func_L01_003D4788(s32 *arg) {
    s32 i;
    s32 **slot;
    if (((s32 (*)(s32 *))func_L01_003D4718)(arg) == 0) {
        for (i = 0; i < 12; i++) {
            if (((s32 **)D_L01_001E2360)[i] == 0) {
                ((s32 **)D_L01_001E2360)[i] = arg;
                return;
            }
        }
    } else {
        slot = &((s32 **)D_L01_001E2360)[func_00382468(12)];
        func_L01_003D42D0(*slot);
        func_L01_003D4750(*slot);
        *slot = arg;
    }
}
/* localdecomp:end func_L01_003D4788 */

/* localdecomp:start func_L01_003D4828 */
#include "vu0.h"
extern u8 D_001A4C60[];
extern u8 *D_L01_00221208 __attribute__((section(".data")));
extern u8 D_001425C0[];
extern s32 D_L01_001DFD34[] __attribute__((section(".sdata")));
void func_L01_003D4828(u8 *m) {
    extern u8 D_L01_001D66B0_003D4828;
    extern s32 func_00382468(s32);
    extern f32 func_L01_00443A18(f32, f32);
    extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void func_00382580(void *, f32, f32);
    extern void func_0038CF68_003D4828(vu0_v4 *, vu0_v4 *, f32);
    extern u8 *func_L01_004735F0(void *, void *, s32, f32);
    extern f32 func_0038CF38(void *, void *);
    extern s32 func_L01_00418D48(s32);
    extern void func_L01_004C94C0(s32, s32);
    extern void func_L01_00419318(s32);
    extern void func_L01_00418C90(s32, s32);
    extern void func_L01_00391610(void);
    extern void func_003C2880(u8 *);
    vu0_v4 pos, jitter, origin, delta;
    u8 *effect;
    s32 state, n;
    R_003D3100 *table;
    f32 duration = 105000.0f;
    if (*(u8 **)(m+0xB8))
        *(u128_t *)(m+0x10) = *(u128_t *)(*(u8 **)(m+0xB8)+0x10);
    *(u128_t *)&pos = *(u128_t *)(m+0x10);
    pos.z += 0.5f;
    if (func_00382468(2)) {
        effect = func_L01_0046A610(&pos, &D_L01_001D66B0_003D4828, 12, 6, 0x409020,
            (s32)func_L01_00443A18(1.0f,-1.0f),420000.0f,500.0f,1.0f,0.0f,0.0f);
        if (effect) effect[2] = D_L01_00221208[1];
    }
    jitter.x = pos.x + func_L01_00443A18(0.0f,0.04f);
    jitter.y = pos.y + func_L01_00443A18(0.0f,0.04f);
    jitter.z = pos.z + func_L01_00443A18(0.0f,0.04f);
    effect = func_L01_0046A610(&jitter,&D_L01_001D66B0_003D4828,12,127,0x408020,
        (s32)func_L01_00443A18(1.0f,-1.0f),duration*2.4f,500.0f,1.0f,0.0f,0.0f);
    if (effect) {
        effect[3] = func_00382468(2) ? 72 : 68;
        effect[2] = D_L01_00221208[0];
    }
    func_00382580(&origin,0.025f,0.15f);
    vec_add_ab(&origin,&origin,&pos);
    vec_sub_ab(&delta,&pos,&origin);
    func_0038CF68_003D4828(&delta,&delta,0.015000001f);
    func_L01_004735F0(&origin,&delta,12,1.0f);
    if (m[0xBC] && func_0038CF38(m+0x10,D_001A4C60)<10.0f) {
        state = *(s32 *)(D_001A4C60+0x11A8);
        if (state != 9) {
            n = func_L01_00418D48(state);
            table = D_L01_002C5600;
            if (table[D_001425C0[state]].b1 != n) {
                if (table[D_001425C0[state]].b1 == n-1 && state != 127) {
                    D_L01_001DFD34[1] = 1;
                    func_L01_004C94C0(state,*(s16 *)((u8 *)&table[D_001425C0[state]] + 0x46));
                    func_L01_00419318(*(s16 *)((u8 *)&table[D_001425C0[state]] + 0x46));
                    D_L01_001DFD34[1] = 0;
                } else {
                    func_L01_00418C90(state,0);
                    func_L01_00419318(state);
                    func_L01_00391610();
                }
                func_003C2880(m);
            }
        }
    }
}
/* localdecomp:end func_L01_003D4828 */

/* localdecomp:start func_L01_003D4BB0 */

extern u8 *func_003C24B0(s32, s32);

u8 *func_L01_003D4BB0(u8 *src) {
    u8 *o = func_003C24B0(7110, 128);
    if (o != 0) {
        *(u128_t *)(o + 16) = *(u128_t *)(src + 16);
        o[48] = 64;
        *(u8 **)(o + 184) = src;
    }
    return o;
}
/* localdecomp:end func_L01_003D4BB0 */

/* localdecomp:start func_L01_003D4C00 */
void func_L01_003D4C00(void) {

}
/* localdecomp:end func_L01_003D4C00 */

/* localdecomp:start func_L01_003D4C08 */
typedef struct {
    u8 pad0[0x20];
    u32 color0, color1, color2, color3;
    u8 pad30[0xC0 - 0x30];
    s32 time0, time1;
    u8 *second;
    u8 padCC[4];
    u8 *first;
    u8 padD4[0xE0 - 0xD4];
} Pair_003D4C08;
typedef struct { u8 pad[0x1C]; f32 width, height; } Style_003D4C08;
typedef struct {
    Pair_003D4C08 pairs[3];
    Style_003D4C08 *style;
    s32 count;
} Effect_003D4C08;
typedef struct { u8 pad0[0x20]; u8 state; u8 pad21[0x30-0x21]; u8 opacity; u8 pad31; u16 group; u16 flags; u8 pad36[0x68-0x36]; Effect_003D4C08 *data; u8 pad6C[0x98-0x6C]; s32 update; } Moby_003D4C08;
__asm__(".extern D_L01_001DF3C0, 4");
__asm__(".extern D_L01_001DF3B8, 4");
__asm__(".extern D_L01_001DF3BC, 4");
extern Style_003D4C08 D_L01_001DF3C0 __attribute__((section(".sdata")));
extern u32 D_L01_001DF3B8;
extern u32 D_L01_001DF3BC;
u8 *func_L01_003D4C08(s32 count, u8 **objects, s32 mode, s32 maximum, s32 ticks, f32 scale) {
    extern u8 *func_003C24B0(s32, s32);
    extern void func_L01_004AA7E8(u8 *, s32);
    Moby_003D4C08 *m;
    s32 pair = 0;
    s32 limit;
    Effect_003D4C08 *data;
    s32 index;
    s32 accepted;
    Pair_003D4C08 *entry;
    u8 *object;
    m = (Moby_003D4C08 *)func_003C24B0(0x1BE6, 0x2B0);
    if (m != 0) {
        data = m->data;
        m->group = 255;
        m->opacity = 255;
        m->state = 0;
        data->style = &D_L01_001DF3C0;
        data->style->height = scale * 0.02f;
        data->style->width = scale * 0.05f;
        limit = maximum < 4 ? maximum : 3;
        data->count = limit;
        index = 0;
        accepted = 0;
        while (accepted < count && pair < data->count) {
            object = objects[index];
            if (object == 0 || object[0x20] == 0xFE || object[0x20] == 0xFD || (*(u16 *)(object + 0x34) & 2)) goto next;
            entry = &data->pairs[pair];
            if (entry->first == 0) {
                entry->first = object;
                switch (mode) {
                case 1: D_L01_001DF3B8 = 0xFF0086FF; D_L01_001DF3BC = 0x200057FF; break;
                case 4: D_L01_001DF3B8 = 0xFFEB86C9; D_L01_001DF3BC = 0x20BA008D; break;
                case 5: D_L01_001DF3B8 = 0xFFBEDB6B; D_L01_001DF3BC = 0x200057FF; break;
                case 2: D_L01_001DF3B8 = 0xFFD1C0FF; D_L01_001DF3BC = 0x204500FF; break;
                case 3:
                default: D_L01_001DF3B8 = 0xFFE6925B; D_L01_001DF3BC = 0x20A40032; break;
                }
                {
                    Pair_003D4C08 *color = &data->pairs[pair];
                    color->color0 = D_L01_001DF3B8;
                    color->color2 = D_L01_001DF3BC;
                    color->color1 = D_L01_001DF3B8;
                    color->color3 = D_L01_001DF3BC;
                }
            } else {
                entry->second = object;
                entry->time1 = (ticks * 5 + 2) / 6;
                entry->time0 = (ticks * 5 + 2) / 6;
                pair++;
            }
            accepted++;
next:
            index++;
        }
        m->update = 0;
        m->flags = (m->flags | 0x41) & 0xEFFF;
        func_L01_004AA7E8((u8 *)m, 1);
    }
    return (u8 *)m;
}
/* localdecomp:end func_L01_003D4C08 */

/* localdecomp:start func_L01_003D4E70 */
extern void func_L01_0040C948(u8 *, s32);
void func_L01_003D4E70(u8 *a0) {
    s32 i;
    u8 *p = *(u8 **)(a0 + 104);
    for (i = 0; i < *(s32 *)(p + 676); i++) {
        if (*(s32 *)(p + i * 224 + 192) > 0) {
            func_L01_0040C948(p + i * 224, *(s32 *)(p + 672));
        }
    }
}
/* localdecomp:end func_L01_003D4E70 */

/* localdecomp:start func_L01_003D4EE0 */
void func_L01_003D4EE0(void *dst, u8 *obj) {
    func_0038D000(dst, *(u8 **)(obj + 0x68) + 0x20, obj + 0xC0);
    vec_add_ba(dst, dst, obj + 0x10);
}
/* localdecomp:end func_L01_003D4EE0 */

/* localdecomp:start func_L01_003D4F30 */
#include "vu0.h"
typedef struct { u8 pad[0x20]; u32 color0; u8 pad24[4]; u32 color1; u8 pad2c[0x84]; vu0_v4 position; s32 timer; s32 delay; s32 target; u8 padcc[4]; u8 *parent; u8 tail[0xC]; } Row_003D4F30;
extern vu0_v4 D_L01_001EAA20[];
void func_L01_003D4F30(u8 *self, s32 index)
{
    extern void func_L01_003D4EE0_003D4F30(void *, u8 *);
    extern s32 func_L01_003FB640(void *, f32, s32, u8 *);
    extern f32 func_0038CF00(void *, void *);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68_003D4F30(void *, void *, f32);
    extern void func_00382580(void *, f32, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_00474078(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
    extern void func_L01_0040C8A0(void *, s32);
    extern s32 func_0038CAD0(s32 *);
    vu0_v4 previous, direction, velocity;
    Row_003D4F30 *rows = *(Row_003D4F30 **)(self + 0x68);
    s32 i;
    func_L01_003D4EE0_003D4F30(&rows[index], rows[index].parent);
    if (rows[index].timer <= 0) {
        if (func_L01_003FB640(&rows[index], 4.0f, 0, rows[index].parent)) {
            previous = rows[index].position;
            rows[index].position = D_L01_001EAA20[0];
            rows[index].target = 0;
            rows[index].timer = rows[index].delay;
            if (func_0038CF00(&previous, &rows[index].position) > 1.6f) {
                func_0038CF68_003D4F30(&direction, &D_L01_001EAA20[2], func_003824E0(1.5f, 1.7f) * 0.020000001f);
                for (i = 0; i < 5; i++) {
                    func_00382580(&velocity, 0.03f, 0.045f);
                    vec_add_ab(&velocity, &velocity, &direction);
                    func_L01_00474078(&rows[index].position, &velocity, (func_00382498(20, 30) * 5 + 2) / 6,
                        0.07f, 0.25f, 0.6f, 0.5f, rows[index].color0, rows[index].color1, 0, 0);
                }
            }
        }
    }
    if (rows[index].target == 0) *(vu0_v4 *)((u8 *)&rows[index] + 0x10) = rows[index].position;
    else func_L01_003D4EE0_003D4F30((u8 *)&rows[index] + 0x10, (u8 *)rows[index].target);
    if (func_0038CF00(&rows[index], (u8 *)&rows[index] + 0x10) > 2.8f) rows[index].timer = 0;
    else rows[index].timer = rows[index].delay;
    func_L01_0040C8A0(&rows[index], *(s32 *)((u8 *)rows + 0x2A0));
    if (rows[index].timer > 0) func_0038CAD0(&rows[index].timer);
}
/* localdecomp:end func_L01_003D4F30 */

/* localdecomp:start func_L01_003D5198 */
extern void func_L01_00404A10_003D5198(void *, s32);
extern void func_003C2880(u8 *);
extern void func_L01_004450F0(u8 *, int, int);
extern void func_L01_003D4F30_003D5198(u8 *, int);
extern void func_L01_003D4E70(u8 *);

void func_L01_003D5198(u8 *m) {
    u8 *pv = *(u8 **)(m + 0x68);
    u8 *e;
    u8 *t;
    int i;

    if (m[0x20] == 0) {
        for (i = 0; i < *(int *)(pv + 676); i++) {
            e = pv + i * 224;
            t = *(u8 **)(e + 208);
            if (t == 0) {
                goto kill;
            }
            if (t[0x20] == 254) {
                goto kill;
            }
            if (t[0x20] == 253) {
                goto kill;
            }
            if (*(u16 *)(t + 0x34) & 2) {
                goto kill;
            }
            t = *(u8 **)(e + 200);
            if (t == 0) {
                goto ok;
            }
            if (t[0x20] == 254) {
                goto kill;
            }
            if (t[0x20] == 253) {
                goto kill;
            }
            if (!(*(u16 *)(t + 0x34) & 2)) {
                goto ok;
            }
        kill:
            func_L01_004450F0(m, 1, -1);
            continue;
        ok:
            func_L01_003D4F30_003D5198(m, i);
            ((void (*)(void (*)(u8 *), u8 *))func_L01_00404A10_003D5198)(func_L01_003D4E70, m);
        }
    } else {
        func_003C2880(m);
    }
}
/* localdecomp:end func_L01_003D5198 */

/* localdecomp:start func_L01_003D52A8 */
extern vu0_v4 D_L01_001D66E0 __attribute__((section(".sdata")));
extern f32 func_0038D160(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_0038CAD0(s32 *);
extern f32 func_L01_0044AE78(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_003D57E8(vu0_v4 *);
extern void func_L01_004450F0(u8 *, int, int);
extern void func_003C2880(u8 *);
extern void func_L01_003D5F28(Moby_003D4478 *);
extern void func_L01_00404808(void *, void *);

void func_L01_003D52A8(u8 *m) {
    vu0_v4 origin, temp;
    s32 i = 0, finished;
    u8 *p = *(u8 **)(m + 0x68);
    origin = *(vu0_v4 *)(m + 0x10);
    origin.w = *(f32 *)(p + 0x3D8) * 3.0f;
    finished = 0;
    for (; i < p[0x3D2] && i < 10; i++) {
        f32 w = *(f32 *)(p + i * 0x60 + 0xC);
        f32 radius = *(f32 *)(p + i * 0x60 + 0x4C);
        f32 fall = *(f32 *)(p + i * 0x60 + 0x1C);
        switch (p[i * 0x60 + 0x54]) {
        case 0: {
            u8 *q = p + i * 0x60;
            *(f32 *)(q + 0x48) = func_0038D160(*(f32 *)(q + 0x10), *(f32 *)(q + 0x14));
            *(f32 *)(q + 0x44) = 3.1415927f;
            q[0x54] = 1;
            *(s32 *)(q + 0x50) = (func_00382498(10, 20) * 5 + 2) / 6;
            break;
        }
        case 1: {
            u8 *q;
            vec_add_ab(p + i * 0x60, p + i * 0x60, p + i * 0x60 + 0x10);
            q = p + i * 0x60;
            func_0038CE20(q + 0x10, q + 0x10, 0.90400004f);
            if (func_0038CAD0((s32 *)(q + 0x50))) {
                func_0038CE20(&temp, q + 0x30, -radius);
                vec_add_ab(q + 0x20, &temp, q);
                *(f32 *)(q + 0x28) -= radius * 0.5f;
                *(f32 *)(q + 0x58) = 1.5707964f;
                *(f32 *)(q + 0x5C) = 3.1415927f / (w + w);
                q[0x54] = 2;
                *(s32 *)(q + 0x50) = 1000;
            }
            break;
        }
        case 2: {
            f32 angle, sine, height, vertical, linear;
            u8 *q;
            *(f32 *)(p + i * 0x60 + 0x28) -= fall;
            angle = func_L01_0044AE78(*(f32 *)(p + i * 0x60 + 0x5C) * w);
            sine = func_0038D0B0(angle);
            linear = sine * 3.0f;
            if (sine >= 0.0f) {
                height = radius * (sqrt_asm(sine) + linear) * 0.25f;
            } else {
                height = radius * (-sqrt_asm(-sine) + linear) * 0.25f;
            }
            q = p + i * 0x60;
            vertical = radius * sine * sine * (*(f32 *)(q + 0x58) / 1.5707964f) * 0.5f;
            *(f32 *)(q + 0x44) = -(*(f32 *)(q + 0x58) * sine + 1.5707964f);
            *(f32 *)(q + 0x48) = -(*(f32 *)(q + 0x58) * func_0038D0B0(func_L01_0044AE78((*(f32 *)(q + 0x5C) * w) * 2.0f)) + 1.5707964f);
            if (p[0x3D1]) func_L01_003D57E8((vu0_v4 *)(q + 0x20));
            func_0038CE20(&temp, &D_L01_001D66E0, vertical);
            vec_add_ab(q, &temp, q + 0x20);
            func_0038CE20(&temp, q + 0x30, height);
            vec_add_ab(q, &temp, q);
            if (fabs_asm(angle) < 0.1f) *(f32 *)(q + 0x58) = func_003824E0(30.0f, 60.0f) * 0.017453292f;
            if (*(f32 *)(q + 8) < *(f32 *)(p + 0x3D4) || func_0038CAD0((s32 *)(q + 0x50))) {
                q[0x54] = 3;
                *(s32 *)(q + 0x50) = 50;
            }
            break;
        }
        case 3: {
            u8 *q = p + i * 0x60;
            *(f32 *)(q + 0x44) = (*(f32 *)(q + 0x44) + 1.5707964f) * 0.94f - 1.5707964f;
            q[0x55] = ((f32)*(s32 *)(q + 0x50) / 50.0f) * 127.0f;
            if (func_0038CAD0((s32 *)(q + 0x50))) {
                *(s32 *)(q + 0x50) = 0;
                q[0x54] = 4;
            }
            break;
        }
        case 4:
            finished++;
            break;
        }
        {
            u8 *q = p + i * 0x60;
            *(f32 *)(q + 0xC) = w;
            *(f32 *)(q + 0x4C) = radius;
            *(f32 *)(q + 0x1C) = fall;
            *(f32 *)(q + 0x5C) += 1.0f;
        }
    }
    func_L01_004450F0(m, 1, -1);
    if (finished == p[0x3D2]) {
        func_L01_004450F0(m, 4, -1);
        func_003C2880(m);
    } else if (m[0x20] != 0 && m[0x20] != 4) {
        func_L01_00404808(func_L01_003D5F28, m);
    }
}
/* localdecomp:end func_L01_003D52A8 */

/* localdecomp:start func_L01_003D57E8 */
#include "vu0.h"
extern u8 D_001A4C60[];
void func_L01_003D57E8(vu0_v4 *p) {
    extern f32 func_0038CE68(vu0_v4 *, vu0_v4 *);
    extern f32 func_0038CED8(vu0_v4 *);
    extern void func_0038CF68(vu0_v4 *, vu0_v4 *, f32);
    vu0_v4 d, e;
    f32 dot, dist, strength, z;
    vec_sub_ba(&d, p, D_001A4C60 + 0x60);
    vec_sub_ab(&e, D_001A4C60, D_001A4C60 + 0x2260);
    if (d.z < 0.0f) { d.z *= 0.05f; }
    if (d.z < 0.0f) { z = d.z * 0.02f; } else { z = 0.005f; }
    d.z = z;
    dot = func_0038CE68(&d, &e);
    dist = func_0038CED8(&d);
    if (3.5f - dist > 0.0f) {
        if (dot > -0.5f && dot < 0.0f) { dot = -0.5f; }
        if (dot < 0.1f && dot >= 0.0f) { dot = 0.1f; }
        strength = (3.5f - dist) / 3.5f;
        dist = func_0038CED8(&e);
        func_0038CF68(&d, &d, dist * strength * 1.6f * dot);
        vec_add_ab(p, p, &d);
    }
}
/* localdecomp:end func_L01_003D57E8 */

/* localdecomp:start func_L01_003D59C0 */
/* Each record address is an inline argument built in one register (index * sizeof + vars, retail's
 * per-store mul_acc sums); record is formed after the first random call, so 0x60 lives in $s0.
 * Integer record address as entry_00319718 (func_L01_00319718); inline parameter copy as
 * qcopy_00348A98 (func_L01_00348A98). */
static __inline__ vu0_v4 *rec_vec_003D59C0(u32 addr, s32 off) { return (vu0_v4 *)(addr + off); }
typedef struct { vu0_v4 pos, vel, start, dir, col; s32 x50; u8 x54, x55; u8 p56[2]; s32 x58, x5C; } Rec_003D59C0;
void func_L01_003D59C0(M_3D41E8 *obj, s32 index, void *position, void *matrix,
                       f32 speed, f32 radius, f32 duration, f32 size, f32 acceleration) {
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382468(s32);
    extern void func_L01_00443B18(void *, f32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038CF68(vu0_v4 *, vu0_v4 *, f32);
    vu0_v4 velocity, point;
    V_3D41E8 *vars = obj->x68;
    Rec_003D59C0 *record;
    f32 f;
    switch (vars->x3D0) {
    case 1:
        velocity.x = func_003824E0(2.0f, 4.0f) * speed * 0.0200000014f;
        velocity.y = func_003824E0(3.0f, vars->x3D2 + 4.0f) * speed * 0.0200000014f * 0.5f;
        if (func_00382468(2)) velocity.y = -velocity.y;
        velocity.z = func_003824E0(0, 1.0f) * 0.0200000014f;
        *(vu0_q *)&point = *(vu0_q *)position;
        break;
    case 2: case 3: case 4:
        func_L01_00443B18(&velocity, speed * 4.0f * 0.0200000014f);
        velocity.z = func_003824E0(0, 4.0f) * 0.0200000014f;
        func_L01_00443B18(&point, radius);
        point.z = func_003824E0(0, radius * 0.25f);
        vec_add_ba(&point, &point, position);
        break;
    }
    func_0038D000(&velocity, &velocity, matrix);
    *rec_vec_003D59C0(index * sizeof(Rec_003D59C0) + (u32)vars, 0x0) = point;
    *rec_vec_003D59C0(index * sizeof(Rec_003D59C0) + (u32)vars, 0x20) = point;
    *rec_vec_003D59C0(index * sizeof(Rec_003D59C0) + (u32)vars, 0x30) = velocity;
    *rec_vec_003D59C0(index * sizeof(Rec_003D59C0) + (u32)vars, 0x10) = velocity;
    *rec_vec_003D59C0(index * sizeof(Rec_003D59C0) + (u32)vars, 0x40) = *(vu0_v4 *)((u8 *)obj + 0xF0);
    f = func_003824E0(duration * 0.75f, duration * 1.25f);
    record = (Rec_003D59C0 *)(index * sizeof(Rec_003D59C0) + (u32)vars);
    record->pos.w = f * 2.0f * 3.14159274f / 50.3333321f;
    record->vel.w = func_003824E0(acceleration * 0.75f, acceleration * 2.0f);
    record->col.w = func_003824E0(size * 0.5f, size * 1.5f);
    record->x50 = 0;
    record->x54 = 0;
    record->x5C = 0;
    record->x58 = 0;
    record->dir.z = 0;
    record->x55 = 0x7F;
    func_0038CF68(&record->dir, &record->dir, 1.0f);
}
/* localdecomp:end func_L01_003D59C0 */

/* localdecomp:start func_L01_003D5C98 */
extern void func_L01_004450F0(u8 *, int, int);
extern u8 *func_003C24B0(s32, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern s32 func_00382468(s32);
extern void func_L01_003D59C0(M_3D41E8 *, s32, void *, void *, f32, f32, f32, f32, f32);
extern f32 func_003824E0(f32, f32);

M_3D41E8 *func_L01_003D5C98(M_3D41E8 *o, s128_3D41E8 *pos, s32 n, s32 mode, s32 a, s32 b, u8 c,
                        f32 f0, f32 f1, f32 f2, f32 f3, f32 f4) {
    M_3D41E8 *m = ((M_3D41E8 * (*)(s32, s32))func_003C24B0)(7181, 1008);
    if (m) {
        V_3D41E8 *v;
        s32 i;
        v = m->x68;
        m->x30 = o->x30;
        m->x32 = o->x30;
        m->x10 = *pos;
        ((void (*)(M_3D41E8 *, s32, s32))func_L01_004450F0)(m, 0, -1);
        v->x3D1 = c;
        v->x3D0 = mode;
        v->x3D2 = n;
        v->x3D4 = func_003C3D30(pos, 0, 0, 0.5f) + 0.1f;
        if (v->x3D0 == 1) {
            v->x3EC = func_00382468(2) ? 0x7F205050 : 0x7F50A0A0;
        }
        for (i = 0; i < n && i < 10; i++) {
            func_L01_003D59C0(m, i, pos, o->xC0, f3, f4, f0, f1, f2);
        }
        if (mode == 0) {
            m->x23 = 127;
            m->x31 = 1;
            m->x34 &= ~1;
            m->x7C = (1 << func_00382468(4)) - 0x8000;
        } else {
            m->x31 = 0;
            m->x34 |= 1;
            v->x3C4 = a;
            v->x3C6 = b;
            v->x3D8 = func_003824E0(0.06f, 0.1f) * f3;
            v->x3DC = func_003824E0(0.06f, 0.1f) * f3;
        }
    }
    return m;
}
/* localdecomp:end func_L01_003D5C98 */

/* localdecomp:start func_L01_003D5ED0 */
extern void func_0038D000(void *, void *, void *);

void func_L01_003D5ED0(void *a0, void *a1, f32 *a2, f32 x, f32 y, f32 z) {
    a2[0] = x;
    a2[1] = y;
    a2[2] = z;
    func_0038D000(a2, a2, a1);
    vec_add_ba(a2, a2, a0);
}
/* localdecomp:end func_L01_003D5ED0 */

/* localdecomp:start func_L01_003D5F28 */




extern s32 func_00382468(s32);
extern void func_003D93B0(Quad_003D4478 *, s32, s32, s32);
extern void func_0038D308(void *, void *);
extern void func_L01_003D5ED0(void *, void *, f32 *, f32, f32, f32);
extern void func_003D2DA0(Quad_003D4478 *, s32, s32);

void func_L01_003D5F28(Moby_003D4478 *moby) {
    Quad_003D4478 q;
    u8 mtx[48];
    Hdr_003D4478 *hdr;
    Elem_003D4478 *e;
    u32 color;
    s32 odd;
    s32 i;

    hdr = moby->data;
    for (i = 0; i < hdr->count && i < 10; i++) {
        e = &hdr->elem[i];
        odd = i % 2;
        q.uv[0] = 0.0f;
        q.uv[1] = 0.0f;
        q.uv[2] = 0.0f;
        q.uv[3] = 1.0f;
        q.uv[4] = 1.0f;
        q.uv[5] = 0.0f;
        q.uv[6] = 1.0f;
        q.uv[7] = 1.0f;
        switch (hdr->mode) {
        case 1:
            color = hdr->color;
            break;
        case 2:
            color = odd ? 0x7F00E7B9 : 0x7F297E38;
            break;
        case 3:
            func_00382468(2);
            color = 0x7F54F6D9;
            break;
        default:
            color = 0x7F808080;
            break;
        }
        color &= 0xFFFFFF;
        color += e->alpha << 24;
        q.color[3] = color;
        q.color[2] = color;
        q.color[1] = color;
        q.color[0] = color;
        func_003D93B0(&q, odd ? hdr->h3C4 : hdr->h3C6, 0, 128);
        func_0038D308(mtx, hdr->elem[i].mtx);
        func_L01_003D5ED0(e, mtx, q.v[0], 0.0f, hdr->w, -hdr->h);
        func_L01_003D5ED0(e, mtx, q.v[1], 0.0f, hdr->w, hdr->h);
        func_L01_003D5ED0(e, mtx, q.v[2], 0.0f, -hdr->w, -hdr->h);
        func_L01_003D5ED0(e, mtx, q.v[3], 0.0f, -hdr->w, hdr->h);
        func_003D2DA0(&q, 0, 0);
    }
}
/* localdecomp:end func_L01_003D5F28 */

/* localdecomp:start func_L01_003D6158 */
extern void func_L01_00450DE8(void *, void *, f32, f32, f32);
extern M_3D41E8 *func_L01_003D5C98(M_3D41E8 *o, s128_3D41E8 *pos, s32 n, s32 mode, s32 a, s32 b, u8 c, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4);
void func_L01_003D6158(M_3D41E8 *a0, s32 a1, s32 a2, s32 a3, s32 a4, f32 f12, f32 f13) {
    s128_3D41E8 loc;

    func_L01_00450DE8(a0, &loc, 0.35f, 0.0f, f13);
    func_L01_003D5C98(a0, &loc, a3, 1, a1, a2, 1, 0.2f, 1.0f, 0.004f, f12, 0.0f);
}
/* localdecomp:end func_L01_003D6158 */

/* localdecomp:start func_L01_003D6218 */
typedef struct { u128_t rotation; u8 vec[16]; s16 life, time; s32 owner, handle; } Data_003D6218;
typedef struct { u8 pad0[16]; u128_t position; u8 state; u8 pad21[11]; f32 scale; u8 opacity, pad31; s16 group; u16 flags; u8 pad36[0x68-0x36]; Data_003D6218 *data; u8 pad6C[0xC0-0x6C]; u8 matrix[0x30]; f32 rotation[4]; } Moby_003D6218;
extern s32 D_L01_001DF424;
__asm__(".extern D_L01_001DF424, 4");
u8 *func_L01_003D6218(void *position, void *rotation, s32 lifetime, s32 owner, s32 unused) {
    extern u8 *func_003C24B0(s32, s32);
    extern s32 func_00382498(s32, s32);
    extern f32 func_00382538(void);
    extern void func_0038D308(void *, void *);
    extern f32 func_003824E0(f32, f32);
    extern void func_003C4840(void *, void *, f32);
    extern s32 func_L01_004C85C8(void *, s32, f32, f32, f32);
    extern void func_003C7C38(void *);
    Moby_003D6218 *m = (Moby_003D6218 *)func_003C24B0(0x1C59, 0x80);
    Data_003D6218 *data;
    if (m) {
        m->state = 0;
        m->opacity = m->group = 255;
        data = m->data;
        m->position = *(u128_t *)position;
        data->rotation = *(u128_t *)rotation;
        data->life = (func_00382498(360, 500) * 5 + 2) / 6;
        m->flags |= 0x100;
        m->rotation[0] = func_00382538();
        m->rotation[1] = func_00382538();
        m->rotation[2] = func_00382538();
        func_0038D308(m->matrix, m->rotation);
        { f32 speed = func_003824E0(0.05235987901687622f, 0.10471975803375244f);
        func_003C4840(data->vec, m->matrix + 0x10, speed); }
        data->owner = owner;
        data->time = lifetime + (D_L01_001DF424 * 5 + 2) / 6;
        m->scale *= 0.25f;
        data->handle = func_L01_004C85C8(m, 0, 1.0f, 1.0f, 1.0f);
        func_003C7C38(m);
    }
    return (u8 *)m;
}
/* localdecomp:end func_L01_003D6218 */

/* localdecomp:start func_L01_003D6398 */
#include "structs/weapon.h"
typedef struct {
    vu0_v4 velocity;
    vu0_v4 spin;
    s16 timer;
    s16 cooldown;
    s32 big;
    s32 effect;
} Vars_003D6398;
typedef struct {
    vu0_q start, end, velocity;
    u8 *hit;
    s32 *options;
    s32 mode;
    f32 radius, factor0, factor1;
    s32 flags, unknown;
    s32 field50;
    s32 field54;
    s32 field58;
    f32 field5C;
} Move_003D6398;
typedef struct {
    vu0_v4 dir;
    u8 *owner;
    s32 flags;
    u8 kind, count;
    s16 oclass;
    f32 damage;
    s32 field20;
} Hit_003D6398;
typedef struct { s32 w[3]; } Options_003D6398;
extern Options_003D6398 D_L01_001DF428;
extern f32 D_L01_001DF400;
__asm__(".extern D_L01_001DF400, 4");
extern f32 D_L01_001DF40C;
__asm__(".extern D_L01_001DF40C, 4");
extern f32 D_L01_001DF410;
__asm__(".extern D_L01_001DF410, 4");
extern f32 D_L01_001DF420;
__asm__(".extern D_L01_001DF420, 4");
/* A weapon projectile's update (34 places): in flight it moves, spins and sweeps for collisions,
 * steers toward the nearest enemy when its weapon row's level is 2 or more, and explodes on a hit;
 * at that level it also trails particles every frame. */
void func_L01_003D6398(u8 *self) {
    extern void func_003C5180(void *, void *, s32);
    extern void func_L01_004CAB30(void *, void *);
    extern void func_L01_004C8688(s32, void *, s32);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_004C7D40(void *, void *, f32);
    extern s32 func_L01_004C7E70(Move_003D6398 *, s32);
    extern s32 func_L01_004CB018(s32);
    extern void func_0038D850(void *, void *, void *);
    extern u8 *func_00382348(void *);
    extern s32 func_003C4B50(void *);
    extern f32 func_0038CF00(void *, void *);
    extern f32 func_0038CE68(void *, void *);
    extern void func_0038CE90(void *, void *, void *);
    extern f32 func_L01_00443A18(f32, f32);
    extern void func_003C4840(void *, void *, f32);
    extern s32 func_0038CB00(void *);
    extern void func_L01_00446978(void *, void *);
    extern void func_L01_004C8668(s32);
    extern void func_L01_004C7D98(void *, void *);
    extern s32 func_003D4D00(void *, s32, void *, s32, f32);
    extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern u8 *func_L01_004669B0(void *, s32, void *, u32, s32, f32, f32, f32, f32);
    extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32,
                                 s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                                 s32, s32);
    extern u8 *D_L01_001EEA80[];
    extern u8 *D_L01_00221098[];
    vu0_v4 dir;
    vu0_v4 pos;
    Vars_003D6398 *vars = *(Vars_003D6398 **)(self + 0x68);

    func_003C5180(self + 0x10, &dir, 1);
    func_L01_004CAB30(self + 0x10, self + 0x10);
    if (self[0x20] == 0) {
        {
            Options_003D6398 options;
            Move_003D6398 move;
            s32 hits, surface, collided;
            f32 radius;

            pos = *(vu0_v4 *)(self + 0x10);
            vec_add_ab(self + 0x10, self + 0x10, &vars->velocity);
            func_L01_004C8688(vars->effect, vars, 0);
            func_0038CF68(&vars->velocity, &vars->velocity, func_0038CEA8(&vars->velocity) * 0.995f);
            func_L01_004C7D40(self + 0x10, &vars->velocity, 0.00584f);
            options = D_L01_001DF428;
            move.start = *(vu0_q *)&pos;
            move.end = *(vu0_q *)(self + 0x10);
            move.velocity = *(vu0_q *)&vars->velocity;
            move.options = options.w;
            move.mode = 3;
            move.radius = D_L01_001DF40C;
            move.factor0 = (D_L01_001DF400 - 1.0f) * 1.2f + 1.0f;
            move.factor1 = 1.5f;
            move.field5C = 0.09f;
            move.hit = self;
            move.flags = 0;
            move.unknown = 0;
            move.field58 = 1;
            move.field50 = 1;
            hits = func_L01_004C7E70(&move, -1);
            surface = func_L01_004CB018(move.field54);
            *(vu0_q *)(self + 0x10) = move.end;
            *(vu0_q *)&vars->velocity = move.velocity;
            func_0038D850(self + 0xC0, self + 0xC0, &vars->spin);
            func_0038D850(self + 0xD0, self + 0xD0, &vars->spin);
            func_0038D850(self + 0xE0, self + 0xE0, &vars->spin);
            if (hits > 0) {
                if ((D_L01_002C5600 + D_001425C0[0x8F])->b1 >= 2) {
                    s32 n = func_003D4D00(self + 0x10, 1, (void *)D_001A71A0, 0, 7.0f);
                    s32 best = -1;
                    if (n != 0) {
                        f32 nearest = 10000.0f;
                        s32 i;
                        for (i = 0; i < n; i++) {
                            u8 *t = D_L01_001EEA80[i];
                            u8 *h;
                            if (t[0x31] != 0 && !func_003C4B50(t) && (h = func_00382348(t)) != 0 &&
                                !(*(f32 *)h <= 0.0f) && t != 0 && *(u8 **)(t + 0x24) != 0 &&
                                (*(u8 **)(t + 0x24))[0x46] == 5) {
                                f32 d = func_0038CF00(t + 0x10, self + 0x10);
                                if (d < nearest) {
                                    nearest = d;
                                    best = i;
                                }
                            }
                        }
                        if (best >= 0) {
                            u8 *t = D_L01_001EEA80[best];
                            u8 *h = func_00382348(t);
                            vu0_v4 axis, turn, side, to, part, aim;
                            f32 len;
                            axis = *(vu0_v4 *)(t + 0x10);
                            if (D_L01_001D673C) {
                                func_0038CE20(&turn, t + 0xE0, *(f32 *)(h + 0x10));
                                vec_add_ab(&axis, &axis, &turn);
                            } else {
                                axis.z += *(f32 *)(h + 0x10);
                            }
                            func_0038CE20(&turn, &dir, func_0038CE68(&dir, &vars->velocity));
                            vec_sub_ab(&side, &vars->velocity, &turn);
                            len = func_0038CEA8(&side);
                            if (len != 0.0f) {
                                f32 dot;
                                vec_sub_ba(&to, &axis, self + 0x10);
                                dot = func_0038CE68(&to, &dir);
                                func_0038CE20(&part, &dir, dot);
                                vec_sub_ab(&aim, &to, &part);
                                if (len < 0.080000006f) {
                                    len = 0.080000006f;
                                }
                                func_0038CF68(&aim, &aim, len);
                                vec_add_ab(&vars->velocity, &aim, &turn);
                            }
                        }
                    }
                }
                {
                vu0_v4 axis, turn;
                f32 angle, speed;
                axis = vars->velocity;
                axis.z = 0.0f;
                func_0038CE90(&axis, &axis, &dir);
                func_0038CF68(&axis, &axis, 1.0f);
                angle = func_L01_00443A18(0.0f, 0.5235988f);
                if (fabs_asm(angle) < 1e-05f) {
                    func_003C4840(&turn, &dir, angle);
                    func_0038D850(&axis, &axis, &turn);
                }
                speed = ((f32)vars->timer + 1.0f) * 0.017453292f * 0.020000001f;
                func_003C4840(&vars->spin, &axis, func_003824E0(speed, speed));
                func_003A52A0(0, 0, self);
                if (func_0038CEA8(&vars->velocity) <= 0.010000001f) {
                    vars->timer = 0;
                }
                }
            }
            {
                Hit_003D6398 hit;
                hit.owner = self;
                hit.flags = 0x01030000;
                hit.field20 = 1;
                collided = 0;
                hit.damage = ((struct WeaponRow *)(D_L01_002C5600 + D_001425C0[0x8F]))->damage;
                hit.dir = vars->velocity;
                func_0038CF68(&hit.dir, &hit.dir, 1.0f);
                hit.kind = 3;
                hit.dir.w = 5627.925f;
                hit.count = 1;
                hit.oclass = *(s16 *)(self + 0xAA);
                radius = 2.0f;
                if (vars->big) {
                    radius = 8.0f;
                }
                if (func_0038CB00(&vars->timer) || (hits > 0 && (u32)(surface - 1) < 2)) {
                    collided = 1;
                } else if (vars->cooldown == 0) {
                    s32 n = func_003D4D00(self + 0x10, 1, (void *)D_001A71A0, 0, radius);
                    s32 i;
                    for (i = 0; i < n; i++) {
                        u8 *t = D_L01_001EEA80[i];
                        u8 *h = func_00382348(t);
                        if (func_003C4B50(t) || (h != 0 && 0.0f < *(f32 *)h && *(s16 *)(h + 6) == 0)) {
                            s16 c = *(s16 *)(t + 0xAA);
                            if (c != 0x189B && c != 0x1BC3) {
                                func_L01_00446978(t, &hit);
                                collided = 1;
                                break;
                            }
                        }
                    }
                } else {
                    if (--vars->cooldown < 0) {
                        vars->cooldown = 0;
                    }
                }
                if (collided) {
                    func_003A52A0(1, 0, self);
                    func_L01_003303B8(self + 0x10, 0, 5, 5, 5, 10, 0, 3, 0.3f, 0.0f, 0.0f, 0.0f,
                                      0, 0, 0, 0, 0, 0, 0x10000, (s32)D_L01_001DAFEC, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    func_L01_004C8668(vars->effect);
                    func_003C2880(self);
                    return;
                }
            }
        }
    }
    {
        f32 scale = D_L01_001DF410;
        if (vars->big) {
            scale = D_L01_001DF420;
        }
        if (!D_L01_001D673C && !D_L01_001D6740) {
            func_L01_004471A8(self, scale);
        }
    }
    if ((D_L01_002C5600 + D_001425C0[0x8F])->b1 >= 2) {
        vu0_v4 vel;
        u8 *p;
        s32 i;
        for (i = 0; i < 1; i++) {
            u32 color;
            u8 *q;
            pos = *(vu0_v4 *)(self + 0x10);
            pos.x += func_003824E0(-0.02f, 0.02f);
            pos.y += func_003824E0(-0.02f, 0.02f);
            pos.z += func_003824E0(-0.02f, 0.02f);
            func_L01_004C7D98(self + 0x10, &vel);
            func_0038CE20(&vel, &vel, func_003824E0(0.4f, 1.0f) * 0.020000001f);
            if (func_00382468(4)) {
                color = func_00382498(0x40, 0x64) | 0x5F404000;
            } else {
                color = (func_00382498(0x96, 0x64) << 16) | 0x5F002C2C;
            }
            q = func_L01_004713C8(&pos, &vel, (func_00382498(10, 15) * 5 + 2) / 6, color, 1, 0x4F, 0,
                                  58800.0f, 27299.998f, 0.0f, 0);
            if (q != 0) {
                q[2] = *D_L01_00221098[0x5B];
            }
        }
        func_L01_004C7D98(self + 0x10, &vel);
        func_0038CE20(&vel, &vel, func_003824E0(0.4f, 1.0f) * 0.020000001f);
        pos.x += func_003824E0(-0.02f, 0.02f);
        pos.y += func_003824E0(-0.02f, 0.02f);
        pos.z += func_003824E0(-0.02f, 0.02f);
        {
            s32 count = func_00382468(5) + 1;
            f32 size = func_003824E0(0.25f, 0.4f) * 210000.0f;
            p = func_L01_004669B0(&pos, count, &vel, func_00382498(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, size);
        }
        if (p != 0) {
            p[3] = func_00382468(2) ? 0x44 : 0x48;
            *(s16 *)(p + 0xA) = 2;
        }
    }
}
/* localdecomp:end func_L01_003D6398 */

/* localdecomp:start func_L01_003D6F10 */
typedef struct { vu0_v4 axis; vu0_v4 normal; vu0_v4 points[8]; f32 radius; u8 padA4[0x1A]; u8 mode; } Vars_003D6F10;
extern const vu0_v4 D_L01_001D66B0;
extern vu0_v4 D_L01_001EAA40;
void func_L01_003D6F10(u8 *obj) {
    extern f32 func_003C3D30(void *, s32, s32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038CE68(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038D890(void *, void *, void *, f32);
    vu0_v4 v;
    vu0_v4 pos;
    vu0_v4 normal;
    Vars_003D6F10 *vars = *(Vars_003D6F10 **)(obj + 0x68);
    f32 half = vars->radius * 0.5f;
    f32 radius, angle, z;
    s32 i;
    s32 j;
    if (vars->mode == 0) {
        z = func_003C3D30(obj + 0x10, 0, 0, 3.0f);
        func_0038CF68(&vars->axis, &D_L01_001EAA40, 1.0f);
        vars->axis.w = z;
        for (i = 0; i < 8; i++) {
            if (i < 3) radius = func_003824E0(0.0f, half);
            else radius = func_003824E0(half, vars->radius);
            angle = func_00382538();
            qzero(&v);
            v.x = func_0038D098(angle) * radius;
            v.y = func_0038D0B0(angle) * radius;
            vec_add_ba(&vars->points[i], &v, obj + 0x10);
            { f32 height = vars->axis.w;
            vars->points[i].w = radius;
            vars->points[i].z = height; }
        }
    } else {
        vu0_q c, p, n, pq;
        pq = *(vu0_q *)(obj + 0x10);
        __asm__("lqc2 %0, %1" : "=j"(c) : "i"(&D_L01_001D66B0));
        *(vu0_q *)&pos = pq;
        __asm__("lqc2 %0, %1" : "=j"(p) : "m"(pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(n) : "j"(c), "j"(p));
        __asm__("sqc2 %1, %0" : "=m"(normal) : "j"(n));
        func_0038CE20(&normal, &vars->axis, func_0038CE68(&vars->axis, &normal));
        vec_add_ba(&normal, &pos, &normal);
        { vu0_q c2, n2, r2;
            __asm__("lqc2 %0, %1" : "=j"(c2) : "i"(&D_L01_001D66B0));
            __asm__("lqc2 %0, %1" : "=j"(n2) : "m"(normal));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(r2) : "j"(c2), "j"(n2));
            __asm__("sqc2 %1, %0" : "=m"(normal) : "j"(r2));
        }
        func_0038CF68(&normal, &normal, 1.0f);
        *(vu0_q *)&vars->normal = *(vu0_q *)&normal;
        for (j = 0; j < 8; j++) {
            qzero(&v);
            func_0038D890(&v, &normal, &vars->axis, func_00382538());
            if (j < 3) radius = func_003824E0(0.0f, half);
            else radius = func_003824E0(half, vars->radius);
            func_0038CE20(&v, &v, radius);
            vec_add_ab(&vars->points[j], &v, obj + 0x10);
            vars->points[j].w = radius;
        }
    }
}
/* localdecomp:end func_L01_003D6F10 */
