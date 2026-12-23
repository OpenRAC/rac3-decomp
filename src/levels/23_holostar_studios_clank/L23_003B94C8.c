#include "common.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { s32 w0; f32 f4; } V_3B9940;
typedef struct {
    u8 pad0[0x10]; u128_t pos; u8 b20; u8 pad21[0xB]; f32 f2C; u8 b30; u8 pad31; u16 h32; u16 h34;
    u8 pad36[0x68 - 0x36]; V_3B9940 *vars;
} M_3B9940;
typedef struct { u8 pad0[0x20]; u8 a20[0x10]; u128_t pos; } E_3B9940;
typedef struct { u8 pad0[0x4C]; u32 w4C; } T_3B9940;
typedef struct {
    s32 id;
    f32 x4;
    s32 x8;
    f32 xC;
    u8 pad10[0x10];
    u8 x20[0x10];
} Vars_3BA3E8;
typedef struct {
    u8 pad0[0x10];
    u128_t pos;
    u8 pad20[0xC];
    f32 scale;
    u8 pad30[4];
    u16 x34;
    u8 pad36[0x32];
    Vars_3BA3E8 *vars;
    u8 pad6C[0x54];
    V4 m[3];
} Moby_3BA3E8;
typedef struct {
    u8 pad0[0x38];
    long x38;
    u8 pad40[0x24];
    void (*update)(void);
} Spawn_3B94C8;

/* localdecomp:start func_L23_003B94C8 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero D_001A4BE0;
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern E_3B9940 *D_L23_001E001C;
__asm__(".extern D_L23_001E001C, 16");
extern u8 *D_L23_001E0014_3B9940;
__asm__(".extern D_L23_001E0014_3B9940, 4");
extern u8 *D_L23_001E0014;
__asm__(".extern D_L23_001E0014, 16");
extern s16 D_L23_0023A3C0[];
extern s32 D_L23_001DEC40;
extern s32 D_L23_001DE530;
__asm__(".extern D_L23_001DE530, 4");
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00404808(void *, void *);
extern void func_L23_003B9AC0();
extern void func_L01_00439880(void *, u16 *, s32 *);
extern f32 func_0038D160(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern Spawn_3B94C8 *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void func_L01_002FFF00(void);
extern void func_L01_0044E820(void *, s32);
extern void func_003C2880(void *);

/* Updates a breakable prop tied to the group in its pvars. In state 1 it waits for damage above
   9 or for its class 0x1D51 marker to differ in height, blinking the marker and queuing a
   billboard meanwhile; in state 2 it throws out debris pieces, sets bit 2 of the marker's flags
   and removes itself. */
void func_L23_003B94C8(Moby_3BA3E8 *self)
{
    Vars_3BA3E8 *vars = self->vars;
    u8 *damage;
    f32 angle;
    V4 velocity;
    u16 id;
    s32 pieces_left;
    Spawn_3B94C8 *debris;

    if (*(u8 *)((u8 *)self + 0x20) == 1) {
        u16 *member;
        E_3B9940 *cuboid;
        u8 *entry;

        damage = (u8 *)func_L01_00447490(self, -1, 0);
        if (damage != 0 && *(f32 *)(damage + 0x2C) > 9.0f) {
            func_L01_004450F0(self, 2, -1);
        }
        member = D_L23_001D6764[vars->id];
        while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[vars->id])) {
            cuboid = D_L23_001E001C + (*member & 0x7FFF);
            if (cuboid == 0)
                break;
            entry = D_L23_001E0014_3B9940 + ((*member & 0x7FFF) << 5);
            if (D_L23_0023A3C0[entry[0x1D]] == 0x1D51) {
                if (fabs_asm(((V4 *)&cuboid->pos)->z - ((V4 *)&self->pos)->z) > 0.01f) {
                    func_L01_004450F0(self, 2, -1);
                }
                if (((D_L23_001DEC40 >> 3) & 3) == 0) {
                    func_L01_00404808(func_L23_003B9AC0, self);
                    entry[0x1E] |= 2;
                } else {
                    entry[0x1E] &= ~2;
                }
            }
            member++;
        }
    }
    if (*(u8 *)((u8 *)self + 0x20) == 2) {
        u16 *member;
        u8 *entry;

        func_L01_00439880(self, &id, &pieces_left);
        while (pieces_left > 0) {
            pieces_left--;
            angle = func_0038D160(((V4 *)&self->pos)->x - D_001A4BE0.pos.x, ((V4 *)&self->pos)->y - D_001A4BE0.pos.y);
            func_0038DAB8(angle, func_003824E0(-0.5235988f, 0.5235988f));
            velocity.x = func_0038D098(angle) * func_003824E0(0.3f, 0.50000006f);
            velocity.y = func_0038D0B0(angle) * func_003824E0(0.3f, 0.50000006f);
            velocity.z = 0.0f;
            velocity.w = 1.0f;
            debris = func_L01_003F79D8(self, 2, *(s16 *)((u8 *)self + 0xAA), pieces_left, &self->pos, (u8 *)self + 0xF0, &velocity, 0xFF, 30.0f, 15.0f, 0xB4, 0, 0x80);
            debris->update = func_L01_002FFF00;
            func_L01_0044E820(debris, D_L23_001DE530);
            debris->x38 = *(long *)((u8 *)D_001A4BE0.hero_moby + 0x38);
        }
        member = D_L23_001D6764[vars->id];
        while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[vars->id])) {
            entry = D_L23_001E0014 + ((*member & 0x7FFF) << 5);
            if (entry == 0)
                break;
            if (D_L23_0023A3C0[entry[0x1D]] == 0x1D51) {
                entry[0x1E] |= 4;
                break;
            }
            member++;
        }
        func_003C2880(self);
    }
}
/* localdecomp:end func_L23_003B94C8 */

/* localdecomp:start func_L23_003B98A8 */
/* Returns 1 if group `index` has a member whose class is 0x1D51, otherwise 0. */
s32 func_L23_003B98A8(s32 index) {
    u16 *member = D_L23_001D6764[index];
    u8 *entry;

    while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[index])) {
        entry = D_L23_001E0014 + ((*member & 0x7FFF) << 5);
        if (entry == 0)
            break;
        if (D_L23_0023A3C0[entry[0x1D]] == 0x1D51)
            return 1;
        member++;
    }
    return 0;
}
/* localdecomp:end func_L23_003B98A8 */

/* localdecomp:start func_L23_003B9940 */
extern u8 *func_003C24B0(s32, s32);
extern u32 func_L01_0044E7D8(s32);
extern void func_L01_0044E820(void *, s32);
extern f32 func_0038CEA8(void *);
extern s32 D_001A71A0[];
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern E_3B9940 *D_L23_001E001C;
__asm__(".extern D_L23_001E001C, 16");
extern u8 *D_L23_001E0014_3B9940;
__asm__(".extern D_L23_001E0014_3B9940, 4");
extern s16 D_L23_0023A3C0[];
extern T_3B9940 *D_L23_0023A1C0[];

/* Spawns a moby of class 0x1C23 for group `group`, placed and scaled from the cuboid of the
   group's class 0x1D51 member, and writes color 0x80404080 into that class's data. */
void func_L23_003B9940(s32 group)
{
    M_3B9940 *moby;
    V_3B9940 *vars;
    u16 *member;
    E_3B9940 *cuboid;
    u8 *entry;

    moby = (M_3B9940 *)func_003C24B0(0x1C23, 0x80);
    if (moby == 0) {
        return;
    }
    vars = moby->vars;
    vars->w0 = group;
    moby->b20 = 1;
    moby->b30 = 0xFF;
    moby->h32 = 0xFF;
    func_L01_0044E820(moby, func_L01_0044E7D8(D_001A71A0[0]));
    moby->h34 |= 0x41;
    member = D_L23_001D6764[vars->w0];
    while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[vars->w0])) {
        cuboid = D_L23_001E001C + (*member & 0x7FFF);
        if (cuboid == 0) {
            break;
        }
        entry = D_L23_001E0014_3B9940 + ((*member & 0x7FFF) << 5);
        member++;
        if (D_L23_0023A3C0[entry[0x1D]] == 0x1D51) {
            moby->pos = cuboid->pos;
            vars->f4 = func_0038CEA8(cuboid->a20);
            moby->f2C *= vars->f4;
            D_L23_0023A1C0[entry[0x1D]]->w4C = 0x80404080;
            return;
        }
    }
}
/* localdecomp:end func_L23_003B9940 */

/* localdecomp:start func_L23_003B9AC0 */
#include "vu0.h"
extern void func_0038CE20(void *, void *, f32);
extern void func_003D9508(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);
__asm__(".extern D_L23_001DE540, 8");
__asm__(".extern D_L23_001DE550, 4");
__asm__(".extern D_L23_001DE554, 4");
__asm__(".extern D_L23_001DE558, 4");
__asm__(".extern D_L23_001DEC40_3B9AC0, 4");
extern f32 D_L23_001DE540[2];
extern s32 D_L23_001DE550;
extern u32 D_L23_001DE554;
extern f32 D_L23_001DE558;
extern s32 D_L23_001DEC40_3B9AC0;

/* Draws a billboard at the moby's position plus a fixed offset scaled by the second pvar word,
   with a size that pulses on an 8-frame cycle. */
void func_L23_003B9AC0(void *moby) {
    V4 pos;
    f32 *vars;
    f32 pulse;

    vars = *(f32 **)((u8 *)moby + 0x68);
    if (vars != 0) {
        pulse = 1.0f - (f32)(D_L23_001DEC40_3B9AC0 % 8 - 4) * 0.25f;
        func_0038CE20(&pos, D_L23_001DE540, vars[1]);
        vec_add_ba(&pos, &pos, (u8 *)moby + 0x10);
        func_003D9508(&pos, D_L23_001DE550, D_L23_001DE554, 1, D_L23_001DE558 * pulse, 0.3f, 0.0f);
    }
}
/* localdecomp:end func_L23_003B9AC0 */

/* localdecomp:start func_L23_003B9B88 */
#include "vu0.h"
#include "structs/hero.h"
typedef struct { u8 pad0[0x28]; u8 *x28; } Fx_003B9B88;
typedef struct { u8 pad0[0x20]; f32 x20; u8 pad24[4]; s32 x28; s32 x2C; } Snd_003B9B88;
typedef struct {
    u8 pad0[0x10];
    u128_t pos;
    u8 state;
    u8 pad21[3];
    u8 *x24;
    u8 pad28[4];
    f32 scale;
    u8 pad30[4];
    u16 x34;
    u8 pad36[0x32];
    Vars_3BA3E8 *vars;
    u8 pad6C[0x2A];
    u16 x96;
    s32 x98;
    u8 pad9C[0xC];
    u8 xA8;
    u8 padA9[0x17];
    V4 m[3];
} Moby_003B9B88;
/* vu0_s_003B9B88: a 128-bit struct with TImode, so its "m" operand is a TImode MEM (per-offset stack dependences) */
typedef struct { vu0_q q; } vu0_s_003B9B88;
/* vec_add_copy_003B9B88(): d = a + b, then cd = *cs through the register b was loaded into */
static __inline__ void vec_add_copy_003B9B88(void *d, void *a, void *b, void *cd, void *cs) {
    vu0_q x, y;
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(y) : "j"(x));
    __asm__("lqc2 %0, %1" : "+j"(x) : "m"(*(vu0_v4 *)cs));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)cd) : "j"(x));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(y));
}
/* vec_sub_bq_003B9B88(): d = a - b, b loaded first through a TImode operand */
static __inline__ void vec_sub_bq_003B9B88(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_s_003B9B88 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
extern struct Hero D_001A4BE0;
extern s32 D_L23_001DEC40;
extern s32 D_L23_001DE134;
__asm__(".extern D_L23_001DE134, 16");
extern u8 D_L23_001FDA3C[];
__asm__(".extern D_L23_001FDA3C, 16");
extern Fx_003B9B88 *D_L23_001FB440[];
extern Snd_003B9B88 D_L23_001E1A40;
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *D_L23_001E0014;
__asm__(".extern D_L23_001E0014, 16");
extern void func_L23_003BA3E8(Moby_3BA3E8 *);
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A4FF8(u8 *, s32, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_0044F450(void *, void *);
extern f32 func_003824E0(f32, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_L01_00443A18(f32, f32);
extern s32 func_0013D3E0(void);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_00382468(s32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_003A4F28(s32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L23_00453470(void *, void *, s32, s32, float, float, s32, float);

/* Updates a prop that falls into a surface at height vars->x4. It initializes (state 0), breaks
   loose away from the hero when hit hard enough (state 1), falls under gravity trailing smoke
   (state 2), then splashes and throws particles until, after 34 frames, it hides itself and
   flags its group members (state 3). */
void func_L23_003B9B88(Moby_003B9B88 *self)
{
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 accel;
    vu0_v4 drop_velocity;
    vu0_v4 sum;
    vu0_v4 *pos_ptr;
    vu0_v4 *drop_pos;
    Vars_3BA3E8 *vars = self->vars;
    u8 *damage;
    s32 i;
    s32 j;
    f32 half_length;
    f32 splash_half_length;

    if (vars->id < 0) {
        return;
    }
    switch (self->state) {
    case 0:
        func_L23_003BA3E8((Moby_3BA3E8 *)self);
        break;
    case 1:
        damage = (u8 *)func_L01_00447490(self, -1, 0);
        if (damage != 0) {
            if (D_L23_001DEC40 >= D_L23_001DE134 && *(f32 *)(damage + 0x2C) > 3.0f) {
                func_003A4FF8(D_L23_001FB440[D_L23_001FDA3C[0]]->x28 + 0x20, 0x10, (s32)self, 0, 0x400);
                D_L23_001DE134 = D_L23_001DEC40 + 0x19;
                self->x34 &= ~0x10;
                vec_sub_ba(vars->pad10, &self->pos, &D_001A4BE0.pos);
                func_0038CF68(vars->pad10, vars->pad10, 0.120000005f);
                ((V4 *)vars->pad10)->z = -0.080000006f;
                func_L01_004450F0(self, 2, -1);
            }
            self->xA8 = 0xFF;
        }
        break;
    case 2:
        if (func_L01_004561B8(self) != 0) {
            vars->x8 = func_003A4FF8(D_L23_001FB440[D_L23_001FDA3C[0]]->x28, 0x14, (s32)self, 0, 0x400);
            D_L23_001E1A40.x2C = 0;
            D_L23_001E1A40.x20 = 0.1f;
            D_L23_001E1A40.x28 = 0xFA;
        }
        func_003A52A0(0, 0, self);
        ((V4 *)vars->pad10)->z += -0.004f;
        vec_add_ab(&self->pos, &self->pos, vars->pad10);
        func_L01_0044F450(self, vars->x20);
        half_length = self->scale * 3.5f / *(f32 *)(self->x24 + 0x24);
        for (i = 0; i < 8; i++) {
            pos_ptr = &pos;
            qzero(&pos);
            pos.x = func_003824E0(-half_length, half_length);
            pos.y = -pos.x;
            func_0038D000(pos_ptr, pos_ptr, self->m);
            vec_add_ab(&pos, &pos, &self->pos);
            qzero(&vel);
            vel.x = func_L01_00443A18(0.0f, 0.020000001f);
            vel.y = func_L01_00443A18(0.0f, 0.020000001f);
            vel.z = func_003824E0(0.0f, 0.020000001f);
            vel.w = 1.5f;
            qzero(&accel);
            accel.w = func_003824E0(1.5f, 3.0f);
            func_L01_00463378(pos_ptr, &vel, &accel, func_0038DBD8(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 1, ((func_00382468(0x14) + 0x1E) * 5 + 2) / 6, ((func_00382468(0xA) + 0x1E) * 5 + 2) / 6, -1);
        }
        if (((V4 *)&self->pos)->z <= vars->x4) {
            func_L01_004450F0(self, 3, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(self) != 0) {
            D_L23_001E1A40.x28 = 0x32;
            D_L23_001E1A40.x20 = 0.5f;
            ((V4 *)&self->pos)->z = vars->x4;
            if (vars->x8 >= 0) {
                func_003A4F28(vars->x8);
                vars->x8 = -1;
            }
        }
        splash_half_length = self->scale * 3.5f / *(f32 *)(self->x24 + 0x24);
        drop_pos = &pos;
        for (j = 0; j < 8; j++) {
            qzero(&pos);
            pos.x = func_003824E0(-splash_half_length, splash_half_length);
            pos.y = -pos.x;
            pos.x += func_L01_00443A18(0.0f, 2.0f);
            pos.y += func_L01_00443A18(0.0f, 2.0f);
            func_0038D000(&pos, &pos, self->m);
            vec_add_copy_003B9B88(&pos, &pos, &self->pos, &sum, &self->pos);
            pos.z = vars->x4;
            vec_sub_bq_003B9B88(&vel, &pos, &sum);
            vel.x = func_L01_00443A18(0.0f, 10.0f);
            vel.y = func_L01_00443A18(0.0f, 10.0f);
            vel.z = func_003824E0(1.0f, splash_half_length * 4.0f);
            func_0038CF68(&vel, &vel, func_003824E0(0.020000001f, 0.080000006f) * 2.0f);
            qzero(&accel);
            vel.w = 0.5f;
            accel.w = func_003824E0(1.5f, 3.0f);
            func_L01_00463378(&pos, &vel, &accel, func_0038DBD8(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 0x11, ((func_00382468(0xA) + 0x14) * 5 + 2) / 6, ((func_00382468(0xA) + 0x1E) * 5 + 2) / 6, -1);
            if (self->x96 < 4) {
                f32 z;

                drop_velocity.x = func_L01_00443A18(0.020000001f, 0.080000006f) * 2.0f;
                drop_velocity.y = func_L01_00443A18(0.020000001f, 0.080000006f) * 2.0f;
                drop_velocity.z = func_003824E0(0.020000001f, 0.080000006f) * 2.0f;
                drop_velocity.w = func_003824E0(1.5f, 3.0f) * 0.125f;
                z = vars->x4 - 1.0f;
                func_L23_00453470(drop_pos, &drop_velocity, 0, 0x80606060, drop_velocity.w, z, func_00382498(1, 2), 0.004f);
            }
        }
        if (self->x96 >= 0x22) {
            u16 *member;
            u8 *entry;

            self->x98 = 0;
            self->x34 |= 0x43;
            member = D_L23_001D6764[vars->id];
            while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[vars->id])) {
                entry = D_L23_001E0014 + ((*member & 0x7FFF) << 5);
                if (entry == 0)
                    break;
                entry[0x1E] |= 4;
                member++;
            }
        }
        break;
    }
    self->x96++;
}
/* localdecomp:end func_L23_003B9B88 */

/* localdecomp:start func_L23_003BA3E8 */
extern s32 D_L23_001DE134;
__asm__(".extern D_L23_001DE134, 16");
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0044ED88(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Initializes the falling prop from the cuboid of its group's class 0x1CCE member: copies its
   position and rotation, scales the moby by the cuboid's larger side, sets the surface height to
   400.11 and enters state 1. */
void func_L23_003BA3E8(Moby_3BA3E8 *self)
{
    Vars_3BA3E8 *vars = self->vars;
    E_3B9940 *cuboid = 0;
    E_3B9940 *candidate_cuboid;
    u16 *member;
    f32 size;

    member = D_L23_001D6764[vars->id];
    while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[vars->id])) {
        candidate_cuboid = D_L23_001E001C + (*member & 0x7FFF);
        if (candidate_cuboid == 0)
            break;
        if (D_L23_0023A3C0[(D_L23_001E0014_3B9940 + ((*member & 0x7FFF) << 5))[0x1D]] == 0x1CCE) {
            cuboid = candidate_cuboid;
            break;
        }
        member++;
    }
    if (func_0038CEA8(cuboid) > func_0038CEA8(cuboid->pad0 + 0x10))
        size = func_0038CEA8(cuboid);
    else
        size = func_0038CEA8(cuboid->pad0 + 0x10);
    vars->xC = size;
    self->scale *= size;
    self->pos = cuboid->pos;
    func_0038CF68(&self->m[0], cuboid->pad0, 1.0f);
    func_0038CF68(&self->m[1], cuboid->pad0 + 0x10, 1.0f);
    func_0038CF68(&self->m[2], cuboid->a20, 1.0f);
    vars->x8 = -1;
    vars->x4 = 400.11f;
    self->x34 |= 0x110;
    D_L23_001DE134 = 0;
    func_L01_0044ED88(self, vars->x20, 8, -1, vars->id, -1, 7, 0);
    self->x34 |= 0x41;
    func_L01_004450F0(self, 1, -1);
}
/* localdecomp:end func_L23_003BA3E8 */

/* localdecomp:start func_L23_003BA5D8 */
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *D_L23_001E0014;
__asm__(".extern D_L23_001E0014, 16");
extern s16 D_L23_0023A3C0[];

/* Returns 1 if group `index` has a member whose class is 0x1CCE, otherwise 0. */
s32 func_L23_003BA5D8(s32 index) {
    u16 *member = D_L23_001D6764[index];
    u8 *entry;

    while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[index])) {
        entry = D_L23_001E0014 + ((*member & 0x7FFF) << 5);
        if (entry == 0)
            break;
        if (D_L23_0023A3C0[entry[0x1D]] == 0x1CCE)
            return 1;
        member++;
    }
    return 0;
}
/* localdecomp:end func_L23_003BA5D8 */

/* localdecomp:start func_L23_003BA670 */
#include "vu0.h"
typedef struct { vu0_q q; } vu0_s_003BA670;
/* Sets d to a + b (xyz) and copies the vector at `cs` to `cd`. */
static __inline__ void vec_add_copy_003BA670(void *d, void *a, void *b, void *cd, void *cs) {
    vu0_q x, y;
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(y) : "j"(x));
    __asm__("lqc2 %0, %1" : "+j"(x) : "m"(*(vu0_v4 *)cs));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)cd) : "j"(x));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(y));
}
/* Sets d to a - b (xyz), loading b first. */
static __inline__ void vec_sub_bq_003BA670(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_s_003BA670 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
extern s32 D_L23_001DEC40_003BA670;
__asm__(".extern D_L23_001DEC40_003BA670, 4");
extern s32 D_L23_001DEC40;
extern s32 D_L23_001DE134;
__asm__(".extern D_L23_001DE134, 16");
extern u8 D_L23_001FDA3C[];
__asm__(".extern D_L23_001FDA3C, 16");
extern u8 D_001A4BE0_003BA670[];
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *D_L23_001E0014;
__asm__(".extern D_L23_001E0014, 16");
extern void func_L23_003BAEC8(); /* defined later in this file with its own Moby_3BA3E8 type: declared without a prototype */
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A4FF8(u8 *, s32, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_0044F450(void *, void *);
extern f32 func_003824E0(f32, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_L01_00443A18(f32, f32);
extern s32 func_0013D3E0(void);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_00382468(s32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_003A4F28(s32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L23_00453470(void *, void *, s32, s32, float, float, s32, float);

/* Variant of the falling prop update for the class 0x1CCF group: it breaks loose when hit, falls
   with smoke, splashes at the surface height and then hides itself and flags its group members.
   Its particles spread along one axis only. */
void func_L23_003BA670(u8 *self)
{
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 accel;
    vu0_v4 drop_velocity;
    vu0_v4 sum;
    vu0_v4 *pos_ptr;
    vu0_v4 *drop_pos;
    u8 *vars = *(u8 **)(self + 0x68);
    u8 *damage;
    s32 i;
    s32 j;
    f32 half_length;
    f32 splash_half_length;

    if (*(s32 *)vars < 0) {
        return;
    }
    switch (self[0x20]) {
    case 0:
        func_L23_003BAEC8(self);
        break;
    case 1:
        damage = (u8 *)func_L01_00447490(self, -1, 0);
        if (damage != 0) {
            if (D_L23_001DEC40_003BA670 >= D_L23_001DE134 && *(f32 *)(damage + 0x2C) > 3.0f) {
                func_003A4FF8(D_L23_001FB440[D_L23_001FDA3C[0]]->x28 + 0x20, 0x10, (s32)self, 0, 0x400);
                {
                    u16 flags = *(u16 *)(self + 0x34);
                    D_L23_001DE134 = D_L23_001DEC40 + 0x19;
                    *(u16 *)(self + 0x34) = flags & ~0x10;
                }
                vec_sub_ba(vars + 0x10, self + 0x10, D_001A4BE0_003BA670 + 0x80);
                func_0038CF68(vars + 0x10, vars + 0x10, 0.120000005f);
                *(f32 *)(vars + 0x18) = -0.080000006f;
                func_L01_004450F0(self, 2, -1);
            }
            self[0xA8] = 0xFF;
        }
        break;
    case 2:
        if (func_L01_004561B8(self) != 0) {
            *(s32 *)(vars + 8) = func_003A4FF8(D_L23_001FB440[D_L23_001FDA3C[0]]->x28, 0x14, (s32)self, 0, 0x400);
            D_L23_001E1A40.x2C = 0;
            D_L23_001E1A40.x20 = 0.1f;
            D_L23_001E1A40.x28 = 0xFA;
        }
        func_003A52A0(0, 0, self);
        *(f32 *)(vars + 0x18) += -0.004f;
        vec_add_ab(self + 0x10, self + 0x10, vars + 0x10);
        func_L01_0044F450(self, vars + 0x20);
        half_length = *(f32 *)(self + 0x2C) * 3.5f / *(f32 *)(*(u8 **)(self + 0x24) + 0x24);
        for (i = 0; i < 8; i++) {
            pos_ptr = &pos;
            qzero(&pos);
            pos.y += func_003824E0(-half_length, half_length);
            func_0038D000(pos_ptr, pos_ptr, self + 0xC0);
            vec_add_ab(&pos, &pos, self + 0x10);
            qzero(&vel);
            vel.x = func_L01_00443A18(0.0f, 0.020000001f);
            vel.y = func_L01_00443A18(0.0f, 0.020000001f);
            vel.z = func_003824E0(0.0f, 0.020000001f);
            vel.w = 1.5f;
            qzero(&accel);
            accel.w = func_003824E0(1.5f, 3.0f);
            func_L01_00463378(pos_ptr, &vel, &accel, func_0038DBD8(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 1, ((func_00382468(0x14) + 0x1E) * 5 + 2) / 6, ((func_00382468(0xA) + 0x1E) * 5 + 2) / 6, -1);
        }
        if (*(f32 *)(self + 0x18) <= *(f32 *)(vars + 4)) {
            func_L01_004450F0(self, 3, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(self) != 0) {
            D_L23_001E1A40.x28 = 0x32;
            D_L23_001E1A40.x20 = 0.5f;
            *(f32 *)(self + 0x18) = *(f32 *)(vars + 4);
            if (*(s32 *)(vars + 8) >= 0) {
                func_003A4F28(*(s32 *)(vars + 8));
                *(s32 *)(vars + 8) = -1;
            }
        }
        splash_half_length = *(f32 *)(self + 0x2C) * 3.5f / *(f32 *)(*(u8 **)(self + 0x24) + 0x24);
        drop_pos = &pos;
        for (j = 0; j < 8; j++) {
            qzero(&pos);
            pos.y = func_003824E0(-splash_half_length, splash_half_length);
            pos.x += func_L01_00443A18(0.0f, 2.0f);
            pos.y += func_L01_00443A18(0.0f, 2.0f);
            func_0038D000(&pos, &pos, self + 0xC0);
            vec_add_copy_003BA670(&pos, &pos, self + 0x10, &sum, self + 0x10);
            pos.z = *(f32 *)(vars + 4);
            vec_sub_bq_003BA670(&vel, &pos, &sum);
            vel.x = func_L01_00443A18(0.0f, 10.0f);
            vel.y = func_L01_00443A18(0.0f, 10.0f);
            vel.z = func_003824E0(1.0f, splash_half_length * 4.0f);
            func_0038CF68(&vel, &vel, func_003824E0(0.020000001f, 0.080000006f) * 2.0f);
            qzero(&accel);
            vel.w = 0.5f;
            accel.w = func_003824E0(1.5f, 3.0f);
            func_L01_00463378(&pos, &vel, &accel, func_0038DBD8(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 0x11, ((func_00382468(0xA) + 0x14) * 5 + 2) / 6, ((func_00382468(0xA) + 0x1E) * 5 + 2) / 6, -1);
            if (*(u16 *)(self + 0x96) < 4) {
                f32 z;

                drop_velocity.x = func_L01_00443A18(0.020000001f, 0.080000006f) * 2.0f;
                drop_velocity.y = func_L01_00443A18(0.020000001f, 0.080000006f) * 2.0f;
                drop_velocity.z = func_003824E0(0.020000001f, 0.080000006f) * 2.0f;
                drop_velocity.w = func_003824E0(1.5f, 3.0f) * 0.125f;
                z = *(f32 *)(vars + 4) - 1.0f;
                func_L23_00453470(drop_pos, &drop_velocity, 0, 0x80606060, drop_velocity.w, z, func_00382498(1, 2), 0.004f);
            }
        }
        if (*(u16 *)(self + 0x96) >= 0x22) {
            u16 *member;
            u8 *entry;
            u16 **groups = D_L23_001D6764;

            *(s32 *)(self + 0x98) = 0;
            *(u16 *)(self + 0x34) |= 0x43;
            member = groups[*(s32 *)vars];
            while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[*(s32 *)vars])) {
                entry = D_L23_001E0014 + ((*member & 0x7FFF) << 5);
                if (entry == 0)
                    break;
                entry[0x1E] |= 4;
                member++;
            }
        }
        break;
    }
    (*(u16 *)(self + 0x96))++;
}
/* localdecomp:end func_L23_003BA670 */

/* localdecomp:start func_L23_003BAEC8 */
/* Initializes the second kind of falling prop from the cuboid of its group's class 0x1CCF
   member: position, rotation, size, surface height 400.11, then state 1. */
void func_L23_003BAEC8(Moby_3BA3E8 *self)
{
    Vars_3BA3E8 *vars = self->vars;
    E_3B9940 *cuboid = 0;
    E_3B9940 *candidate_cuboid;
    u16 *member;
    f32 size;

    member = D_L23_001D6764[vars->id];
    while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[vars->id])) {
        candidate_cuboid = D_L23_001E001C + (*member & 0x7FFF);
        if (candidate_cuboid == 0)
            break;
        if (D_L23_0023A3C0[(D_L23_001E0014_3B9940 + ((*member & 0x7FFF) << 5))[0x1D]] == 0x1CCF) {
            cuboid = candidate_cuboid;
            break;
        }
        member++;
    }
    if (func_0038CEA8(cuboid) > func_0038CEA8(cuboid->pad0 + 0x10))
        size = func_0038CEA8(cuboid);
    else
        size = func_0038CEA8(cuboid->pad0 + 0x10);
    vars->xC = size;
    self->scale *= size;
    self->pos = cuboid->pos;
    func_0038CF68(&self->m[0], cuboid->pad0, 1.0f);
    func_0038CF68(&self->m[1], cuboid->pad0 + 0x10, 1.0f);
    func_0038CF68(&self->m[2], cuboid->a20, 1.0f);
    vars->x8 = -1;
    vars->x4 = 400.11f;
    self->x34 |= 0x110;
    D_L23_001DE134 = 0;
    func_L01_0044ED88(self, vars->x20, 8, -1, vars->id, -1, 7, 0);
    self->x34 |= 0x41;
    func_L01_004450F0(self, 1, -1);
}
/* localdecomp:end func_L23_003BAEC8 */

/* localdecomp:start func_L23_003BB0B8 */
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *D_L23_001E0014;
__asm__(".extern D_L23_001E0014, 16");
extern s16 D_L23_0023A3C0[];

/* Returns 1 if group `index` has a member whose class is 0x1CCF, otherwise 0. */
s32 func_L23_003BB0B8(s32 index)
{
    u16 *member = D_L23_001D6764[index];
    u8 *entry;

    while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[index])) {
        entry = D_L23_001E0014 + ((*member & 0x7FFF) << 5);
        if (entry == 0)
            break;
        if (D_L23_0023A3C0[entry[0x1D]] == 0x1CCF)
            return 1;
        member++;
    }
    return 0;
}
/* localdecomp:end func_L23_003BB0B8 */

/* localdecomp:start func_L23_003BB150 */
/* MATCH (file flags as is: L23_003B94C8.c) */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero D_001A4BE0;
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern E_3B9940 *D_L23_001E001C;
__asm__(".extern D_L23_001E001C, 16");
extern u8 *D_L23_001E0014_3B9940;
__asm__(".extern D_L23_001E0014_3B9940, 4");
extern u8 *D_L23_001E0014;
__asm__(".extern D_L23_001E0014, 16");
extern s16 D_L23_0023A3C0[];
extern V4 D_L23_001DE560[2] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE560, 4");
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00404808(void *, void *);
extern void func_L23_003BB700(u8 *m);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                          f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                          s32 h, s32 k);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C2880(void *);

/* Updates another breakable prop, keyed on its group's class 0x1CF8 member. In state 1 it waits
   for damage above 9 or for the member's height to differ, queuing its glow draw; in state 2 it
   bursts into debris and two particle sprays, sets bit 2 of the member's flags and removes
   itself. */
void func_L23_003BB150(Moby_3BA3E8 *self)
{
    Vars_3BA3E8 *vars = self->vars;
    u8 *damage;
    u16 *member;
    u16 *flag_member;
    E_3B9940 *cuboid;
    u8 *entry;
    f32 angle;
    V4 velocity;
    V4 zero;
    V4 spray_pos;
    s32 i;

    if (*(u8 *)((u8 *)self + 0x20) == 1) {
        damage = (u8 *)func_L01_00447490(self, -1, 0);
        if (damage != 0 && *(f32 *)(damage + 0x2C) > 9.0f) {
            func_L01_004450F0(self, 2, -1);
        }
        member = D_L23_001D6764[vars->id];
        while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[vars->id])) {
            cuboid = D_L23_001E001C + (*member & 0x7FFF);
            if (cuboid == 0)
                break;
            if (D_L23_0023A3C0[(D_L23_001E0014_3B9940 + ((*member & 0x7FFF) << 5))[0x1D]] == 0x1CF8 &&
                fabs_asm(((V4 *)&cuboid->pos)->z - ((V4 *)&self->pos)->z) > 0.01f) {
                func_L01_004450F0(self, 2, -1);
            }
            member++;
        }
        func_L01_00404808(func_L23_003BB700, self);
    }
    if (*(u8 *)((u8 *)self + 0x20) == 2) {
        angle = func_0038D160(((V4 *)&self->pos)->x - D_001A4BE0.pos.x, ((V4 *)&self->pos)->y - D_001A4BE0.pos.y);
        velocity.x = func_0038D098(angle) * 0.3f;
        velocity.y = func_0038D0B0(angle) * 0.3f;
        velocity.z = 0.0f;
        velocity.w = 1.0f;
        func_L01_00451FE0(self, 0xFF, &velocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        flag_member = D_L23_001D6764[vars->id];
        while (flag_member != 0 && ((s16)flag_member[-1] >= 0 || flag_member == D_L23_001D6764[vars->id])) {
            entry = D_L23_001E0014 + ((*flag_member & 0x7FFF) << 5);
            if (entry == 0)
                break;
            if (D_L23_0023A3C0[entry[0x1D]] == 0x1CF8) {
                entry[0x1E] |= 4;
                break;
            }
            flag_member++;
        }
        for (i = 0; i < 2; i++) {
            qzero(&zero);
            func_0038D000(&spray_pos, &D_L23_001DE560[i], self->m);
            func_0038CE20(&spray_pos, &spray_pos, vars->x4);
            func_L02_003E2E38(self, &spray_pos, 5.0f, &zero, 0x28, 0, 0, 0.40000004f, 2.0f, 10.0f, 1.0f);
        }
        func_003A52A0(0, 0, self);
        func_003C2880(self);
    }
}
/* localdecomp:end func_L23_003BB150 */

/* localdecomp:start func_L23_003BB510 */
extern u16 **D_L23_001D6764;
extern u8 *D_L23_001E0014;
extern s16 D_L23_0023A3C0[];

/* Returns 1 if group `index` has a member whose class is 0x1CF8, otherwise 0. */
s32 func_L23_003BB510(s32 index) {
    u16 *member;
    u8 *entry;

    member = D_L23_001D6764[index];
    while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[index])) {
        entry = D_L23_001E0014 + ((*member & 0x7FFF) << 5);
        if (entry == 0) {
            break;
        }
        if (D_L23_0023A3C0[entry[0x1D]] == 0x1CF8) {
            return 1;
        }
        member++;
    }
    return 0;
}
/* localdecomp:end func_L23_003BB510 */

/* localdecomp:start func_L23_003BB5A8 */
extern void func_003C48A8(void *, void *);

/* Spawns a moby of class 0x1C2A for group `group`, taking position, rotation and scale from the
   cuboid of the group's class 0x1CF8 member. */
void func_L23_003BB5A8(s32 group)
{
    M_3B9940 *moby;
    V_3B9940 *vars;
    u16 *member;
    E_3B9940 *cuboid;
    u8 *entry;

    moby = (M_3B9940 *)func_003C24B0(0x1C2A, 0x80);
    if (moby == 0) {
        return;
    }
    vars = moby->vars;
    vars->w0 = group;
    moby->b20 = 1;
    moby->b30 = 0xFF;
    moby->h32 = 0xFF;
    func_L01_0044E820(moby, func_L01_0044E7D8(D_001A71A0[0]));
    moby->h34 |= 0x41;
    member = D_L23_001D6764[vars->w0];
    while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[vars->w0])) {
        cuboid = D_L23_001E001C + (*member & 0x7FFF);
        if (cuboid == 0) {
            break;
        }
        entry = D_L23_001E0014_3B9940 + ((*member & 0x7FFF) << 5);
        if (D_L23_0023A3C0[entry[0x1D]] == 0x1CF8) {
            moby->pos = cuboid->pos;
            vars->f4 = func_0038CEA8(cuboid->a20);
            moby->f2C *= vars->f4;
            func_003C48A8(cuboid, (u8 *)moby + 0xF0);
            return;
        }
        member++;
    }
}
/* localdecomp:end func_L23_003BB5A8 */

/* localdecomp:start func_L23_003BB700 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x10];
    u128_t pos;
    u8 x20;
    u8 pad21[0xB];
    f32 x2C;
    u8 x30;
    u8 pad31[0x37];
    u8 *vars;
    u8 pad6C[0x2A];
    u16 x96;
    u8 pad98[0x12];
    s16 xAA;
} Moby_3BB7C8;
extern vu0_v4 D_L23_002BC900[];
extern s32 D_L23_001DE580;
extern s32 D_L23_001DE584;
extern f32 D_L23_001DE588;
__asm__(".extern D_L23_001DE580, 4");
__asm__(".extern D_L23_001DE584, 4");
__asm__(".extern D_L23_001DE588, 4");
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_003D9508(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);

/* Draws five billboards at fixed local offsets on the moby, scaled by the second pvar word. */
void func_L23_003BB700(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 pos;
    s32 i;
    if (vars == 0) {
        return;
    }
    for (i = 0; i < 5; i++) {
        func_0038CE20(&pos, &D_L23_002BC900[i], *(f32 *)(vars + 4));
        func_0038D000(&pos, &pos, moby + 0xC0);
        vec_add_ab(&pos, &pos, moby + 0x10);
        func_003D9508(&pos, D_L23_001DE580, D_L23_001DE584, 1, D_L23_001DE588, 0.3f, 0.0f);
    }
}
/* localdecomp:end func_L23_003BB700 */

/* localdecomp:start func_L23_003BB7C8 */
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00446748(void *, void *, s32, f32);
extern s32 D_L23_001DEC40;

/* Spawns a glowing shot (class 0x1C43) at `pos` with velocity `velocity`, owned by `owner` and
   lasting 300 frames. `damage_flags` and `damage` fill its damage record. Returns the moby, or 0
   if none could be spawned. */
Moby_3BB7C8 *func_L23_003BB7C8(s32 owner, u128_t *pos, u128_t *velocity, f32 scale, s32 damage_flags, f32 damage) {
    Moby_3BB7C8 *moby;
    u8 *vars;

    moby = (Moby_3BB7C8 *)func_003C24B0(0x1C43, 0x80);
    if (moby != 0) {
        moby->x20 = 0;
        moby->x30 = 0xFF;
        moby->x2C = scale;
        vars = moby->vars;
        moby->pos = *pos;
        *(u128_t *)(vars + 0x40) = *velocity;
        *(s32 *)(vars + 0x0) = owner;
        *(s32 *)(vars + 0x4) = D_L23_001DEC40 + 300;
        func_L01_00446748(vars + 0x10, moby, damage_flags, damage);
        *(u16 *)(vars + 0x2A) = moby->xAA;
        *(u8 *)(vars + 0x28) = 3;
        *(u8 *)(vars + 0x29) = 3;
    }
    return moby;
}
/* localdecomp:end func_L23_003BB7C8 */

/* localdecomp:start func_L23_003BB8A8 */
typedef struct { u8 pad0[0x18]; Moby_3BB7C8 *p18; } H_3BB8A8;
extern H_3BB8A8 D_L23_001E8780;
__asm__(".extern D_L23_001E8780, 16");
__asm__(".extern D_L23_001DE590, 4");
__asm__(".extern D_L23_001DE594, 4");
extern s32 D_L23_001DE590;
extern s32 D_L23_001DE594;
extern void func_00382580(void *, f32, f32);
extern s32 func_00382498(s32, s32);
extern void *func_L01_00470668(void *, void *, s32, f32);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 func_003D3CB0(void *, void *, s32, s32, void *);
extern s32 func_003D4D00(void *, s32, f32, s32, void *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);
extern void func_L01_00404808(void *, void *);
void func_L23_003BBCB0(Moby_3BB7C8 *m);

/* Updates a glowing shot: emits particles in its first frames, moves by its velocity, and
   explodes and is removed if it hits something (unless the hit moby has class 0x1B6A). It is
   also removed when its time runs out; otherwise it queues its draw callback. */
void func_L23_003BB8A8(Moby_3BB7C8 *moby)
{
    u8 *vars = moby->vars;
    V4 start;
    V4 end;
    V4 particle_velocity;
    V4 accel;
    s32 i;
    s32 j;
    s32 r1;
    s32 r2;
    s32 r3;
    f32 f;
    Moby_3BB7C8 *hit_moby;

    *(u128_t *)&start = moby->pos;
    vec_add_ab(&end, &start, vars + 0x40);
    if (moby->x96 < 5) {
        for (i = 0; i < D_L23_001DE594; i++) {
            func_00382580(&particle_velocity, moby->x2C * 0.10000001f, moby->x2C * 0.40000004f);
            vec_add_ab(&particle_velocity, &particle_velocity, vars + 0x40);
            func_0038CE20(&particle_velocity, &particle_velocity, 0.8f);
            func_L01_00470668(&moby->pos, &particle_velocity, (func_00382498(0x19, 0x28) * 5 + 2) / 6, 0.00584f);
        }
    }
    if (moby->x96 < 2) {
        for (j = 0; j < D_L23_001DE590; j++) {
            particle_velocity.x = func_0038D098(func_00382538()) * func_003824E0(0.0f, 0.40000004f);
            particle_velocity.y = func_0038D0B0(func_00382538()) * func_003824E0(0.0f, 0.40000004f);
            particle_velocity.z = 0.0f;
            vec_add_ab(&particle_velocity, &particle_velocity, vars + 0x40);
            func_0038CE20(&particle_velocity, &particle_velocity, 0.3f);
            qzero(&accel);
            accel.z = 0.20000002f;
            particle_velocity.w = moby->x2C;
            accel.w = moby->x2C + moby->x2C;
            r1 = func_00382498(4, 8);
            r2 = func_00382498(8, 0x11);
            r3 = func_00382498(7, 10);
            func_L01_00463378(&start, &particle_velocity, &accel, 0x60000030, 0x60101010, r1, r2, r3, -1);
        }
    }
    if (func_003D3CB0(&start, &end, 0, *(s32 *)vars, vars + 0x10) != 0 || func_003D4D00(&end, 0, 0.2f, *(s32 *)vars, vars + 0x10) != 0) {
        hit_moby = D_L23_001E8780.p18;
        if (hit_moby == 0 || hit_moby->xAA != 0x1B6A) {
            func_L01_003303B8((u8 *)&end, 1, 2, 0, 2, 0x14, 0, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_003C2880(moby);
            return;
        }
    } else {
        moby->pos = *(u128_t *)&end;
    }
    moby->x96++;
    if (*(s32 *)(vars + 4) < D_L23_001DEC40) {
        func_003C2880(moby);
    } else {
        func_L01_00404808(func_L23_003BBCB0, moby);
    }
}
/* localdecomp:end func_L23_003BB8A8 */

/* localdecomp:start func_L23_003BBCB0 */
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0040A8C0(u128_t *a, u128_t *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3,
                              f32 e, f32 f, f32 g);
__asm__(".extern D_L23_001DE598, 4");
__asm__(".extern D_L23_001DE59C, 4");
extern f32 D_L23_001DE598;
extern u32 D_L23_001DE59C;

/* Draws the glowing shot: four spinning billboards at its position and a beam along its
   velocity. */
void func_L23_003BBCB0(Moby_3BB7C8 *moby)
{
    u128_t head;
    u128_t tail;
    u8 *vars;
    f32 spin;

    spin = (f32)(D_L23_001DEC40 % 50) / 50.0f * 6.2831855f - 1.5707964f;
    vars = moby->vars;
    func_003D9508(&moby->pos, 0x67, 0x40003080, 1, moby->x2C, 0.0f, spin);
    func_003D9508(&moby->pos, 0x67, 0x40005080, 1, moby->x2C * 1.2f, 0.0f, -spin);
    func_003D9508(&moby->pos, 0x68, 0x80002080, 1, moby->x2C * 0.4f, 0.0f, spin);
    func_003D9508(&moby->pos, 7, 0x40008080, 1, moby->x2C * 0.4f, 0.0f, spin);
    func_0038CF68(&head, vars + 0x40, moby->x2C);
    vec_add_ba(&head, &moby->pos, &head);
    func_0038CF68(&tail, vars + 0x40, moby->x2C * -4.0f * D_L23_001DE598);
    vec_add_ba(&tail, &moby->pos, &tail);
    func_L01_0040A8C0(&tail, &head, 0x69, 1, D_L23_001DE59C, D_L23_001DE59C, D_L23_001DE59C, D_L23_001DE59C,
                      moby->x2C * D_L23_001DE598, 1.0f, 0.0f);
}
/* localdecomp:end func_L23_003BBCB0 */
