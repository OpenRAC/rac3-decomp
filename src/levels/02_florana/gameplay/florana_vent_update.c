#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L02_0039EF28 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_39EF28;
typedef struct {
    s16 f0, f2, f4, f6;
    union {
        unsigned long q8;
        struct { s16 f8; u8 fA, fB; s32 fC; } s;
    } u;
    V4_39EF28 v[4];
} P_39EF28;
typedef struct { u8 pad[0x18]; u8 f18; u8 f19; u16 f1A; u8 pad1C[4]; } S_39EF28;
typedef struct {
    u8 pad0[0x10];
    V4_39EF28 pos;
    u8 state;
    u8 pad21[0x47];
    P_39EF28 *p;
    u8 pad70[0x3E];
    u16 fAA;
    u8 padAC[0xC];
    s32 fB8;
} O_39EF28;
typedef struct { u8 pad[0x35C]; s32 f35C; s32 f360; } G_39EF28;
typedef struct { u8 pad[0xD0]; u8 fD0; u8 padD1[0xB]; void *fDC; u8 padE0[0x20]; } E_39EF28;

extern void func_L02_0039F7D8(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_0038CB00(void *);
extern void func_L01_00470150(void *, s32, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern void func_L01_00466F50(void *, void *, s32, f32, f32);
extern s32 func_L01_0041A4F0(void);
extern void func_L01_00446748(void *, void *, s32, f32);
extern void func_003D4D00(void *, s32, s32, S_39EF28 *, f32);
extern s32 func_L01_004AA710(void *, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern u8 D_001A30B0[];
extern u8 D_L02_001E1300[];
extern G_39EF28 D_001A4BE0;
extern f32 D_L02_002EF1F0[];
extern u8 *D_L02_0021E134[];
__asm__(".extern D_L02_0021E134, 16");
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");

/* Update of a fire or steam vent with four nozzles, probably: it idles with small puffs, gives a
   warning, erupts with damage and a looping sound, then settles and waits for its timer, its
   trigger or the hero standing on it before going again. */
void func_L02_0039EF28(O_39EF28 *self) {
    P_39EF28 *pvars;
    V4_39EF28 velocity;
    V4_39EF28 w;
    S_39EF28 damage;
    u8 *particle;
    f32 size;
    int i, j;
    s32 is_far;
    f32 end_size;
    char buf[0x10];
    func_L02_0039F7D8(self);
    pvars = self->p;
    /* A duration of -1 with the byte at +0xB clear disables the vent. */
    if ((pvars->u.q8 & 0xFF00FFFF) != 0xFFFF) {
        switch (self->state) {
        case 3:
            if ((pvars->u.q8 & 0xFFFF0000) == 0) {
                func_L01_004450F0(self, 3, -1);
                pvars->f0 = (pvars->u.s.f8 * 5 + 2) / 6;
            } else if (func_0038CB00(pvars) != 0) {
                func_L01_004450F0(self, 4, -1);
                pvars->f0 = (pvars->f2 * 5 + 2) / 6;
            } else if (pvars->f4 != 30 && pvars->f0 + pvars->f2 < 33) {
                *(u128_t *)&w = 0;
                w.z = func_003824E0(0.3f, 0.7f) * 0.020000001f;
                velocity = w;
                size = func_003824E0(0.4f, 0.7f) * 210000.0f;
                j = func_00382468(4);
                particle = func_L01_0046FB40(&pvars->v[j], &velocity, (func_00382498(20, 30) * 5 + 2) / 6, 0x10101, 1, 0x30, 0, size, size, 0, -0.0002f);
                if (particle != 0) {
                    particle[2] = D_L02_0021E134[0][0];
                    particle[3] = 0x44;
                }
            }
            break;
        case 4:
            if ((pvars->u.q8 & 0xFFFF0000) == 0) {
                func_L01_004450F0(self, 3, -1);
                pvars->f0 = (pvars->u.s.f8 * 5 + 2) / 6;
            } else if (func_0038CB00(pvars) != 0) {
                func_L01_004450F0(self, 5, -1);
                pvars->f0 = (pvars->f4 * 5 + 2) / 6;
                velocity = self->pos;
                velocity.z += 4.5f;
                func_L01_00470150(&velocity, 0, 0x10204070, -1, 1, (pvars->f4 * 5 + 2) / 6, 1.47e+06f, 1.0f, 0, -1, 1.0f, 0, 0);
                for (i = 0; i < 4; i++) {
                    func_L01_00470150(&pvars->v[i], 0, 0x30103060, -1, 1, (pvars->f4 * 5 + 2) / 6, 3.15e+05f, 1.0f, 0, -1, 1.0f, 0, 0);
                }
            } else if (pvars->f4 != 30 && pvars->f0 < 33) {
                *(u128_t *)&w = 0;
                w.z = func_003824E0(0.3f, 0.7f) * 0.020000001f;
                velocity = w;
                size = func_003824E0(0.4f, 0.7f) * 210000.0f;
                j = func_00382468(4);
                particle = func_L01_0046FB40(&pvars->v[j], &velocity, (func_00382498(20, 30) * 5 + 2) / 6, 0x10101, 1, 0x30, 0, size, size, 0, -0.0002f);
                if (particle != 0) {
                    particle[2] = D_L02_0021E134[0][0];
                    particle[3] = 0x44;
                }
            }
            break;
        case 5:
            if ((pvars->u.q8 & 0xFFFF0000) == 0) {
                func_L01_004450F0(self, 3, -1);
                pvars->f0 = (pvars->u.s.f8 * 5 + 2) / 6;
            } else if (func_0038CB00(pvars) != 0) {
                func_L01_004450F0(self, 6, -1);
                pvars->f0 = (pvars->f2 * 5 + 2) / 6;
                if (pvars->u.s.fC != -1) {
                    u8 *e = (u8 *)D_001A30B0 + (pvars->u.s.fC << 7);
                    if (*(void **)(e + 0xDC) == self && e[0xD0] != 0) {
                        func_003A4F28(pvars->u.s.fC);
                    }
                }
                pvars->u.s.fC = -1;
            } else {
                *(u128_t *)&w = 0;
                w.x = func_L01_00443A18(0.0f, 0.02f);
                w.y = func_L01_00443A18(0.0f, 0.02f);
                w.z = func_003824E0(4.0f, 6.0f) * 0.020000001f;
                velocity = w;
                is_far = func_0038CF38(&self->pos, D_L02_001E1300) > 18.0f;
                if (is_far == 0) {
                    size = func_003824E0(0.4f, 0.8f) * 2.1e+05f;
                    end_size = size * 0.25f;
                    for (i = 0; i < 4; i++) {
                        func_L01_0046FB40(&pvars->v[i], &velocity, (func_00382498(10, 20) * 5 + 2) / 6, 0x7F7F7F, 1, 0x7F, 0, size, end_size, 0, -0.003f);
                    }
                    if (func_00382468(2) == 0) {
                        func_L01_00466F50(&pvars->v[func_00382468(4)], &velocity, 0, -1.0f, 0.0f);
                    }
                } else {
                    size = func_003824E0(0.5f, 0.9f) * 2.1e+05f;
                    end_size = size * 0.25f;
                    for (j = 0; j < 4; j++) {
                        if (func_00382468(2) == 0) {
                            func_L01_0046FB40(&pvars->v[j], &velocity, (func_00382498(10, 20) * 5 + 2) / 6, 0x7F7F7F, 1, 0x7F, 0, size, end_size, 0, -0.003f);
                        }
                    }
                }
                func_L01_00446748(&damage, self, 0x10001, func_L01_0041A4F0() != 0 ? D_L02_002EF1F0[D_001D545C_sda] : 1.0f);
                w = self->pos;
                w.z += 3.0f;
                damage.f18 = 0;
                damage.f19 = 1;
                damage.f1A = self->fAA;
                func_003D4D00(&w, 0, self->fB8, &damage, 1.5f);
                if (func_L01_004AA710(self, pvars->u.s.fC) == 0) {
                    pvars->u.s.fC = func_003A52A0(0, 4, self);
                }
            }
            break;
        case 6:
            if ((pvars->u.q8 & 0xFFFF0000) == 0) {
                func_L01_004450F0(self, 3, -1);
                pvars->f0 = (pvars->u.s.f8 * 5 + 2) / 6;
            }
            if (func_0038CB00(pvars) != 0) {
                if (pvars->u.s.fB != 0) {
                    func_L01_004450F0(self, 2, -1);
                } else if (pvars->u.s.fA != 0) {
                    func_L01_004450F0(self, 3, -1);
                    pvars->f0 = (pvars->f6 * 5 + 2) / 6;
                } else {
                    func_L01_004450F0(self, 1, -1);
                }
            } else if (!(func_0038CF38(&self->pos, D_L02_001E1300) > 18.0f)) {
                *(u128_t *)&w = 0;
                w.z = func_003824E0(0.3f, 0.7f) * 0.020000001f;
                velocity = w;
                size = func_003824E0(0.4f, 0.7f) * 210000.0f;
                j = func_00382468(4);
                particle = func_L01_0046FB40(&pvars->v[j], &velocity, (func_00382498(20, 30) * 5 + 2) / 6, 0x10101, 1, 0x30, 0, size, size, 0, -0.0002f);
                if (particle != 0) {
                    particle[2] = D_L02_0021E134[0][0];
                    particle[3] = 0x44;
                }
            }
            break;
        case 1:
            if (pvars->u.s.fA != 0) {
                func_L01_004450F0(self, 3, -1);
                pvars->u.s.fA = 0;
                pvars->f0 = (pvars->u.s.f8 * 5 + 2) / 6;
            }
            break;
        case 2:
            if (D_001A4BE0.f35C == (s32)self && D_001A4BE0.f360 >= 2) {
                func_L01_004450F0(self, 3, -1);
                pvars->f0 = (pvars->f6 * 5 + 2) / 6;
            }
            break;
        }
    }
}
/* localdecomp:end func_L02_0039EF28 */

/* localdecomp:start func_L02_0039F7D8 */
extern void func_0038D890(void *, void *, void *, f32);

/* First-frame setup of the vent: places the four nozzle points around it at quarter turns
   (tilted with the moby), picks state 2 or 1 by the byte at pvars +0xB, and loads the first
   timer. */
void func_L02_0039F7D8(void *moby_arg) {
    u8 *moby = moby_arg;
    u8 *pvars;
    vu0_v4 axis;
    vu0_v4 *nozzle;
    s32 i;

    if (moby[0x20] != 0) return;
    pvars = *(u8 **)(moby + 0x68);
    *(u128_t *)&axis = 0;
    for (i = 0; i < 4; i++) {
        nozzle = (vu0_v4 *)(pvars + 0x10) + i;
        nozzle->y = 0.0f;
        nozzle->w = 0.0f;
        nozzle->x = 1.0f;
        nozzle->z = 3.0f;
        axis.z = 1.0f;
        func_0038D890(nozzle, nozzle, &axis, *(f32 *)(moby + 0xF8) + -0.7853982f + (f32)i * 1.5707964f);
        axis.z = 0.0f;
        if (*(f32 *)(moby + 0xF4) != 0.0f) {
            axis.y = 1.0f;
            func_0038D890(nozzle, nozzle, &axis, *(f32 *)(moby + 0xF4));
            axis.y = 0.0f;
            nozzle->x += 0.3f;
            nozzle->y += 0.3f;
        }
        vec_add_ab(nozzle, nozzle, moby + 0x10);
    }
    moby[0x20] = pvars[0xB] ? 2 : 1;
    moby[0x30] = 0xFF;
    *(s16 *)pvars = (*(s16 *)(pvars + 8) * 5 + 2) / 6;
}
/* localdecomp:end func_L02_0039F7D8 */

/* localdecomp:start func_L02_0039F980 */
extern u8 D_001A4C60[];
extern u8 D_L02_001DDC70;
extern u8 D_L02_001DDC80;
extern u8 D_L02_001DDC90;
__asm__(".extern D_L02_001DDC70, 4");
__asm__(".extern D_L02_001DDC80, 4");
__asm__(".extern D_L02_001DDC90, 4");
extern void func_003C6680(void *, void *, s32, s32, void *, s32, s32, s32, void *, void *, s32);
extern void func_003C6990(void *, void *, s32);
extern void func_003C4DA8(void *, void *, void *, void *);
extern s32 func_00382380(void *, s32, s32);
extern f32 func_003C4138(f32 *, f32, f32);

/* Update of a swaying platform. One with a cuboid set starts 7 units low and rises to its place
   when the hero enters it; the movement is recorded each frame so that riders move with it. */
void func_L02_0039F980(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 old_pos, old_rot, delta;

    if (pvars == 0) return;
    old_pos = *(vu0_v4 *)(moby + 0x10);
    old_rot = *(vu0_v4 *)(moby + 0xF0);
    if (moby[0x20] == 0) {
        func_003C6680(moby, pvars + 0x70, 0, 0, &D_L02_001DDC70, 0, 0, 0, &D_L02_001DDC90, &D_L02_001DDC80, 0);
    } else if (moby[0x20] == 2) {
        func_003C6990(moby, pvars + 0x70, 0);
    }
    vec_sub_ab(&delta, &old_pos, moby + 0x10);
    func_003C4DA8(pvars + 0x30, &delta, &old_rot, moby + 0xF0);
    if (moby[0x20] == 0) {
        if (*(s32 *)(pvars + 0x130) != 0) {
            *(f32 *)(pvars + 0x138) = *(f32 *)(moby + 0x18);
            moby[0x20] = 1;
            *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) - 7.0f;
        } else {
            moby[0x20] = 2;
        }
    }
    if (moby[0x20] == 1) {
        if (func_00382380(D_001A4C60, *(s32 *)(pvars + 0x134), 0) != 0) {
            func_003C4138((f32 *)(moby + 0x18), *(f32 *)(pvars + 0x138), 0.120000005f);
            if (*(f32 *)(moby + 0x18) == *(f32 *)(pvars + 0x138)) moby[0x20] = 2;
        }
    }
}
/* localdecomp:end func_L02_0039F980 */
