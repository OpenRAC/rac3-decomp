#include "common.h"

/* localdecomp:start func_L18_00322F80 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00322F80;
extern s32 func_L01_00459590(void *, void *, f32);
extern void func_L01_0044AF78(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 *func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Explosion at a point (the moby's position when at is null): flying pieces, fewer the farther
   it is from view and none when off screen, plus the fireball itself. */
void func_L18_00322F80(u8 *moby, void *direction, void *at, f32 a, f32 b) {
    V_00322F80 *center = at;
    V_00322F80 sphere;
    f32 view_distance;
    s32 pieces_a, pieces_b, pieces_c;

    if (center == 0) {
        center = (V_00322F80 *)(moby + 0x10);
    }
    sphere = *center;
    sphere.w = a;
    if (func_L01_00459590(&sphere, &view_distance, 128.0f) >= 0) {
        pieces_a = 10;
        pieces_b = 3;
        pieces_c = 9;
        if (64.0f < view_distance) {
            pieces_a = 0;
            pieces_b = 1;
            pieces_c = 1;
        } else if (32.0f < view_distance) {
            pieces_a = 5;
            pieces_c = 1;
        }
        func_L01_0044AF78(moby, direction, center, a, b, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, pieces_a, pieces_b, pieces_c, 0, 1, 1, -1, 0, 0x1010001);
    }
    func_L01_003303B8(center, 0, 3, 3, 6, 10, 3, 0, 1.5f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                      0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
}
/* localdecomp:end func_L18_00322F80 */

/* localdecomp:start func_L18_00323178 */
typedef struct {
    u8 p0[0x20]; u8 b20; u8 p21[0x89]; s16 hAA;
} M_00323178;
extern M_00323178 *D_L18_001EAA98 __attribute__((section(".data")));
extern void (**func_L01_0043B568(s32, s32, s32))(void);
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* Line collision test with the listed mobys included, run between the two hooks of class 0x1E6F.
   A hit on moby class 0x186D puts it in state 4. Returns what the line test returns. */
s32 func_L18_00323178(s32 a0, void *a1, void *a2, s32 a3, void *a4, s32 a5) {
    void (**hooks)(void) = func_L01_0043B568(0x1E6F, 0, 0xC);
    s32 hit;
    if (hooks != 0) {
        hooks[1]();
    }
    func_L01_004CB320();
    hit = func_003D3CB0(a1, a2, a3, a4, a5);
    if (hit != 0) {
        M_00323178 *hit_moby = D_L18_001EAA98;
        if (hit_moby != 0 && hit_moby->hAA == 0x186D && hit_moby->b20 != 2 && hit_moby->b20 != 5) {
            hit_moby->b20 = 4;
        }
    }
    func_L01_004CB358();
    if (hooks != 0) {
        hooks[2]();
    }
    return hit;
}
/* localdecomp:end func_L18_00323178 */

/* localdecomp:start func_L18_00323278 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00323278;
typedef struct {
    u8 p0[0x10]; V_00323278 v10; V_00323278 v20; u8 *w30; s32 w34; f32 f38; f32 f3C; f32 f40; f32 f44;
    f32 f48; f32 f4C; f32 f50; f32 f54; u8 p58[4]; f32 f5C; s32 w60; s32 w64;
} P_00323278;
typedef struct { u8 p0[0x24]; f32 f24; } C_00323278;
typedef struct {
    u8 p0[0x10]; V_00323278 pos; u8 b20; u8 p21[3]; C_00323278 *cls; u8 p28[4]; f32 f2C; u8 b30; u8 b31; s16 h32;
    u8 p34[0x34]; P_00323278 *vars; u8 p6C[0x88]; f32 fF4; f32 fF8;
} M_00323278;
typedef struct { u8 p0[0x10]; V_00323278 pos; } H_00323278;
typedef struct { u8 p0[0x25C0]; H_00323278 *hero; } G_00323278;
typedef struct { u8 p0[0x18]; H_00323278 *w18; u8 p1C[4]; V_00323278 v20; u8 p30[0x10]; V_00323278 v40; } T_00323278;
extern G_00323278 D_001A4BE0;
extern T_00323278 D_L18_001EAA80;
extern M_00323278 *func_003C24B0(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_003C7C38(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L18_00323178(s32, void *, void *, s32, void *, s32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_L01_0040E790(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L18_00322F80(u8 *, void *, void *, f32, f32);
extern void func_003C2880(void *);

/* Spawns the spiral shot (class 0x15A5) at position at, aimed at to, with random spin rates and
   phases. If something already stands between the hero and the muzzle it explodes at once and 0
   is returned; otherwise returns the moby. */
M_00323278 *func_L18_00323278(u8 *owner, V_00323278 *at, V_00323278 *to, s32 extra_word, s32 extra_word2, f32 f12, f32 f13, f32 f14, f32 f15) {
    M_00323278 *moby;
    P_00323278 *pvars;
    V_00323278 from_hero;
    V_00323278 forward;
    V_00323278 bounce_dir;
    T_00323278 *collision;

    moby = func_003C24B0(0x15A5, 0x80);
    if (moby == 0) {
        return 0;
    }
    moby->b30 = 0xFF;
    moby->fF8 = f12;
    moby->fF4 = f13;
    moby->h32 = 0xFF;
    moby->b31 = 1;
    moby->b20 = 0;
    moby->f2C = moby->cls->f24 * 0.25f;
    pvars = moby->vars;
    pvars->w30 = owner;
    pvars->w64 = extra_word2;
    moby->pos = *at;
    pvars->v20 = *at;
    pvars->v10 = *to;
    pvars->f50 = func_003824E0(-0.007736f, 0.007736f);
    pvars->f54 = func_003824E0(-0.019248f, 0.019248f);
    pvars->f38 = f14;
    pvars->f5C = f15;
    pvars->f3C = 0;
    pvars->f40 = 0;
    pvars->f44 = 0;
    pvars->f48 = func_003824E0(-0.785398f, 0.785398f);
    pvars->f4C = func_003824E0(-0.785398f, 0.785398f);
    pvars->w60 = extra_word;
    pvars->w34 = 0xD0;
    func_003C7C38(moby);
    func_003A52A0(0, 0, moby);
    from_hero = D_001A4BE0.hero->pos;
    from_hero.z = at->z;
    if (func_L18_00323178(-1, &from_hero, at, 0, pvars->w30, 0) != 0) {
        collision = &D_L18_001EAA80;
        if (collision->w18 == 0 || (collision->w18 != D_001A4BE0.hero && collision->w18 != (H_00323278 *)pvars->w30)) {
            moby->pos = collision->v20;
            func_00382760(&forward, pvars->f38, moby->fF8, -moby->fF4);
            func_L01_0040E790(&bounce_dir, &forward, &collision->v40);
            func_0038CF68(&bounce_dir, &bounce_dir, 0.0400000028f);
            func_L18_00322F80((u8 *)moby, &bounce_dir, 0, 0.0f, 0.0f);
            func_003C2880(moby);
            return 0;
        }
    }
    return moby;
}
/* localdecomp:end func_L18_00323278 */

/* localdecomp:start func_L18_00323518 */
#include "vu0.h"
typedef struct { u8 p0[0x38]; f32 f38; } P_00323518;
typedef struct { u8 p0[0x10]; vu0_v4 pos; u8 p20[0x48]; P_00323518 *vars; } M_00323518;
extern u8 *D_L18_00221174 __attribute__((section(".data")));
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0013D3E0(void);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Emits one particle of the shot's trail somewhere along dir behind the moby, randomly either a
   dark large one or a lighter smaller one. */
void func_L18_00323518(M_00323518 *moby, vu0_v4 *forward) {
    P_00323518 *pvars = moby->vars;
    vu0_v4 velocity;
    vu0_v4 pos;
    f32 size;
    s32 ember_arg;
    s32 alpha;
    s32 color;
    u8 *ember;

    size = func_003824E0(200.0f, 1000.0f);
    ember_arg = func_L01_00443A18(1.0f, 3.0f);
    pos = (vu0_v4){0};
    pos.x = func_003824E0(-1.0f, 1.0f);
    pos.y = func_003824E0(-1.0f, 1.0f);
    pos.z = func_003824E0(-1.0f, 1.0f);
    velocity = pos;
    func_0038CF68(&velocity, &velocity, func_003824E0(0.1f, 0.2f) * 0.0200000014f);
    func_0038CF68(&pos, forward, -func_003824E0(0.002f, 0.0200000014f));
    vec_add_ba(&velocity, &velocity, &pos);
    func_0038CF68(&pos, forward, func_003824E0(0.0f, 1.0f) * pvars->f38);
    vec_add_ba(&pos, &pos, &moby->pos);
    if (func_0013D3E0() & 1) {
        alpha = 0x40;
        color = 0;
        size += size;
    } else {
        color = 0x406080;
        alpha = 0x7F;
    }
    ember = func_L01_0046A610(&pos, &velocity, (func_00382498(0x1C, 0x28) * 5 + 2) / 6, alpha, color, ember_arg, 273000.0f, size, 1.0f, 0.0f, 0.0f);
    if (ember != 0) {
        ember[2] = *D_L18_00221174;
        ember[3] = alpha == 0x7F ? 0x48 : 0x44;
    }
}
/* localdecomp:end func_L18_00323518 */

/* localdecomp:start func_L18_00323760 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad0[0xAA]; s16 xAA; } T_00323760;
typedef struct { u8 pad0[0x24]; f32 x24; } U_00323760;
typedef struct {
    u8 pad0[0x10]; u128_t x10; u128_t x20; T_00323760 *x30; u8 x34[4]; f32 x38; f32 x3C; f32 x40; f32 x44;
    u8 pad48[0x5C - 0x48]; f32 x5C; s32 x60;
} M_00323760;
typedef struct {
    u8 pad0[0x10]; u128_t x10; u8 pad20[4]; U_00323760 *x24; u8 pad28[4]; f32 x2C; u8 pad30; u8 x31; u8 pad32[0x68 - 0x32];
    M_00323760 *x68; u8 pad6C[0xAA - 0x6C]; u16 xAA; u8 padAC[0xF4 - 0xAC]; f32 xF4; f32 xF8;
} O_00323760;
typedef struct {
    u128_t x0; void *x10; s32 x14; u8 x18; u8 x19; u16 x1A; f32 x1C; s32 x20; u8 pad24[4]; s32 x28; u8 pad2C[4];
} S_00323760;
typedef struct { u8 pad0[0x18]; T_00323760 *x18; s32 x1C; u128_t x20; u8 pad30[0x10]; u128_t x40; } G_00323760;
__asm__(".extern D_L18_001DC7A4, 4");
__asm__(".extern D_L18_001DC7A8, 4");
__asm__(".extern D_L18_001DC7AC, 4");
__asm__(".extern D_L18_001DC7B0, 4");
extern f32 D_L18_001DC7A4;
extern f32 D_L18_001DC7A8;
extern f32 D_L18_001DC7AC;
extern f32 D_L18_001DC7B0;
extern void func_L18_00323B20(u8 *);
extern void func_L01_00404A10(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_L18_00457C10(f32, f32, f32, f32, f32, f32 *);
extern f32 func_0038CED8(void *);
extern f32 func_0038CEA8(void *);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038CFB8(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C2880(void *);
extern s32 func_0038CAD0(void *);

/* Update of the spiral shot: turns towards its aim point, advances, and tests the path with a
   damaging line check. It explodes when it hits something and is removed when it leaves the
   world or its time runs out. */
void func_L18_00323760(O_00323760 *moby) {
    M_00323760 *pvars;
    u128_t segment[2];
    vu0_v4 to_aim;
    S_00323760 damage_info;
    vu0_v4 bounce_dir;
    s32 hit;
    T_00323760 *hit_moby;
    T_00323760 *hit_moby2;
    u128_t *hit_pos;
    vu0_v4 *bounce_ptr;
    u128_t *pos;
    f32 blast_size;

    if (moby == 0 || (pvars = moby->x68) == 0) {
        return;
    }
    moby->x2C += (moby->x24->x24 - moby->x2C) * 0.0600000024f;
    pvars->x38 += (D_L18_001DC7A4 - pvars->x38) * 0.120000005f * 1.44f;
    func_L01_00404A10(func_L18_00323B20, moby);
    vec_sub_ba(&to_aim, &pvars->x10, &moby->x10);
    moby->xF8 = func_L18_00457C10(moby->xF8, func_0038D160(to_aim.x, to_aim.y),
                               D_L18_001DC7AC, D_L18_001DC7A8, D_L18_001DC7B0, &pvars->x3C);
    moby->xF4 = func_L18_00457C10(moby->xF4, -func_0038D160(func_0038CED8(&to_aim), to_aim.z),
                               D_L18_001DC7AC, D_L18_001DC7A8, D_L18_001DC7B0, &pvars->x40);
    vec_sub_ab(&to_aim, &pvars->x10, &pvars->x20);
    if (func_0038CEA8(&to_aim) < 6.0f) {
        pvars->x44 *= func_0038CEA8(&to_aim) / 6.0f;
    } else {
        pvars->x44 += 0.120000005f;
    }
    func_00382760(&segment[1], pvars->x38, moby->xF8, -moby->xF4);
    if (moby->x31 != 0) {
        func_L18_00323518((M_00323518 *)moby, (vu0_v4 *)&segment[1]);
    }
    pos = &moby->x10;
    segment[0] = moby->x10;
    vec_add_ab(&pvars->x20, &pvars->x20, &segment[1]);
    moby->x10 = pvars->x20;
    if (((f32 *)&moby->x10)[0] < 0.0f || ((f32 *)&moby->x10)[1] < 0.0f || ((f32 *)&moby->x10)[2] < 0.0f) {
        func_003C2880(moby);
        return;
    }
    damage_info.x10 = moby;
    damage_info.x14 = 0x1030001;
    damage_info.x1C = pvars->x5C;
    damage_info.x20 = 1;
    damage_info.x0 = segment[1];
    func_0038CFB8(&damage_info, &damage_info, 1.0f);
    ((f32 *)&damage_info.x0)[2] = 1.0f;
    ((f32 *)&damage_info.x0)[3] = 5627.9248f;
    damage_info.x18 = 3;
    damage_info.x19 = 3;
    damage_info.x1A = moby->xAA;
    damage_info.x28 = pvars->x60;
    hit = func_L18_00323178(-1, segment, pos, 0, pvars->x30, (s32)&damage_info);
    if (hit != 0) {
        hit_moby = ((G_00323760 *)&D_L18_001EAA80)->x18;
        if ((hit_moby != 0 && hit_moby != pvars->x30 && hit_moby->xAA != 0x15A5) || ((G_00323760 *)&D_L18_001EAA80)->x1C > 0) {
            hit_pos = &((G_00323760 *)&D_L18_001EAA80)->x20;
            moby->x10 = *hit_pos;
            func_00382760(&segment[1], pvars->x38, moby->xF8, -moby->xF4);
            bounce_ptr = &bounce_dir;
            func_L01_0040E790((f32 *)bounce_ptr, (f32 *)&segment[1], (f32 *)&((G_00323760 *)&D_L18_001EAA80)->x40);
            func_0038CF68(bounce_ptr, bounce_ptr, 0.0400000028f);
            blast_size = 1.5f;
            hit_moby2 = ((G_00323760 *)&D_L18_001EAA80)->x18;
            if (hit_moby2 != 0 && hit_moby2 != pvars->x30 && hit_moby2->xAA != 0x15A5) {
                blast_size = 2.5f;
            }
            func_L18_00322F80((u8 *)pvars->x30, bounce_ptr, pos, blast_size, pvars->x5C);
            func_003C2880(moby);
            return;
        }
    }
    if (func_0038CAD0(pvars->x34) != 0) {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L18_00323760 */
