#include "common.h"
#include "vu0.h"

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
    u8 velocity[0xC4 - 0xB0];
    M_3CC220 *owner;
    u8 padC8[0xD4 - 0xC8];
    f32 damage;
} V_3CC220;
struct M_3CC220 {
    u8 pad0[0x10];
    u8 pos[0x10];
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 mode_flags;
    u8 pad36[0x68 - 0x36];
    V_3CC220 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 o_class;
};
typedef struct {
    u8 pad0[0x18];
    u8 b18;
    u8 b19;
    u16 attacker_class;
    u8 pad1C[0x30 - 0x1C];
} L_3CC220;
typedef struct {
    u8 pad0[0x18];
    M_3CC220 *hit_moby;
} G_3CC220;
typedef struct {
    u8 pad0[44];
    s32 w2C;
    u8 pad1[64 - 48];
    s32 w40;
} Obj3CEDD0;
typedef struct {
    u8 pad0[32];
    u8 b20;
    u8 pad1[170 - 33];
    s16 hAA;
} Moby3CEDD0;
typedef struct {
    void (*f0)(Moby3CEDD0 *);
    s32 pad;
    s32 (*f8)(Moby3CEDD0 *);
} Vt3CEDD0;
typedef int s128 __attribute__((mode(TI)));
typedef struct S_3CF0C0o {
    u8 pad0[0x10];
    s128 x10;
    u8 x20;
    u8 pad21[0xAA - 0x21];
    s16 xAA;
    u8 padac[0xF8 - 0xAC];
    f32 xF8;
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
    s32 x28;
    s32 x2C;
    u8 pad30[0x10];
    s32 x40;
    u8 pad44[0xE8 - 0x44];
    s32 xE8;
    s32 xEC;
} S_3CF0C0p;

typedef struct {
    u8 pad0[0xF8];
    f32 xF8;
} Self_003D0850;
typedef struct {
    u8 pad0[0x2C];
    s32 w2C;
    u8 pad30[0x40 - 0x30];
    s32 w40;
    u8 pad44[0xBC - 0x44];
    s32 xBC[4];
    u8 padCC[0x130 - 0xCC];
    f32 x130;
} Obj_003D0850;
typedef struct {
    u8 pad0[32];
    u8 b20;
    u8 pad1[170 - 33];
    s16 hAA;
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

/* localdecomp:start func_L01_003CCB58 */
typedef int Q_3CCB58 __attribute__((mode(TI)));
extern void func_L01_003CCED8_003CCB58(M_3CC220 *, void *);
extern int func_0038CAD0(void *);
extern void func_003C2880(s32);
extern void func_L01_003CD068_003CCB58(u8 *);
extern void func_L01_00404A10_003CCB58(void *, void *);

/* Update of the projectile spawned by func_L01_003CCC20: each frame adds the velocity to its
   position and tests the move for a hit, and removes it once its frame timer has run out. While
   it is alive it queues its draw callback. */
void func_L01_003CCB58(M_3CC220 *moby) {
    u8 *velocity = (u8 *)moby->vars;
    Q_3CCB58 old_pos;
    switch (moby->state) {
    case 0:
        moby->state = 1;
    case 1: {
        u8 *pos = moby->pos;
        old_pos = *(Q_3CCB58 *)pos;
        vec_add_ba(pos, velocity, pos);
        func_L01_003CCED8_003CCB58(moby, &old_pos);
        if (func_0038CAD0(velocity + 0x10)) {
            moby->state = 2;
        }
        break;
    }
    case 2:
        func_003C2880((s32)moby);
        return;
    }
    func_L01_00404A10_003CCB58(func_L01_003CD068_003CCB58, moby);
}
/* localdecomp:end func_L01_003CCB58 */

/* localdecomp:start func_L01_003CCC20 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CCC20;
typedef struct { V4_3CCC20 dir; s32 frames_left; s32 scroll_phase; s32 distance_travelled; f32 damage; void *owner; s32 full_push; } D_3CCC20;
typedef struct {
    u8 pad0[0x10]; V4_3CCC20 pos; u8 x20; u8 pad21[0xF]; u8 x30; u8 pad31; s16 x32; u8 pad34[0x34];
    D_3CCC20 *x68; u8 pad6C[0x54]; V4_3CCC20 xC0; V4_3CCC20 xD0; V4_3CCC20 xE0;
} M_3CCC20;
__asm__(".extern D_L01_001DEF90, 4");
__asm__(".extern D_L01_001DEF94, 4");
__asm__(".extern D_L01_001DEF98, 4");
__asm__(".extern D_L01_001DEF9C, 4");
__asm__(".extern D_L01_001DEFA0, 4");
__asm__(".extern D_L01_001DEFC0, 4");
__asm__(".extern D_L01_001DEFE0, 4");
__asm__(".extern D_L01_001DF000, 4");
extern f32 D_L01_001DEF90;
extern f32 D_L01_001DEF94;
extern f32 D_L01_001DEF98;
extern f32 D_L01_001DEF9C;
extern s32 D_L01_001DEFA0;
extern s32 D_L01_001DEFA4;
extern f32 D_L01_001DEFC0;
extern f32 D_L01_001DEFE0;
extern s32 D_L01_001DF000;
extern u8 D_L01_001D66B0[8];
extern void func_003C5180(void *, void *, s32);
extern u8 *func_003C24B0(s32, s32);
extern void func_0038CF68(f32 *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_00382580(void *, f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_00474078(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_00470C78(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                             void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);

/* Spawns a projectile (moby class 0x1B33) at pos with velocity dir, oriented along it with the
   level's up, and throws ten ray particles and seven sparkle and burst particles at the muzzle.
   damage is what a hit deals, full_push keeps the push on the target at full strength (halved
   when 0). Returns the moby, or 0 if none could be spawned. */
M_3CCC20 *func_L01_003CCC20(void *owner, u8 *pos, V4_3CCC20 *dir, f32 damage, s32 full_push) {
    V4_3CCC20 up;
    V4_3CCC20 forward;
    V4_3CCC20 spark_velocity;
    M_3CCC20 *shot;
    D_3CCC20 *pvars;
    s32 i;

    func_003C5180(pos, &up, 1);
    shot = (M_3CCC20 *)func_003C24B0(0x1B33, 0x80);
    if (shot != 0) {
        pvars = shot->x68;
        pvars->frames_left = 0x43;
        shot->x30 = 0xFF;
        shot->x32 = 0xFF;
        shot->x20 = 0;
        shot->pos = *(V4_3CCC20 *)pos;
        pvars->dir = *dir;
        pvars->damage = damage;
        pvars->distance_travelled = 0;
        pvars->scroll_phase = 0;
        func_0038CF68((f32 *)&forward, dir, 1.0f);
        shot->xC0 = forward;
        func_0038CE90(&shot->xD0, &shot->xC0, &up);
        func_0038CF68((f32 *)&shot->xD0, &shot->xD0, 1.0f);
        func_0038CE90(&shot->xE0, &shot->xD0, &shot->xC0);
        shot->xC0.w = shot->xD0.w = shot->xE0.w = 0.0f;
        pvars->owner = owner;
        pvars->full_push = full_push;
        for (i = 0; i < 10; i++) {
            func_00382580(&spark_velocity, 0.100000009f, 0.200000018f);
            func_L01_00474078(pos, &spark_velocity, (func_00382498(10, 0x19) * 5 + 2) / 6, D_L01_001DEF90, D_L01_001DEF94,
                              D_L01_001DEF98, D_L01_001DEF9C, D_L01_001DEFA0, D_L01_001DEFA4, 0, 0);
        }
        for (i = 0; i < 4; i++)
            func_L01_0046B458(pos, 0xC, (&D_L01_001DEFC0)[i], (&D_L01_001DEFE0)[i], (&D_L01_001DEFA0)[i],
                              2, 1, D_L01_001D66B0, 0.0f, 1);
        for (; i < 7; i++)
            func_L01_00470C78(pos, 0x11, (&D_L01_001DEFC0)[i], (&D_L01_001DEFE0)[i], (&D_L01_001DEFA0)[i], 2, 2,
                              D_L01_001D66B0, 0, (&D_L01_001DF000)[i - 4], 6, 1);
    }
    return shot;
}
/* localdecomp:end func_L01_003CCC20 */

/* localdecomp:start func_L01_003CCED8 */
__asm__(".extern D_L01_001DF00C_003CCED8, 4");
__asm__(".extern D_L01_001DF010_003CCED8, 4");
extern f32 D_L01_001DF00C_003CCED8;
extern f32 D_L01_001DF010_003CCED8;
typedef struct {
    u8 pad0[0x1C];
    f32 damage;
    M_3CC220 *owner;
    s32 full_push;
} V_3CCED8_003CCED8;
extern M_3CC220 *D_L01_001EAA18_003CCED8[];
extern G_3CC220 D_L01_001EAA00_003CCED8;
extern void func_L01_004CB320_003CCED8(void);
extern void func_L01_004CB358_003CCED8(void);
extern int func_L01_003FA5F0_003CCED8(void *, void *, int, M_3CC220 *, int);
extern void func_L01_0040E620_003CCED8(f32 *, V_3CCED8_003CCED8 *, f32);
extern void func_L01_00446A70_003CCED8(M_3CC220 *, M_3CC220 *, int, void *, f32 *, f32);
extern void func_L01_003CD248_003CCED8(void *, int, int, int, M_3CC220 *);

/* Tests the projectile's move from old_pos for a hit. A hit moby that is not the owner and has
   mode flag 0x4000 gets damage queued with a push along the velocity, and an impact effect
   plays; a hit on no moby plays a larger one. Any hit ends the projectile (state 2); a moby of
   class 6253 that was hit is also put into state 4. */
void func_L01_003CCED8(M_3CC220 *moby, void *old_pos) {
    f32 push[4];
    void *pos = moby->pos;
    V_3CCED8_003CCED8 *pvars = (V_3CCED8_003CCED8 *)moby->vars;
    M_3CC220 *other;
    int hit;
    f32 push_length;

    func_L01_004CB320_003CCED8();
    hit = func_L01_003FA5F0_003CCED8(old_pos, pos, 0, moby, 0);
    if (hit != 0) {
        other = D_L01_001EAA18_003CCED8[0];
        if (other != 0 && other->o_class == 6253 && other->state != 2 && other->state != 5) {
            other->state = 4;
        }
    }
    func_L01_004CB358_003CCED8();
    if (hit == 0) {
        return;
    }
    if (D_L01_001EAA00_003CCED8.hit_moby != 0) {
        if (D_L01_001EAA00_003CCED8.hit_moby != pvars->owner && (D_L01_001EAA00_003CCED8.hit_moby->mode_flags & 0x4000)) {
            push_length = D_L01_001DF00C_003CCED8;
            if (pvars->full_push == 0) {
                push_length *= 0.5f;
            }
            func_L01_0040E620_003CCED8(push, pvars, push_length);
            push[2] = D_L01_001DF010_003CCED8;
            push[3] = 5627.9248046875f;
            func_L01_00446A70_003CCED8(D_L01_001EAA00_003CCED8.hit_moby, moby, 0x10001, moby->pos, push, pvars->damage);
            func_L01_003CD248_003CCED8(moby->pos, 10, 2, 1, moby);
        }
        if (D_L01_001EAA00_003CCED8.hit_moby != 0) {
            moby->state = 2;
            return;
        }
    }
    func_L01_003CD248_003CCED8(moby->pos, 15, 5, 0, moby);
    moby->state = 2;
}
/* localdecomp:end func_L01_003CCED8 */

/* localdecomp:start func_L01_003CD068 */
typedef int u128_t_3CD068 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CD068;
__asm__(".extern D_L01_001DF028, 4");
__asm__(".extern D_L01_001DF018, 4");
__asm__(".extern D_L01_001DF058, 4");
__asm__(".extern D_L01_001DF068, 4");
__asm__(".extern D_L01_001DF038, 4");
__asm__(".extern D_L01_001DF048, 4");
extern u32 D_L01_001DF028;
extern u32 D_L01_001DF02C;
extern u32 D_L01_001DF030;
extern f32 D_L01_001DF018;
extern f32 D_L01_001DF01C;
extern f32 D_L01_001DF020;
extern u32 D_L01_001DF058;
extern u32 D_L01_001DF05C;
extern u32 D_L01_001DF060;
extern s32 D_L01_001DF068;
extern s32 D_L01_001DF06C;
extern s32 D_L01_001DF070;
extern f32 D_L01_001DF038;
extern f32 D_L01_001DF03C;
extern f32 D_L01_001DF040;
extern f32 D_L01_001DF048;
typedef struct { f32 a; f32 b; } P_3CD068;
__asm__(".extern D_L01_001DF04C, 16");
extern P_3CD068 D_L01_001DF04C;
extern f32 func_0038CEA8(void *);
extern f32 func_00382538(void);
extern void func_003D9508(u8 *, s32, s32, s32, f32, f32, f32);
extern void func_L01_0040A4A0(void *, void *, s32, u32, s32, s32, f32, f32, f32);

/* Draw callback of the projectile: scrolls its texture phase and draws three camera-facing quads
   at its position, and once it has travelled more than 1 unit also three quads on the moby's
   axes. */
void func_L01_003CD068(u8 *moby) {
    u8 *pvars;
    V4_3CD068 offset;

    *(u128_t_3CD068 *)&offset = 0;
    pvars = *(u8 **)(moby + 0x68);
    offset.w = 1.0f;
    *(f32 *)(pvars + 0x14) = *(f32 *)(pvars + 0x14) - 0.1f;
    if (*(f32 *)(pvars + 0x14) <= -8.0f)
        *(f32 *)(pvars + 0x14) = *(f32 *)(pvars + 0x14) + 8.0f;
    *(f32 *)(pvars + 0x18) = *(f32 *)(pvars + 0x18) + func_0038CEA8(pvars);
    func_003D9508(moby + 0x10, 0x31, D_L01_001DF028, 1, D_L01_001DF018, 0.0f, func_00382538());
    func_003D9508(moby + 0x10, 0x31, D_L01_001DF02C, 0, D_L01_001DF01C, 0.0f, func_00382538());
    func_003D9508(moby + 0x10, 0x2F, D_L01_001DF030, 1, D_L01_001DF020, 0.0f, func_00382538());
    if (1.0f < *(f32 *)(pvars + 0x18)) {
        func_L01_0040A4A0(moby, &offset, 1, D_L01_001DF058, D_L01_001DF068, 0x17, D_L01_001DF038, D_L01_001DF048, *(f32 *)(pvars + 0x14));
        func_L01_0040A4A0(moby, &offset, 1, D_L01_001DF05C, D_L01_001DF06C, 0x17, D_L01_001DF03C, D_L01_001DF04C.a, *(f32 *)(pvars + 0x14));
        func_L01_0040A4A0(moby, &offset, 1, D_L01_001DF060, D_L01_001DF070, 0x17, D_L01_001DF040, D_L01_001DF04C.b, *(f32 *)(pvars + 0x14));
    }
}
/* localdecomp:end func_L01_003CD068 */

/* localdecomp:start func_L01_003CD248 */
typedef int u128_t_3C41F0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C41F0;
__asm__(".extern D_L01_001DF078, 4");
__asm__(".extern D_L01_001DF080, 4");
__asm__(".extern D_L01_001DF084, 4");
__asm__(".extern D_L01_001DF088, 4");
__asm__(".extern D_L01_001DF08C, 4");
__asm__(".extern D_L01_001DF090, 4");
__asm__(".extern D_L01_001DF094, 4");
__asm__(".extern D_L01_001DF098, 4");
extern s32 D_L01_001DF078;
extern s32 D_L01_001DF07C;
extern f32 D_L01_001DF080;
extern f32 D_L01_001DF084;
extern f32 D_L01_001DF088;
extern f32 D_L01_001DF08C;
extern f32 D_L01_001DF090;
extern f32 D_L01_001DF094;
extern f32 D_L01_001DF098;
extern V4_3C41F0 D_L01_001E29C0;
extern V4_3C41F0 D_001A4EC0;
extern u8 *D_L01_00221098[];
extern f32 func_L01_00443A18(f32, f32);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038D890(void *, f32, void *, void *);
extern void func_0038CF68(f32 *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern u8 *func_L01_004708C8(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);

/* Impact effect at a point: spark_count sparkle particles thrown towards D_L01_001E29C0
   (probably the camera), smoke_count puffs of dark smoke and two glows. short_glow gives the
   glows a shorter random life (8 to 17 instead of 21 to 50). Moves the point towards
   D_L01_001E29C0 as it places the glows; the moby argument is unused. */
void func_L01_003CD248(void *point, s32 smoke_count, s32 spark_count, s32 short_glow, u8 *moby) {
    V4_3C41F0 *pos = point;
    V4_3C41F0 up_axis;
    V4_3C41F0 velocity;
    V4_3C41F0 to_camera;
    V4_3C41F0 a;
    V4_3C41F0 c;
    V4_3C41F0 glow_pos;
    s32 spin;
    s32 k;
    s32 i, j;
    s32 one;
    s32 life;
    f32 size;
    f32 yaw;
    f32 pitch;
    u8 *smoke;
    u8 *smoke_data;
    u8 *glow;

    *(u128_t_3C41F0 *)&up_axis = 0;
    up_axis.z = 1.0f;
    up_axis.w = 1.0f;
    vec_sub_ab(&to_camera, &D_L01_001E29C0, pos);
    for (i = 0; i < spark_count; i++) {
        {
            a = *pos;
            a.x += func_L01_00443A18(0.0f, 0.05f);
            a.y += func_L01_00443A18(0.0f, 0.05f);
            a.z += func_L01_00443A18(0.0f, 0.05f);
            spin = func_00382468(2);
            if (spin == 0)
                spin--;
            func_0038D890(&velocity, func_003824E0(-1.0471976f, 1.0471976f), &to_camera, &up_axis);
            func_0038CF68((f32 *)&velocity, &velocity, func_003824E0(D_L01_001DF080, D_L01_001DF084) * 0.020000001f);
            velocity.z = func_003824E0(D_L01_001DF088, D_L01_001DF08C) * 0.020000001f;
            func_L01_0046B458((u8 *)&a, 0x32, func_003824E0(D_L01_001DF094, D_L01_001DF098), D_L01_001DF098,
                              D_L01_001DF078, 0, spin, &velocity, D_L01_001DF090 * 1.44f, 0);
        }
    }
    for (j = 0; j < smoke_count; j++) {
        {
            func_0038CE20(&a, &D_001A4EC0, -(func_003824E0(0.1f, 1.5f) * 0.020000001f));
            k = (s32)func_L01_00443A18(1.0f, 2.0f);
            size = func_003824E0(0.15f, 0.35f) * 210000.0f;
            c.x = pos->x + func_L01_00443A18(0.0f, 0.1f);
            c.y = pos->y + func_L01_00443A18(0.0f, 0.1f);
            c.z = pos->z + func_L01_00443A18(0.0f, 0.1f);
            smoke = func_L01_004669B0(&c, 0.0f, 1.0f, 1.01f, size, k, &a, 0x7F202020, 0);
            if (smoke != 0) {
                *(s16 *)(smoke + 0xA) = 0x4B;
                smoke_data = smoke + 0x20;
                smoke[0x3] = 0x44;
                smoke[0x9] = 0x44;
                *(f32 *)(smoke_data + 0x1C) = 4.0f;
                *(s32 *)(smoke_data + 0x4) = 3;
                smoke_data[0xA] = 0x30;
                smoke_data[0xB] = smoke[0xA];
            }
        }
    }
    one = 1;
    for (j = 0; j < 2; j++) {
        pitch = func_003824E0(-0.9599311f, -1.3962634f);
        yaw = func_00382538();
        func_00382760(&a, func_003824E0(0.0f, 0.5f) * 0.020000001f, yaw, pitch);
        vec_sub_ab(&c, &D_L01_001E29C0, pos);
        func_0038CF68((f32 *)&c, &c, 0.3f);
        vec_add_ba(pos, pos, &c);
        size = func_003824E0(20000.0f, 75000.0f);
        glow_pos.x = pos->x + func_L01_00443A18(0.0f, 0.02f);
        glow_pos.y = pos->y + func_L01_00443A18(0.0f, 0.02f);
        glow_pos.z = pos->z + func_L01_00443A18(0.01f, 0.05f);
        if (short_glow)
            glow = func_L01_004708C8(&glow_pos, &a, D_L01_001DF078, D_L01_001DF07C, size, 0.1f, func_00382498(8, 0x11), 1, 1, -1, one);
        else
            glow = func_L01_004708C8(&glow_pos, &a, D_L01_001DF078, D_L01_001DF07C, size, 0.1f, func_00382498(0x15, 0x32), 1, 1, -1, one);
        if (glow != 0)
            glow[2] = D_L01_00221098[0x16C / 4][1];
    }
}
/* localdecomp:end func_L01_003CD248 */

/* localdecomp:start func_L01_003CD778 */
typedef int Q_3CD778 __attribute__((mode(TI)));
extern void func_L01_003CDDD8(void *, int, int, int, M_3CC220 *, int);
extern void func_L01_003CDB08(M_3CC220 *, int);
extern void func_L01_003CE2E8(u8 *);
extern int func_0038CAD0(void *);
extern void func_L01_003CDCE8(u8 *);
extern void func_L01_00404A10_003CD778(void *, void *);

/* Update of the moby spawned by func_L01_003CD878 (class 0x1B3C): moves it by its velocity,
   tests for a hit, reshapes its curve back to the owner and counts its lifetime down, ending
   with an impact effect. Queues its draw callback while it is alive. */
void func_L01_003CD778(M_3CC220 *moby) {
    V_3CC220 *pvars = moby->vars;
    Q_3CD778 old_pos;
    switch (moby->state) {
    case 0:
        moby->state = 1;
    case 1: {
        u8 *pos = moby->pos;
        old_pos = *(Q_3CD778 *)pos;
        vec_add_ba(pos, pvars->velocity, pos);
        func_L01_003CDB08(moby, (int)&old_pos);
        func_L01_003CE2E8((u8 *)moby);
        if (func_0038CAD0((u8 *)pvars + 0xD0)) {
            moby->state = 2;
            func_L01_003CDDD8(pos, 20, 5, 0, moby, pvars->owner != 0);
        }
        break;
    }
    case 2:
        func_003C2880((s32)moby);
        return;
    }
    func_L01_00404A10_003CD778(func_L01_003CDCE8, moby);
}
/* localdecomp:end func_L01_003CD778 */

/* localdecomp:start func_L01_003CD878 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CD878;
typedef struct {
    u8 pad0[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    u8 pad30[0x80];
    V4_3CD878 velocity;
    void *wobble_params;
    s32 owner;
    s32 owner_point;
    s32 scroll_phase;
    s32 frames_left;
    f32 damage;
} D_3CD878;
typedef struct {
    u8 pad0[0x10];
    V4_3CD878 q10;
    u8 x20;
    u8 pad21[0xF];
    u8 x30;
    u8 pad31;
    s16 x32;
    u8 pad34[0x34];
    D_3CD878 *x68;
    u8 pad6C[0x54];
    V4_3CD878 qC0;
    V4_3CD878 vD0;
    V4_3CD878 vE0;
} M_3CD878;

__asm__(".extern D_L01_001DF0F0, 4");
__asm__(".extern D_L01_001DF110, 4");
__asm__(".extern D_L01_001DF130, 4");
__asm__(".extern D_L01_001DF150, 4");
__asm__(".extern D_L01_001DF0B0, 4");
__asm__(".extern D_L01_001DF0A0, 4");
__asm__(".extern D_L01_001DF0A4, 4");
__asm__(".extern D_L01_001DF0A8, 4");
extern s32 D_L01_001DF0F0;
extern f32 D_L01_001DF110;
extern f32 D_L01_001DF130;
extern s32 D_L01_001DF150;
extern s32 D_L01_001DF0B0;
extern s32 D_L01_001DF0A0;
extern s32 D_L01_001DF0A4;
extern s32 D_L01_001DF0A8;
extern u8 D_L01_001D66B0[8];
extern void func_003C5180(void *, void *, s32);
extern u8 *func_003C24B0(s32, s32);
extern void func_0038CF68(f32 *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_00470C78(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                             void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);
extern void func_L01_0040C7A0(void *, void *);

/* Spawns a moby of class 0x1B3C at pos flying along dir, drawn as a wobbling curve tied to point
   owner_point of the owner, and throws seven sparkle and burst particles. lifetime is in frames
   at 60 Hz (-1 takes the default) and damage is what a hit deals. Returns the moby, or 0 if none
   could be spawned. */
M_3CD878 *func_L01_003CD878(s32 owner, V4_3CD878 *pos, V4_3CD878 *dir, s32 owner_point, f32 damage, s32 lifetime) {
    V4_3CD878 up;
    V4_3CD878 forward;
    M_3CD878 *bolt;
    D_3CD878 *pvars;
    s32 i;

    func_003C5180(pos, &up, 1);
    bolt = (M_3CD878 *)func_003C24B0(0x1B3C, 0x100);
    if (bolt != 0) {
        pvars = bolt->x68;
        if (lifetime == -1) {
            pvars->frames_left = (D_L01_001DF0A8 * 5 + 2) / 6;
        } else {
            pvars->frames_left = (lifetime * 5 + 2) / 6;
        }
        bolt->x30 = 0xFF;
        bolt->x32 = 0xFF;
        bolt->x20 = 0;
        bolt->q10 = *pos;
        pvars->velocity = *dir;
        pvars->owner_point = owner_point;
        pvars->damage = damage;
        pvars->scroll_phase = 0;
        func_0038CF68((f32 *)&forward, dir, 1.0f);
        bolt->qC0 = forward;
        func_0038CE90(&bolt->vD0, &bolt->qC0, &up);
        func_0038CF68((f32 *)&bolt->vD0, &bolt->vD0, 1.0f);
        func_0038CE90(&bolt->vE0, &bolt->vD0, &bolt->qC0);
        bolt->qC0.w = bolt->vD0.w = bolt->vE0.w = 0.0f;
        pvars->owner = owner;
        for (i = 0; i < 4; i++) {
            func_L01_0046B458((u8 *)pos, 0xC, (&D_L01_001DF110)[i], (&D_L01_001DF130)[i], (&D_L01_001DF0F0)[i], 2, 1, D_L01_001D66B0, 0.0f, 1);
        }
        for (; i < 7; i++) {
            func_L01_00470C78((u8 *)pos, 0x11, (&D_L01_001DF110)[i], (&D_L01_001DF130)[i], (&D_L01_001DF0F0)[i], 2, 2, D_L01_001D66B0, 0, (&D_L01_001DF150)[i - 4], 6, 1);
        }
        pvars->wobble_params = &D_L01_001DF0B0;
        pvars->w24 = pvars->w20 = D_L01_001DF0A0;
        pvars->w2C = pvars->w28 = D_L01_001DF0A4;
        func_L01_0040C7A0(pvars, &D_L01_001DF0B0);
    }
    return bolt;
}
/* localdecomp:end func_L01_003CD878 */

/* localdecomp:start func_L01_003CDB08 */





extern M_3CC220 *D_L01_001EAA18[];
extern G_3CC220 D_L01_001EAA00;
extern void func_0038CF68(f32 *, void *, f32);
extern void func_L01_00446760(L_3CC220 *, M_3CC220 *, int, f32, f32 *);
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern int func_003D3CB0(int, void *, int, M_3CC220 *, L_3CC220 *);
extern void func_L01_00446978(M_3CC220 *, L_3CC220 *);
extern void func_L01_003CDDD8(void *, int, int, int, M_3CC220 *, int);

/* Hit test for the class 0x1B3C projectile's move from old_pos: fills a damage record with a
   push along the velocity and runs a line test. A hit moby that is not the owner and has mode
   flag 0x4000 gets the damage queued and an impact effect plays; a hit on no moby plays a
   smaller one. Any hit ends the projectile (state 2); a moby of class 6253 that was hit is also
   put into state 4. */
void func_L01_003CDB08(M_3CC220 *moby, int old_pos) {
    f32 push_dir[4];
    L_3CC220 damage;
    void *pos = moby->pos;
    V_3CC220 *pvars = moby->vars;
    M_3CC220 *other;
    int hit;

    func_0038CF68(push_dir, pvars->velocity, 1.0f);
    func_L01_00446760(&damage, moby, 0x410001, pvars->damage, push_dir);
    damage.b18 = 5;
    damage.attacker_class = moby->o_class;
    damage.b19 = 3;
    func_L01_004CB320();
    hit = func_003D3CB0(old_pos, pos, 16, moby, &damage);
    if (hit != 0) {
        other = D_L01_001EAA18[0];
        if (other != 0 && other->o_class == 6253 && other->state != 2 && other->state != 5) {
            other->state = 4;
        }
    }
    func_L01_004CB358();
    if (hit == 0) {
        return;
    }
    if (D_L01_001EAA00.hit_moby != 0) {
        if (D_L01_001EAA00.hit_moby != pvars->owner && (D_L01_001EAA00.hit_moby->mode_flags & 0x4000)) {
            func_0038CF68(push_dir, pvars->velocity, 1.0f);
            func_L01_00446760(&damage, moby, 0x410001, pvars->damage, push_dir);
            damage.b18 = 5;
            damage.b19 = 3;
            damage.attacker_class = moby->o_class;
            func_L01_00446978(D_L01_001EAA00.hit_moby, &damage);
            func_L01_003CDDD8(moby->pos, 30, 10, 1, moby, pvars->owner != 0);
        }
        if (D_L01_001EAA00.hit_moby != 0) {
            moby->state = 2;
            return;
        }
    }
    func_L01_003CDDD8(moby->pos, 20, 5, 0, moby, pvars->owner != 0);
    moby->state = 2;
}
/* localdecomp:end func_L01_003CDB08 */

/* localdecomp:start func_L01_003CDCE8 */
__asm__(".extern D_L01_001DF160, 8");
__asm__(".extern D_L01_001DF170, 8");
__asm__(".extern D_L01_001DF180, 8");
__asm__(".extern D_L01_001DF190, 8");
extern f32 D_L01_001DF160[2];
extern s32 D_L01_001DF170[2];
extern s32 D_L01_001DF180[2];
extern s32 D_L01_001DF190[2];
extern f32 func_00382538(void);
extern void func_003D9508(u8 *, s32, s32, s32, f32, f32, f32);
extern void func_L01_0040C948(u8 *, s32);

/* Draw callback of the class 0x1B3C projectile: scrolls its texture phase, draws three
   camera-facing quads at its position and then the jagged curve. */
void func_L01_003CDCE8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 phase = *(f32 *)(pvars + 0xCC) - 0.1f;
    s32 i;
    *(f32 *)(pvars + 0xCC) = phase;
    if (phase <= -8.0f) {
        *(f32 *)(pvars + 0xCC) = phase + 8.0f;
    }
    for (i = 0; i < 3; i++) {
        func_003D9508(moby + 0x10, D_L01_001DF180[i], D_L01_001DF170[i], D_L01_001DF190[i], D_L01_001DF160[i], 0.0f, func_00382538());
    }
    func_L01_0040C948(pvars, *(s32 *)(pvars + 0xC0));
}
/* localdecomp:end func_L01_003CDCE8 */

/* localdecomp:start func_L01_003CDDD8 */
typedef int u128_003CDDD8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003CDDD8;
__asm__(".extern D_L01_001DF1A0, 4");
__asm__(".extern D_L01_001DF1A8, 4");
__asm__(".extern D_L01_001DF1AC, 4");
__asm__(".extern D_L01_001DF1B0, 4");
__asm__(".extern D_L01_001DF1B4, 4");
__asm__(".extern D_L01_001DF1B8, 4");
__asm__(".extern D_L01_001DF1BC, 4");
__asm__(".extern D_L01_001DF1C0, 4");
__asm__(".extern D_L01_001DF1C4, 4");
__asm__(".extern D_L01_001DF1C8, 4");
__asm__(".extern D_L01_001DF1CC, 4");
__asm__(".extern D_L01_001DF1D0, 4");
__asm__(".extern D_L01_001DF1D4, 4");
extern s32 D_L01_001DF1A0;
extern s32 D_L01_001DF1A4;
extern s32 D_L01_001DF1A8;
extern f32 D_L01_001DF1AC;
extern f32 D_L01_001DF1B0;
extern f32 D_L01_001DF1B4;
extern f32 D_L01_001DF1B8;
extern f32 D_L01_001DF1BC;
extern f32 D_L01_001DF1C0;
extern f32 D_L01_001DF1C4;
extern f32 D_L01_001DF1C8;
extern f32 D_L01_001DF1CC;
extern f32 D_L01_001DF1D0;
extern f32 D_L01_001DF1D4;
extern V4_003CDDD8 D_L01_001E29C0_003CDDD8;
extern V4_003CDDD8 D_001A4EC0_003CDDD8;
extern u8 *D_L01_00221098[];
extern f32 func_L01_00443A18(f32, f32);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038D890(void *, f32, void *, void *);
extern void func_0038CF68(f32 *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern u8 *func_L01_004708C8(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);

/* Impact effect like func_L01_003CD248 with its own tuning values: spark_count sparkles,
   smoke_count smoke puffs and, only if draw_glows is set, two glows. short_glow gives the glows
   a shorter life. Moves the point towards D_L01_001E29C0 (probably the camera) when it places
   glows. */
void func_L01_003CDDD8(void *point, s32 smoke_count, s32 spark_count, s32 short_glow, M_3CC220 *unused, s32 draw_glows) {
    V4_003CDDD8 *pos = point;
    V4_003CDDD8 up_axis;
    V4_003CDDD8 velocity;
    V4_003CDDD8 to_camera;
    V4_003CDDD8 a;
    V4_003CDDD8 c;
    V4_003CDDD8 glow_pos;
    s32 spin;
    s32 k;
    s32 i, j, m;
    s32 one;
    f32 size;
    f32 yaw;
    f32 pitch;
    u8 *smoke;
    u8 *smoke_data;
    u8 *glow;

    *(u128_003CDDD8 *)&up_axis = 0;
    up_axis.z = 1.0f;
    up_axis.w = 1.0f;
    vec_sub_ab(&to_camera, &D_L01_001E29C0_003CDDD8, pos);
    for (i = 0; i < spark_count; i++) {
        {
            a = *pos;
            a.x += func_L01_00443A18(0.0f, 0.05f);
            a.y += func_L01_00443A18(0.0f, 0.05f);
            a.z += func_L01_00443A18(0.0f, 0.05f);
            spin = func_00382468(2);
            if (spin == 0)
                spin--;
            func_0038D890(&velocity, func_003824E0(-1.0471976f, 1.0471976f), &to_camera, &up_axis);
            func_0038CF68((f32 *)&velocity, &velocity, func_003824E0(D_L01_001DF1AC, D_L01_001DF1B0) * 0.020000001f);
            velocity.z = func_003824E0(D_L01_001DF1B4, D_L01_001DF1B8) * 0.020000001f;
            func_L01_0046B458((u8 *)&a, 0x32, func_003824E0(D_L01_001DF1C0, D_L01_001DF1C4), D_L01_001DF1C4,
                              D_L01_001DF1A8, 0, spin, &velocity, D_L01_001DF1BC * 1.44f, 0);
        }
    }
    for (j = 0; j < smoke_count; j++) {
        {
            func_0038CE20(&a, &D_001A4EC0_003CDDD8, -(func_003824E0(0.1f, 1.5f) * 0.020000001f));
            k = (s32)func_L01_00443A18(1.0f, 2.0f);
            size = func_003824E0(D_L01_001DF1D0, D_L01_001DF1D4) * 210000.0f;
            c.x = pos->x + func_L01_00443A18(0.0f, 0.1f);
            c.y = pos->y + func_L01_00443A18(0.0f, 0.1f);
            c.z = pos->z + func_L01_00443A18(0.0f, 0.1f);
            smoke = func_L01_004669B0(&c, 0.0f, 1.0f, 1.01f, size, k, &a, 0x7F202020, 0);
            if (smoke != 0) {
                *(s16 *)(smoke + 0xA) = 0x4B;
                smoke_data = smoke + 0x20;
                smoke[0x3] = 0x44;
                smoke[0x9] = 0x44;
                *(f32 *)(smoke_data + 0x1C) = 4.0f;
                *(s32 *)(smoke_data + 0x4) = 3;
                smoke_data[0xA] = 0x30;
                smoke_data[0xB] = smoke[0xA];
            }
        }
    }
    if (draw_glows != 0) {
        for (m = 0; m < 2; m++) {
            pitch = func_003824E0(-0.9599311f, -1.3962634f);
            yaw = func_00382538();
            func_00382760(&a, func_003824E0(0.0f, 0.5f) * 0.020000001f, yaw, pitch);
            vec_sub_ab(&c, &D_L01_001E29C0_003CDDD8, pos);
            func_0038CF68((f32 *)&c, &c, 0.3f);
            vec_add_ba(pos, pos, &c);
            size = func_003824E0(D_L01_001DF1C8, D_L01_001DF1CC);
            glow_pos.x = pos->x + func_L01_00443A18(0.0f, 0.02f);
            glow_pos.y = pos->y + func_L01_00443A18(0.0f, 0.02f);
            glow_pos.z = pos->z + func_L01_00443A18(0.01f, 0.05f);
            one = 1;
            if (short_glow)
                glow = func_L01_004708C8(&glow_pos, &a, D_L01_001DF1A0, D_L01_001DF1A4, size, 0.1f, func_00382498(8, 0x11), 1, 1, -1, one);
            else
                glow = func_L01_004708C8(&glow_pos, &a, D_L01_001DF1A0, D_L01_001DF1A4, size, 0.1f, func_00382498(0x15, 0x32), 1, 1, -1, one);
            if (glow != 0)
                glow[2] = D_L01_00221098[0x16C / 4][1];
        }
    }
}
/* localdecomp:end func_L01_003CDDD8 */

/* localdecomp:start func_L01_003CE2E8 */
__asm__(".extern D_L01_001DF0A8, 4");
__asm__(".extern D_L01_001DF0A0, 4");
__asm__(".extern D_L01_001DF0A4, 4");
extern void func_L01_0043A778(s32, s32, u8 *);
extern s32 func_L01_0040F550(s32, s32, f32);
extern void func_L01_0040C8A0(u8 *, s32);
extern s32 D_L01_001DF0A8;
extern s32 D_L01_001DF0A0;
extern s32 D_L01_001DF0A4;

/* While the projectile has an owner, sets one end of its curve to the owner's point and the
   other to its own position, scales the curve's two pairs of values by the share of lifetime
   left, and wobbles the curve's handles. */
void func_L01_003CE2E8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(pvars + 0xC4) != 0) {
        f32 life_share;
        s32 a;
        s32 b;
        s32 c;
        func_L01_0043A778(*(s32 *)(pvars + 0xC4), *(s32 *)(pvars + 0xC8), pvars);
        *(s128 *)(pvars + 0x10) = *(s128 *)(moby + 0x10);
        life_share = (f32)*(s32 *)(pvars + 0xD0);
        life_share = life_share / (f32)((D_L01_001DF0A8 * 5 + 2) / 6);
        a = func_L01_0040F550(0, D_L01_001DF0A0, life_share);
        b = D_L01_001DF0A4;
        *(s32 *)(pvars + 0x24) = a;
        c = func_L01_0040F550(0, b, life_share);
        b = D_L01_001DF0A0;
        *(s32 *)(pvars + 0x2C) = c;
        c = func_L01_0040F550(0, b, life_share);
        b = D_L01_001DF0A4;
        *(s32 *)(pvars + 0x20) = c;
        c = func_L01_0040F550(0, b, life_share);
        *(s32 *)(pvars + 0x28) = c;
        func_L01_0040C8A0(pvars, *(s32 *)(pvars + 0xC0));
    }
}
/* localdecomp:end func_L01_003CE2E8 */

/* localdecomp:start func_L01_003CE3D0 */
typedef int Q_3CE3D0 __attribute__((mode(TI)));
typedef struct {
    f32 velocity[4];
    u8 pad10[4];
    f32 damage;
    s32 life_timer;
    s32 shrink_delay;
    f32 intensity;
    f32 size_share;
} V_3CE3D0_003CE3D0;
typedef struct M_3CE3D0_003CE3D0 M_3CE3D0_003CE3D0;
struct M_3CE3D0_003CE3D0 {
    u8 pad0[0x10];
    u8 pos[0x10];
    u8 b20;
    u8 pad21[0x68 - 0x21];
    V_3CE3D0_003CE3D0 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
    u8 padAC[0xB2 - 0xAC];
    s16 hB2;
    u8 padB4[0xB8 - 0xB4];
    M_3CE3D0_003CE3D0 *owner;
    u8 padBC[0xC0 - 0xBC];
    u8 rot[0x10];
};

__asm__(".extern D_L01_001DF1DC_003CE3D0, 4");
__asm__(".extern D_L01_001DF1E0_003CE3D0, 4");
__asm__(".extern D_L01_001DF1E4_003CE3D0, 4");
__asm__(".extern D_L01_001DF1E8_003CE3D0, 4");
__asm__(".extern D_L01_001DF1EC_003CE3D0, 4");
__asm__(".extern D_L01_001DF1F4_003CE3D0, 4");
__asm__(".extern D_L01_001DF1F8_003CE3D0, 4");
__asm__(".extern D_L01_001DF204_003CE3D0, 4");
__asm__(".extern D_L01_001DF208_003CE3D0, 4");
extern f32 D_L01_001DF1DC_003CE3D0;
extern f32 D_L01_001DF1E0_003CE3D0;
extern f32 D_L01_001DF1E4_003CE3D0;
extern f32 D_L01_001DF1E8_003CE3D0;
extern f32 D_L01_001DF1EC_003CE3D0;
extern f32 D_L01_001DF1F4_003CE3D0;
extern f32 D_L01_001DF1F8_003CE3D0;
extern f32 D_L01_001DF204_003CE3D0;
extern f32 D_L01_001DF208_003CE3D0;
extern s32 D_L01_001DFB40_003CE3D0;
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern M_3CC220 *D_L01_001EAA18_003CE3D0[];
extern void func_L01_00446760_003CE3D0(L_3CC220 *, M_3CC220 *, int, f32, f32 *);
extern void func_L01_004CB320_003CE3D0(void);
extern void func_L01_004CB358_003CE3D0(void);
extern int func_003D3CB0(int, void *, int, M_3CC220 *, L_3CC220 *);
extern int func_0038CAD0(void *);
extern void func_003C2880(s32);
extern s32 func_L01_003FB640_003CE3D0(void *, s32, void *, f32);
extern void func_003D4D00(void *, s32, void *, void *, f32);
extern s32 func_L01_003303B8_003CE3D0(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003A52A0(s32, s32, u8 *);
extern void func_L01_004450F0_003CE3D0(M3C7568 *, s32, s32);
extern void func_0038CF68(f32 *, void *, f32);
extern s32 func_0038DC20(void *, f32);
extern void func_L01_003CE8A8_003CE3D0(M_3CE3D0_003CE3D0 *);
extern void func_L01_00404A10_003CE3D0(void *, void *);

/* Update of the projectile spawned by func_L01_003CE780: grows in (and fades out once in state
   2, being removed below 0.01) while flying along its velocity. On a hit, on a sphere contact
   (tested every other frame) or when its life timer ends it damages what it touches, explodes
   and enters state 2. Queues its draw callback when its glow is in view. */
void func_L01_003CE3D0(M_3CE3D0_003CE3D0 *moby) {
    V_3CE3D0_003CE3D0 *pvars = moby->vars;
    vu0_v4 next_pos;
    f32 sphere[4];
    L_3CC220 damage;
    f32 length;
    int hit;
    u8 *pos;
    M_3CE3D0_003CE3D0 *owner;
    L_3CC220 *damage_ptr;

    if (moby->b20 == 2) {
        pvars->intensity = pvars->intensity - D_L01_001DF1E4_003CE3D0;
        if (pvars->intensity < 0.01f) {
            func_003C2880((s32)moby);
            return;
        }
    } else {
        if (pvars->intensity < D_L01_001DF1E0_003CE3D0) {
            pvars->intensity = pvars->intensity + D_L01_001DF1DC_003CE3D0;
            if (D_L01_001DF1E0_003CE3D0 < pvars->intensity) {
                pvars->intensity = D_L01_001DF1E0_003CE3D0;
            }
        }
        vec_add_ba(&next_pos, moby->pos, pvars);
        func_L01_00446760_003CE3D0(&damage, (M_3CC220 *)moby->owner, 1, pvars->damage, (f32 *)pvars);
        damage.b18 = 1;
        damage.attacker_class = moby->hAA;
        owner = moby->owner;
        func_L01_004CB320_003CE3D0();
        hit = func_003D3CB0((int)moby->pos, &next_pos, 0, (M_3CC220 *)owner, &damage);
        if (hit != 0) {
            M_3CC220 *other = D_L01_001EAA18_003CE3D0[0];
            if (other != 0 && other->o_class == 0x186D && other->state != 2 && other->state != 5) {
                other->state = 4;
            }
        }
        func_L01_004CB358_003CE3D0();
        pos = moby->pos;
        damage_ptr = &damage;
        if (hit != 0 ||
            (((D_L01_001DFB40_003CE3D0 + moby->owner->hB2) & 1) && func_L01_003FB640_003CE3D0(pos, 1, moby->owner, D_L01_001DF1E8_003CE3D0) != 0) ||
            func_0038CAD0(&pvars->life_timer) != 0) {
            func_003D4D00(pos, 0, moby->owner, damage_ptr, D_L01_001DF1EC_003CE3D0);
            func_L01_003303B8_003CE3D0(pos, 0, 5, 5, 5, 5, 5, 0, 0.2f, 0.0f, 0.0f, 1.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x38F7, 0xF7, 0x40FF, 0xFF, 0xFF, 0x30FF,
                              0x7F0060FF, 0x280000FF, 0x30FF, 0);
            func_003A52A0(0, 0, (u8 *)moby);
            func_L01_004450F0_003CE3D0((M3C7568 *)moby, 2, -1);
        }
        *(vu0_v4 *)moby->pos = next_pos;
    }
    if (func_0038CAD0(&pvars->shrink_delay) != 0) {
        if (D_L01_001DF1F8_003CE3D0 < pvars->size_share) {
            pvars->size_share = pvars->size_share - D_L01_001DF1F4_003CE3D0;
            if (pvars->size_share < D_L01_001DF1F8_003CE3D0) {
                pvars->size_share = D_L01_001DF1F8_003CE3D0;
            }
        }
    }
    length = pvars->size_share * pvars->intensity;
    func_0038CF68(sphere, moby->rot, -D_L01_001DF204_003CE3D0 * length);
    vec_add_ab(sphere, sphere, moby->pos);
    sphere[3] = D_L01_001DF208_003CE3D0 * length;
    if ((D_001D545C != 1 || moby->owner->hAA != 0xC23 ? func_0038DC20(sphere, 64.0f) : func_0038DC20(sphere, 255.0f)) >= 0) {
        func_L01_00404A10_003CE3D0(func_L01_003CE8A8_003CE3D0, moby);
    }
}
/* localdecomp:end func_L01_003CE3D0 */

/* localdecomp:start func_L01_003CE780 */
typedef int W76Quad __attribute__((mode(TI)));
extern u8 *func_003C24B0(int,int);
extern void func_L01_004450F0(void *,int,int);
extern float func_0038CED8(void *);
extern float func_0038D160(float,float);
extern void func_0038D308(void *,void *);
extern float D_L01_001DF1D8;
extern int D_L01_001DF1F0;
__asm__(".extern D_L01_001DF1D8,4");
__asm__(".extern D_L01_001DF1F0,4");
typedef struct { W76Quad velocity; int x10; float damage; int life_timer; int shrink_delay; float intensity; float size_share; int color0; int color1; } D_3CE780;
/* Spawns a projectile (moby class 0x1B62) at position, turned to face its velocity, with a life
   timer of 500 frames. damage is what it deals; the two colors are stored but the draw callback
   overwrites them. Returns the moby, or 0 if none could be spawned. */
u8 *func_L01_003CE780(void *owner,void *position,u8 *velocity,int color0,int color1,float damage) {
    u8 *shot;
    D_3CE780 *pvars;
    float start_intensity; int shrink_delay;
    shot=func_003C24B0(0x1B62,0x80);
    if(shot) {
        *(void **)(shot+0xB8)=owner;
        *(u16 *)(shot+0x34)|=1;
        shot[0x31]=0;
        pvars=*(D_3CE780 **)(shot+0x68);
        shot[0x30]=255;
        func_L01_004450F0(shot,1,-1);
        *(W76Quad *)(shot+0x10)=*(W76Quad *)position;
        *(float *)(shot+0xF4)=-func_0038D160(func_0038CED8(velocity),*(float *)(velocity+8));
        *(float *)(shot+0xF8)=func_0038D160(*(float *)velocity,*(float *)(velocity+4));
        func_0038D308(shot+0xC0,shot+0xF0);
        *(W76Quad *)pvars=*(W76Quad *)velocity;
        pvars->damage=damage;
        start_intensity=D_L01_001DF1D8;
        shrink_delay=D_L01_001DF1F0;
        pvars->intensity=start_intensity;
        pvars->shrink_delay=shrink_delay;
        pvars->size_share=1.0f;
        pvars->life_timer=500;
        pvars->color0=color0;
        pvars->color1=color1;
    }
    return shot;
}
/* localdecomp:end func_L01_003CE780 */

/* localdecomp:start func_L01_003CE8A8 */
/* Qualify the regional data references and the small-data vector declaration used by this caller. */
typedef struct {
    u8 pad0[0x10];
    f32 phase;      /* 0x10 */
    u8 pad14[0xC];
    f32 intensity;  /* 0x20 */
    f32 size_share; /* 0x24 */
    s32 color0;     /* 0x28 */
    s32 color1;     /* 0x2C */
} V_003CE8A8;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;     /* 0x10 */
    u8 pad20[0x48];
    V_003CE8A8 *vars; /* 0x68 */
    u8 pad6C[0x54];
    vu0_v4 rot[3];  /* 0xC0 */
} M_003CE8A8;

extern vu0_v4 D_L01_001E29C0_003CE8A8 __attribute__((section(".sdata")));
extern s32 D_L01_001DBCA0;
extern s32 D_L01_001DF250;
__asm__(".extern D_L01_001DF250, 4");
extern s32 D_L01_001DF254;
__asm__(".extern D_L01_001DF254, 4");
extern f32 D_L01_001DF20C_003CE8A8;
__asm__(".extern D_L01_001DF20C_003CE8A8, 4");
extern f32 D_L01_001DF1FC_003CE8A8;
__asm__(".extern D_L01_001DF1FC_003CE8A8, 4");
extern f32 D_L01_001DF200_003CE8A8;
__asm__(".extern D_L01_001DF200_003CE8A8, 4");
extern f32 D_L01_001DF210_003CE8A8[2];
__asm__(".extern D_L01_001DF210_003CE8A8, 8");
extern f32 D_L01_001DF214_003CE8A8[] __attribute__((section(".sdata")));
extern f32 D_L01_001DF230_003CE8A8[2];
__asm__(".extern D_L01_001DF230_003CE8A8, 8");
extern f32 D_L01_001DF234[] __attribute__((section(".sdata")));
extern f32 D_L01_001E22A0[] __attribute__((section(".sdata")));
extern f32 D_L01_001E22A4[] __attribute__((section(".sdata")));
extern f32 D_L01_001E22A8[] __attribute__((section(".sdata")));
extern s32 D_L01_001E22D0[] __attribute__((section(".sdata")));
extern f32 D_L01_001E22E0[] __attribute__((section(".sdata")));
extern f32 D_L01_001E22E4[] __attribute__((section(".sdata")));
extern f32 D_L01_002BB550[];

/* Draw callback of the class 0x1B62 projectile: builds its shape from triangle strips in the
   moby's frame, one four-vertex strip and then five more from a table, each drawn textured and
   again tinted with a scrolling texture. It shrinks as it nears D_L01_001E29C0 (probably the
   camera). */
void func_L01_003CE8A8(M_003CE8A8 *self) {
    extern void func_003A9440(s32, unsigned long);
    extern void func_0038C750(void);
    extern f32 func_0038CF00(void *, void *);
    extern void func_003D3A24(s32, void *, void *, void *, s32);
    extern unsigned long func_00389598(s32);
    vu0_v4 corner;
    vu0_v4 offset;
    V_003CE8A8 *pvars;
    s32 color0;
    s32 color1;
    s32 i;
    s32 j;
    f32 *row;
    f32 *row2;
    f32 phase;
    f32 camera_distance;
    f32 near_scale;
    f32 width;
    f32 length;
    f32 c, cy;

    pvars = self->vars;
    color0 = D_L01_001DF250;
    color1 = D_L01_001DF254;
    pvars->color0 = color0;
    pvars->color1 = color1;
    if ((u32)(color0 & 0xFF000000) > 0x80000000 || (u32)(color1 & 0xFF000000) > 0x80000000) {
        D_L01_001DBCA0 |= 1;
    }
    phase = pvars->phase + D_L01_001DF20C_003CE8A8;
    pvars->phase = phase - (f32)(s32)phase;
    func_003A9440(8, 0);
    func_003A9440(0x14, 0xFF9000000260);
    func_003A9440(0x47, 0x513F1);
    func_0038C750();
    camera_distance = func_0038CF00(&self->pos, &D_L01_001E29C0_003CE8A8);
    if (camera_distance < D_L01_001DF1FC_003CE8A8) {
        near_scale = D_L01_001DF200_003CE8A8 + camera_distance / D_L01_001DF1FC_003CE8A8 * (1.0f - D_L01_001DF200_003CE8A8);
    } else {
        near_scale = 1.0f;
    }
    width = pvars->size_share * near_scale;
    length = width * pvars->intensity;
    for (i = 0; i < 4; i++) {
        func_0038CE20(&corner, &self->rot[0], D_L01_001DF210_003CE8A8[i + i] * length);
        func_0038CE20(&offset, &self->rot[1], D_L01_001DF214_003CE8A8[i + i] * width);
        vec_add_ab(&corner, &offset, &corner);
        vec_add_ab(&corner, &corner, &self->pos);
        cy = corner.y;
        c = corner.x;
        D_L01_001E22A0[i * 3] = c;
        c = corner.z;
        D_L01_001E22A4[i * 3] = cy;
        D_L01_001E22A8[i * 3] = c;
        D_L01_001E22D0[i] = -1;
        D_L01_001E22E0[i + i] = D_L01_001DF230_003CE8A8[i + i];
        D_L01_001E22E4[i + i] = D_L01_001DF234[i + i];
    }
    func_003A9440(6, func_00389598(0x3A));
    func_003A9440(0x42, 0x800000006A);
    func_003D3A24(4, D_L01_001E22A0, D_L01_001E22D0, D_L01_001E22E0, 1);
    for (i = 0; i < 4; i++) {
        D_L01_001E22D0[i] = pvars->color0;
        D_L01_001E22E4[i + i] += pvars->phase;
    }
    func_003A9440(0x42, 0x8000000058);
    func_003D3A24(4, D_L01_001E22A0, D_L01_001E22D0, D_L01_001E22E0, 1);
    for (j = 0; j < 5; j++) {
        for (i = 0; i < 4; i++) {
            row = &D_L01_002BB550[j * 12];
            row2 = &D_L01_002BB550[j * 12 + 2];
            func_0038CE20(&corner, &self->rot[0], row[i * 3] * length);
            func_0038CE20(&offset, &self->rot[1], row[i * 3 + 1] * width);
            vec_add_ab(&corner, &offset, &corner);
            func_0038CE20(&offset, &self->rot[2], row2[i * 3] * width);
            vec_add_ab(&corner, &offset, &corner);
            vec_add_ab(&corner, &corner, &self->pos);
            cy = corner.y;
            c = corner.x;
            D_L01_001E22A0[i * 3] = c;
            c = corner.z;
            D_L01_001E22A4[i * 3] = cy;
            D_L01_001E22A8[i * 3] = c;
            D_L01_001E22D0[i] = -1;
            D_L01_001E22E0[i + i] = D_L01_001DF230_003CE8A8[i + i];
            D_L01_001E22E4[i + i] = D_L01_001DF234[i + i];
        }
        func_003A9440(0x42, 0x800000006A);
        func_003D3A24(4, D_L01_001E22A0, D_L01_001E22D0, D_L01_001E22E0, 1);
        for (i = 0; i < 4; i++) {
            D_L01_001E22D0[i] = pvars->color1;
            D_L01_001E22E4[i + i] += pvars->phase;
        }
        func_003A9440(0x42, 0x8000000058);
        func_003D3A24(4, D_L01_001E22A0, D_L01_001E22D0, D_L01_001E22E0, 1);
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L01_003CE8A8 */

/* localdecomp:start func_L01_003CEE90 */
typedef union Obj_3CEE90 { u8 b[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; f32 f[0x40]; union Obj_3CEE90 *ptr[0x40]; s128 q[0x10]; } Obj_3CEE90;
typedef union { u8 b[0x700]; s32 i[0x1C0]; f32 f[0x1C0]; } Vars_3CEE90;
typedef union { u8 b[0x2A00]; s32 i[0xA80]; Obj_3CEE90 *ptr[0xA80]; } Hero_3CEE90;
typedef struct { u8 pad[0x6C]; f32 f6C; f32 f70; u8 pad74[0xF0 - 0x74]; } Row_3CEE90;
extern Hero_3CEE90 D_001A4BE0;
extern u8 D_001D5470[8];
extern u8 D_001425C0[];
extern Row_3CEE90 D_L01_002C5600[];
__asm__(".extern D_001D5470, 16");
__asm__(".extern D_L01_001DF258, 4");
__asm__(".extern D_L01_001DF260, 4");
__asm__(".extern D_L01_001D6694, 4");
extern f32 D_L01_001DF258;
extern s32 D_L01_001DF260;
extern s32 D_L01_001D6694;
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_L01_00513EF0(void);
extern void func_L01_00448E10(void *);
extern void func_003C7DD8(void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_003C2F58(u8 *, s32, f32 *);
extern void func_0038D590(void *, void *);
extern void func_003C4138(void *, f32, f32);
extern void func_L01_0044C280(void *, void *, void *, s32, f32);
extern void func_L01_00404808(void *, void *);
extern void func_L01_003CF5E0(u8 *);
extern void func_L01_003CF918(u8 *);

/* Update of the moby held for hero item 9, probably a blade weapon: follows the hero's hand and
   hides it when the game mode or hero state calls for it, removing it once the hand item
   changes. In hero states 0x13 and 0x14 (or with hero byte 0x121A set) it runs line tests along
   the blade and back to the previous tip position to deal the weapon's damage. */
void func_L01_003CEE90(Obj_3CEE90 *moby) {
    Vars_3CEE90 *pvars = (Vars_3CEE90 *)moby->ptr[0x68 / 4];
    s32 draw_blade = 1;
    vu0_v4 points[4];
    L_3CC220 damage;
    Row_3CEE90 *weapon_row;
    vu0_v4 *p1, *p3, *p70, *p80, *p90;
    L_3CC220 *damage_ptr;
    f32 damage_amount;
    s32 n2;
    vu0_v4 tip_rel;
    vu0_v4 sweep_point;
    vu0_v4 prev_rel;
    s32 i;
    u8 *prev_tip;

    if (moby->b[0x20] == 0) {
        moby->b[0x30] = 0xFF;
        D_001A4BE0.b[0x25E6] = 1;
        if (D_001A4BE0.i[0x1228 / 4] != 9) {
            moby->i[0x98 / 4] = 0;
            moby->uh[0x34 / 2] = (moby->uh[0x34 / 2] | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            if ((Obj_3CEE90 *)D_001A4BE0.ptr[0x28D0 / 4] != moby) {
                moby->uh[0x96 / 2] = 0;
            } else {
                D_001A4BE0.ptr[0x28D0 / 4] = 0;
                func_003C2880((s32)moby);
                return;
            }
        } else {
            D_001A4BE0.ptr[0x1200 / 4]->uh[0x34 / 2] |= 0x80;
            moby->b[0x20] = 1;
            moby->uh[0x34 / 2] |= 0x100;
            moby->f[0x2C / 4] = moby->ptr[0x24 / 4]->f[0x24 / 4] * 0.3f * D_L01_001DF258;
            pvars->i[0x610 / 4] = 0x4096006B;
            pvars->i[0x614 / 4] = 0x450030;
            pvars->f[0x604 / 4] = 2.0f;
            pvars->f[0x608 / 4] = 2.0f;
            moby->uh[0x96 / 2] = 0;
        }
    }
    if (moby->b[0x20] != 1) {
        return;
    }
    if (moby->uh[0x96 / 2] < 200) {
        moby->uh[0x96 / 2] = moby->uh[0x96 / 2] + 1;
    }
    if (D_001A4BE0.i[0x1228 / 4] != 9) {
        moby->i[0x98 / 4] = 0;
        moby->uh[0x34 / 2] = (moby->uh[0x34 / 2] | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
        if ((Obj_3CEE90 *)D_001A4BE0.ptr[0x28D0 / 4] == moby) {
            D_001A4BE0.ptr[0x28D0 / 4] = 0;
            func_003C2880((s32)moby);
            return;
        }
    } else {
        if (D_001A4BE0.b[0x25E4] == 1 || D_L01_001D6694 == 2 || (D_001A4BE0.b[0x25ED] != 0 && D_001A4BE0.i[0x25C4 / 4] != 0x37)) {
            moby->i[0x98 / 4] = 0;
            moby->uh[0x34 / 2] = (moby->uh[0x34 / 2] | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            return;
        }
        if ((func_L01_00513EF0() == 2 || D_001A4BE0.i[0x25C4 / 4] == 1 || D_001A4BE0.i[0x25C4 / 4] == 0x1D) && D_001A4BE0.b[0x121A] == 0) {
            moby->i[0x98 / 4] = 0;
            moby->uh[0x34 / 2] = (moby->uh[0x34 / 2] | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            draw_blade = 0;
        } else {
            if (D_001A4BE0.b[0x25E4] == 3) {
                moby->i[0x98 / 4] = 0;
                moby->uh[0x34 / 2] = (moby->uh[0x34 / 2] | 0x41) & 0xEFFF;
                func_L01_004AA7E8(moby, 1);
                return;
            }
            if (D_001D5470[9] == 0) {
                moby->i[0x98 / 4] = 0;
                moby->uh[0x34 / 2] = (moby->uh[0x34 / 2] | 0x41) & 0xEFFF;
                func_L01_004AA7E8(moby, 1);
                D_001A4BE0.ptr[0x1200 / 4]->uh[0x34 / 2] &= 0xFF7F;
                if ((Obj_3CEE90 *)D_001A4BE0.ptr[0x28D0 / 4] == moby) {
                    D_001A4BE0.ptr[0x28D0 / 4] = 0;
                    func_003C2880((s32)moby);
                    return;
                }
            } else {
                D_001A4BE0.ptr[0x1200 / 4]->uh[0x34 / 2] |= 0x80;
                for (i = 0; i < 4; i++) {
                    if (D_001A4BE0.ptr[0x1E00 / 4 + i] != 0) {
                        D_001A4BE0.ptr[0x1E00 / 4 + i]->uh[0x34 / 2] |= 0x80;
                    }
                }
                moby->uh[0x34 / 2] &= 0xFFBE;
                moby->uh[0x34 / 2] |= moby->ptr[0x24 / 4]->uh[0x44 / 2] & 0x1000;
                moby->i[0x98 / 4] = moby->ptr[0x24 / 4]->i[0x10 / 4];
            }
        }
    }
    if (pvars->i[0x620 / 4] < 6) {
        pvars->i[0x620 / 4] = pvars->i[0x620 / 4] + 1;
    }
    if (D_001A4BE0.i[0x1228 / 4] == 9) {
        moby->q[0x10 / 16] = D_001A4BE0.ptr[0x1200 / 4]->q[0x10 / 16];
        moby->q[0xC0 / 16] = D_001A4BE0.ptr[0x1200 / 4]->q[0xC0 / 16];
        moby->q[0xD0 / 16] = D_001A4BE0.ptr[0x1200 / 4]->q[0xD0 / 16];
        moby->q[0xE0 / 16] = D_001A4BE0.ptr[0x1200 / 4]->q[0xE0 / 16];
        moby->q[0xF0 / 16] = D_001A4BE0.ptr[0x1200 / 4]->q[0xF0 / 16];
        func_L01_00448E10(&moby->b[0xC0]);
        func_003C7DD8(moby);
    } else {
        func_003C2EC0(D_001A4BE0.ptr[0x25C0 / 4], 0, points);
        moby->q[0x10 / 16] = *(s128 *)&points[3];
        func_0038D590(&moby->b[0xC0], points);
        func_L01_00448E10(&moby->b[0xC0]);
        func_003C7DD8(moby);
    }
    if ((D_001A4BE0.i[0x25C4 / 4] - 0x13 < 2U || D_001A4BE0.b[0x121A] != 0) && moby->uh[0x96 / 2] >= 9) {
        func_003C4138(&pvars->f[0x604 / 4], 3.5f, 0.120000005f);
        func_003C4138(&pvars->f[0x608 / 4], 1.5f, 0.120000005f);
        func_003C2F58((u8 *)moby, 2, (f32 *)&points[0]);
        p1 = &points[1];
        func_003C2F58((u8 *)moby, 3, (f32 *)p1);
        vec_sub_ba(&points[2], &points[0], &points[1]);
        func_0038CF68((f32 *)&points[2], &points[2], pvars->f[0x608 / 4]);
        vec_add_ba(&points[1], &points[2], &points[0]);
        p3 = &points[3];
        n2 = D_L01_001DF260 - 2;
        prev_tip = (u8 *)(((pvars->i[0x60C / 4] + n2) % D_L01_001DF260) * 16) + (s32)pvars;
        vec_sub_ab(&points[3], &pvars->b[pvars->i[0x60C / 4] * 16], prev_tip);
        func_0038CF68((f32 *)p3, p3, 2.5f);
        points[3].z = 1.0f;
        points[3].w = 5627.9248f;
        weapon_row = &D_L01_002C5600[D_001425C0[9]];
        damage_amount = weapon_row->f6C;
        if (D_001A4BE0.i[0x25C4 / 4] == 0x14) {
            damage_amount = weapon_row->f70;
        }
        damage_ptr = &damage;
        func_L01_00446760(damage_ptr, (M_3CC220 *)moby, 0x10000, damage_amount, (f32 *)p3);
        damage.b19 = 1;
        damage.attacker_class = moby->h[0xAA / 2];
        damage.b18 = 0;
        func_003D3CB0((int)&points[0], p1, 9, (M_3CC220 *)moby, damage_ptr);
        p80 = &sweep_point;
        p90 = &prev_rel;
        p70 = &tip_rel;
        vec_sub_ba(&prev_rel, prev_tip, &D_001A4BE0.b[0x80]);
        vec_sub_ba(&tip_rel, &points[1], &D_001A4BE0.b[0x80]);
        func_L01_0044C280(p80, p90, p70, 0, 0.2f);
        vec_add_ab(&sweep_point, &sweep_point, &D_001A4BE0.b[0x80]);
        func_003D3CB0((int)&points[0], p80, 9, (M_3CC220 *)D_001A4BE0.ptr[0x25C0 / 4], damage_ptr);
        func_L01_0044C280(p80, p90, p70, 0, 0.4f);
        vec_add_ab(&sweep_point, &sweep_point, &D_001A4BE0.b[0x80]);
        func_003D3CB0((int)&points[0], p80, 9, (M_3CC220 *)D_001A4BE0.ptr[0x25C0 / 4], damage_ptr);
        func_L01_0044C280(p80, p90, p70, 0, 0.6f);
        vec_add_ab(&sweep_point, &sweep_point, &D_001A4BE0.b[0x80]);
        func_003D3CB0((int)&points[0], p80, 9, (M_3CC220 *)D_001A4BE0.ptr[0x25C0 / 4], damage_ptr);
        func_L01_0044C280(p80, p90, p70, 0, 0.8f);
        vec_add_ba(&sweep_point, &sweep_point, &D_001A4BE0.b[0x80]);
        func_003D3CB0((int)&points[0], p80, 9, (M_3CC220 *)D_001A4BE0.ptr[0x25C0 / 4], damage_ptr);
        func_003D3CB0((int)&points[0], prev_tip, 9, (M_3CC220 *)D_001A4BE0.ptr[0x25C0 / 4], damage_ptr);
    } else {
        func_003C4138(&pvars->f[0x604 / 4], 1.75f, 0.120000005f);
        func_003C4138(&pvars->f[0x608 / 4], 2.0f, 0.120000005f);
    }
    if (D_001A4BE0.i[0x1228 / 4] == 9 && draw_blade != 0) {
        func_L01_00404808(func_L01_003CF5E0, moby);
    }
    func_L01_003CF918((u8 *)moby);
}
/* localdecomp:end func_L01_003CEE90 */

/* localdecomp:start func_L01_003CF5E0 */
extern void func_L01_0043A778_003CF5E0(s32, s32, u8 *);
extern void func_L01_0043A6E0_003CF5E0(void *, s32, void *);
extern void func_L01_0040E620_003CF5E0(void *, void *, f32);
extern void func_L01_0040A8C0_003CF5E0(void *, void *, u32, s32, u32, u32, u32, u32, f32, f32, f32);
extern void func_L01_00408C98_003CF5E0(void *, s32, void *, void *, s32, s32, f32, s32, s32, s32);
__asm__(".extern D_L01_001DF25C_003CF5E0, 4");
__asm__(".extern D_L01_001DF260_003CF5E0, 4");
extern const u32 D_L01_001DF25C_003CF5E0;
extern s32 D_L01_001DF260_003CF5E0;

/* Draw callback of the hero item 9 moby: takes four points of the model, stretches the two pairs
   by the lengths in the pvars, draws a thin and a wide beam along each pair and then the trail
   ribbon from the stored tip positions. */
void func_L01_003CF5E0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 point0[4] __attribute__((aligned(16)));
    f32 point2[4] __attribute__((aligned(16)));
    f32 point1[4] __attribute__((aligned(16)));
    f32 point3[4] __attribute__((aligned(16)));
    f32 span0[4] __attribute__((aligned(16)));
    f32 span1[4] __attribute__((aligned(16)));
    f32 joint_matrix[16] __attribute__((aligned(16)));
    f32 w[4] __attribute__((aligned(16)));
    f32 phase;
    u8 *q;

    phase = *(f32 *)(pvars + 0x600) - 0.1f;
    *(f32 *)(pvars + 0x600) = phase;
    if (phase <= -8.0f) {
        *(f32 *)(pvars + 0x600) = phase + 8.0f;
    }
    func_L01_0043A778_003CF5E0((s32)moby, 0, (u8 *)point0);
    func_L01_0043A778_003CF5E0((s32)moby, 2, (u8 *)point2);
    func_L01_0043A778_003CF5E0((s32)moby, 1, (u8 *)point1);
    func_L01_0043A778_003CF5E0((s32)moby, 3, (u8 *)point3);
    vec_sub_ba(span0, point0, point1);
    func_L01_0040E620_003CF5E0(span0, span0, *(f32 *)(pvars + 0x608));
    vec_add_ba(point1, span0, point0);
    vec_sub_ba(span1, point2, point3);
    func_L01_0040E620_003CF5E0(span1, span1, *(f32 *)(pvars + 0x604));
    vec_add_ab(point3, span1, point2);
    func_L01_0043A6E0_003CF5E0(moby, 1, joint_matrix);
    *(vu0_q *)w = *(vu0_q *)joint_matrix;
    func_L01_0040E620_003CF5E0(w, w, -2.75f);
    *(vu0_q *)(pvars + 0x410) = *(vu0_q *)w;
    *(f32 *)(pvars + 0x41C) = 1.0f;
    *(vu0_q *)w = *(vu0_q *)joint_matrix;
    func_L01_0040E620_003CF5E0(w, w, 0.75f);
    *(vu0_q *)(pvars + 0x400) = *(vu0_q *)w;
    *(f32 *)(pvars + 0x40C) = 1.0f;
    q = pvars + 0x400;
    func_L01_0040A8C0_003CF5E0(point0, point1, D_L01_001DF25C_003CF5E0, 1, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0.035f, 0.45f, *(f32 *)(pvars + 0x600));
    func_L01_0040A8C0_003CF5E0(point2, point3, D_L01_001DF25C_003CF5E0, 1, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0.035f, 0.45f, *(f32 *)(pvars + 0x600));
    func_L01_0040A8C0_003CF5E0(point0, point1, D_L01_001DF25C_003CF5E0, 1, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0.08f, 0.75f, *(f32 *)(pvars + 0x600));
    func_L01_0040A8C0_003CF5E0(point2, point3, D_L01_001DF25C_003CF5E0, 1, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0.08f, 0.75f, *(f32 *)(pvars + 0x600));
    func_L01_00408C98_003CF5E0(q, D_L01_001DF260_003CF5E0, pvars, pvars + 0x200, *(s32 *)(pvars + 0x60C), *(s32 *)(pvars + 0x61C), *(f32 *)(pvars + 0x618), *(s32 *)(pvars + 0x610), *(s32 *)(pvars + 0x614), 5);
}
/* localdecomp:end func_L01_003CF5E0 */

/* localdecomp:start func_L01_003CF918 */
extern void func_003C2F58(u8 *, s32, f32 *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(f32 *, void *, f32);
extern void func_L01_0044C280_003CF918(void *, void *, void *, s32, f32);
extern void func_003C3FC0(void *, void *);
__asm__(".extern D_L01_001DF260_003CF918, 4");
extern s32 D_L01_001DF260_003CF918;
extern u8 D_001A4C60[];

/* Records the blade tip (model point 2 extended away from point 3) in the trail ring buffer in
   the pvars. Once two points exist it also inserts a point between the previous and new ones,
   turned around the hero's position so the trail follows an arc. */
void func_L01_003CF918(u8 *moby) {
    vu0_v4 tip;
    vu0_v4 mtx[4];
    vu0_v4 point2;
    vu0_v4 span;
    vu0_v4 zero;
    vu0_v4 tip_rel;
    vu0_v4 prev_rel;
    vu0_v4 mid_rel;
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(f32 *)(pvars + 0x618) = 0.0f;
    func_003C2F58(moby, 3, (f32 *)&tip);
    func_003C2EC0(moby, 3, mtx);
    func_003C2F58(moby, 2, (f32 *)&point2);
    vec_sub_ba(&span, &point2, &tip);
    func_0038CF68((f32 *)&span, &span, *(f32 *)(pvars + 0x604));
    vec_add_ab(&tip, &span, &point2);
    if (*(f32 *)(pvars + 0x618) == 0.0f) {
        s32 n = D_L01_001DF260_003CF918;
        *(s32 *)(pvars + 0x60C) = (*(s32 *)(pvars + 0x60C) + 1) % n;
        if (*(s32 *)(pvars + 0x61C) < n) {
            *(s32 *)(pvars + 0x61C) = *(s32 *)(pvars + 0x61C) + 1;
        }
    }
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    zero.w = 0.0f;
    if (*(s32 *)(pvars + 0x620) >= 2) {
        s32 n = D_L01_001DF260_003CF918;
        s32 i = (*(s32 *)(pvars + 0x60C) - 1 + n) % n;
        vec_sub_ab(&tip_rel, &tip, D_001A4C60);
        vec_sub_ba(&prev_rel, pvars + i * 16, D_001A4C60);
        func_L01_0044C280_003CF918(&mid_rel, &prev_rel, &tip_rel, 0, 0.5f);
        func_003C3FC0(pvars + 0x200 + *(s32 *)(pvars + 0x60C) * 16, &zero);
        vec_add_ba(pvars + *(s32 *)(pvars + 0x60C) * 16, &mid_rel, D_001A4C60);
        *(s32 *)(pvars + 0x60C) = (*(s32 *)(pvars + 0x60C) + 1) % D_L01_001DF260_003CF918;
    }
    func_003C3FC0(pvars + 0x200 + *(s32 *)(pvars + 0x60C) * 16, &zero);
    *(s128 *)(pvars + *(s32 *)(pvars + 0x60C) * 16) = *(s128 *)&tip;
}
/* localdecomp:end func_L01_003CF918 */
