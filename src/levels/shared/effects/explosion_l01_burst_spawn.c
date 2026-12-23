#include "common.h"

typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} V_3B9B00;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3B9B00 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_3B9B00;
typedef struct { u8 b[256]; } C_3B9B00;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} V_3B9D08;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3B9D08 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_3B9D08;
typedef struct { u8 b[256]; } C_3B9D08;
typedef struct {
    u8 pad0[28];
    f32 f28;
    u8 pad1[104];
    f32 f136;
    u8 pad2[28];
    s32 i168;
    u8 pad3[4];
    u8 v176[16];
} V_003B9F08;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 b33;
    u8 pad1[15];
    u8 b49;
    u8 pad2[2];
    u16 h52;
    u8 pad3[50];
    V_003B9F08 *vars;
    u8 pad4[62];
    s16 oclass;
    u8 pad5[84];
} M_003B9F08;
typedef struct {
    u8 pad0[28];
    f32 f28;
    u8 pad1[104];
    f32 f136;
    u8 pad2[28];
    s32 i168;
    u8 pad3[4];
    u8 v176[16];
} V_003BA0F8;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 b33;
    u8 pad1[15];
    u8 b49;
    u8 pad2[2];
    u16 h52;
    u8 pad3[50];
    V_003BA0F8 *vars;
    u8 pad4[62];
    s16 oclass;
    u8 pad5[84];
} M_003BA0F8;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} V_3BA2E8;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3BA2E8 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_3BA2E8;
typedef struct { u8 b[256]; } C_3BA2E8;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} V_3BA4F0;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3BA4F0 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_3BA4F0;
typedef struct { u8 b[256]; } C_3BA4F0;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} V_3BA6D0;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3BA6D0 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_3BA6D0;
typedef struct { u8 b[256]; } C_3BA6D0;
typedef struct {
    u8 pad0[28];
    f32 phase;
    u8 pad20[136 - 32];
    f32 size;
    u8 pad8C[168 - 140];
    s32 range;
    u8 padAC[4];
    u8 trail0[32];
    u8 trail1[32];
} Vars_003BA8B0;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 group;
    u8 pad22[49 - 34];
    u8 visible;
    u8 pad32[2];
    u16 flags;
    u8 pad36[104 - 54];
    Vars_003BA8B0 *vars;
    u8 pad6C[170 - 108];
    s16 oclass;
    u8 padAC[84];
} Moby_003BA8B0;
typedef struct {
    u8 pad[0x1C];
    f32 f1C;
    u8 pad2[0x88 - 0x20];
    f32 f88;
    u8 pad3[0xA8 - 0x8C];
    int xA8;
    u8 pad4[0xB0 - 0xAC];
    u8 xB0[4];
} S_3BAAD8v;
typedef struct {
    u8 pad[0x20];
    u8 b20;
    u8 b21;
    u8 pad2[0x31 - 0x22];
    u8 b31;
    u8 pad3[0x34 - 0x32];
    u16 h34;
    u8 pad4[0x68 - 0x36];
    S_3BAAD8v *v;
    u8 pad5[0xAA - 0x6C];
    s16 hAA;
} S_3BAAD8m;

typedef struct {
    u8 pad[0x24];
    f32 f24;
} P_003B8B50;
typedef struct {
    u8 pad[0xC];
    s32 iC;
    u8 pad2[0xAC - 0x10];
    s16 hAC;
} V_003B8B50;
typedef struct {
    u8 pad[0x20];
    u8 b20;
    u8 b21;
    u8 pad2[0x24 - 0x22];
    P_003B8B50 *p24;
    u8 pad3[0x2C - 0x28];
    f32 f2C;
    u8 pad4[0x34 - 0x30];
    u16 h34;
    u8 pad5[0x68 - 0x36];
    V_003B8B50 *v;
    u8 pad6[0xAA - 0x6C];
    s16 hAA;
} M_003B8B50;

typedef struct {
    u8 pad0[0x84];
    s16 h84;
    u8 pad86[0x9C - 0x86];
    s32 i9C;
} V_003BB258;
typedef struct {
    u8 pad0[0x68];
    V_003BB258 *vars;
    u8 pad6C[0x78 - 0x6C];
    s32 i78;
    u8 pad7C[0xAA - 0x7C];
    s16 hAA;
} M_003BB258;

/* localdecomp:start func_L01_003B84E8 */
/* Does nothing. */
void func_L01_003B84E8(void) {

}
/* localdecomp:end func_L01_003B84E8 */

/* localdecomp:start func_L01_003B84F0 */
#include "vu0.h"
extern f32 D_L01_001DE7CC_003B84F0;
__asm__(".extern D_L01_001DE7CC_003B84F0, 4");
extern s32 D_L01_001DE7D4_003B84F0;
__asm__(".extern D_L01_001DE7D4_003B84F0, 4");
extern f32 D_L01_001DE7D8_003B84F0;
__asm__(".extern D_L01_001DE7D8_003B84F0, 4");
extern f32 D_L01_001DE7DC_003B84F0;
__asm__(".extern D_L01_001DE7DC_003B84F0, 4");
extern f32 D_L01_001DE7E0_003B84F0;
__asm__(".extern D_L01_001DE7E0_003B84F0, 4");
extern f32 D_L01_001DE7E8_003B84F0;
__asm__(".extern D_L01_001DE7E8_003B84F0, 4");
extern f32 D_L01_001DE7EC_003B84F0;
__asm__(".extern D_L01_001DE7EC_003B84F0, 4");
extern u8 D_L01_00221098_003B84F0[];
__asm__(".extern D_L01_00221098_003B84F0, 16");
extern void func_00382580(void *, f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_003D8E60_003B84F0(void *, void *, f32, s32, f32, s32, f32, s32, s32, s32, s32);
extern u8 *func_L01_00475C60_003B84F0(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_L01_003303B8_003B84F0(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Spawns an explosion burst at a position: a large flash, a full explosion one time in
   explosion_odds, and sprite_count spinning sprites with smaller orange ones mixed in. scale
   scales the sizes. */
void func_L01_003B84F0(void *position, s32 sprite_count, s32 a, s32 explosion_odds, s32 base_life, f32 scale) {
    u8 velocity[0x10];
    u8 *particle;
    s32 spin;
    f32 start_size, end_size, size;
    s32 life;
    u8 *textures;

    func_00382580(velocity, D_L01_001DE7CC_003B84F0 * 0.5f * 0.020000001f, D_L01_001DE7CC_003B84F0 * 0.020000001f);
    func_L01_003D8E60_003B84F0(position, velocity, -1e+05f, D_L01_001DE7D4_003B84F0, scale * 3.5f, 7, -5.0f, 5, sprite_count, a, 0);
    if (explosion_odds > 0) {
        if (func_00382468(explosion_odds) == 0) {
            func_L01_003303B8_003B84F0(position, scale, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (sprite_count > 0) {
        textures = D_L01_00221098_003B84F0;
        do {
            func_00382580(velocity, D_L01_001DE7D8_003B84F0 * 0.5f * 0.020000001f, D_L01_001DE7D8_003B84F0 * 0.020000001f);
            life = (base_life * 5 + 2) / 6;
            spin = func_00382498(-2, 2);
            size = D_L01_001DE7E0_003B84F0 * scale * 210000.0f;
            particle = func_L01_00475C60_003B84F0(position, velocity, life, spin, 0x7F407FFF, 0x407FFF, size, size,
                func_003824E0(D_L01_001DE7E8_003B84F0 * 0.6f, D_L01_001DE7E8_003B84F0), 0);
            if (particle != 0) {
                particle[9] = 0xF2;
                particle[2] = (*(u8 **)(textures + 0x184))[3];
            }
            if (func_00382468(5) == 0) {
                func_0038CE20(velocity, velocity, D_L01_001DE7DC_003B84F0);
                *(f32 *)(velocity + 8) = fabs_asm(*(f32 *)(velocity + 8));
                spin = func_00382498(-2, 2);
                start_size = D_L01_001DE7E0_003B84F0 * scale * 0.4f * 210000.0f;
                end_size = D_L01_001DE7E0_003B84F0 * scale * 0.04f * 210000.0f;
                particle = func_L01_00475C60_003B84F0(position, velocity, life, spin, 0x7F0048FF, 0x48FF, start_size, end_size,
                    func_003824E0(D_L01_001DE7EC_003B84F0 * 0.6f, D_L01_001DE7EC_003B84F0), 0);
                if (particle != 0) {
                    particle[9] = 0xF2;
                    particle[2] = (*(u8 **)(textures + 0x184))[3];
                }
            }
            sprite_count--;
        } while (sprite_count != 0);
    }
}
/* localdecomp:end func_L01_003B84F0 */

/* localdecomp:start func_L01_003B8878 */
extern void func_00382580(void *, f32, f32);
extern s32 func_0038DC20(f32 *, f32);
extern void func_L01_003B84F0(void *, s32, s32, s32, s32, f32);
extern s32 D_L01_001DE7E4;
__asm__(".extern D_L01_001DE7E4, 4");

/* If the moby's surroundings are in view, spawns two explosion bursts at random points near it.
   lift raises them, spread scatters them around the moby and jitter around each other, all times
   scale. */
void func_L01_003B8878(void *moby_ptr, f32 lift, f32 spread, f32 jitter, f32 scale, s32 sprite_count, s32 a, s32 explosion_odds) {
    u8 *moby = moby_ptr;
    vu0_v4 sphere, center, point;
    f32 lift_scaled, spread_scaled, jitter_scaled;
    s32 i;

    a = (a == 0x1FF) ? 0xFF : a;
    lift_scaled = lift * scale;
    spread_scaled = spread * scale;
    jitter_scaled = jitter * scale;
    *(vu0_q *)&sphere = *(vu0_q *)(moby + 0x10);
    sphere.w = scale + scale;
    if (func_0038DC20((f32 *)&sphere, a > 128 ? (f32)a : 128.0f) >= 0) {
        func_00382580(&center, spread_scaled * 0.8f, spread_scaled * 1.2f);
        center.z += lift_scaled;
        vec_add_ab(&center, &center, moby + 0x10);
        for (i = 1; i >= 0; i--) {
            func_00382580(&point, jitter_scaled * 0.15f, jitter_scaled);
            vec_add_ab(&point, &center, &point);
            func_L01_003B84F0(&point, sprite_count, a, explosion_odds, D_L01_001DE7E4, scale * 0.04f);
        }
    }
}
/* localdecomp:end func_L01_003B8878 */

/* localdecomp:start func_L01_003B89F8 */
extern s16 *D_L01_0021DE20[];
extern int D_L01_001E0058;
extern int D_L01_001E001C;

/* Shows (show non-zero) or hides every member of the rail group controller's moby group. */
void func_L01_003B89F8(void *self, s32 show) {
    M_3B9B00 *group = (M_3B9B00 *)self;
    s16 *entry;
    M_3B9B00 *member;

    for (entry = D_L01_0021DE20[group->b21];
         group->b21 != 255 && group->b21 <= D_L01_001E0058 && entry != 0 &&
         (entry[-1] >= 0 || entry == D_L01_0021DE20[group->b21]); entry++) {
        member = (M_3B9B00 *)(D_L01_001E001C + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        if (show == 0) {
            if ((*(u8 *)&member->h34 ^ 1) & 1) {
                member->b31 = 0;
                member->h34 |= 1;
            }
        } else if (member->h34 & 1) {
            member->h34 &= 0xFFFE;
            member->b31 = 1;
        }
    }
}
/* localdecomp:end func_L01_003B89F8 */

/* localdecomp:start func_L01_003B8AD8 */
extern s32 D_001D545C;
extern s32 D_L01_001E6DB0[];
extern s32 func_L01_004BA800(void);
extern void func_L01_003B89F8(void *a0, s32 a1);

/* In the given level, hides the rail group while the given cutscene plays and shows it again
   when no cutscene is running. */
void func_L01_003B8AD8(void *self, s32 level, s32 cutscene) {
    if (D_001D545C == level) {
        if (func_L01_004BA800() != 0) {
            if (D_L01_001E6DB0[0] == cutscene) {
                func_L01_003B89F8(self, 0);
            }
        } else {
            func_L01_003B89F8(self, 1);
        }
    }
}
/* localdecomp:end func_L01_003B8AD8 */

/* localdecomp:start func_L01_003B8B50 */
extern f32 D_001A4C68[];
extern s32 D_L01_001F3F40[];
extern u8 D_L01_001E29C0[];
extern s16 *D_L01_0021DE20[];
extern int D_L01_001E001C;
extern int D_L01_001E0058;
extern s32 func_L01_00445F40(void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003C7C38(void *);
extern void func_L01_003B8E60(void *, s32);
extern s32 func_L01_00456500(void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_003B9BB8(void *);
extern void func_L01_003BB2E0(void *);
extern void func_L01_00404808(void (*)(void *), void *);

/* Update of a rail group controller: sets up its members, then each frame moves them and queues
   their exhaust drawing. A shape group at +0xC can switch the whole group off (state 2) and back
   on. */
void func_L01_003B8B50(M_003B8B50 *self) {
    V_003B8B50 *vars = self->v;

    if (self->h34 & 2) {
        return;
    }
    if (self->hAA != 0x1D3E && *(u8 *)0x1D5476 != 0) {
        func_L01_00445F40(self, 0x1D3E);
        self->f2C = self->p24->f24 * 1.5f;
        func_003C3A10(self, 5, 0, 0);
        func_003C7C38(self);
    }
    if (D_001D545C == 9) {
        if (D_L01_001F3F40[0] != 2) {
            return;
        }
    } else if (D_L01_001F3F40[0] != 0) {
        return;
    }
    func_L01_003B8AD8(self, 9, 1);
    func_L01_003B8AD8(self, 0x16, 0);
    switch (self->b20) {
    case 0:
        func_L01_003B8E60(self, self->b21);
        vars->hAC = 0;
        break;
    case 1:
        if (vars->iC != -1 && func_L01_00456500(D_L01_001E29C0, vars->iC) != 0) {
            s16 *entry;
            u8 *member;

            entry = D_L01_0021DE20[self->b21];
            while (self->b21 != 0xFF && self->b21 <= D_L01_001E0058 && entry != 0 &&
                   ((entry != 0 && entry[-1] >= 0) || entry == D_L01_0021DE20[self->b21])) {
                member = (u8 *)(D_L01_001E001C + ((*entry & 0x7FFF) << 8));
                if (member == 0)
                    break;
                member[0x31] = 0;
                *(u16 *)(member + 0x34) |= 1;
                entry++;
            }
            func_L01_004450F0(self, 2, -1);
        }
        func_L01_003B9BB8(self);
        if (D_001D545C != 13 || !(89.0f < D_001A4C68[0]))
            func_L01_00404808(func_L01_003BB2E0, self);
        break;
    case 2:
        if (func_L01_00456500(D_L01_001E29C0, vars->iC) == 0) {
            s16 *entry;
            u8 *member;

            entry = D_L01_0021DE20[self->b21];
            while (self->b21 != 0xFF && self->b21 <= D_L01_001E0058 && entry != 0 &&
                   ((entry != 0 && entry[-1] >= 0) || entry == D_L01_0021DE20[self->b21])) {
                member = (u8 *)(D_L01_001E001C + ((*entry & 0x7FFF) << 8));
                if (member == 0)
                    break;
                member[0x31] = 1;
                *(u16 *)(member + 0x34) &= 0xFFFE;
                entry++;
            }
            func_L01_004450F0(self, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L01_003B8B50 */

/* localdecomp:start func_L01_003B8E60 */
/* rac2's twin is InitRailGroupMembers (OpenRAC/rac2-decomp, L02_0038BD00-g8.c): the copy loops walk
   scaled/walker, the destination and the source with pointers as there (its qcopy is a plain copy here). */
typedef int u128_3B8E60 __attribute__((mode(TI)));
typedef union {
    u128_3B8E60 q;
    f32 f[4];
} R_3B8E60;
extern u8 *D_L01_0021F6C0[];
extern u8 D_001D5470_003B8E60[8];
__asm__(".extern D_001D5470_003B8E60, 16");
__asm__(".extern D_L01_001DE780, 4");
extern s32 D_L01_001DE780;
extern s32 D_L01_001DE780_003B8E60[2];
__asm__(".extern D_L01_001DE780_003B8E60, 16");
__asm__(".extern D_L01_001DE788, 4");
extern f32 D_L01_001DE788;
extern f32 D_L01_001DE788_003B8E60[2];
__asm__(".extern D_L01_001DE788_003B8E60, 16");
extern u128_3B8E60 D_L01_001DE7F0[];
extern u128_3B8E60 D_L01_001DE820[];
extern u128_3B8E60 D_L01_001DE840[];
extern u128_3B8E60 D_L01_001DE860[];
extern u128_3B8E60 D_L01_001DE8A0[];
extern u128_3B8E60 D_L01_001DE8C0[];
extern f32 func_0038CF00(void *, void *);
extern f32 func_00382538(void);
extern f32 func_L01_00443A18(f32, f32);

/* Sets up the members of the given rail group on the controller's spline: shuffles their order,
   spaces them along it, randomizes bobbing and roll, and fills in each class's exhaust and glow
   offsets scaled to the member's size. */
void func_L01_003B8E60(void *self, s32 group) {
    s16 *entry;
    u8 *spline;
    u8 *member;
    u8 *vars;
    u8 *r;
    f32 segment_length;
    f32 inv_length;
    f32 point_count;
    f32 fc;
    f32 bob_amplitude;
    f32 bob_speed_base;
    f32 q;
    f32 k55;
    f32 km55;
    f32 km16;
    f32 km015;
    f32 k10;
    f32 k20;
    f32 km50;
    s32 slot;
    s32 member_count;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s16 tmp;
    R_3B8E60 offsets[10];
    R_3B8E60 *scaled;

    entry = D_L01_0021DE20[group];
    if (entry == 0) {
        return;
    }
    *(u8 *)((u8 *)self + 0x30) = 0xff;
    vars = *(u8 **)((u8 *)self + 0x68);
    spline = D_L01_0021F6C0[*(s32 *)vars];
    segment_length = func_0038CF00(spline + 0x10, spline + 0x20);
    point_count = *(s32 *)spline;
    inv_length = 1.0f / segment_length;
    segment_length = func_0038CF00(spline + 0x10, spline + *(s32 *)spline * 16);
    *(s16 *)(vars + 0x80) = segment_length < 5.0f;
    *(f32 *)(vars + 0x14) = *(f32 *)(vars + 8) * 0.020000001f * inv_length;
    *(u8 **)(vars + 0x70) = spline;
    entry = D_L01_0021DE20[group];
    i = 0;
    member_count = 1;
    while (!(entry[i] & 0x8000)) {
        if (i > 0) {
            j = func_00382468(i);
            tmp = entry[j];
            entry[j] = entry[i];
            entry[i] = tmp;
        }
        i++;
        member_count++;
    }
    bob_amplitude = (f32)*(s32 *)spline * 0.400000006f / (f32)member_count;
    bob_speed_base = *(f32 *)(vars + 0x14) * 0.25f / bob_amplitude;
    entry = D_L01_0021DE20[group];
    slot = member_count - 1;
    k20 = 2.0f;
    k10 = 1.0f;
    km16 = -1.60000002f;
    km015 = -0.150000006f;
    km50 = -5.0f;
    k55 = 5.5f;
    km55 = -5.5f;
    do {
        member = (u8 *)(D_L01_001E001C + ((*(u16 *)entry & 0x7fff) << 8));
        vars = *(u8 **)(member + 0x68);
        if (member != self) {
            *(u16 *)(member + 0x34) |= 2;
        }
        if (*(s16 *)(member + 0xaa) != 0x1d3e && D_001D5470_003B8E60[6] != 0) {
            func_L01_00445F40(member, 0x1d3e);
            *(f32 *)(member + 0x2c) = *(f32 *)(*(u8 **)(member + 0x24) + 0x24) * 1.5f;
            func_003C3A10(member, 5, 0, 0);
            func_003C7C38(member);
        }
        *(f32 *)(vars + 0x10) = (f32)slot / (f32)member_count * point_count;
        *(f32 *)(vars + 0x8c) = bob_amplitude;
        *(f32 *)(vars + 0x94) = bob_speed_base * func_003824E0(0.75f, 1.25f);
        *(f32 *)(vars + 0x90) = func_00382538();
        qzero(vars + 0x20);
        *(s16 *)(vars + 0x82) = 1;
        *(f32 *)(vars + 0x28) = *(f32 *)(vars + 4) * func_L01_00443A18(0.5f, 1.0f);
        *(s16 *)(vars + 0x86) = (func_00382498(D_L01_001DE780, D_L01_001DE780_003B8E60[1]) * 5 + 2) / 6;
        *(f32 *)(vars + 0x78) = func_00382538();
        *(f32 *)(vars + 0x7c) = func_L01_00443A18(D_L01_001DE788, D_L01_001DE788_003B8E60[1]) * 0.0174532924f * 0.020000001f;
        *(f32 *)(vars + 0x88) = *(f32 *)(member + 0x2c) / *(f32 *)(*(u8 **)(member + 0x24) + 0x24);
        *(s32 *)(vars + 0x18) = -1;
        *(s32 *)(vars + 0x1c) = 0;
        *(s32 *)(vars + 0x98) = 0;
        if (*(s16 *)(member + 0xaa) == 0x9b0) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[2].q = 0;
            offsets[0].f[1] = 0.75f;
            offsets[1].f[0] = offsets[0].f[0] = -2.0999999f;
            offsets[1].f[1] = -0.75f;
            offsets[1].f[2] = offsets[0].f[2] = 0.860000014f;
            offsets[2].f[0] = -3.0f;
            offsets[2].f[2] = -0.670000017f;
            func_0038CE20(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            func_0038CE20(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
            func_0038CE20(&offsets[2], &offsets[2], *(f32 *)(vars + 0x88));
            {
                u128_3B8E60 T0 = D_L01_001DE7F0[0];
                u128_3B8E60 T1 = D_L01_001DE7F0[1];
                u128_3B8E60 TV = offsets[2].q;
                u128_3B8E60 T2 = D_L01_001DE7F0[2];
                *(u128_3B8E60 *)(vars + 0x50) = TV;
                offsets[3].q = T0;
                offsets[4].q = T1;
                offsets[5].q = T2;
            }
            for (k = 0; k < 3; k++) {
                func_0038CE20(vars + 0xb0 + k * 16, &offsets[3 + k], *(f32 *)(vars + 0x88));
            }
        }
        if (*(s16 *)(member + 0xaa) == 0x1c87) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[0].f[0] = -3.70000005f;
            offsets[0].f[1] = -1.70000005f;
            offsets[0].f[2] = 4.0f;
            offsets[1].f[0] = -3.70000005f;
            offsets[1].f[1] = 1.70000005f;
            offsets[1].f[2] = 4.0f;
            func_0038CE20(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            func_0038CE20(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            {
                u128_3B8E60 T0 = D_L01_001DE820[0];
                u128_3B8E60 T1 = D_L01_001DE820[1];
                *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
                offsets[2].q = T0;
                offsets[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                func_0038CE20(vars + 0xb0 + k * 16, &offsets[2 + k], *(f32 *)(vars + 0x88));
            }
        }
        if (*(s16 *)(member + 0xaa) == 0x1a78) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[0].f[0] = -3.75f;
            offsets[0].f[1] = 2.5999999f;
            offsets[0].f[2] = k20;
            offsets[0].f[3] = k10;
            offsets[1].f[0] = -3.75f;
            offsets[1].f[1] = -2.5999999f;
            offsets[1].f[2] = k20;
            offsets[1].f[3] = k10;
            func_0038CE20(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            func_0038CE20(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            {
                u128_3B8E60 T0 = D_L01_001DE840[0];
                u128_3B8E60 T1 = D_L01_001DE840[1];
                *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
                offsets[2].q = T0;
                offsets[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                func_0038CE20(vars + 0xb0 + k * 16, &offsets[2 + k], *(f32 *)(vars + 0x88));
            }
        }
        if (*(s16 *)(member + 0xaa) == 0x1c46) {
            offsets[0].q = 0;
            offsets[0].f[0] = km16;
            offsets[0].f[2] = km015;
            offsets[0].f[3] = k10;
            func_0038CE20(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            offsets[1].q = 0;
            offsets[1].f[0] = km16;
            offsets[1].f[2] = km015;
            offsets[1].f[3] = k10;
            func_0038CE20(vars + 0xb0, &offsets[1], *(f32 *)(vars + 0x88));
        }
        if (*(s16 *)(member + 0xaa) == 0xb13) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[0].f[0] = -3.67799997f;
            offsets[0].f[1] = 0.808000028f;
            offsets[0].f[2] = 0.100000001f;
            offsets[0].f[3] = k10;
            offsets[1].f[0] = -3.67799997f;
            offsets[1].f[1] = -0.808000028f;
            offsets[1].f[2] = 0.100000001f;
            offsets[1].f[3] = k10;
            func_0038CE20(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            func_0038CE20(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
        }
        if (*(s16 *)(member + 0xaa) == 0x1d94) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[2].q = 0;
            offsets[3].q = 0;
            offsets[0].f[0] = km50;
            offsets[0].f[1] = k55;
            offsets[0].f[2] = 4.5f;
            offsets[0].f[3] = k10;
            offsets[1].f[0] = km50;
            offsets[1].f[1] = km55;
            offsets[1].f[2] = 4.5f;
            offsets[1].f[3] = k10;
            offsets[2].f[0] = km50;
            offsets[2].f[1] = k55;
            offsets[2].f[2] = k20;
            offsets[2].f[3] = k10;
            offsets[3].f[0] = km50;
            offsets[3].f[1] = km55;
            offsets[3].f[2] = k20;
            offsets[3].f[3] = k10;
            func_0038CE20(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            func_0038CE20(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
            func_0038CE20(&offsets[2], &offsets[2], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x50) = offsets[2].q;
            func_0038CE20(&offsets[3], &offsets[3], *(f32 *)(vars + 0x88));
            {
                u128_3B8E60 T0 = D_L01_001DE860[0];
                u128_3B8E60 T1 = D_L01_001DE860[1];
                u128_3B8E60 T2 = D_L01_001DE860[2];
                u128_3B8E60 TV = offsets[3].q;
                u128_3B8E60 T3 = D_L01_001DE860[3];
                *(u128_3B8E60 *)(vars + 0x60) = TV;
                offsets[6].q = T0;
                offsets[7].q = T1;
                offsets[8].q = T2;
                offsets[9].q = T3;
            }
            for (k = 0; k < 4; k++) {
                func_0038CE20(vars + 0xb0 + k * 16, &offsets[6 + k], *(f32 *)(vars + 0x88));
            }
        }
        if (*(s16 *)(member + 0xaa) == 0x127d) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[0].f[0] = -0.165000007f;
            offsets[0].f[1] = 0.699999988f;
            offsets[0].f[2] = -0.160999998f;
            offsets[0].f[3] = k10;
            offsets[1].f[0] = -0.165000007f;
            offsets[1].f[1] = -0.699999988f;
            offsets[1].f[2] = -0.160999998f;
            offsets[1].f[3] = k10;
            func_0038CE20(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            func_0038CE20(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
            {
                R_3B8E60 *walker;
                u8 *dst;
                u128_3B8E60 *s;
                scaled = &offsets[2];
                walker = scaled;
                dst = vars + 0xb0;
                s = (u128_3B8E60 *)(vars + 0x30);
                for (l = 0; l < 2; l++) {
                    offsets[2 + l].q = *s;
                    func_0038CE20(dst, walker, *(f32 *)(vars + 0x88));
                    dst += 16;
                    walker++;
                    s++;
                }
            }
        }
        if (*(s16 *)(member + 0xaa) == 0x1c4d) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[0].f[0] = -1.89999998f;
            offsets[0].f[1] = 0.839999974f;
            offsets[0].f[2] = -0.200000003f;
            offsets[0].f[3] = k10;
            offsets[1].f[0] = -1.89999998f;
            offsets[1].f[1] = -0.839999974f;
            offsets[1].f[2] = -0.200000003f;
            offsets[1].f[3] = k10;
            func_0038CE20(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            func_0038CE20(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            {
                u128_3B8E60 T0 = D_L01_001DE8A0[0];
                u128_3B8E60 T1 = D_L01_001DE8A0[1];
                *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
                offsets[2].q = T0;
                offsets[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                func_0038CE20(vars + 0xb0 + k * 16, &offsets[2 + k], *(f32 *)(vars + 0x88));
            }
        }
        if (*(s16 *)(member + 0xaa) == 0x1290) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[2].q = 0;
            offsets[0].f[0] = -0.823000014f;
            offsets[0].f[1] = 0.698000014f;
            offsets[0].f[2] = -0.218999997f;
            offsets[0].f[3] = k10;
            offsets[1].f[0] = -0.823000014f;
            offsets[1].f[1] = -0.698000014f;
            offsets[1].f[2] = -0.218999997f;
            offsets[1].f[3] = k10;
            offsets[2].f[0] = -1.37600005f;
            offsets[2].f[2] = 0.208000004f;
            offsets[2].f[3] = k10;
            func_0038CE20(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            func_0038CE20(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
            func_0038CE20(&offsets[2], &offsets[2], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x50) = offsets[2].q;
            {
                R_3B8E60 *walker;
                u8 *dst;
                u128_3B8E60 *s;
                scaled = &offsets[3];
                walker = scaled;
                dst = vars + 0xb0;
                s = (u128_3B8E60 *)(vars + 0x30);
                for (l = 0; l < 3; l++) {
                    offsets[3 + l].q = *s;
                    func_0038CE20(dst, walker, *(f32 *)(vars + 0x88));
                    dst += 16;
                    walker++;
                    s++;
                }
            }
        }
        if (*(s16 *)(member + 0xaa) == 0x1340) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[0].f[0] = -0.215000004f;
            offsets[0].f[1] = 2.13199997f;
            offsets[0].f[2] = -0.319000006f;
            offsets[0].f[3] = k10;
            offsets[1].f[0] = -0.215000004f;
            offsets[1].f[1] = -2.13199997f;
            offsets[1].f[2] = -0.319000006f;
            offsets[1].f[3] = k10;
            func_0038CE20(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            func_0038CE20(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            {
                u128_3B8E60 T0 = D_L01_001DE8C0[0];
                u128_3B8E60 T1 = D_L01_001DE8C0[1];
                *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
                offsets[2].q = T0;
                offsets[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                func_0038CE20(vars + 0xb0 + k * 16, &offsets[2 + k], *(f32 *)(vars + 0x88));
            }
        }
        *(u8 *)(member + 0x20) = 1;
        if (D_001D545C != 0x10 && D_001D545C != 1 && D_001D545C != 5 && D_001D545C != 0xe) {
            *(s16 *)(member + 0x32) = 0xbe;
        }
        slot--;
    } while (*entry++ >= 0);
}
/* localdecomp:end func_L01_003B8E60 */

/* localdecomp:start func_L01_003B9BB8 */
extern s16 *D_L01_0021DE20_003B9BB8[];
extern int D_L01_001E0058_003B9BB8;
extern int D_L01_001E001C_003B9BB8;
extern f32 D_L01_001DE8E0;
__asm__(".extern D_L01_001DE8E0, 4");
extern s32 D_001D545C;
extern u8 D_001D5476;
__asm__(".extern D_001D5476, 16");
typedef struct { u8 p0[0x20]; f32 f20; u8 p24[4]; s32 f28; s32 f2C; } S_2A40_3B9BB8;
extern S_2A40_3B9BB8 D_L01_001E2A40_003B9BB8;
extern s32 func_L01_00445F40(void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003C7C38(void *);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_L01_00477998(void *, s32, void *, void *, s32, f32);
extern void *func_L01_00447490(void *, s32, s32);
extern void func_L01_00459C50(s32);
extern void func_L01_00450DE8(void *, void *, f32, f32, f32);
extern void func_L01_0044AF78(void *, void *, void *, f32, f32, f32, s32, s32, s32, f32, f32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00452310(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_L01_00459590(void *, s32, f32);
extern void func_L01_003B84F0(void *, s32, s32, s32, s32, f32);
extern s32 func_0038CB00(void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_003B8878(void *, f32, f32, f32, f32, s32, s32, s32);
extern void func_003C4138(void *, f32, f32);
extern void func_L01_003BA358(void *);
extern void func_L01_003BB258(M_003BB258 *);

typedef int Q_003B9BB8 __attribute__((mode(TI)));

/* Moves every member of a rail group along the spline with bobbing, rolling and banking,
   explodes members that take damage, and spawns their engine glows. One class in level 16 burns
   for a while before blowing up. */
void func_L01_003B9BB8(void *self)
{
    u8 *moby = (u8 *)self;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 bank_step = D_L01_001DE8E0 * 0.017453292f * 0.020000001f;
    s32 *spline = *(s32 **)(vars + 0x70);
    f32 point_count = (f32)*spline;
    f32 speed = *(f32 *)(vars + 0x14);
    s16 loop = *(s16 *)(vars + 0x80);
    u8 *member;
    u8 *member_vars;
    s16 *entry;
    f32 at;
    f32 old_yaw;
    f32 scale;
    f32 *qp;
    u8 *rows;
    f32 q[4] __attribute__((aligned(16)));
    f32 r[4] __attribute__((aligned(16)));
    f32 t[4] __attribute__((aligned(16)));
    s32 i;

    member = 0;
    member_vars = 0;
    for (entry = D_L01_0021DE20_003B9BB8[moby[0x21]];
         moby[0x21] != 0xFF && moby[0x21] <= D_L01_001E0058_003B9BB8 && entry != 0 &&
         (entry[-1] >= 0 || entry == D_L01_0021DE20_003B9BB8[moby[0x21]]);
         entry++) {
        member = (u8 *)(D_L01_001E001C_003B9BB8 + ((*(u16 *)entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        member_vars = *(u8 **)(member + 0x68);
        old_yaw = *(f32 *)(member + 0xF8);
        if (*(s16 *)(member + 0xAA) != 0x1D3E && D_001D5476 != 0) {
            func_L01_00445F40(member, 0x1D3E);
            ((M_003B8B50 *)member)->f2C = ((M_003B8B50 *)member)->p24->f24 * 1.5f;
            func_003C3A10(member, 5, 0, 0);
            func_003C7C38(member);
        }
        at = *(f32 *)(member_vars + 0x10) + *(f32 *)(member_vars + 0x8C) * func_0038D0B0(*(f32 *)(member_vars + 0x90));
        if (point_count <= at) {
            at -= point_count;
        } else if (at < 0.0f) {
            at += point_count;
        }
        func_L01_00477998(spline, loop, member + 0x10, member + 0xF0, 0, at);
        *(f32 *)(member_vars + 0x78) = func_0038DAB8(*(f32 *)(member_vars + 0x78), *(f32 *)(member_vars + 0x7C));
        *(f32 *)(member + 0x18) = *(f32 *)(member + 0x18) + func_0038D0B0(*(f32 *)(member_vars + 0x78));
        *(f32 *)(member_vars + 0x10) = *(f32 *)(member_vars + 0x10) + speed;
        if (point_count <= *(f32 *)(member_vars + 0x10)) {
            *(f32 *)(member_vars + 0x10) = *(f32 *)(member_vars + 0x10) - point_count;
        }
        *(f32 *)(member_vars + 0x90) = func_0038DAB8(*(f32 *)(member_vars + 0x90), *(f32 *)(member_vars + 0x94));
        if (func_L01_00447490(member, 0x8010000, 0) != 0) {
            if (member[0x31] != 0) {
                if (D_001D545C == 0x10 && *(s16 *)(member + 0xAA) == 0x1C4E) {
                    func_L01_00459C50(0x12);
                    *(s16 *)(member_vars + 0xAE) = 5;
                    if (*(s16 *)(member_vars + 0xAC) == 0) {
                        *(s16 *)(member_vars + 0xAC) = 0xFA;
                    }
                } else {
                    member[0x31] = 0;
                    *(u16 *)(member + 0x34) = *(u16 *)(member + 0x34) | 1;
                    *(s32 *)(member + 0x98) = 0;
                    *(Q_003B9BB8 *)(q) = 0;
                    q[2] = 0.060000002f;
                    func_L01_00450DE8(member, r, 0.0f, 0.0f, 0.0f);
                    func_L01_0044AF78(member, q, r, 0.0f, 0.0f, 5.0f, 0x23, 8, 0x10, 2.5f, 0.0f, -1, 1, 3.0f, 15.0f, 10, -1, 0, 0x1010001);
                    if (*(s16 *)(member + 0xAA) == 0x1C46 || *(s16 *)(member + 0xAA) == 0x1C87) {
                        func_003A52A0(0, 0, member);
                    }
                    if (*(s16 *)(member + 0xAA) == 0xB13) {
                        func_003A52A0(1, 0, member);
                    }
                    func_0038CF68(t, member + 0xC0, *(f32 *)(member_vars + 8) * 0.020000001f * 0.6f);
                    func_L01_00452310(member, 0xFF, t, 1, 0x23, 1.3f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
                }
            }
        }
        member[0xA8] = 0xFF;
        if (*(s16 *)(member_vars + 0xAC) != 0 && *(s16 *)(member + 0xAA) == 0x1C4E) {
            for (i = 0; i < *(s16 *)(member_vars + 0xAE); i++) {
                func_003C2F58(member, i, q);
                qp = q;
                *(Q_003B9BB8 *)r = *(Q_003B9BB8 *)qp;
                r[3] = 5.0f;
                if (func_L01_00459590(r, 0, 255.0f) >= 0) {
                    func_L01_003B84F0(qp, 2, 0xFF, 0x5A, 0x32, 0.75f);
                }
            }
            if (func_0038CB00(member_vars + 0xAC) != 0) {
                member[0x31] = 0;
                *(u16 *)(member + 0x34) = *(u16 *)(member + 0x34) | 1;
                *(s32 *)(member + 0x98) = 0;
                scale = *(f32 *)(member + 0x2C) / *(f32 *)(*(u8 **)(member + 0x24) + 0x24);
                func_L01_003303B8(member + 0x10, 0, 0x19, 0, 0x14, 3, 0xA, 2, scale * 0.15f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                D_L01_001E2A40_003B9BB8.f2C = 0;
                D_L01_001E2A40_003B9BB8.f28 = 0x25;
                D_L01_001E2A40_003B9BB8.f20 = 1.0f;
                rows = member + 0xC0;
                for (i = 14; i >= 0; i--) {
                    func_L01_003B8878(member, 0.0f, 0.35f, 0.05f, scale, 3, 0xFF, 0);
                }
                func_0038CF68(t, rows, *(f32 *)(member_vars + 8) * 0.020000001f * 0.6f);
                func_L01_00452310(member, 0x3FF, t, 1, 0x23, 1.3f, 6.0f, 12.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
            }
        }
        if (member[0x31] != 0 && ((*(u8 *)(member + 0x34) ^ 1) & 1) != 0) {
            at = -func_0038DB00(*(f32 *)(member + 0xF8), old_yaw) * 50.0f;
            if (0.7853982f < at) {
                at = 0.7853982f;
            }
            if (at < -0.7853982f) {
                at = -0.7853982f;
            }
            func_003C4138(member + 0xF0, at, bank_step);
            if (*(s16 *)(member_vars + 0x82) != 0) {
                func_L01_003BA358(member);
            }
            func_L01_003BB258((M_003BB258 *)member);
        }
        func_003C7C38(member);
    }
}
/* localdecomp:end func_L01_003B9BB8 */

/* localdecomp:start func_L01_003BA358 */
extern u8 D_L01_001E29C0_003BA358[];
extern s32 D_001D545C_003BA358;
__asm__(".extern D_001D545C_003BA358, 16");
extern f32 func_0038CF00(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_0038CB00(void *);
extern u8 *func_L01_00470150(void *, void *, s32, s32, s32, f32, f32, s32, s32, s32, f32, s32, s32);

/* Spawns a rail group member's engine glow sprites at its class's offsets while the camera is
   within the member's glow distances. Class 0xD2C also blinks a tint. */
void func_L01_003BA358(void *moby)
{
    u8 *self = (u8 *)moby;
    u8 *vars = *(u8 **)(self + 0x68);

    if (*(s16 *)(self + 0xAA) == 0xD2C) {
        if (func_0038CB00(vars + 0x84) != 0) {
            *(s16 *)(vars + 0x84) = 0x1D;
            *(s32 *)(vars + 0x9C) = *(s32 *)(vars + 0x9C) == 0;
        }
        *(s32 *)(self + 0x78) = func_0038DBD8(*(s32 *)(self + 0x78), 0x50000046, 0.18f);
    }
    if (D_001D545C_003BA358 == 13 && 89.0f < D_001A4C68[0]) {
        return;
    }
    switch (*(s16 *)(self + 0xAA)) {
    case 0x9B0:
        {
        f32 camera_distance = func_0038CF00(D_L01_001E29C0_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            func_L01_00470150(vars + 0x30, self, 0x40804040, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x40804040, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x50, self, 0x40804040, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            func_L01_00470150(vars + 0x30, self, 0x20804040, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x20804040, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x50, self, 0x20804040, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1C87:
        {
        f32 camera_distance = func_0038CF00(D_L01_001E29C0_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            func_L01_00470150(vars + 0x30, self, 0x405696FF, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x405696FF, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            func_L01_00470150(vars + 0x30, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1A78:
        {
        f32 camera_distance = func_0038CF00(D_L01_001E29C0_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            func_L01_00470150(vars + 0x30, self, 0x4096FF56, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x4096FF56, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            func_L01_00470150(vars + 0x30, self, 0x2096FF56, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x2096FF56, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1C46:
        {
        f32 camera_distance = func_0038CF00(D_L01_001E29C0_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            func_L01_00470150(vars + 0x30, self, 0x40804040, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f * 0.45f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x40804040, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f * 0.45f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            func_L01_00470150(vars + 0x30, self, 0x20804040, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f * 0.25f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x20804040, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f * 0.25f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0xB13:
        {
        f32 camera_distance = func_0038CF00(D_L01_001E29C0_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            func_L01_00470150(vars + 0x30, self, 0x40804040, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x40804040, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            func_L01_00470150(vars + 0x30, self, 0x20804040, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x20804040, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1D94:
        {
        f32 camera_distance = func_0038CF00(D_L01_001E29C0_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            func_L01_00470150(vars + 0x30, self, 0x40202080, -1, 0, *(f32 *)(vars + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x40202080, -1, 0, *(f32 *)(vars + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x50, self, 0x40202080, -1, 0, *(f32 *)(vars + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x60, self, 0x40202080, -1, 0, *(f32 *)(vars + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            func_L01_00470150(vars + 0x30, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x50, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x60, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x127D:
        {
        f32 camera_distance = func_0038CF00(D_L01_001E29C0_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            func_L01_00470150(vars + 0x30, self, 0x40202080, -1, 0, *(f32 *)(vars + 0x88) * 210000.0f * 1.4f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x40202080, -1, 0, *(f32 *)(vars + 0x88) * 210000.0f * 1.4f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            func_L01_00470150(vars + 0x30, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 210000.0f * 1.1f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 210000.0f * 1.1f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1290:
        {
        f32 camera_distance = func_0038CF00(D_L01_001E29C0_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            func_L01_00470150(vars + 0x30, self, 0x40804020, -1, 0, *(f32 *)(vars + 0x88) * 210000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x40804020, -1, 0, *(f32 *)(vars + 0x88) * 210000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x50, self, 0x40804020, -1, 0, *(f32 *)(vars + 0x88) * 210000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            func_L01_00470150(vars + 0x30, self, 0x20905010, -1, 1, *(f32 *)(vars + 0x88) * 210000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x40, self, 0x20905010, -1, 1, *(f32 *)(vars + 0x88) * 210000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(vars + 0x50, self, 0x20905010, -1, 1, *(f32 *)(vars + 0x88) * 210000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    }
}
/* localdecomp:end func_L01_003BA358 */

/* localdecomp:start func_L01_003BB258 */
extern s32 func_0038CB00(void *p);
extern s32 func_0038DBD8(s32 a, s32 b, f32 f);

/* For class 0x9B0 rail group members, toggles every 42 frames between a light and a dark tint
   and blends toward it. */
void func_L01_003BB258(M_003BB258 *moby) {
    V_003BB258 *vars = moby->vars;

    if (moby->hAA != 0x9B0) {
        return;
    }
    if (func_0038CB00(&vars->h84) != 0) {
        vars->h84 = 0x2A;
        vars->i9C = (vars->i9C == 0);
    }
    moby->i78 = func_0038DBD8(moby->i78, vars->i9C != 0 ? 0x50787878 : 0x50141414, 0.18f);
}
/* localdecomp:end func_L01_003BB258 */

/* localdecomp:start func_L01_003BB2E0 */
extern void func_L01_003BC320(S_3BAAD8m *o);
extern void func_L01_003BC0F8(Moby_003BA8B0 *self);
extern void func_L01_003BBF18(M_3BA6D0 *a0);
extern void func_L01_003BBD38(M_3BA4F0 *a0);
extern void func_L01_003BBB30(M_3BA2E8 *a0);
extern void func_L01_003BB348(M_3B9B00 *a0);
extern void func_L01_003BB550(M_3B9D08 *a0);
extern void func_L01_003BB750(M_003B9F08 *o);
extern void func_L01_003BB940(M_003BA0F8 *o);

/* Draw callback of a rail group: runs the exhaust drawing pass of every member class. */
void func_L01_003BB2E0(void *self)
{
    ((void (*)(void *a))func_L01_003BB348)(self);
    ((void (*)(void *a))func_L01_003BB750)(self);
    ((void (*)(void *a))func_L01_003BB940)(self);
    ((void (*)(void *a))func_L01_003BBB30)(self);
    ((void (*)(void *a))func_L01_003BBD38)(self);
    ((void (*)(void *a))func_L01_003BBF18)(self);
    ((void (*)(void *a))func_L01_003BC0F8)(self);
    ((void (*)(void *a))func_L01_003BC320)(self);
    ((void (*)(void *a))func_L01_003BB550)(self);
}
/* localdecomp:end func_L01_003BB2E0 */

/* localdecomp:start func_L01_003BB348 */



extern s16 *D_L01_0021DE20[];
extern int D_L01_001E0058;
extern int D_L01_001E001C;
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);
extern int func_L01_0040AF60(void);
extern int func_0038DC20(f32 *, f32);
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);

/* Draws the scrolling exhaust quads of the visible class 0x9B0 members of a rail group. */
void func_L01_003BB348(M_3B9B00 *self) {
    s16 *entry;
    M_3B9B00 *member;
    V_3B9B00 *vars;
    f32 sphere[4];
    int animate;

    if (self->b21 == 255) {
        return;
    }
    animate = func_L01_0040AF60();
    for (entry = D_L01_0021DE20[self->b21];
         self->b21 != 255 && self->b21 <= D_L01_001E0058 && entry != 0 &&
         (entry[-1] >= 0 || entry == D_L01_0021DE20[self->b21]); entry++) {
        member = (M_3B9B00 *)(D_L01_001E001C + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b31 == 0) {
            continue;
        }
        func_0038CE50(sphere, member, 0.0009765625f);
        sphere[3] *= 1.1f;
        if (func_0038DC20(sphere, (f32)vars->iA8) == -1) {
            continue;
        }
        if (member->h34 & 1) {
            continue;
        }
        if (member->hAA != 2480) {
            continue;
        }
        if (member->b20 != 1) {
            continue;
        }
        if (animate) {
            vars->f1C -= 0.1f;
            if (vars->f1C <= -8.0f) {
                vars->f1C += 8.0f;
            }
        }
        func_L01_0040A4A0(member, vars->bB0, 3, 0x60804040, 0x204090, 23, vars->f88 * 0.8f, vars->f88 * 5.0f, vars->f1C);
    }
}
/* localdecomp:end func_L01_003BB348 */

/* localdecomp:start func_L01_003BB550 */
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);



extern s16 *D_L01_0021DE20[];
extern int D_L01_001E0058;
extern int D_L01_001E001C;
extern int func_L01_0040AF60(void);
extern int func_0038DC20(f32 *, f32);

/* Draws the scrolling exhaust quads of the visible class 0x1D94 members of a rail group. */
void func_L01_003BB550(M_3B9D08 *self) {
    s16 *entry;
    M_3B9D08 *member;
    V_3B9D08 *vars;
    f32 sphere[4];
    int animate;

    if (self->b21 == 255) {
        return;
    }
    animate = func_L01_0040AF60();
    for (entry = D_L01_0021DE20[self->b21];
         self->b21 != 255 && self->b21 <= D_L01_001E0058 && entry != 0 &&
         (entry[-1] >= 0 || entry == D_L01_0021DE20[self->b21]); entry++) {
        member = (M_3B9D08 *)(D_L01_001E001C + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b31 == 0) {
            continue;
        }
        ((void (*)(f32 *, M_3B9D08 *, f32))func_0038CE50)(sphere, member, 0.0009765625f);
        sphere[3] *= 1.1f;
        if (func_0038DC20(sphere, (f32)vars->iA8) == -1) {
            continue;
        }
        if (member->h34 & 1) {
            continue;
        }
        if (member->hAA != 7572) {
            continue;
        }
        if (member->b20 != 1) {
            continue;
        }
        if (animate) {
            vars->f1C -= 0.1f;
            if (vars->f1C <= -8.0f) {
                vars->f1C += 8.0f;
            }
        }
        ((void (*)(M_3B9D08 *, void *, int, int, int, int, f32, f32, f32))func_L01_0040A4A0)(member, vars->bB0, 4, 0x605696FF, 192, 23, vars->f88 * 2.4f, vars->f88 * 10.0f, vars->f1C);
    }
}
/* localdecomp:end func_L01_003BB550 */

/* localdecomp:start func_L01_003BB750 */
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);
extern int D_L01_001E001C;


extern s16 *D_L01_0021DE20[];
extern s32 D_L01_001E0058;
extern s32 func_L01_0040AF60(void);
extern s32 func_0038DC20(f32 *, f32);

/* Draws the scrolling exhaust quads of the visible class 0x1C87 members of a rail group. */
void func_L01_003BB750(M_003B9F08 *self) {
    f32 sphere[4];
    s32 animate;
    s16 *entry;
    M_003B9F08 *member;
    V_003B9F08 *vars;

    if (self->b33 == 255) {
        return;
    }
    animate = func_L01_0040AF60();
    entry = D_L01_0021DE20[self->b33];
    while (self->b33 != 255 && self->b33 <= D_L01_001E0058 && entry != 0 && (entry[-1] >= 0 || entry == D_L01_0021DE20[self->b33])) {
        member = &(*(M_003B9F08 * *)&D_L01_001E001C)[*entry & 0x7FFF];
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b49 != 0) {
            ((void (*)(f32 *, M_003B9F08 *, f32))((void (*)(f32 *, M_3B9D08 *, f32))func_0038CE50))(sphere, member, 0.0009765625f);
            sphere[3] *= 1.1f;
            if (func_0038DC20(sphere, (f32)vars->i168) != -1 && !(member->h52 & 1) && member->oclass == 7303 && member->state == 1) {
                if (animate != 0) {
                    vars->f28 -= 0.1f;
                    if (vars->f28 <= -8.0f) {
                        vars->f28 += 8.0f;
                    }
                }
                ((void (*)(M_003B9F08 *, void *, s32, s32, s32, s32, f32, f32, f32))((void (*)(M_3B9D08 *, void *, int, int, int, int, f32, f32, f32))func_L01_0040A4A0))(member, vars->v176, 2, 0x605696FF, 192, 23, vars->f136, vars->f136 * 7.0f, vars->f28);
            }
        }
        entry++;
    }
}
/* localdecomp:end func_L01_003BB750 */

/* localdecomp:start func_L01_003BB940 */
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);
extern int D_L01_001E001C;


extern s16 *D_L01_0021DE20[];
extern s32 D_L01_001E0058;
extern s32 func_L01_0040AF60(void);
extern s32 func_0038DC20(f32 *, f32);

/* Draws the scrolling exhaust quads of the visible class 0x1A78 members of a rail group. */
void func_L01_003BB940(M_003BA0F8 *self) {
    f32 sphere[4];
    s32 animate;
    s16 *entry;
    M_003BA0F8 *member;
    V_003BA0F8 *vars;

    if (self->b33 == 255) {
        return;
    }
    animate = func_L01_0040AF60();
    entry = D_L01_0021DE20[self->b33];
    while (self->b33 != 255 && self->b33 <= D_L01_001E0058 && entry != 0 && (entry[-1] >= 0 || entry == D_L01_0021DE20[self->b33])) {
        member = &(*(M_003BA0F8 * *)&(*(M_003B9F08 * *)&D_L01_001E001C))[*entry & 0x7FFF];
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b49 != 0) {
            ((void (*)(f32 *, M_003BA0F8 *, f32))((void (*)(f32 *, M_003B9F08 *, f32))((void (*)(f32 *, M_3B9D08 *, f32))func_0038CE50)))(sphere, member, 0.0009765625f);
            sphere[3] *= 1.1f;
            if (func_0038DC20(sphere, (f32)vars->i168) != -1 && !(member->h52 & 1) && member->oclass == 6776 && member->state == 1) {
                if (animate != 0) {
                    vars->f28 -= 0.1f;
                    if (vars->f28 <= -8.0f) {
                        vars->f28 += 8.0f;
                    }
                }
                ((void (*)(M_003BA0F8 *, void *, s32, s32, s32, s32, f32, f32, f32))((void (*)(M_003B9F08 *, void *, s32, s32, s32, s32, f32, f32, f32))((void (*)(M_3B9D08 *, void *, int, int, int, int, f32, f32, f32))func_L01_0040A4A0)))(member, vars->v176, 2, 0x6096FF56, 0xC000, 23, vars->f136, vars->f136 * 7.0f, vars->f28);
            }
        }
        entry++;
    }
}
/* localdecomp:end func_L01_003BB940 */

/* localdecomp:start func_L01_003BBB30 */
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);
extern int D_L01_001E001C;



extern s16 *D_L01_0021DE20[];
extern int D_L01_001E0058;
extern int func_L01_0040AF60(void);
extern int func_0038DC20(f32 *, f32);

/* Draws the scrolling exhaust quads of the visible class 0x1C46 members of a rail group. */
void func_L01_003BBB30(M_3BA2E8 *self) {
    s16 *entry;
    M_3BA2E8 *member;
    V_3BA2E8 *vars;
    f32 sphere[4];
    int animate;

    if (self->b21 == 255) {
        return;
    }
    animate = func_L01_0040AF60();
    for (entry = D_L01_0021DE20[self->b21];
         self->b21 != 255 && self->b21 <= D_L01_001E0058 && entry != 0 &&
         (entry[-1] >= 0 || entry == D_L01_0021DE20[self->b21]); entry++) {
        member = (M_3BA2E8 *)((*(int *)&(*(M_003BA0F8 * *)&(*(M_003B9F08 * *)&D_L01_001E001C))) + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b31 == 0) {
            continue;
        }
        ((void (*)(f32 *, M_3BA2E8 *, f32))((void (*)(f32 *, M_003BA0F8 *, f32))((void (*)(f32 *, M_003B9F08 *, f32))((void (*)(f32 *, M_3B9D08 *, f32))func_0038CE50))))(sphere, member, 0.0009765625f);
        sphere[3] *= 1.1f;
        if (func_0038DC20(sphere, (f32)vars->iA8) == -1) {
            continue;
        }
        if (member->h34 & 1) {
            continue;
        }
        if (member->hAA != 7238) {
            continue;
        }
        if (member->b20 != 1) {
            continue;
        }
        if (animate) {
            vars->f1C -= 0.1f;
            if (vars->f1C <= -8.0f) {
                vars->f1C += 8.0f;
            }
        }
        ((void (*)(M_3BA2E8 *, void *, int, int, int, int, f32, f32, f32))func_L01_0040A4A0)(member, vars->bB0, 2, 0x60804040, 0x204090, 23, vars->f88 * 0.3f, vars->f88 * 7.0f * 0.3f, vars->f1C);
    }
}
/* localdecomp:end func_L01_003BBB30 */

/* localdecomp:start func_L01_003BBD38 */
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);



extern s16 *D_L01_0021DE20[];
extern int D_L01_001E0058;
extern int D_L01_001E001C;
extern int func_0038DC20(f32 *, f32);

/* Draws the scrolling exhaust quads of the visible class 0x127D members of a rail group. */
void func_L01_003BBD38(M_3BA4F0 *self) {
    s16 *entry;
    M_3BA4F0 *member;
    V_3BA4F0 *vars;
    f32 sphere[4];

    if (self->b21 == 255) {
        return;
    }
    for (entry = D_L01_0021DE20[self->b21];
         self->b21 != 255 && self->b21 <= D_L01_001E0058 && entry != 0 &&
         (entry[-1] >= 0 || entry == D_L01_0021DE20[self->b21]); entry++) {
        member = (M_3BA4F0 *)(D_L01_001E001C + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b31 == 0) {
            continue;
        }
        ((void (*)(f32 *, M_3BA4F0 *, f32))func_0038CE50)(sphere, member, 0.0009765625f);
        sphere[3] *= 1.1f;
        if (func_0038DC20(sphere, (f32)vars->iA8) == -1) {
            continue;
        }
        if (member->h34 & 1) {
            continue;
        }
        if (member->hAA != 4733) {
            continue;
        }
        if (member->b20 != 1) {
            continue;
        }
        vars->f1C -= 0.1f;
        if (vars->f1C <= -8.0f) {
            vars->f1C += 8.0f;
        }
        ((void (*)(M_3BA4F0 *, void *, int, int, int, int, f32, f32, f32))func_L01_0040A4A0)(member, vars->bB0, 2, 0x605696FF, 192, 23, vars->f88 * 0.4f, vars->f88 * 4.0f, vars->f1C);
    }
}
/* localdecomp:end func_L01_003BBD38 */

/* localdecomp:start func_L01_003BBF18 */
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);



extern s16 *D_L01_0021DE20[];
extern int D_L01_001E0058;
extern int D_L01_001E001C;
extern int func_0038DC20(f32 *, f32);

/* Draws the scrolling exhaust quads of the visible class 0x1C4D members of a rail group. */
void func_L01_003BBF18(M_3BA6D0 *self) {
    s16 *entry;
    M_3BA6D0 *member;
    V_3BA6D0 *vars;
    f32 sphere[4];

    if (self->b21 == 255) {
        return;
    }
    for (entry = D_L01_0021DE20[self->b21];
         self->b21 != 255 && self->b21 <= D_L01_001E0058 && entry != 0 &&
         (entry[-1] >= 0 || entry == D_L01_0021DE20[self->b21]); entry++) {
        member = (M_3BA6D0 *)(D_L01_001E001C + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b31 == 0) {
            continue;
        }
        ((void (*)(f32 *, M_3BA6D0 *, f32))func_0038CE50)(sphere, member, 0.0009765625f);
        sphere[3] *= 1.1f;
        if (func_0038DC20(sphere, (f32)vars->iA8) == -1) {
            continue;
        }
        if (member->h34 & 1) {
            continue;
        }
        if (member->hAA != 7245) {
            continue;
        }
        if (member->b20 != 1) {
            continue;
        }
        vars->f1C -= 0.1f;
        if (vars->f1C <= -8.0f) {
            vars->f1C += 8.0f;
        }
        ((void (*)(M_3BA6D0 *, void *, int, int, int, int, f32, f32, f32))func_L01_0040A4A0)(member, vars->bB0, 2, 0x605696FF, 192, 23, vars->f88 * 0.4f, vars->f88 * 3.0f, vars->f1C);
    }
}
/* localdecomp:end func_L01_003BBF18 */

/* localdecomp:start func_L01_003BC0F8 */
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);
extern int D_L01_001E001C;
extern s16 *D_L01_0021DE20[];


extern s32 D_L01_001E0058 __attribute__((section(".sdata")));

extern s32 func_0038DC20(f32 *, f32);

/* Draws the scrolling exhaust quads of the visible class 0x1290 members of a rail group, two
   layers each. */
void func_L01_003BC0F8(Moby_003BA8B0 *self) {
    f32 sphere[4];
    u16 *entry;
    Moby_003BA8B0 *member;
    Vars_003BA8B0 *vars;
    f32 width;
    f32 length;

    if (self->group != 255) {
        entry = ((u16 * *)&D_L01_0021DE20)[self->group];
        while (self->group != 255 && self->group <= D_L01_001E0058 && entry != 0 &&
               (((s16 *)entry)[-1] >= 0 || entry == ((u16 * *)&D_L01_0021DE20)[self->group])) {
            member = &(*(Moby_003BA8B0 * *)&D_L01_001E001C)[*entry & 0x7FFF];
            if (member == 0) break;
            vars = member->vars;
            if (member->visible != 0) {
                ((void (*)(f32 *, Moby_003BA8B0 *, f32))func_0038CE50)(sphere, member, 0.0009765625f);
                sphere[3] *= 1.1f;
                if (func_0038DC20(sphere, (f32)vars->range) != -1 && !(member->flags & 1) &&
                    member->oclass == 4752 && member->state == 1) {
                    vars->phase -= 0.1f;
                    if (vars->phase <= -8.0f) {
                        vars->phase += 8.0f;
                    }
                    width = vars->size * 0.4f;
                    length = vars->size * 3.0f;
                    ((void (*)(Moby_003BA8B0 *, void *, s32, u32, u32, s32, f32, f32, f32))func_L01_0040A4A0)(member, vars->trail0, 2, 0x60804020, 0xC00000, 23, width, length, vars->phase);
                    ((void (*)(Moby_003BA8B0 *, void *, s32, u32, u32, s32, f32, f32, f32))func_L01_0040A4A0)(member, vars->trail1, 1, 0x60804020, 0xC00000, 23, width * 1.5f, length * 1.5f, vars->phase);
                }
            }
            entry++;
        }
    }
}
/* localdecomp:end func_L01_003BC0F8 */

/* localdecomp:start func_L01_003BC320 */
extern int D_L01_001E001C;
extern s16 *D_L01_0021DE20[];
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);

extern int func_L01_0040AF60(void);
extern int func_0038DC20(f32 *, f32);
extern int D_L01_001E0058;

/* Draws the scrolling exhaust quads of the visible class 0x1340 members of a rail group. */
void func_L01_003BC320(S_3BAAD8m *self) {
    u16 *entry;
    int animate;
    S_3BAAD8m *member;
    S_3BAAD8v *vars;
    f32 sphere[4];

    if (self->b21 == 255) {
        return;
    }
    animate = func_L01_0040AF60();
    entry = ((u16 * *)&D_L01_0021DE20)[self->b21];
    while (self->b21 != 255 && self->b21 <= D_L01_001E0058 && entry != 0
           && (((s16 *)entry)[-1] >= 0 || entry == ((u16 * *)&D_L01_0021DE20)[self->b21])) {
        member = (S_3BAAD8m *)((*(u8 * *)&D_L01_001E001C) + (*entry & 0x7FFF) * 256);
        if (member == 0) {
            return;
        }
        vars = member->v;
        if (member->b31 != 0) {
            ((void (*)(f32 *, S_3BAAD8m *, f32))func_0038CE50)(sphere, member, 0.0009765625f);
            sphere[3] *= 1.1f;
            if (func_0038DC20(sphere, vars->xA8) != -1 && !(member->h34 & 1) && member->hAA == 4928 && member->b20 == 1) {
                if (animate != 0) {
                    vars->f1C -= 0.1f;
                    if (vars->f1C <= -8.0f) {
                        vars->f1C += 8.0f;
                    }
                }
                ((void (*)(S_3BAAD8m *, void *, int, int, int, int, f32, f32, f32))func_L01_0040A4A0)(member, vars->xB0, 2, 0x605696FF, 192, 23, vars->f88, vars->f88 * 7.0f, vars->f1C);
            }
        }
        entry++;
    }
}
/* localdecomp:end func_L01_003BC320 */
