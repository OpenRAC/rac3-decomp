#include "common.h"

typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad21[16];
    u8 unk31;
    u8 pad32[2];
    u16 unk34;
} M3C7568;
typedef struct Moby Moby;
typedef struct {
    char pad0[0x550];
    Moby *child;
} Vars;
struct Moby {
    char pad0[0x42];
    unsigned char anim;
    char pad43[0x48 - 0x43];
    float animSpeed;
    char pad4C[0x68 - 0x4C];
    Vars *vars;
};
typedef int u128_3C9E88 __attribute__((mode(TI)));
typedef struct { u8 pad[0x10]; u128_3C9E88 pos; u8 pad20[0xE0]; } M_3C9E88;
typedef struct { u8 pad[0x30]; u128_3C9E88 x30; u8 pad40[0x40]; } E_3C9E88;
typedef struct { u8 pad[0x60]; s32 x60; s32 x64; } T_3C9E88;
typedef struct { u8 pad[0x47C]; s32 x47C; u8 pad480[0x10]; u8 x490; u8 x491; u8 pad492[0x4A0 - 0x492]; u128_3C9E88 x4A0; } V_3C9E88;
typedef struct O_3C9E88 O_3C9E88;
struct O_3C9E88 { u8 pad[0x20]; u8 x20; u8 pad21[0x68 - 0x21]; void *x68; u8 pad6C[0xB8 - 0x6C]; O_3C9E88 *xB8; u8 xBC; };
typedef struct M_3CC220 M_3CC220;
typedef struct {
    u8 pad0[0xB0];
    u8 bB0[0xC4 - 0xB0];
    M_3CC220 *tgt;
    u8 padC8[0xD4 - 0xC8];
    f32 fD4;
} V_3CC220;
struct M_3CC220 {
    u8 pad0[0x10];
    u8 pos[0x10];
    u8 b20;
    u8 pad21[0x34 - 0x21];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3CC220 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
};
typedef struct {
    u8 pad0[0x18];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[0x30 - 0x1C];
} L_3CC220;
typedef struct {
    u8 pad0[0x18];
    M_3CC220 *m18;
} G_3CC220;
typedef struct {
    u8 pad0[44];
    s32 group;
    u8 pad1[64 - 48];
    s32 linked_moby;
} Obj3CEDD0;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad1[170 - 33];
    s16 o_class;
} Moby3CEDD0;
typedef struct {
    void (*f0)(Moby3CEDD0 *);
    s32 pad;
    s32 (*f8)(Moby3CEDD0 *);
} Vt3CEDD0;
typedef int s128 __attribute__((mode(TI)));
typedef struct S_3CF0C0o {
    u8 pad0[0x10];
    s128 pos;
    u8 state;
    u8 pad21[0xAA - 0x21];
    s16 o_class;
    u8 padac[0xF8 - 0xAC];
    f32 yaw;
    u8 padfc[4];
} S_3CF0C0o;
typedef struct S_3CF0C0f {
    u8 pad0[8];
    s32 (*x8)(S_3CF0C0o *);
    u8 padc[8];
    void (*x14)(S_3CF0C0o *, s32, s128 *, f32 *);
} S_3CF0C0f;
typedef struct S_3CF0C0p {
    u8 pad0[0x28];
    s32 slot_moby;
    s32 group;
    u8 pad30[0x10];
    s32 linked_moby;
    u8 pad44[0xE8 - 0x44];
    s32 xE8;
    s32 xEC;
} S_3CF0C0p;

typedef struct {
    u8 pad0[0xF8];
    f32 yaw;
} Self_003D0850;
typedef struct {
    u8 pad0[0x2C];
    s32 group;
    u8 pad30[0x40 - 0x30];
    s32 linked_moby;
    u8 pad44[0xBC - 0x44];
    s32 xBC[4];
    u8 padCC[0x130 - 0xCC];
    f32 axis_origin;
} Obj_003D0850;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad1[170 - 33];
    s16 o_class;
} Moby_003D0850;
typedef struct {
    void (*f0)(Moby_003D0850 *);
    void (*f4)(Moby_003D0850 *, f32, f32, f32);
    s32 (*f8)(Moby_003D0850 *);
} Vt_003D0850;

typedef struct {
    u8 pad0[0x68];
    u8 *vars;
} O_003CB9B0;
typedef struct {
    u8 pad0[0x491];
    u8 x491;
    u8 pad492[0x550 - 0x492];
    u8 *child;
} V_003CB9B0;


/* localdecomp:start func_L01_003CFB08 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;              /* 0x10 */
    u8 state;                /* 0x20 */
    u8 pad21[0x30 - 0x21];
    u8 b30;                  /* 0x30 */
    u8 pad31[0xC0 - 0x31];
    vu0_v4 mtx[3];           /* 0xC0 */
    u8 padF0[0xF8 - 0xF0];
    f32 fF8;                 /* 0xF8 */
} Self_003CFB08;

typedef struct {
    s32 trigger_cuboid;                  /* 0x00 */
    u8 pad4[0x24 - 0x4];
    s32 progress_flag;       /* 0x24 */
    s32 origin_moby;         /* 0x28 */
    s32 i2C;                 /* 0x2C */
    u8 pad30[0x38 - 0x30];
    s32 i38;                 /* 0x38 */
    u8 pad3C[0x40 - 0x3C];
    s32 linked_moby;         /* 0x40 */
    s32 i44;                 /* 0x44 */
    u8 pad48[0x4C - 0x48];
    s32 sound;               /* 0x4C */
    u8 pad50[0x54 - 0x50];
    f32 f54;                 /* 0x54 */
    u8 pad58[0x60 - 0x58];
    s32 i60;                 /* 0x60 */
    s32 i64;                 /* 0x64 */
    s32 teleport_cuboid;     /* 0x68 */
    s32 i6C;                 /* 0x6C */
    u8 pad70[0xB0 - 0x70];
    u8 bB0;                  /* 0xB0 */
    u8 camera_was_reset;     /* 0xB1 */
    u8 padB2[0xB4 - 0xB2];
    s32 timer;               /* 0xB4 */
    s32 timer_reload;        /* 0xB8 */
    u8 padBC[0x130 - 0xBC];
    f32 axis_origin;         /* 0x130 */
    f32 f134;                /* 0x134 */
    u8 pad138[0x140 - 0x138];
    vu0_v4 v140;             /* 0x140 */
    vu0_v4 v150;             /* 0x150 */
} Obj_003CFB08;

typedef struct { u8 pad[0xAA]; u16 oClass; } Moby_003CFB08;

typedef struct {
    u8 pad_0[0x80];
    vu0_v4 pos;                /* 0x80 */
    u8 pad_90[0x33C - 0x90];
    f32 f33C;                  /* 0x33C */
    u8 pad_340[0x35C - 0x340];
    Moby_003CFB08 *m35C;       /* 0x35C */
    s32 i360;                  /* 0x360 */
    u8 pad_364[0x36E - 0x364];
    s16 h36E;                  /* 0x36E */
    u8 pad_370[0x25C4 - 0x370];
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x2850 - 0x25C8];
    s32 i2850;                 /* 0x2850 */
} Hero_003CFB08;

typedef struct { u8 pad[0x30]; vu0_v4 pos; u8 pad40[0x30]; vu0_v4 v70; } Ent_003CFB08;
typedef struct { u8 pad[0x10]; vu0_v4 pos; u8 pad20[0x14]; u16 flags; u8 pad36[0x100 - 0x36]; } Spot_003CFB08;
typedef struct { u8 pad[0xD0]; u8 playing; u8 padD1[0xDC - 0xD1]; void *owner; } Chan_003CFB08;

extern Hero_003CFB08 D_001A4BE0_003CFB08;
extern u8 D_001A30B0_003CFB08[];
extern Ent_003CFB08 *D_L01_001E0100_003CFB08;
extern Spot_003CFB08 *D_L01_001E001C_003CFB08;
extern s32 D_L01_001DFB40;
extern f32 D_L01_001DF2A8, D_L01_001DF2BC, D_L01_001DF2C0, D_L01_001DF2C4;
__asm__(".extern D_L01_001DF2A8, 4");
__asm__(".extern D_L01_001DF2BC, 4");
__asm__(".extern D_L01_001DF2C0, 4");
__asm__(".extern D_L01_001DF2C4, 4");

#define HERO D_001A4BE0_003CFB08
#define CHAN(h) ((Chan_003CFB08 *)(D_001A30B0_003CFB08 + (h) * 0x80))

/* Update of a Veldin-style interactive object: a 12-state machine (0 init, 1 wait for its trigger,
 * 2 arm and check the hero's zone, 3-9 activation and cool-down phases, 10 a looping sound while the
 * hero rides it, 11 wait for the linked spot, 12 shut down). Each state ends by setting the next one
 * (func_L01_004450F0). */
void func_L01_003CFB08(Self_003CFB08 *self) {
    extern s32 func_L01_003D0530();
    extern s32 func_L01_003D06E0();
    extern void func_L01_003D0850();
    extern void func_L01_003D09D0();
    extern void func_L01_003D0B70();
    extern void func_L01_003D0BD0();
    extern void func_L01_003D0D48();
    extern void func_L01_003D1210();
    extern void func_L01_003D1848();
    extern void func_L01_003D18C0();
    extern void func_L01_003D1A50();
    extern void func_L01_003D1C60();
    extern void func_L01_003D2158();
    extern void func_L01_003D2278();
    extern void func_L01_003D22A8();
    extern void func_L01_003D3090();
    extern s32 func_0038CAD0(void *);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_0038CE68(void *, void *);
    extern void func_003C2880(void *);
    extern s32 func_00382380(void *, s32, s32);
    extern void func_003A4F28(s32);
    extern void func_L01_0043B510(s32);
    extern void func_L01_004450F0(void *, s32, s32);
    extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
    extern s32 func_L01_004561B8(void *);
    extern s32 func_L01_004AAC98(s32, s32, void *, s32);
    extern void func_L01_004F50C8(void *, void *, s32, s32);
    extern s32 func_L01_005003D0(s32, s32);
    extern void func_L01_00511A40(void *, s32, f32);
    Obj_003CFB08 *pvars = (Obj_003CFB08 *)*(void **)((u8 *)self + 0x68);
    vu0_v4 v;
    vu0_v4 *axis;
    Ent_003CFB08 *cuboid;
    s32 t;
    s32 state;
    s32 leaving_slot, loop_slot, idle_slot;
    s32 linked_index;
    f32 hero_offset;

    if (self->state == 0) {
        func_L01_003D0530(self, pvars);
        return;
    }
    switch (self->state) {
    case 1:
        if ((pvars->i2C == -1 && pvars->linked_moby == -1) || func_L01_003D06E0(self, pvars)) {
            func_L01_004450F0(self, 2, -1);
        }
        break;
    case 2:
        t = HERO.state;
        if (t == 0x74 || t == 0x31 || t == 0x65) {
            break;
        }
        if (pvars->timer == D_L01_001DFB40 - 1) {
        if (pvars->i6C != -1 && func_00382380(&HERO.pos, pvars->i6C, 0)) {
            cuboid = &D_L01_001E0100_003CFB08[pvars->teleport_cuboid];
            if (pvars->i60) {
                func_L01_003D2158(self, pvars);
                func_L01_004F50C8(&cuboid->pos, &cuboid->v70, 0x74, 1);
                func_L01_003D1848(self, pvars);
                func_L01_003D09D0(self, pvars);
                func_L01_003D1C60(self, pvars);
                func_L01_003D0B70(self, pvars);
                func_L01_003D0BD0(self, pvars);
                func_L01_004450F0(self, 6, -1);
                break;
            }
            if (pvars->i64 != -1) {
                func_L01_003D2158(self, pvars);
            }
            func_L01_004F50C8(&cuboid->pos, &cuboid->v70, 0xB0, 1);
            func_L01_003D1848(self, pvars);
            func_L01_003D09D0(self, pvars);
            func_L01_003D0B70(self, pvars);
            self->b30 = 0xFF;
            pvars->i38 = 0;
            pvars->v150 = pvars->v140;
            pvars->f134 = pvars->f54;
            pvars->i44 = 0;
            func_L01_004450F0(self, 9, -1);
            break;
        }
        if (func_00382380(&HERO.pos, pvars->trigger_cuboid, 0)) {
            func_L01_003D1848(self, pvars);
            func_L01_003D09D0(self, pvars);
            func_L01_003D1A50(self, pvars);
            func_L01_003D0B70(self, pvars);
            func_L01_004450F0(self, 3, -1);
        }
        } else {
            if ((pvars->i6C != -1 && func_00382380(&HERO.pos, pvars->i6C, 0)) || func_00382380(&HERO.pos, pvars->trigger_cuboid, 0)) {
                func_L01_003D22A8(self);
            }
            pvars->timer = D_L01_001DFB40;
            pvars->camera_was_reset = 0;
        }
        break;
    case 3:
        t = func_L01_004561B8(self);
        axis = self->mtx;
        if (t) {
            if (pvars->origin_moby != -1) {
                pvars->axis_origin = func_0038CE68(&D_L01_001E001C_003CFB08[pvars->origin_moby].pos, axis);
            } else {
                pvars->axis_origin = func_0038CE68(&self->pos, axis);
            }
        }
        func_L01_003D1848(self, pvars);
        func_L01_003D0BD0(self, pvars);
        func_L01_003D09D0(self, pvars);
        func_L01_003D18C0(self, pvars);
        hero_offset = func_0038CE68(&HERO.pos, axis) - pvars->axis_origin;
        if (D_L01_001DF2BC < hero_offset) {
            func_0038CE20(&v, axis, 20.0f);
            vec_add_ab(&v, &v, &D_L01_001E0100_003CFB08[pvars->trigger_cuboid].pos);
            func_L01_00511A40(&v, 0, self->fF8);
            func_L01_003D0850(self, pvars);
            func_L01_004450F0(self, 4, -1);
        }
        break;
    case 4:
        func_L01_003D1848(self, pvars);
        func_L01_003D0BD0(self, pvars);
        func_L01_003D18C0(self, pvars);
        hero_offset = func_0038CE68(&HERO.pos, self->mtx) - pvars->axis_origin;
        if (D_L01_001DF2C0 < hero_offset || (pvars->i60 && D_L01_001DF2C4 < hero_offset)) {
            func_L01_005003D0(0x69, 1);
            func_L01_004450F0(self, 5, -1);
        }
        break;
    case 5:
        func_L01_003D1848(self, pvars);
        func_L01_003D0BD0(self, pvars);
        func_L01_003D18C0(self, pvars);
        if (HERO.pos.z < D_L01_001E0100_003CFB08[pvars->trigger_cuboid].pos.z && 3.0f < HERO.f33C) {
            func_L01_005003D0(0xB0, 1);
            self->b30 = 0xFF;
            func_L01_004450F0(self, 10, -1);
            pvars->v150 = pvars->v140;
            pvars->f134 = pvars->f54;
            pvars->i38 = 0;
            pvars->i44 = 0;
        }
        break;
    case 6:
        if (func_L01_004561B8(self)) {
            if (pvars->origin_moby != -1) {
                pvars->axis_origin = func_0038CE68(&D_L01_001E001C_003CFB08[pvars->origin_moby].pos, self->mtx);
            } else {
                pvars->axis_origin = func_0038CE68(&self->pos, self->mtx);
            }
            pvars->timer = 0x43;
        }
        func_L01_003D1848(self, pvars);
        func_L01_003D0BD0(self, pvars);
        func_L01_003D09D0(self, pvars);
        func_L01_003D18C0(self, pvars);
        if (func_0038CAD0(&pvars->timer)) {
            func_0038CE20(&v, self->mtx, 20.0f);
            vec_add_ab(&v, &v, &D_L01_001E0100_003CFB08[pvars->trigger_cuboid].pos);
            func_L01_00511A40(&v, 0, self->fF8);
            func_L01_004450F0(self, 7, -1);
        }
        break;
    case 7:
        func_L01_003D1848(self, pvars);
        func_L01_003D0BD0(self, pvars);
        func_L01_003D09D0(self, pvars);
        func_L01_003D18C0(self, pvars);
        hero_offset = func_0038CE68(&HERO.pos, self->mtx) - pvars->axis_origin;
        if (D_L01_001DF2C0 < hero_offset || (pvars->i60 && D_L01_001DF2C4 < hero_offset)) {
            func_L01_005003D0(0x69, 1);
            func_L01_004450F0(self, 8, -1);
        }
        break;
    case 8:
        func_L01_003D1848(self, pvars);
        func_L01_003D0BD0(self, pvars);
        func_L01_003D09D0(self, pvars);
        func_L01_003D18C0(self, pvars);
        if (HERO.pos.z < D_L01_001E0100_003CFB08[pvars->trigger_cuboid].pos.z && 3.0f < HERO.f33C) {
            func_L01_003D2278(self, pvars);
            func_L01_005003D0(0xB0, 1);
            self->b30 = 0xFF;
            func_L01_004450F0(self, 9, -1);
            pvars->v150 = pvars->v140;
            pvars->f134 = pvars->f54;
            pvars->i38 = 0;
            pvars->i44 = 0;
        }
        break;
    case 9:
        func_L01_003D1848(self, pvars);
        if (func_L01_004561B8(self)) {
            pvars->timer = pvars->timer_reload;
            func_L01_003D1A50(self, pvars);
        }
        func_L01_003D09D0(self, pvars);
        func_L01_003D18C0(self, pvars);
        func_L01_003D1210(self, pvars);
        func_L01_003D0D48(self, pvars, 1);
        if (func_0038CAD0(&pvars->timer)) {
            func_L01_003D0850(self, pvars);
            func_L01_004450F0(self, 10, -1);
        }
        break;
    case 10:
        func_L01_00452560(0, 5, 0, 1, 0, 0, 0);
        func_L01_003D1848(self, pvars);
        state = HERO.state;
        if (state != 0xB0 && state != 0x16 && state != 0x39) {
            if (pvars->progress_flag != -1 && HERO.i2850 > 0) {
                func_L01_0043B510(pvars->progress_flag);
            }
            func_L01_003D0D48(self, pvars, 0);
            leaving_slot = pvars->sound;
            if (leaving_slot != -1 && CHAN(leaving_slot)->owner == self && CHAN(leaving_slot)->playing) {
                func_003A4F28(leaving_slot);
            }
            pvars->sound = -1;
            func_L01_004450F0(self, 12, -1);
            break;
        }
        func_L01_003D1210(self, pvars);
        if (D_L01_001DF2A8 < HERO.f33C ||
            (HERO.m35C != 0 && (u32)(HERO.m35C->oClass - 0x191F) < 2)) {
            func_L01_003D0D48(self, pvars, 1);
            loop_slot = pvars->sound;
            if (loop_slot == -1 || CHAN(loop_slot)->owner != self || !CHAN(loop_slot)->playing) {
                pvars->sound = func_L01_004AAC98(2, 4, self, 0x1D84);
            }
        } else {
            func_L01_003D0D48(self, pvars, 0);
            idle_slot = pvars->sound;
            if (idle_slot != -1 && CHAN(idle_slot)->owner == self && CHAN(idle_slot)->playing) {
                func_003A4F28(idle_slot);
            }
            pvars->sound = -1;
        }
        func_L01_003D3090(self, pvars);
        func_L01_003D18C0(self, pvars);
        break;
    case 11:
        linked_index = pvars->linked_moby;
        if (linked_index != -1) {
            if (((Spot_003CFB08 *)((u8 *)D_L01_001E001C_003CFB08 + (linked_index << 8)))->flags & 2) {
                func_L01_004450F0(self, 1, -1);
            }
        } else {
            func_L01_004450F0(self, 1, -1);
        }
        break;
    case 12:
        if (HERO.i360 != 0 && HERO.h36E == 0) {
            if (pvars->bB0 != 0 || pvars->linked_moby != -1) {
                func_L01_004450F0(self, 11, -1);
            } else {
                func_003C2880(self);
            }
        } else {
            func_L01_00452560(0, 5, 0, 1, 0, 0, 0);
        }
        break;
    }
}
/* localdecomp:end func_L01_003CFB08 */

/* localdecomp:start func_L01_003D0530 */
typedef struct {
    u8 pad0[0x50];
    s32 (*f50)(u8 *);
} Vt_003D0530;
typedef struct Node_003D0530 Node_003D0530;
struct Node_003D0530 {
    u8 pad0[0x28];
    Node_003D0530 *next;
    u8 pad2C[4];
};
typedef struct {
    u8 pad0[0x24];
    s32 progress_flag;
    u8 pad28[0x40 - 0x28];
    s32 linked_moby;
    u8 pad44[0x48 - 0x44];
    s32 w48;
    s32 w4C;
    s32 w50;
    u8 pad54[0x6C - 0x54];
    s32 teleport_cuboid;
    u8 pad70[0xB0 - 0x70];
    u8 bB0;
    u8 bB1;
    u8 padB2[2];
    s32 wB4;
    u8 padB8[0xE4 - 0xB8];
    s32 wE4;
    u8 padE8[0x138 - 0xE8];
    Node_003D0530 *w138;
    u8 pad13C[0x180 - 0x13C];
    Node_003D0530 nodes[160];
} V_003D0530;

extern Vt_003D0530 *func_L01_0043B548(s32, s32);
extern void func_003C2880(void *);
extern void func_0038CB78(void *, s32, s32);
extern void func_0038D308(void *, void *);
extern s32 func_L01_0041A4F0(void);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 D_001D545C;
extern u8 D_001BBC40[][16];
extern u8 D_0014275B[];
extern f32 D_L01_001DAA38;
extern f32 D_L01_002F16F0[];

/* First update of the object: asks class 0x19E1 whether its position counts (stored at +0xB0),
   removes itself and returns 0 if its progress flag is already set, links 160 nodes into a free
   list, scales a value by a per-level factor in challenge mode, and enters state 1. Returns 1. */
s32 func_L01_003D0530(u8 *moby, V_003D0530 *pvars) {
    Vt_003D0530 *iface;
    Node_003D0530 *node_pool;
    s32 level;

    iface = func_L01_0043B548(0x19E1, 0x6C);
    if (iface != 0 && iface->f50(moby + 0x10) != 0) {
        pvars->bB0 = 1;
    } else {
        pvars->bB0 = 0;
    }
    pvars->bB1 = 0;
    if (pvars->progress_flag != -1 && (D_001BBC40[D_001D545C][pvars->progress_flag] & 0x80) && pvars->bB0 == 0 && pvars->linked_moby == -1) {
        func_003C2880(moby);
        return 0;
    }
    if (pvars->teleport_cuboid == -1) {
        moby[0x30] = 0x40;
    } else {
        moby[0x30] = 0xFF;
    }
    do {
        Node_003D0530 *node;
        s32 i;

        node_pool = pvars->nodes;
        func_0038CB78(node_pool, 0, 0x1E00);
        node = node_pool;
        for (i = 0; i < 159; i++) {
            node->next = node + 1;
            node++;
        }
    } while (0);
    pvars->w138 = node_pool;
    if (pvars->wE4 < 0) {
        pvars->wE4 = 0;
    }
    func_0038D308(moby + 0xC0, moby + 0xF0);
    pvars->w50 = 0;
    pvars->wB4 = 0;
    pvars->w4C = -1;
    if (func_L01_0041A4F0()) {
        level = D_001D545C;
        pvars->w48 = (s32)((f32)pvars->w48 * (level == 7 && D_0014275B[0] ? D_L01_001DAA38 : D_L01_002F16F0[level]));
    }
    func_L01_004450F0(moby, 1, -1);
    return 1;
}
/* localdecomp:end func_L01_003D0530 */

/* localdecomp:start func_L01_003D06E0 */
extern M_3C9E88 *D_L01_001E001C;



extern s32 D_L01_001E0058;
extern u16 *D_L01_0021DE20[];
extern Vt3CEDD0 *func_L01_0043B568(s32, s32, s32);
/* Calls class 7032's interface function on each live member of the object's moby group, first
   taking the group number from the linked moby if there is one (and skipping members whose own
   class interface returns nonzero). Returns 0 if the linked moby is not ready, else 1. */
s32 func_L01_003D06E0(s32 self, Obj3CEDD0 *pvars) {
    u8 *linked;
    u8 *p;
    u16 *member;
    Moby3CEDD0 *member_moby;
    Vt3CEDD0 *iface;

    if (pvars->linked_moby != -1) {
        linked = (*(u8 * *)&D_L01_001E001C) + (pvars->linked_moby << 8);
        if (*(u16 *)(linked + 52) & 2) {
            return 0;
        }
        p = *(u8 **)(*(u8 **)(linked + 104) + 284);
        if (p == 0) {
            return 0;
        }
        pvars->group = p[33];
    }
    for (member = D_L01_0021DE20[pvars->group];
         (pvars->group & 0xFF) != 255 && pvars->group <= D_L01_001E0058 && member != 0
         && (((s16 *)member)[-1] >= 0 || member == D_L01_0021DE20[pvars->group]);
         member++) {
        member_moby = (Moby3CEDD0 *)((*(u8 * *)&D_L01_001E001C) + ((*member & 0x7FFF) << 8));
        if (member_moby == 0) {
            break;
        }
        if (member_moby->state == 254) {
            continue;
        }
        if (member_moby->state == 253) {
            continue;
        }
        if (pvars->linked_moby != -1) {
            iface = func_L01_0043B568(member_moby->o_class, 1, 28);
            if (iface == 0) {
                continue;
            }
            if (iface->f8(member_moby) != 0) {
                continue;
            }
        }
        iface = func_L01_0043B568(7032, 0, 16);
        iface->f0(member_moby);
    }
    return 1;
}
/* localdecomp:end func_L01_003D06E0 */

/* localdecomp:start func_L01_003D0850 */
__asm__(".extern D_L01_001DF2C0, 4");
__asm__(".extern D_L01_001DF2C8, 8");
extern s32 D_L01_001E0058;
extern u16 *D_L01_0021DE20[];
extern f32 D_L01_001DF2C0;
extern f32 D_L01_001DF2C8[2];

/* Calls class 7032's second interface function on each live member of the object's moby group
   with the object's yaw, a per-slot value from D_L01_001DF2C8 and the object's axis origin plus
   an offset. Clears each slot's word at +0xBC. */
void func_L01_003D0850(Self_003D0850 *self, Obj_003D0850 *pvars) {
    u16 *member;
    Moby_003D0850 *member_moby;
    Vt_003D0850 *iface;
    s32 slot;

    slot = 0;
    for (member = D_L01_0021DE20[pvars->group];
         (pvars->group & 0xFF) != 255 && pvars->group <= D_L01_001E0058 && member != 0
         && (((s16 *)member)[-1] >= 0 || member == D_L01_0021DE20[pvars->group]);
         member++) {
        member_moby = (Moby_003D0850 *)((*(u8 **)&D_L01_001E001C) + ((*member & 0x7FFF) << 8));
        if (member_moby == 0) {
            break;
        }
        pvars->xBC[slot] = 0;
        if (member_moby->state == 254) {
            slot++;
            continue;
        }
        if (member_moby->state == 253) {
            slot++;
            continue;
        }
        if (pvars->linked_moby != -1) {
            iface = ((Vt_003D0850 * (*)(s32, s32, s32))func_L01_0043B568)(member_moby->o_class, 1, 28);
            if (iface == 0) {
                continue;
            }
            if (iface->f8(member_moby) != 0) {
                continue;
            }
        }
        iface = ((Vt_003D0850 * (*)(s32, s32, s32))func_L01_0043B568)(7032, 0, 16);
        iface->f4(member_moby, self->yaw, D_L01_001DF2C8[slot], pvars->axis_origin + D_L01_001DF2C0);
        slot++;
    }
}
/* localdecomp:end func_L01_003D0850 */

/* localdecomp:start func_L01_003D09D0 */
extern Vt3CEDD0 *func_L01_0043B568(s32, s32, s32);
extern M_3C9E88 *D_L01_001E001C;


extern s32 D_L01_001E0058;
extern u16 *D_L01_0021DE20[];

/* Places the live members of the object's moby group on the numbered slots of the linked moby:
   class 6877's interface gives each slot's position and yaw. */
void func_L01_003D09D0(s32 self, S_3CF0C0p *pvars) {
    S_3CF0C0o *linked;
    S_3CF0C0o *member_moby;
    S_3CF0C0f *slot_iface;
    S_3CF0C0f *iface;
    u16 *member;
    s32 slot;
    s128 slot_pos;
    f32 slot_yaw;

    if (pvars->group == -1 || pvars->slot_moby == -1) {
        return;
    }
    linked = &(*(S_3CF0C0o * *)&D_L01_001E001C)[pvars->slot_moby];
    slot_iface = ((S_3CF0C0f * (*)(s32, s32, s32))func_L01_0043B568)(6877, 0, 104);
    slot = 0;
    for (member = D_L01_0021DE20[pvars->group];
         (pvars->group & 0xFF) != 255 && pvars->group <= D_L01_001E0058 && member != 0
         && (((s16 *)member)[-1] >= 0 || member == D_L01_0021DE20[pvars->group]);
         member++) {
        member_moby = &(*(S_3CF0C0o * *)&D_L01_001E001C)[*member & 0x7FFF];
        if (member_moby == 0) {
            break;
        }
        if (member_moby->state == 254) {
            continue;
        }
        if (member_moby->state == 253) {
            continue;
        }
        if (pvars->linked_moby != -1) {
            iface = ((S_3CF0C0f * (*)(s32, s32, s32))func_L01_0043B568)(member_moby->o_class, 1, 28);
            if (iface == 0) {
                continue;
            }
            if (iface->x8(member_moby) != 0) {
                continue;
            }
        }
        slot_iface->x14(linked, slot, &slot_pos, &slot_yaw);
        slot++;
        member_moby->pos = slot_pos;
        member_moby->yaw = slot_yaw;
    }
    pvars->xEC = 0;
    pvars->xE8 = 5;
}
/* localdecomp:end func_L01_003D09D0 */

/* localdecomp:start func_L01_003D0B70 */
extern void func_L01_003D22A8(s32);
extern s32 func_L01_00513EF0(void);
extern void func_L01_003F5AC0(s32, s32);
extern u8 *D_L01_001E2A90[];

/* Calls func_L01_003D22A8, then, unless hero_camera_allowed returns nonzero or the camera's word
   at +0x86 is set, resets the follow camera and records in the pvars (+0xB1) that it has done
   so. */
void func_L01_003D0B70(s32 self, u8 *pvars) {
    func_L01_003D22A8(self);
    if (func_L01_00513EF0()) return;
    if (*(s16 *)(D_L01_001E2A90[0] + 134)) return;
    func_L01_003F5AC0(0, 1);
    pvars[177] = 1;
}
/* localdecomp:end func_L01_003D0B70 */

/* localdecomp:start func_L01_003D0BD0 */
extern void func_L01_003D22A8_003D0BD0(s32);
extern s32 func_L01_00513EF0_003D0BD0(void);
extern u8 *D_L01_001E2A90_003D0BD0[];
extern void func_L01_003D0B70_003D0BD0(s32 a0, u8 *a1);
extern void func_L01_003E8F90_003D0BD0(s32, s32);
extern void func_L01_003E8BD0_003D0BD0(s32, s32, f32, f32);
extern void func_L01_003E8C28_003D0BD0(s32, f32, f32);
extern void func_L01_003E8C70_003D0BD0(s32, s32, f32, f32);
extern void func_L01_003E8E70_003D0BD0(s32);
extern void func_L01_003E9250_003D0BD0(s32, void *, f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
__asm__(".extern D_L01_001DF270_003D0BD0, 4");
__asm__(".extern D_L01_001DF274_003D0BD0, 4");
__asm__(".extern D_L01_001DF278_003D0BD0, 4");
__asm__(".extern D_L01_001DF27C_003D0BD0, 4");
__asm__(".extern D_L01_001DF280_003D0BD0, 4");
__asm__(".extern D_L01_001DF284_003D0BD0, 4");
extern f32 D_L01_001DF270_003D0BD0;
extern f32 D_L01_001DF274_003D0BD0;
extern f32 D_L01_001DF278_003D0BD0;
extern f32 D_L01_001DF27C_003D0BD0;
extern f32 D_L01_001DF280_003D0BD0;
extern f32 D_L01_001DF284_003D0BD0;

/* Steers the camera to face the object's yaw plus off (radians), horizontally. */
static inline void func_L01_003D0BD0_aim(u8 *self, f32 yaw_offset) {
    f32 direction[3];
    f32 yaw = func_0038DAB8(*(f32 *)(self + 0xF8), yaw_offset);
    direction[0] = func_0038D098(yaw);
    direction[1] = func_0038D0B0(yaw);
    direction[2] = 0.0f;
    func_L01_003E9250_003D0BD0(0, direction, 0.2617994f, direction[2]);
}

/* Per-frame camera control while the object is in use: resets the follow camera once, locks the
   camera stick, sets distance and height targets and steers the view. The heading depends on the
   object's state: offset from its yaw in state 3 and states 6 to 8, otherwise along its matrix's
   first row. Does nothing under the same conditions as func_L01_003D0B70. */
void func_L01_003D0BD0(u8 *self, u8 *pvars) {

    func_L01_003D22A8_003D0BD0((s32)self);
    if (func_L01_00513EF0_003D0BD0()) return;
    if (*(s16 *)(D_L01_001E2A90_003D0BD0[0] + 134)) return;
    if (!pvars[0xB1]) func_L01_003D0B70_003D0BD0((s32)self, pvars);
    func_L01_003E8F90_003D0BD0(0, -1);
    func_L01_003E8BD0_003D0BD0(0, 0, D_L01_001DF270_003D0BD0, 0.003f);
    func_L01_003E8C28_003D0BD0(0, D_L01_001DF274_003D0BD0, 0.003f);
    func_L01_003E8C70_003D0BD0(0, 0, D_L01_001DF278_003D0BD0, 0.005f);
    func_L01_003E8E70_003D0BD0(0);
    if (self[0x20] == 3) {
        func_L01_003D0BD0_aim(self, D_L01_001DF27C_003D0BD0);
    } else if ((u8)(self[0x20] - 6) < 3) {
        func_L01_003E8BD0_003D0BD0(0, 0, D_L01_001DF280_003D0BD0, 0.003f);
        func_L01_003D0BD0_aim(self, D_L01_001DF284_003D0BD0);
    } else {
        func_L01_003E9250_003D0BD0(0, self + 0xC0, 0.15707964f, 0.0f);
    }
}
/* localdecomp:end func_L01_003D0BD0 */
