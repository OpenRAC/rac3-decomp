/* NTSC-U counterpart of func_L01_003727B8 (src/levels/shared/L01_0036B670.c). */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad_0[0x80];
    f32 x;                     /* 0x80: position */
    f32 y;                     /* 0x84 */
    u8 pad_88[0x1210 - 0x88];
    s32 fire_button;           /* 0x1210: the button the item fires on */
    u8 pad_1214[0x25C0 - 0x1214];
    u8 *camera;                /* 0x25C0 */
    s32 state;                 /* 0x25C4: the hero's state (0x1D aiming) */
    u8 pad_25C8[0x25ED - 0x25C8];
    u8 no_firing;              /* 0x25ED: guns refuse to fire while set */
    u8 pad_25EE[0x2874 - 0x25EE];
    s16 mode;                  /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 aiming_fire_wait;      /* 0x28BC: 40 outside state 29 */
} Hero_3727B8;

/* localdecomp:start func_L01_003717A8 */
typedef struct {
    u8 pad_0[0x20];
    s32 timer;                 /* 0x20: frames to the next phase */
    s32 w24;                   /* 0x24 */
    s32 w28;                   /* 0x28: 1 once the glove is ready */
} GloveVars_3727B8;
typedef struct {
    u8 pad_0[0x20];
    u8 phase;                  /* 0x20: 0 start, 1 ready, 2 throwing, 3 wait */
    u8 pad_21[0x31 - 0x21];
    u8 level_flag;             /* 0x31 */
    u8 pad_32[0x68 - 0x32];
    GloveVars_3727B8 *vars;    /* 0x68 */
    u8 pad_6C[0x7C - 0x6C];
    s16 bangles;               /* 0x7C: the glove's bangles by level */
} Glove_3727B8;
typedef struct { u8 pad[0x5C]; u8 *p5C; } T_221098;

extern Hero_3727B8 D_001A4BE0;
extern u8 *D_001D52FC;
extern u8 D_00142627[];
typedef struct { u8 pad_0; u8 kind; u8 pad_2[0xEE]; } Row_3727B8;
extern Row_3727B8 D_L01_002C5640[];
extern f32 D_L01_001E2900[];
extern T_221098 D_L01_00221118;
extern f32 D_L01_002F4DBC[];

extern void func_L01_004C3888(void *out, void *in, s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 func_00388398(s32 *);
extern f32 func_00388770(void *);
extern void func_00388830(void *dst, void *src, f32 s);
extern s32 func_L01_0037B618_003717A8(void);
extern s32 func_L01_0050D8F8(s32, s32);
extern void func_0039FE80(s32, s32, void *);
extern void func_L01_004E6A08(s32);
extern void func_L01_00376960(f32, void *, void *, void *);
extern void func_L01_004E6CB0(void);
extern s32 func_L01_004C3E68(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern f32 func_00388A28(f32, f32);
extern f32 func_L01_00440918(f32, f32);
extern f32 func_0037E250(f32, f32);
extern f32 func_00389380(f32 a, f32 b);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern s32 func_0037E208(s32, s32);
extern u8 *func_L01_0046DCB8(void *a, void *b, s32 life, s32 colour, s32 c, s32 d, s32 e, f32 g, f32 h, f32 i, s32 f);
extern void func_L01_00371CB8(u8 *moby);
extern void func_L01_004026A0(void *, u8 *);

/* holo_glove_update: the Holo Shield Glove's update: phase 2 to throw, 1 for no ammo, 3 with none
   left; each frame it also puffs sparks round the hand */
void func_L01_003717A8(Glove_3727B8 *glove)
{
    GloveVars_3727B8 *vars = glove->vars;
    f32 v[20];
    f32 *pos;
    s32 can_throw;
    u8 kind;
    Row_3727B8 *row;
    s32 i;
    s32 life;
    f32 yaw;
    f32 speed;

    func_003BDA38((s32)glove, 0, &v[0]);
    pos = &v[4];
    speed = 5.0f;
    if (D_001A4BE0.state == 0x1D)
        speed = 8.0f;
    func_L01_004C3888(pos, &v[0], 0, 0, 1.5f, speed, 0.25f, 0.00305555575f);
    if (glove->level_flag)
        D_L01_002F4DBC[0] = 0.10000000149011612f;
    can_throw = 1;
    if (D_001A4BE0.state == 0x1D) {
        if (func_00388398(&D_001A4BE0.aiming_fire_wait) == 0)
            can_throw = 0;
    } else {
        D_001A4BE0.aiming_fire_wait = 40;
    }
    row = D_L01_002C5640 + D_00142627[0];
    kind = row->kind;
    if (kind == 3)
        glove->bangles = 7;
    if (kind == 2)
        glove->bangles = 3;
    else if (kind == 1)
        glove->bangles = kind;
    switch (glove->phase) {
    case 0:
        glove->phase = 1;
        vars->w28 = 1;
        vars->w24 = 0;
    case 1:
        if ((*(s32 *)(D_001D52FC + 0x1A4) & D_001A4BE0.fire_button) ||
            ((*(s32 *)(D_001D52FC + 0x1A4) & 8) && D_001A4BE0.state == 0x1D)) {
            if (D_001A4BE0.no_firing == 0 && can_throw) {
                if (func_L01_0037B618_003717A8() || vars->w28 == 0) {
                    func_0039FE80(3, 0, glove);
                } else if (func_L01_0050D8F8(-1, 1)) {
                    func_0039FE80(2, 0, glove);
                    func_L01_004E6A08(-1);
                    glove->phase = 2;
                    vars->timer = 20;
                } else {
                    func_0039FE80(1, 0, glove);
                }
            }
        }
        break;
    case 2:
        if (func_00388398(&vars->timer)) {
            if (func_00388770(pos) > 0.333333343f)
                func_00388830(pos, pos, 0.333333343f);
            func_L01_00376960(1.0f, glove, &v[0], pos);
            func_L01_004E6CB0();
            glove->phase = 3;
            vars->timer = 60;
        }
        break;
    case 3:
        if (func_00388398(&vars->timer))
            glove->phase = 1;
        break;
    }
    if (glove->phase == 3)
        return;
    if (func_L01_0037B618_003717A8())
        return;
    vars->w24 = func_L01_004C3E68(0.00305555575f, &v[0], pos, vars, (u8 *)vars + 0x10, 0, 0, 0);
    func_003BDA38((s32)glove, 1, &v[8]);
    for (i = 3; i >= 0; i--) {
        yaw = func_00388A28(D_001A4BE0.x - D_L01_001E2900[0x50], D_001A4BE0.y - D_L01_001E2900[0x51]);
        func_L01_00440918(1.0f, 2.0f);
        v[12] = v[8] + func_0037E250(-0.15f, 0.15f);
        v[13] = v[9] + func_0037E250(-0.15f, 0.15f);
        v[14] = v[10] + func_0037E250(-0.15f, 0.15f);
        yaw = func_00389380(yaw, func_L01_00440918(0.0f, -6.2831854820251465f));
        v[16] = func_00388960(yaw) * 0.0125000011f;
        v[17] = func_00388978(yaw) * 0.0125000011f;
        v[18] = 0.0f;
        life = func_0037E208(10, 30);
        {
            u8 *spark = func_L01_0046DCB8(&v[12], &v[16], life, 0x804020, func_0037E208(-2, -4), 0x7F, 0,
                                         46200.0f, 16800.0f, 0.000555555569f, 0);
            if (spark)
                spark[2] = D_L01_00221118.p5C[0];
        }
    }
    func_L01_004026A0(func_L01_00371CB8, (u8 *)glove);
}
/* localdecomp:end func_L01_003717A8 */
