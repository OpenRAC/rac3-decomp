#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0052CF70 (src/levels/shared/L39_0052CF70.c) */
typedef struct { u8 pad[0x90]; s32 f90; } VehicleType2BoltSpawnResult;
extern VehicleType2BoltSpawnResult *energy_bolt_spawn_us(f32, void *, s32, void *, s32, s32, s32, s32);

/* localdecomp:start func_L39_0052CA10 */
/* Log: needs --flags=-mvu0-use-vf0-vf2 --mode S --as ps2as. Compared with retail ignoring nops: every instruction equal; the only
   difference is retail's 'nop nop' before each of the two div.s (no row in config/levels/divs_nops.txt for this function: counts 2 2).
   Keys: compare o->f2B0 directly (not through a local), f21 declared in the if block, k = m->w2548 then 'if (w180 == 2) k = 0'
   (movz), 'o->w1D8 == 0 ? 0xA : 0xB' (movn), the u32 -1 argument, sda float with section(".sdata") + .extern 4. */
#include "vu0.h"

typedef struct VehicleType2FirePad {
    u8 pad0[0x1A0];
    u32 w1A0;
} VehicleType2FirePad;

typedef struct VehicleType2FireDriver {
    s32 w0;
    u8 pad4[0x320 - 4];
    s16 h320;
    u8 pad322[0x2534 - 0x322];
    VehicleType2FirePad *p2534;
    u8 pad2538[0x2548 - 0x2538];
    s32 w2548;
} VehicleType2FireDriver;

typedef struct VehicleType2FireSeat {
    u8 pad0[0x2D8];
    VehicleType2FireDriver *p2D8;
} VehicleType2FireSeat;

typedef struct VehicleType2FirePvars {
    u8 pad0[0x1D8];
    s32 w1D8;
    s32 w1DC;
    u8 pad1E0[0x1F8 - 0x1E0];
    VehicleType2FireSeat *p1F8;
    u8 pad1FC[4];
    u8 b200[0x10];
    u8 pad210[0x28C - 0x210];
    s32 w28C;
    u8 pad290[0x2A0 - 0x290];
    f32 f2A0[4];
    f32 f2B0;
    u8 pad2B4[0x310 - 0x2B4];
    vu0_q q310;
} VehicleType2FirePvars;

typedef struct VehicleType2FireMoby {
    u8 pad0[0x68];
    VehicleType2FirePvars *p68;
} VehicleType2FireMoby;

typedef struct VehicleType2BoltPvars {
    u8 pad0[0x30];
    s32 w30;
} VehicleType2BoltPvars;

typedef struct VehicleType2BoltMoby {
    u8 pad0[0x68];
    VehicleType2BoltPvars *p68;
    u8 pad6C[0x90 - 0x6C];
    s32 w90;
} VehicleType2BoltMoby;

typedef struct VehicleType2FireMatchSettings {
    u8 pad0[0x180];
    s32 w180;
} VehicleType2FireMatchSettings;

extern VehicleType2FireMatchSettings *D_001D5F30_sda_0052CA10;
/* per-function alias: the file declares D_L39_0024AAE0 without a section, which this function reads through $gp */
extern f32 D_L39_0024ABF0_0052CA10 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024ABF0_0052CA10, 4");
extern s32 func_00388398(void *);
extern void func_003BD9A0(void *, s32, void *);
extern f32 func_003887C8(void *, void *);
extern void moby_aim_point_mp(s32, void *, s32);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00388730(void *, void *);
extern void func_00388830(void *, void *, f32);
extern s32 rumble_start_id(s32, void *);
extern s32 shot_event_send(void *, s32, void *, s32, void *);

void vehicle_type2_fire(VehicleType2FireMoby *self) {
    VehicleType2FirePvars *o = self->p68;
    VehicleType2FireDriver *m = o->p1F8->p2D8;
    struct {
        u8 m[0x30];
        vu0_q v30;
        vu0_q v40;
        vu0_q v50;
        vu0_q v60;
    } L;
    f32 f20;
    f32 d;
    VehicleType2BoltMoby *r;
    VehicleType2FireMatchSettings *g;
    s32 k;

    func_00388398(&o->w1DC);
    if (o->w1DC > 0) {
        return;
    }
    if (m->h320 > 0) {
        return;
    }
    if ((m->p2534->w1A0 & 0xA8) == 0) {
        return;
    }
    func_003BD9A0(self, o->w1D8, &L);
    if (o->f2B0 >= 0.9f) {
        f32 f21;

        f20 = (o->f2B0 - 0.9f) / 0.100000024f;
        f21 = func_003887C8(&L.v30, &o->q310) / 1.2500001192092896f;
        moby_aim_point_mp(o->w28C, &L.v50, 0);
        func_003886E8(&L.v60, o->f2A0, f21 * f20);
        vec_add_ab(&L.v50, &L.v50, &L.v60);
    } else {
        L.v50 = o->q310;
    }
    vec_sub_ab(&L.v40, &L.v50, &L.v30);
    d = func_00388730(&L.v40, &L);
    if (d > 0.0f) {
        func_00388830(&L.v40, &L.v40, 1.2500001192092896f);
    } else {
        func_00388830(&L.v40, o->b200, 1.2500001192092896f);
    }
    g = D_001D5F30_sda_0052CA10;
    k = m->w2548;
    if (g->w180 == 2) {
        k = 0;
    }
    r = ((VehicleType2BoltMoby *(*)(f32, void *, void *, void *, s32, u32, s32, s32))energy_bolt_spawn_us)(D_L39_0024ABF0_0052CA10, self, &L.v40, &L.v30, 0, -1, 1, k);
    rumble_start_id(0x1B, m->p2534);
    if (r != 0) {
        r->w90 = m->w0;
        r->p68->w30 = shot_event_send(m, o->w1D8 == 0 ? 0xA : 0xB, r, 0, &L.v40);
    }
    o->w1D8 = (o->w1D8 + 1) & 1;
    o->w1DC = 8;
}
/* localdecomp:end func_L39_0052CA10 */
