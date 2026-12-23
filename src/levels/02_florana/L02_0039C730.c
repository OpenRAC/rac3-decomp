#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L02_0039C730 */
#include "vu0.h"
typedef int u128_0039C730 __attribute__((mode(TI)));
typedef struct { vu0_v4 a; vu0_v4 b; vu0_v4 c; } Hit_0039C730;
extern u8 D_L02_001D66B0[] __attribute__((section(".sdata")));
extern u8 *D_L02_0021E27C[];
extern u8 *D_L02_001E8058[];
/* Update of the Swamp Monster's spit: flies with a two-color ember trail, damages what it
   strikes (or a Holo Shield in the way) and then bursts into a shower of particles before
   removing itself. It also bursts after 240 frames. */
void func_L02_0039C730(u8 *moby) {
    extern void func_L01_004450F0(void *, s32, s32);
    extern void func_L01_00446760(void *, void *, s32, f32, void *);
    extern void func_L01_00446780(void *, void *, f32, s32, f32, f32, s32, s32, s32);
    extern void func_L01_004CB320(void);
    extern void func_L01_004CB358(void);
    extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
    extern void func_003D4D00(void *, s32, void *, void *, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_003C2880(void *);
    extern void func_003C4C18(void *, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 next_pos;
    Hit_0039C730 hit;
    vu0_v4 dir;
    Hit_0039C730 info;
    u8 *particle;
    u8 *hit_moby;
    s32 i, j;
    f32 angle, spread, lift;
    s32 m1, m2;

    *(s32 *)(pvars + 0x24) += 1;
    if (*(s32 *)(pvars + 0x24) > 0xF0) {
        func_L01_00446780(moby, moby + 0x10, 0.6f, 0x10001, *(f32 *)(pvars + 0x14), 0.0f, 0, 1, 0);
        func_L01_004450F0(moby, 1, -1);
    }
    switch (moby[0x20]) {
    case 0:
        particle = func_L01_0046A610(moby + 0x10, D_L02_001D66B0, 5, 0x4F, 0xFF90, (s32)func_00382538(), 472500.0f, -1000.0f, 0.95f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[2] = *D_L02_0021E27C[0];
        }
        particle = func_L01_0046A610(moby + 0x10, D_L02_001D66B0, 5, 0x4F, 0x10A182, (s32)func_00382538(), 168000.0f, -1000.0f, 0.95f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[2] = *D_L02_0021E27C[0];
        }
        vec_add_ba(&next_pos, moby + 0x10, pvars);
        func_L01_00446760(&hit, moby, 1, *(f32 *)(pvars + 0x14), pvars);
        *(u16 *)((u8 *)&hit + 0x1A) = *(u16 *)(moby + 0xAA);
        func_L01_004CB320();
        i = func_003D3CB0(moby + 0x10, &next_pos, 0, moby, &hit);
        if (i != 0) {
            hit_moby = D_L02_001E8058[0];
            if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
                hit_moby[0x20] = 4;
            }
        }
        func_L01_004CB358();
        if (i != 0) {
            if (D_L02_001E8058[0] != 0) {
                if (D_L02_001E8058[0] == *(u8 **)(pvars + 0x10)) {
                    goto fail;
                }
                *(u128_0039C730 *)&dir = *(u128_0039C730 *)pvars;
                func_0038CE20(&dir, &dir, 1.5f);
                dir.z = 1.0f;
                dir.w = 5627.925f;
                func_L01_00446760(&info, moby, 0x10001, *(f32 *)(pvars + 0x14), &dir);
                *((u8 *)&info + 0x19) = 1;
                *(u16 *)((u8 *)&info + 0x1A) = *(u16 *)(moby + 0xAA);
                *((u8 *)&info + 0x18) = 0;
                func_003D4D00(moby + 0x10, 0, *(u8 **)(pvars + 0x10), &info, 0.6f);
                func_L01_004450F0(moby, 1, -1);
                return;
            } else {
                *(u128_0039C730 *)&dir = *(u128_0039C730 *)pvars;
                func_0038CE20(&dir, &dir, 3.0f);
                dir.z = 1.0f;
                dir.w = 5627.925f;
                func_L01_00446760(&info, moby, 0x10001, *(f32 *)(pvars + 0x14), &dir);
                *((u8 *)&info + 0x19) = 1;
                *(u16 *)((u8 *)&info + 0x1A) = *(u16 *)(moby + 0xAA);
                *((u8 *)&info + 0x18) = 0;
                func_003D4D00(moby + 0x10, 0, *(u8 **)(pvars + 0x10), &info, 0.6f);
                func_L01_004450F0(moby, 1, -1);
                return;
            }
        }
    fail:
        *(u128_0039C730 *)(moby + 0x10) = *(u128_0039C730 *)&next_pos;
        func_0038CE20(&dir, pvars, -0.5f);
        break;
    case 1:
        for (i = 0; i < 45; i++) {
            vu0_v4 *pp = &next_pos;
            next_pos = *(vu0_v4 *)(moby + 0x10);
            func_003C4C18(pp, 0.25f);
            next_pos.z += 0.25f;
            angle = func_00382538();
            spread = func_003824E0(1.0f, 8.0f);
            lift = func_003824E0(2.0f, 6.0f);
            func_0038CE20(&hit.a, pvars, func_003824E0(0.0f, 0.0f) * 0.020000001f);
            hit.a.x += func_0038D098(angle) * (spread * 0.020000001f);
            hit.a.y += func_0038D0B0(angle) * (spread * 0.020000001f);
            hit.a.z += lift * 0.020000001f;
            *(u128_0039C730 *)&hit.b = *(u128_0039C730 *)&hit.a;
            hit.b.z -= 0.2f;
            for (j = 14; j >= 0; j--) {
                f32 s = func_003824E0(0.5f, 1.5f);
                hit.a.w = s * 0.125f;
                hit.b.w = s * 0.065f;
                func_003C4C18(&next_pos, 0.125f);
                func_003C4C18(&hit.b, 0.010000001f);
                m1 = func_0038DBD8(0x8000EEEE, 0x8000FF90, func_003824E0(0.0f, 1.0f));
                m2 = func_0038DBD8(0xFFEE, 0xFFEE, func_003824E0(0.0f, 1.0f));
                func_L01_00463378(&next_pos, &hit.a, &hit.b, m1, m2, 8, 0x19, (s32)((func_003824E0(5.0f, 25.0f) * 5.0f + 2.0f) / 6.0f), -1);
            }
        }
        func_003C2880(moby);
        break;
    }
}
/* localdecomp:end func_L02_0039C730 */

/* localdecomp:start func_L02_0039CD18 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_39CD18;
typedef struct P_39CD18 {
    V4_39CD18 v;
    struct O_39CD18 *owner;
    float f14;
    char pad18[8];
    float f20;
    int f24;
} P_39CD18;
typedef struct O_39CD18 {
    char pad0[0x10];
    V4_39CD18 v10;
    unsigned char b20;
    char pad21[2];
    unsigned char b23;
    char pad24[8];
    float f2C;
    unsigned char b30;
    unsigned char b31;
    short s32;
    unsigned short flags;
    char pad36[2];
    long q38;
    char pad40[0x28];
    P_39CD18 *p68;
    char pad6C[0x54];
    V4_39CD18 vC0;
    char padD0[0x20];
    V4_39CD18 vF0;
} O_39CD18;
extern O_39CD18 *func_003C24B0(int a, int b);
extern void func_0038D308(V4_39CD18 *a, V4_39CD18 *b);
/* Spawns the Swamp Monster's spit (class 0x18A5) at `position` with the given velocity and
   damage, owned by the monster. Returns the new moby, or 0 if no slot was free. */
O_39CD18 *func_L02_0039CD18(O_39CD18 *owner, V4_39CD18 *velocity, V4_39CD18 *position, float damage) {
    O_39CD18 *shot = func_003C24B0(0x18A5, 0x80);
    P_39CD18 *pvars;
    V4_39CD18 tmp;
    if (shot != 0) {
        shot->b30 = 255;
        shot->s32 = 255;
        shot->b31 = 1;
        shot->b20 = 0;
        pvars = shot->p68;
        shot->q38 = owner->q38;
        shot->v10 = *position;
        pvars->v = *velocity;
        pvars->f14 = damage;
        pvars->f20 = 0.15f;
        pvars->owner = owner;
        shot->flags |= 0x208;
        shot->vF0 = owner->vF0;
        func_0038D308(&shot->vC0, &shot->vF0);
        shot->flags |= 0x100;
        shot->b23 = 0x80;
        shot->f2C = 1.0f;
        pvars->f24 = 0;
        tmp = *position;
    }
    return shot;
}
/* localdecomp:end func_L02_0039CD18 */

/* localdecomp:start func_L02_0039CE20 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_39CE20;
typedef struct B_39CE20 {
    char pad0[0x6C];
    int f6C;
    float f70;
    int f74;
    short f78;
    short f7A;
    short f7C;
    short f7E;
    float f80, f84, f88, f8C;
} B_39CE20;
typedef struct S_39CE20 {
    char pad0[0x10];
    float f10, f14, f18, f1C;
    unsigned char f20;
    char pad21[0x47];
    B_39CE20 *p68;
    char pad6C[0x84];
    float fF0;
} S_39CE20;
typedef struct G_39CE20 {
    char pad0[0x35C];
    struct S_39CE20 *f35C;
    int f360;
} G_39CE20;
extern G_39CE20 D_001A4BE0_39CE20;
__asm__(".extern D_001A4BE0_39CE20, 16");
extern void func_L02_0039D160();
extern int func_L01_004AA710(void *, int);
extern int func_003A52A0(int, int, void *);
extern int func_0038CB00(void *);
extern void func_L01_00443B88(V4_39CE20 *v, float a, float b);
extern float func_003C3BE8(float a, float b, float c);

/* Update of a tipping platform. Once the hero has stood on it (probably) it shakes, swings down
   to 75 degrees, stays there for 250 frames and swings back more slowly. */
void func_L02_0039CE20(S_39CE20 *self) {
    B_39CE20 *pvars = self->p68;
    V4_39CE20 jitter;
    func_L02_0039D160(self);
    if (self->f20 != 0) {
        if (func_L01_004AA710(self, pvars->f74) == 0) {
            pvars->f74 = func_003A52A0(0, 4, self);
        }
    }
    switch (self->f20) {
    case 1:
        if (D_001A4BE0_39CE20.f35C == self && D_001A4BE0_39CE20.f360 >= 2) {
            self->f20 = 2;
            pvars->f78 = (pvars->f7C * 5 + 2) / 6;
            pvars->f70 = 1.0f / pvars->f78;
            func_003A52A0(2, 0, self);
        }
        break;
    case 2:
        if (func_0038CB00(&pvars->f78)) {
            pvars->f6C &= -2;
            self->f20 = 3;
            pvars->f78 = (pvars->f7E * 5 + 2) / 6;
            pvars->f70 = 1.0f / pvars->f78;
            self->f10 = pvars->f80;
            self->f14 = pvars->f84;
            self->f18 = pvars->f88;
            self->f1C = pvars->f8C;
            pvars->f7A = 1;
            func_003A52A0(3, 0, self);
        } else if (pvars->f7A != 0) {
            pvars->f80 = self->f10;
            pvars->f84 = self->f14;
            pvars->f88 = self->f18;
            pvars->f8C = self->f1C;
            func_L01_00443B88(&jitter, 0.0f, 0.1f);
            vec_add_ab(&self->f10, &self->f10, &jitter);
            pvars->f7A = 0;
        } else {
            self->f10 = pvars->f80;
            self->f14 = pvars->f84;
            self->f18 = pvars->f88;
            self->f1C = pvars->f8C;
            pvars->f7A = 1;
        }
        break;
    case 3:
        if (func_0038CB00(&pvars->f78)) {
            pvars->f78 = 250;
            self->f20 = 4;
        } else {
            self->fF0 = func_003C3BE8(1.3089969f, 0.0f, pvars->f78 * pvars->f70);
        }
        break;
    case 4:
        if (func_0038CB00(&pvars->f78)) {
            func_003A52A0(3, 0, self);
            pvars->f78 = (pvars->f7E * 15 + 2) / 6;
            pvars->f70 = 1.0f / pvars->f78;
            self->f20 = 5;
        }
        break;
    case 5:
        if (func_0038CB00(&pvars->f78)) {
            self->f20 = 1;
        } else {
            self->fF0 = func_003C3BE8(0.0f, 1.3089969f, pvars->f78 * pvars->f70);
        }
        break;
    case 6:
        break;
    }
}
/* localdecomp:end func_L02_0039CE20 */

/* localdecomp:start func_L02_0039D160 */
typedef struct {
    u8 pad0[0x6C];
    u32 flags6C;
    u8 pad70[0xA];
    s16 f7A;
    u16 f7C;
} B_39D160;
typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x47];
    B_39D160 *p68;
    u8 pad6C[0x44];
    u8 fB0;
} S_39D160;
extern s32 D_001C5290[][16];
__asm__(".extern D_001C5290, 16");
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");

/* First-frame setup of the tipping platform: moves to state 1 and scales the shake time by the
   hero's deaths in this area (capped at 3). */
void func_L02_0039D160(S_39D160 *self) {
    B_39D160 *pvars;
    s32 deaths;
    if (self->f20 == 0) {
        pvars = self->p68;
        pvars->f7A = 1;
        pvars->flags6C |= 1;
        self->f20 = 1;
        deaths = D_001C5290[D_001D545C][self->fB0];
        if (deaths >= 4) deaths = 3;
        /* The factor truncates to 1 for every count from 0 to 3, so the shake time does not
           change. */
        pvars->f7C = pvars->f7C * (s32)(deaths * 0.3f + 1.0f);
    }
}
/* localdecomp:end func_L02_0039D160 */

/* localdecomp:start func_L02_0039D200 */
typedef struct {
    s32 f0;
    s16 f4;
    s16 f6;
    float f8;
    float fC;
    float v10[4];
    u8 pad20[0x54];
    float f74;
    u8 pad78[0x18];
    s32 f90;
    s32 f94;
    s32 f98;
    s32 f9C;
    s32 fA0;
    s32 fA4;
} B_39D200;
typedef struct {
    u8 pad0[0x18];
    float f18;
    u8 pad1C[4];
    u8 f20;
    u8 pad21[0x47];
    B_39D200 *p68;
    u8 pad6C[0x44];
    u8 fB0;
    u8 padB1[0x43];
    float fF4;
} S_39D200;
typedef struct {
    u8 pad0[0xD0];
    u8 fD0;
    u8 padD1[0xB];
    S_39D200 *fDC;
} E_39D200;
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern u8 D_001BBC40[][16];
__asm__(".extern D_001BBC40, 16");
extern u8 D_001A4C60[];
extern s16 *D_L02_0021B460[];
extern u8 D_001A30B0[];
extern void func_L01_0044E850(void *a, void *b, int c, float x, float y);
extern void func_L02_0039D680();
extern s32 func_L01_00456500(void *, s32);
extern void func_003C5D60(s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern int func_0038CB00(void *);
extern float func_003C3BE8(float, float, float);
extern int func_L01_004AA710(void *, int);
extern int func_003A52A0(int, int, void *);
extern void func_003A4F28(s32);
extern s32 func_00382380(void *, s32, s32);

/* Update of a two-pose moving structure: waits for the hero to enter a shape group (or for a
   moby group to be cleared, or a saved progress flag), then over 100 frames swings 90 degrees,
   optionally dropping or rising 10 units. One variant swings back when the hero enters a cuboid. */
void func_L02_0039D200(S_39D200 *self) {
    B_39D200 *pvars = self->p68;
    float gain, damping, time_left;
    E_39D200 *slot;
    s32 sound_slot;
    func_L02_0039D680(self);
    switch (self->f20) {
    case 1:
        if (pvars->f0 == -1) break;
        if (func_L01_00456500(D_001A4C60, pvars->f0) == 0) break;
        if (pvars->fA4 != 0 && (D_001BBC40[D_001D545C_sda][self->fB0] & 0x80)) break;
        if (pvars->fA0 != -1) func_003C5D60(pvars->fA0);
        self->f20 = 3;
        pvars->f74 = 0;
        pvars->f4 = 100;
        gain = 1.0f;
        damping = pvars->f74;
        func_L01_0044E850(self, pvars->v10, 0, gain, damping);
        break;
    case 2:
        if (pvars->f0 != -1 && func_L01_00456500(D_001A4C60, pvars->f0) != 0) {
            self->f20 = 4;
            pvars->f74 = 0;
            pvars->f4 = 100;
            gain = 1.0f;
            damping = pvars->f74;
            func_L01_0044E850(self, pvars->v10, 0, gain, damping);
        }
        if (pvars->f98 != 0xFF && D_L02_0021B460[pvars->f98] != 0) {
            if (func_L01_00445AD0(pvars->f98, -1, 0) == 0) {
                self->f20 = 4;
                pvars->f74 = 0;
                pvars->f4 = 100;
                gain = 1.0f;
                damping = pvars->f74;
                func_L01_0044E850(self, pvars->v10, 0, gain, damping);
            } else {
                if (D_001BBC40[D_001D545C_sda][self->fB0] & 0x80) {
                    self->f20 = 4;
                    pvars->f74 = 0;
                    pvars->f4 = 100;
                    gain = 1.0f;
                    damping = pvars->f74;
                    func_L01_0044E850(self, pvars->v10, 0, gain, damping);
                }
                break;
            }
        }
        if (D_001BBC40[D_001D545C][self->fB0] & 0x80) {
            self->f20 = 4;
            pvars->f74 = 0;
            pvars->f4 = 100;
            gain = 1.0f;
            damping = pvars->f74;
            func_L01_0044E850(self, pvars->v10, 0, gain, damping);
        }
        break;
    case 3:
        if (func_0038CB00(&pvars->f4)) {
            self->f20 = 6;
            break;
        }
        time_left = (float)pvars->f4 * pvars->f8;
        if (pvars->f90 != 0) {
            pvars->f74 = func_003C3BE8(6.2831855f, 0.0f, time_left);
            func_L01_0044E850(self, pvars->v10, 0, 1.0f, 0.0f);
            self->fF4 = func_003C3BE8(-1.5707964f, 0.0f, time_left);
            self->f18 = func_003C3BE8(pvars->fC + 10.0f, pvars->fC, time_left);
        } else {
            self->fF4 = func_003C3BE8(1.5707964f, 0.0f, time_left);
        }
        goto tail;
    case 4:
        if (func_0038CB00(&pvars->f4)) {
            self->f20 = 5;
            break;
        }
        time_left = (float)pvars->f4 * pvars->f8;
        if (pvars->f90 != 0) {
            pvars->f74 = func_003C3BE8(0.0f, 6.2831855f, time_left);
            func_L01_0044E850(self, pvars->v10, 0, 1.0f, 0.0f);
            self->fF4 = func_003C3BE8(0.0f, -1.5707964f, time_left);
            self->f18 = func_003C3BE8(pvars->fC, pvars->fC + 10.0f, time_left);
        } else {
            self->fF4 = func_003C3BE8(0.0f, 1.5707964f, time_left);
        }
    tail:
        if (func_L01_004AA710(self, pvars->f94) == 0) {
            pvars->f94 = func_003A52A0(0, 4, self);
        }
        break;
    case 5:
    case 6:
        pvars->f74 = 0;
        gain = 1.0f;
        damping = pvars->f74;
        func_L01_0044E850(self, pvars->v10, 0, gain, damping);
        sound_slot = pvars->f94;
        if (sound_slot != -1) {
            slot = (E_39D200 *)&D_001A30B0[sound_slot << 7];
            if (slot->fDC == self && slot->fD0 != 0) func_003A4F28(sound_slot);
        }
        pvars->f94 = -1;
        if (self->f20 == 6) {
            if (func_00382380(D_001A4C60, pvars->f9C, 0) != 0) {
                self->f20 = 4;
                pvars->f74 = 0;
                pvars->f4 = 100;
                gain = 1.0f;
                damping = pvars->f74;
                func_L01_0044E850(self, pvars->v10, 0, gain, damping);
            }
        }
        break;
    }
}
/* localdecomp:end func_L02_0039D200 */

/* localdecomp:start func_L02_0039D680 */
typedef struct {
    u8 pad0[4];
    s16 f4;
    s16 f6;
    float f8;
    float fC;
    float v10[4];
    u8 pad20[0x54];
    float f74;
    u8 pad78[0x18];
    s32 f90;
    u8 pad94[0x10];
    s32 fA4;
} B_39D680;
typedef struct {
    u8 pad0[0x18];
    float f18;
    u8 pad1C[4];
    u8 f20;
    u8 pad21[0x47];
    B_39D680 *p68;
    u8 pad6C[0x44];
    u8 fB0;
    u8 padB1[0x43];
    float fF4;
} S_39D680;
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern u8 D_001BBC40[][16];
__asm__(".extern D_001BBC40, 16");
extern void func_L01_0044E850(void *a, void *b, int c, float x, float y);

/* First-frame setup of the two-pose structure: remembers its height and resets its joint spring.
   One that starts deployed is placed in the swung pose, unless its saved progress flag says it
   already moved back. */
void func_L02_0039D680(S_39D680 *self) {
    B_39D680 *pvars;
    float damping;
    u8 state;
    float gain;
    if (self->f20 == 0) {
        pvars = self->p68;
        pvars->fC = self->f18;
        pvars->f74 = 0;
        pvars->f8 = 0.01f;
        gain = 1.0f;
        damping = pvars->f74;
        func_L01_0044E850(self, pvars->v10, 0, gain, damping);
        pvars->f74 = damping;
        func_L01_0044E850(self, pvars->v10, 0, gain, damping);
        if (pvars->f6 != 0) {
            if (pvars->fA4 == 0 || (D_001BBC40[D_001D545C_sda][self->fB0] & 0x80) == 0) {
                if (pvars->f90 != 0) {
                    self->fF4 = -1.5707964f;
                    self->f18 = pvars->fC + 10.0f;
                } else {
                    self->fF4 = 1.5707964f;
                }
            }
            state = 2;
        } else state = 1;
        self->f20 = state;
    }
}
/* localdecomp:end func_L02_0039D680 */

LINKER_REMNANT("asm/levels", func_L02_0039D7C0);

/* localdecomp:start func_L02_0039D7D0 */
typedef struct {
    s32 f0;
    s32 timer;
    f32 f8;
    u8 caught_hero;
    u8 padD;
    u8 fE;
    u8 triggered;
    vu0_v4 home;
    s32 sound_slot;
    s32 f24;
} P_39D7D0;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x47];
    P_39D7D0 *p;
    u8 pad6C[0x3E];
    s16 fAA;
    u8 padAC[0xC];
    void *fB8;
    u8 padBC[4];
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    vu0_v4 rot;
} O_39D7D0;
typedef struct { vu0_v4 v; s32 owner; s32 mode; u8 f18; u8 f19; s16 f1A; f32 f1C; s32 f20; } S_39D7D0;
typedef struct { u8 pad[0x9C]; s32 f9C; } C_39D7D0;
typedef struct {
    u8 pad0[0x90];
    vu0_v4 rot;
    u8 padA0[0x16E];
    s16 f20E;
    u8 pad210[0x14C];
    O_39D7D0 *f35C;
    s32 f360;
    u8 pad364[0x1F6C];
    f32 f22D0;
    f32 f22D4;
    f32 f22D8;
    u8 pad22DC[0x2E4];
    C_39D7D0 *f25C0;
    u8 pad25C4[0x2C4];
    s16 f2888;
} G_39D7D0;
typedef struct { u8 pad[0xD0]; u8 fD0; u8 padD1[0xB]; void *fDC; u8 padE0[0x20]; } E_39D7D0;

extern G_39D7D0 D_001A4BE0;
extern u8 D_001A30B0[];
extern f32 D_L02_001DDBF8;
__asm__(".extern D_L02_001DDBF8, 4");
extern O_39D7D0 *D_L02_001EC0C0[];
extern u8 D_L02_001E1300[];
extern f32 D_L02_002EF1F0[];
typedef struct { u8 *p[24]; } T_39D7D0;
extern T_39D7D0 D_L02_0021E0D8;

extern void func_L02_0039E208();
extern s32 func_L01_0041A4F0(void);
extern void func_L01_00446748(void *, void *, s32, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_00446978(void *, void *);
extern s32 func_0038CAD0(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_003C4088(f32, f32, f32);
extern f32 func_003C3BE8(f32, f32, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_L02_004D36C0(s32, s32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_003D4D00(void *, f32, s32, void *, s32);
extern s32 func_L01_00456500(void *, s32);
extern s32 func_L01_004F4E70(s32, s32);
extern s32 func_L01_003F1F20(s32, s32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_L01_0044AE78(f32);
extern void func_003C4840(void *, void *, f32);
extern void func_0038D850(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_003C4C18(void *, f32);
extern void func_L01_00470668(void *, void *, s32, f32);
extern s32 func_L01_004AA710(void *, s32);
extern void func_003A4F28(s32);

/* Update of a trap that waits to be triggered, shoots a head out 4.6 units along its facing,
   damages what is in front of it, holds, and draws back. A hero caught by it is forced into
   another state and carried until it has mostly retracted. */
void func_L02_0039D7D0(O_39D7D0 *self) {
    P_39D7D0 *pvars;
    s32 i;
    s32 j;
    s32 slot;
    s32 hit_count;
    s32 hit_something;
    E_39D7D0 *slot_record;

    func_L02_0039E208(self);
    pvars = self->p;

    if (D_001A4BE0.f35C == self && D_001A4BE0.f360 >= 2) {
        S_39D7D0 s;
        {
        func_L01_00446748(&s, self, 0x10001, func_L01_0041A4F0() != 0 ? D_L02_002EF1F0[D_001D545C_sda] : 1.0f);
        s.f18 = 0;
        s.f19 = 1;
        s.f1A = self->fAA;
        func_L01_00446978(D_001A4BE0.f25C0, &s);
        }
    }
    switch (self->state) {
    case 2:
        if (func_0038CAD0(&pvars->timer)) {
            self->state = 3;
            pvars->timer = 30;
        }
        break;
    case 3:
        if (func_0038CAD0(&pvars->timer)) {
            self->state = 4;
            pvars->caught_hero = 0;
            pvars->timer = 20;
            pvars->f8 = 0.05f;
            pvars->sound_slot = func_003A52A0(0, 4, self);
        }
        break;
    case 4:
        if (func_0038CAD0(&pvars->timer)) {
            self->state = 5;
            pvars->timer = 90;
            pvars->f8 = 0.011111111f;
        } else {
            vu0_v4 w;
            vu0_v4 v;
            {
            *(vu0_q *)&v = 0;
            v.x = func_003C4088(4.6f, 0.0f, (f32)pvars->timer * pvars->f8);
            w = v;
            func_0038D000(&w, &w, &self->vC0);
            vec_add_ab(&self->pos, &pvars->home, &w);
            }
            if (pvars->f24 != 0 && pvars->caught_hero != 0) {
                func_L02_004D36C0(0x31, 1);
                D_001A4BE0.f25C0->f9C = -1;
                if (func_0038CE68(&self->rot, &D_001A4BE0.rot) > 0.0f) {
                    D_001A4BE0.rot.z = func_0038DAB8(self->rot.z, 1.5707964f);
                } else {
                    D_001A4BE0.rot.z = func_0038DAB8(self->rot.z, -1.5707964f);
                }
                D_001A4BE0.f2888 = 1;
                D_001A4BE0.f22D0 = D_001A4BE0.f22D8 = 1.3f;
                D_001A4BE0.f22D4 = 0.2f;
            }
        }
        if (pvars->f24 != 0) {
            vu0_v4 v;
            vu0_v4 u;
            vu0_v4 d;
            S_39D7D0 s;
            {
            *(vu0_q *)&v = 0;
            v.x = 7.5f;
            v.z = 1.5f;
            func_0038D000(&v, &v, &self->vC0);
            hit_something = 0;
            vec_add_ab(&u, &pvars->home, &v);
            if (pvars->caught_hero == 0 && pvars->timer < 2 && pvars->f0 != -1) {
                hit_count = func_003D4D00(&u, D_L02_001DDBF8, 0, self->fB8, 0);
                if (hit_count != 0) {
                    *(vu0_q *)&d = 0;
                    d.x = -1.0f;
                    d.y = 1.0f;
                    d.w = 5627.9248f;
                    for (j = 0; j < hit_count; j++) {
                        if (D_L02_001EC0C0[j]->fAA == 0x18BD) continue;
                        if (func_L01_00456500(&D_L02_001EC0C0[j]->pos, pvars->f0) == 0) continue;
                        if (D_L02_001EC0C0[j]->fAA == 0) pvars->caught_hero = 1;
                        func_L01_00446760(&s, self, 0x10001, func_L01_0041A4F0() != 0 ? D_L02_002EF1F0[D_001D545C_sda] : 1.0f, &d);
                        s.f18 = 0;
                        s.f19 = 1;
                        s.f1A = self->fAA;
                        func_L01_00446978(D_L02_001EC0C0[j], &s);
                        hit_something = 1;
                    }
                }
            }
            if (hit_something) {
                func_003A52A0(3, 0, self);
                if (pvars->caught_hero != 0) {
                    func_L01_004F4E70(0x14, 0);
                    func_L01_003F1F20(0x12, 0);
                    D_001A4BE0.f20E = 0x25;
                }
            }
            }
        }
        if (self->state == 5) {
            vu0_v4 v;
            vu0_v4 u;
            vu0_v4 w;
            vu0_v4 q;
            f32 size;
            u8 *particle;
            s32 count;
            s32 r;
            {
            *(vu0_q *)&v = 0;
            v.x = 3.2f;
            v.z = 1.5f;
            count = 75;
            func_0038D000(&v, &v, &self->vC0);
            vec_add_ba(&v, &self->pos, &v);
            if (func_0038CF38(&self->pos, D_L02_001E1300) > 20.0f) count = 25;
            for (i = 0; i < count; i++) {
                size = func_003824E0(0.25f, 1.5f) * 210000.0f;
                func_003C4840(&q, &self->vC0, func_L01_0044AE78((f32)i * 0.41887903f + func_L01_00443A18(0.0f, 0.06981317f)));
                func_0038D850(&w, &self->vE0, &q);
                vec_add_ab(&u, &v, &w);
                func_0038CE20(&w, &w, func_003824E0(3.0f, 5.0f) * 0.020000001f);
                r = func_00382468(3) - 1;
                particle = func_L01_0046FB40(&u, &w, (func_00382498(40, 70) * 5 + 2) / 6, 0x7F7F7F, r, 0x40, 0, size, size, 0.0f, 0);
                if (particle != 0) {
                    particle[2] = D_L02_0021E0D8.p[23][0];
                    particle[3] = 0x44;
                }
                if (func_00382468(3) == 0) {
                    func_0038CE20(&w, &w, 4.0f);
                    func_003C4C18(&w, 0.040000003f);
                    func_L01_00470668(&u, &w, (func_00382498(10, 20) * 5 + 2) / 6, 0.0f);
                }
            }
            if (func_L01_004AA710(self, pvars->sound_slot) != 0) {
                slot = pvars->sound_slot;
                if (slot != -1) {
                    slot_record = (E_39D7D0 *)&D_001A30B0[slot << 7];
                    if (slot_record->fDC == self && slot_record->fD0 != 0) func_003A4F28(slot);
                }
                pvars->sound_slot = -1;
            }
            func_003A52A0(1, 0, self);
            }
        }
        break;
    case 5:
        if (func_0038CAD0(&pvars->timer)) {
            if (pvars->triggered != 0) {
                self->state = 3;
                pvars->timer = 30;
            } else {
                self->state = 1;
            }
            if (func_L01_004AA710(self, pvars->sound_slot) != 0) {
                slot = pvars->sound_slot;
                if (slot != -1) {
                    slot_record = (E_39D7D0 *)&D_001A30B0[slot << 7];
                    if (slot_record->fDC == self && slot_record->fD0 != 0) func_003A4F28(slot);
                }
                pvars->sound_slot = -1;
            }
        } else {
            vu0_v4 w;
            vu0_v4 v;
            if (func_L01_004AA710(self, pvars->sound_slot) == 0) {
                pvars->sound_slot = func_003A52A0(2, 4, self);
            }
            *(vu0_q *)&v = 0;
            v.x = func_003C3BE8(0.0f, 4.6f, (f32)pvars->timer * pvars->f8);
            w = v;
            func_0038D000(&w, &w, &self->vC0);
            vec_add_ab(&self->pos, &pvars->home, &w);
        }
        if (pvars->f24 != 0 && pvars->caught_hero != 0) {
            if (pvars->timer < 50) {
                if (pvars->timer >= 34) {
                    f32 t;
                    func_L02_004D36C0(0x74, 1);
                    D_001A4BE0.f25C0->f9C = -1;
                    t = 1.0f / (f32)(pvars->timer - 33);
                    D_001A4BE0.f2888 = 1;
                    D_001A4BE0.f22D0 = D_001A4BE0.f22D8 = 1.3f - t * 0.3f;
                    D_001A4BE0.f22D4 = t * 0.8f + 0.2f;
                } else {
                    func_L02_004D36C0(0, 1);
                    D_001A4BE0.f25C0->f9C = 0;
                    D_001A4BE0.f2888 = 0;
                    pvars->caught_hero = 0;
                }
            } else {
                func_L02_004D36C0(0x31, 1);
                D_001A4BE0.f25C0->f9C = -1;
                if (func_0038CE68(&self->rot, &D_001A4BE0.rot) > 0.0f) {
                    D_001A4BE0.rot.z = func_0038DAB8(self->rot.z, 1.5707964f);
                } else {
                    D_001A4BE0.rot.z = func_0038DAB8(self->rot.z, -1.5707964f);
                }
                D_001A4BE0.f2888 = 1;
                D_001A4BE0.f22D0 = D_001A4BE0.f22D8 = 1.3f;
                D_001A4BE0.f22D4 = 0.2f;
            }
        }
        break;
    case 1:
        if (pvars->triggered != 0) {
            if (pvars->fE == 0) {
                pvars->timer = 0;
            } else if (pvars->fE == 1) {
                pvars->timer = 30;
            } else {
                pvars->timer = 60;
            }
            self->state = 2;
            pvars->triggered = 0;
        }
        break;
    }
}
/* localdecomp:end func_L02_0039D7D0 */

/* localdecomp:start func_L02_0039E208 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_39E208;
typedef struct B_39E208 {
    char pad0[4];
    int timer;
    char pad1[6];
    unsigned char kind;
    char pad2[1];
    V4_39E208 v;
} B_39E208;
typedef struct A_39E208 {
    char pad0[0x10];
    V4_39E208 v;
    unsigned char active;
    char pad1[0xF];
    unsigned char flag;
    char pad2[0x37];
    B_39E208 *b;
} A_39E208;

/* First-frame setup of the trap: saves its home position, sets the start delay (0, 30 or 60
   frames by its kind) and moves to state 1. */
void func_L02_0039E208(A_39E208 *moby) {
    B_39E208 *pvars;
    if (moby->active == 0) {
        pvars = moby->b;
        pvars->v = moby->v;
        if (pvars->kind == 0) {
            pvars->timer = 0;
        } else if (pvars->kind == 1) {
            pvars->timer = 30;
        } else {
            pvars->timer = 60;
        }
        moby->flag = 255;
        moby->active = 1;
    }
}
/* localdecomp:end func_L02_0039E208 */
