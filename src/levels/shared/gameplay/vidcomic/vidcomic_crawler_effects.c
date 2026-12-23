#include "common.h"

/* declared by functions of L30_003468C8.c, which this file was cut from */
extern void func_L30_0034CB68(u8 *, void *, int, int, int, int, f32, f32);

/* localdecomp:start func_L30_003477C8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003477C8;
extern s32 D_001D545C;
extern V_003477C8 D_001A4C60;
extern s32 func_L30_0034D8D8(void *, f32);
extern void func_L30_00348240(u8 *);
extern void func_L30_003478F0(u8 *);
extern void func_L01_004450F0(void *, s32, s32);
/* Common crawler step: in view it emits effects chosen by level (flame on levels 30 and 34,
   debris on 35), damages what it touches while searching or crawling, and switches to state 0x42
   once it leaves the view if flag bit 0 at pvars+0x68 is set. */
void func_L30_003477C8(u8 *moby) {
    u8 *pvars;
    V_003477C8 push;
    s32 level;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] != 0x42 && func_L30_0034D8D8(moby + 0x10, 1.4f)) {
        level = D_001D545C;
        if (level == 0x22 || level == 0x1E) {
            func_L30_00348240(moby);
            level = D_001D545C;
        }
        if (level == 0x23) {
            func_L30_003478F0(moby);
        }
    }
    if ((u8)(moby[0x20] - 1) < 2) {
        vec_sub_ba(&push, &D_001A4C60, moby + 0x10);
        func_L30_0034CB68(moby, &push, 1, -1, (int)(moby + 0x10), 1, 20.0f, *(f32 *)(pvars + 0x40));
    }
    if (func_L30_0034D8D8(moby + 0x10, 1.5f) == 0 && moby[0x20] == 2) {
        if (*(s32 *)(pvars + 0x68) & 1) {
            func_L01_004450F0(moby, 0x42, -1);
        }
    }
}
/* localdecomp:end func_L30_003477C8 */

/* localdecomp:start func_L30_003478F0 */
#include "vu0.h"

extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern void func_L30_0034C958(void *, f32);
extern void func_L30_0034C8A8(void *, void *);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

extern f32 D_L30_001DD150[] __attribute__((section(".sdata"))); __asm__(".extern D_L30_001DD150, 8");
extern s32 D_L30_001DD0A0; __asm__(".extern D_L30_001DD0A0, 4");
extern s32 D_L30_001DD12C; __asm__(".extern D_L30_001DD12C, 4");
extern s32 D_L30_001DD120; __asm__(".extern D_L30_001DD120, 4");
extern f32 D_L30_001DD0A4; __asm__(".extern D_L30_001DD0A4, 4");
extern f32 D_L30_001DD0A8; __asm__(".extern D_L30_001DD0A8, 4");
extern s32 D_L30_001DD094; __asm__(".extern D_L30_001DD094, 4");
extern s32 D_L30_001DD098; __asm__(".extern D_L30_001DD098, 4");
extern s32 D_L30_001DD09C; __asm__(".extern D_L30_001DD09C, 4");
extern f32 D_L30_001DD0AC; __asm__(".extern D_L30_001DD0AC, 4");
extern f32 D_L30_001DD0B0; __asm__(".extern D_L30_001DD0B0, 4");
extern f32 D_L30_001DD088; __asm__(".extern D_L30_001DD088, 4");
extern f32 D_L30_001DD08C; __asm__(".extern D_L30_001DD08C, 4");
extern f32 D_L30_001DD0B8; __asm__(".extern D_L30_001DD0B8, 4");
extern f32 D_L30_001DD0BC; __asm__(".extern D_L30_001DD0BC, 4");
extern s32 D_L30_001DD080; __asm__(".extern D_L30_001DD080, 4");
extern s32 D_L30_001DD084; __asm__(".extern D_L30_001DD084, 4");
extern f32 D_L30_001DD0B4; __asm__(".extern D_L30_001DD0B4, 4");
extern s32 D_L30_001DD07C; __asm__(".extern D_L30_001DD07C, 4");
extern s32 D_L30_001DD184; __asm__(".extern D_L30_001DD184, 4");
/* a texture pick: which table and which byte in it */
typedef struct { s32 idx; s32 off; } P_003478F0;
extern P_003478F0 D_L30_001DD188;
extern P_003478F0 D_L30_001DD190;
extern s32 D_L30_001DF2C0;
__asm__(".extern D_L30_001DF2C0, 16");
extern u8 *D_L30_0021F098[];
extern u8 D_L30_001E11C8_003478F0[] __attribute__((section(".sdata")));

/* Advances three wrapping phases, then spawns a burst of spinning sprite particles around the
   crawler, thrown sideways relative to its heading with random texture and blend, and runs its
   particle emitter. */
void func_L30_003478F0(u8 *moby) {
    u8 *pvars;
    f32 *phase;
    f32 *phase_step;
    s32 i;
    s32 n;
    s32 life;
    s32 spin;
    s32 color;
    f32 t;
    f32 radius;
    f32 f;
    f32 g;
    f32 h;
    u8 *particle;
    vu0_v4 position __attribute__((aligned(16)));
    vu0_v4 velocity __attribute__((aligned(16)));

    pvars = *(u8 **)(moby + 0x68);
    phase = (f32 *)(pvars + 0x58);
    phase_step = D_L30_001DD150;
    for (i = 2; i >= 0; i--) {
        t = *phase + *phase_step++;
        *phase++ = t - cvtsw_asm(cvtws_asm(t));
    }
    for (n = 0; n < D_L30_001DD0A0; n++) {
        qzero(&position);
        radius = func_003C4088(D_L30_001DD0A8, D_L30_001DD0A4,
                          func_L03_0034B440(1, 0, 5, D_L30_001DF2C0 + D_L30_001DD12C + *(s32 *)(pvars + 0x54) - D_L30_001DD120,
                                            D_L30_001DD12C, 1.0f));
        func_L30_0034C958(&position, radius);
        f = radius * radius - position.x * position.x - position.z * position.z;
        f = sqrt_asm(f);
        position.y -= f;
        vec_add_ba(&position, &position, moby + 0x10);
        life = func_00382498(D_L30_001DD098, D_L30_001DD094);
        spin = func_00382498(-D_L30_001DD09C, D_L30_001DD09C);
        g = func_003824E0(D_L30_001DD0B0, D_L30_001DD0AC);
        h = func_003824E0(D_L30_001DD08C, D_L30_001DD088);
        f = func_003824E0(D_L30_001DD0BC, D_L30_001DD0B8) * *(f32 *)(pvars + 0x50);
        velocity.x = func_0038D098(func_0038DB48(*(f32 *)(pvars + 0x48) + (*(s32 *)(pvars + 0x4C) ? 1.5707963705062866f : -1.5707963705062866f))) * f;
        velocity.z = func_0038D0B0(func_0038DB48(*(f32 *)(pvars + 0x48) + (*(s32 *)(pvars + 0x4C) ? 1.5707963705062866f : -1.5707963705062866f))) * f;
        velocity.y = 0;
        color = func_0038DBD8(func_003824E0(velocity.y, 1.0f), D_L30_001DD080, D_L30_001DD084);
        particle = func_L01_00475C60(&position, &velocity, life, spin, color, D_L30_001DD07C, g, g / D_L30_001DD0B4, h, 0);
        if (particle != 0) {
            if (func_00382498(0, 2) == 0) {
                particle[2] = D_L30_0021F098[D_L30_001DD188.idx][D_L30_001DD188.off];
            } else {
                particle[2] = D_L30_0021F098[D_L30_001DD190.idx][D_L30_001DD190.off];
            }
            if (func_00382498(0, D_L30_001DD184) == 0) {
                particle[3] = 0x44;
            } else {
                particle[3] = 0x48;
            }
        }
    }
    func_L30_0034C8A8(D_L30_001E11C8_003478F0, moby);
}
/* localdecomp:end func_L30_003478F0 */

/* localdecomp:start func_L30_00347C20 */
#include "vu0.h"
/* D_L30_001DD048 is read as an array element: a scalar at a fixed address would not conflict with the
 * position copy before it and its load would be scheduled above the sq. */
extern f32 D_L30_001DD048[1]; __asm__(".extern D_L30_001DD048, 4");
extern f32 D_L30_001DD078; __asm__(".extern D_L30_001DD078, 4");
extern f32 D_L30_001DD074; __asm__(".extern D_L30_001DD074, 4");
extern f32 D_L30_001DD054; __asm__(".extern D_L30_001DD054, 4");
extern f32 D_L30_001DD058; __asm__(".extern D_L30_001DD058, 4");
extern f32 D_L30_001DD044; __asm__(".extern D_L30_001DD044, 4");
extern f32 D_L30_001DD040; __asm__(".extern D_L30_001DD040, 4");
extern f32 D_L30_001DD064; __asm__(".extern D_L30_001DD064, 4");
extern f32 D_L30_001DD060; __asm__(".extern D_L30_001DD060, 4");
extern f32 D_L30_001DD03C; __asm__(".extern D_L30_001DD03C, 4");
extern f32 D_L30_001DD05C; __asm__(".extern D_L30_001DD05C, 4");
extern f32 D_L30_001DD068; __asm__(".extern D_L30_001DD068, 4");
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00347C20;
typedef struct { u8 pad00[0x10]; V_00347C20 pos; u8 pad20[0x48]; u8 *vars; } Owner_00347C20;
typedef struct {
    Owner_00347C20 *owner;
    void *system;
    s16 life;
    u16 flags;
    s16 threshold;
    u16 color;
    f32 speedX, speedY, speedZ, scale;
} Params_00347C20;
typedef struct {
    u8 pad00[3];
    u8 kind;
    u32 color;
    u8 alpha;
    u8 pad09;
    s16 age;
    f32 size;
    V_00347C20 pos;
} Particle_00347C20;

/* Update for the crawler's spray particles: on the first frame it is placed near the crawler
   with a sideways and outward velocity; after that it falls along its own acceleration while
   fading and resizing with age. */
void func_L30_00347C20(u8 *arg0, u8 *arg1) {
    Particle_00347C20 *particle = (Particle_00347C20 *)arg0;
    Params_00347C20 *params = (Params_00347C20 *)arg1;
    Owner_00347C20 *owner;
    u8 *pvars;
    void *system;
    V_00347C20 velocity, outward;
    f32 s, k, age_fraction, lo, x;

    if (params != 0) {
        owner = params->owner;
        system = params->system;
        pvars = owner->vars;
        if (owner != 0) {
            if (pvars != 0 && system != 0) {
                if (params->flags & 1) {
                    particle->pos = owner->pos;
                    func_L30_0034C958(&particle->pos, D_L30_001DD048[0]);
                    s = func_003824E0(D_L30_001DD078, D_L30_001DD074) * *(f32 *)(pvars + 0x50);
                    velocity.x = func_0038D098(func_0038DB48(*(f32 *)(pvars + 0x48) + (*(s32 *)(pvars + 0x4C) ? 1.5707964f : -1.5707964f))) * s;
                    velocity.z = func_0038D0B0(func_0038DB48(*(f32 *)(pvars + 0x48) + (*(s32 *)(pvars + 0x4C) ? 1.5707964f : -1.5707964f))) * s;
                    velocity.y = 0;
                    k = func_003824E0(D_L30_001DD058, D_L30_001DD054);
                    outward.x = func_0038D098(*(f32 *)(pvars + 0x48)) * k;
                    outward.z = func_0038D0B0(*(f32 *)(pvars + 0x48)) * k;
                    outward.y = 0;
                    vec_add_ab(&velocity, &velocity, &outward);
                    params->speedX = velocity.x;
                    params->speedY = velocity.z;
                    params->speedZ = func_003824E0(D_L30_001DD044, D_L30_001DD040);
                    particle->kind = 0x49;
                    particle->color = 0x80000000;
                    params->scale = func_003824E0(D_L30_001DD064, D_L30_001DD060);
                }
                age_fraction = func_L03_0034B440(1, 0, 0, particle->age, params->life, 1.0f);
                params->speedY = params->speedY + params->speedZ;
                particle->pos.x = particle->pos.x + params->speedX;
                particle->pos.z = particle->pos.z + params->speedY;
                particle->color = (s32)(D_L30_001DD03C * (1.0f - age_fraction)) << 24;
                lo = (f32)(params->color & 0xFF);
                x = lo + (lo + D_L30_001DD05C * (f32)params->life * (f32)(params->color >> 8) * 0.00390625f);
                particle->alpha = (s32)func_003C4088(lo, x, func_L03_0034B148(particle->age, params->life, 0.0f)) % 256;
                particle->size = params->scale * func_003C4088(1.0f, D_L30_001DD068, age_fraction);
            }
        }
    }
}
/* localdecomp:end func_L30_00347C20 */

/* localdecomp:start func_L30_00347EF0 */
__asm__(".extern D_L30_001DD004, 4");
__asm__(".extern D_L30_001DD008, 4");
__asm__(".extern D_L30_001DD00C, 4");
__asm__(".extern D_L30_001DD04C, 4");
__asm__(".extern D_L30_001DD050, 4");
__asm__(".extern D_L30_001DD06C, 4");
__asm__(".extern D_L30_001DD070, 4");
__asm__(".extern D_L30_001DD12C, 4");
extern f32 D_L30_001DD004;
extern f32 D_L30_001DD008;
extern s32 D_L30_001DD00C;
extern s32 D_L30_001DD04C;
extern s32 D_L30_001DD050;
extern f32 D_L30_001DD06C;
extern s32 D_L30_001DD070;
extern s32 D_L30_001DD12C;
/* the record func_L03_0034B218 fills (its S_34B218) */
typedef struct {
    s16 h0;
    s16 h2;
    f32 f4;
    s32 w8;
    s32 wC;
    s32 w10;
    void *w14;
} S_00347EF0;
extern S_00347EF0 D_L30_001E11C8 __attribute__((section(".sdata")));
extern s32 func_00382498(s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L03_0034B218(u8 *, s32, s32, f32, s32, void *);
extern void func_L30_00347C20(u8 *, u8 *);

/* Initialises a crawler: scales its radius and speed by the moby's scale, gives it a random
   phase, turns its collision off and sets up its particle emitter once. */
void func_L30_00347EF0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 t = D_L30_001DD12C;
    f32 scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    f32 radius = D_L30_001DD004 * scale;
    f32 margin = D_L30_001DD008 * scale;
    f32 speed = *(f32 *)(pvars + 0x50) * scale;
    *(f32 *)(pvars + 0x40) = radius;
    *(f32 *)(pvars + 0x50) = speed;
    *(f32 *)(pvars + 0x44) = margin;
    *(s32 *)(pvars + 0x54) = func_00382498(0, t);
    *(s32 *)(pvars + 0x64) = -1;
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
    func_L01_004AA7E8(moby, 1);
    if (D_L30_001DD00C == 0) {
        D_L30_001DD00C = 1;
        func_L03_0034B218((u8 *)&D_L30_001E11C8, D_L30_001DD04C, D_L30_001DD050, D_L30_001DD06C, D_L30_001DD070, (void *)func_L30_00347C20);
    }
}
/* localdecomp:end func_L30_00347EF0 */

/* localdecomp:start func_L30_00347FC8 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x40];
    f32 f40;
    u8 pad44[4];
    f32 f48;
    s32 f4C;
    f32 f50;
} V_00347FC8;

extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_0038CF00(void *, void *);
extern vu0_v4 D_L30_001E9020;

/* Moves the crawler along the surface: travels at right angles to its heading, and if a wall is
   ahead stops short of it and turns its heading by 90 degrees. */
void func_L30_00347FC8(u8 *moby) {
    V_00347FC8 *pvars = *(V_00347FC8 **)(moby + 0x68);
    vu0_v4 ahead;
    vu0_v4 step;
    vu0_v4 c;
    vu0_v4 d;

    ahead.x = func_0038D098(func_0038DB48(pvars->f48 + (pvars->f4C ? 1.5707964f : -1.5707964f))) * pvars->f40;
    ahead.z = func_0038D0B0(func_0038DB48(pvars->f48 + (pvars->f4C ? 1.5707964f : -1.5707964f))) * pvars->f40;
    ahead.y = 0.0f;
    c = ahead;
    func_0038CF68(&ahead, &ahead, pvars->f40);
    func_0038CF68(&step, &ahead, pvars->f50);
    func_0038CF68(&d, &ahead, pvars->f40 + pvars->f40);
    vec_add_ba(&c, &ahead, &step);
    vec_add_ab(&ahead, moby + 0x10, &ahead);
    vec_add_ab(&c, moby + 0x10, &c);
    vec_add_ab(&d, moby + 0x10, &d);
    if (func_003D3CB0(&ahead, &c, 0x12, moby, 0)) {
        func_0038CF68(&step, &step, func_0038CF00(&ahead, &D_L30_001E9020));
        pvars->f48 = pvars->f48 + (pvars->f4C ? 1.5707964f : -1.5707964f);
    }
    vec_add_ab(moby + 0x10, moby + 0x10, &step);
}
/* localdecomp:end func_L30_00347FC8 */
