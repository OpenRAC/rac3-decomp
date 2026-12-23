#include "common.h"

/* localdecomp:start func_L09_003CE7A0 */
typedef int TI_003CE7A0 __attribute__((mode(TI)));

typedef struct {
    s32 timer;         /* 0x00 */
    f32 rate;          /* 0x04 */
    s32 cuboid;        /* 0x08 */
    f32 range;         /* 0x0C */
    f32 home_z;        /* 0x10 */
    s32 sound_slot;    /* 0x14 */
    s32 progress_flag; /* 0x18 */
} V_003CE7A0;

typedef struct {
    u8 pad0[0xAA];
    s16 oclass;
} M_003CE7A0;

extern s32 func_L01_004561B8(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern s32 func_00382380(void *, s32, s32);
extern f32 func_0038CF38(void *, void *);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_0038CAD0(void *);
extern void func_003A4F28(s32);
extern f32 func_003C3BE8(f32, f32, f32);
extern u8 D_001A4C60[];
extern void *D_001A71A0[];
extern u8 D_001A30B0[];
extern s32 D_001D545C;
extern u8 D_001BBC40[];
extern M_003CE7A0 *D_L09_001ED940[];
extern M_003CE7A0 *D_L09_001EEEA8[];
extern s32 D_L09_001D6774;

/* Update for an object that rises 5 units over 60 frames when the hero enters its cuboid or
   comes within range, and sinks again when neither the hero nor a moby of class 0x1AE6 or 0x19C1
   on the level's list is near. A set progress flag keeps it down for good. */
void func_L09_003CE7A0(u8 *self) {
    V_003CE7A0 *pvars = *(V_003CE7A0 **)(self + 0x68);

    switch (self[0x20]) {
    case 0:
        pvars->home_z = *(f32 *)(self + 0x18);
        if (pvars->progress_flag == -1) {
            func_L01_004450F0(self, 1, -1);
        } else {
            func_L01_004450F0(self, 3, -1);
        }
        break;
    case 1: {
        s32 hit_count;
        s32 i;
        s32 j;
        s32 creature_near;

        if (func_L01_004561B8(self) != 0) {
            *(f32 *)(self + 0x18) = pvars->home_z;
        }
        if (pvars->cuboid != -1 ? func_00382380(D_001A4C60, pvars->cuboid, 0) != 0
                         : func_0038CF38(self + 0x10, D_001A4C60) < pvars->range) {
            func_L01_004450F0(self, 2, -1);
        }
        hit_count = func_003D4D00(self + 0x10, 1, D_001A71A0[0], 0, pvars->range);
        if (hit_count != 0) {
            creature_near = 0;
            for (i = 0; i < hit_count; i++) {
                if (D_L09_001ED940[i]->oclass == 0x1AE6 || D_L09_001ED940[i]->oclass == 0x19C1) {
                    for (j = 0; j < D_L09_001D6774; j++) {
                        if (D_L09_001ED940[i] == D_L09_001EEEA8[j]) {
                            func_L01_004450F0(self, 2, -1);
                            creature_near = 1;
                            break;
                        }
                    }
                }
                if (creature_near) {
                    break;
                }
            }
        }
        break;
    }
    case 2: {
        u8 *slot;

        if (func_L01_004561B8(self) != 0) {
            pvars->timer = 60;
            pvars->rate = 0.016666668f;
            if (pvars->sound_slot == -1 || (slot = D_001A30B0 + (pvars->sound_slot << 7), *(void **)(slot + 0xDC) != self)
                || slot[0xD0] == 0) {
                pvars->sound_slot = func_003A52A0(0, 4, self);
            }
        }
        if (func_0038CAD0(pvars) != 0) {
            if (pvars->sound_slot != -1 && (slot = D_001A30B0 + (pvars->sound_slot << 7), *(void **)(slot + 0xDC) == self)
                && slot[0xD0] != 0) {
                func_003A4F28(pvars->sound_slot);
            }
            pvars->sound_slot = -1;
            func_L01_004450F0(self, 3, -1);
        } else {
            *(f32 *)(self + 0x18) = func_003C3BE8(pvars->home_z + 5.0f, pvars->home_z, (f32)pvars->timer * pvars->rate);
        }
        break;
    }
    case 3: {
        s32 hit_count;
        s32 i;
        s32 j;
        s32 hero_near;
        s32 creature_near;
        union { TI_003CE7A0 q; f32 f[4]; } pos;

        if (func_L01_004561B8(self) != 0) {
            *(f32 *)(self + 0x18) = pvars->home_z + 5.0f;
            pvars->timer = 300;
        }
        hero_near = 0;
        creature_near = 0;
        if (pvars->progress_flag != -1) {
            if (D_001BBC40[pvars->progress_flag + D_001D545C * 16] & 0x80) {
                *(f32 *)(self + 0x18) = pvars->home_z;
                func_L01_004450F0(self, 5, -1);
            }
        } else if (pvars->cuboid != -1 ? func_00382380(D_001A4C60, pvars->cuboid, 0) != 0
                                : func_0038CF38(self + 0x10, D_001A4C60) < pvars->range) {
            hero_near = 1;
        }
        if (pvars->progress_flag == -1) {
            pos.q = *(TI_003CE7A0 *)(self + 0x18);
            pos.f[2] = pvars->home_z;
            hit_count = func_003D4D00(&pos, 1, D_001A71A0[0], 0, pvars->range);
            if (hit_count != 0) {
                for (i = 0; i < hit_count; i++) {
                    if (D_L09_001ED940[i]->oclass == 0x1AE6 || D_L09_001ED940[i]->oclass == 0x19C1) {
                        for (j = 0; j < D_L09_001D6774; j++) {
                            if (D_L09_001ED940[i] == D_L09_001EEEA8[j]) {
                                creature_near = 1;
                                break;
                            }
                        }
                    }
                    if (creature_near) {
                        break;
                    }
                }
            }
        }
        if (pvars->progress_flag == -1 && !hero_near && !creature_near) {
            func_L01_004450F0(self, 4, -1);
        }
        break;
    }
    case 4: {
        u8 *slot;

        if (func_L01_004561B8(self) != 0) {
            pvars->timer = 60;
            pvars->rate = 0.016666668f;
            if (pvars->sound_slot == -1 || (slot = D_001A30B0 + (pvars->sound_slot << 7), *(void **)(slot + 0xDC) != self)
                || slot[0xD0] == 0) {
                pvars->sound_slot = func_003A52A0(1, 4, self);
            }
        }
        if (func_0038CAD0(pvars) != 0) {
            if (pvars->sound_slot != -1 && (slot = D_001A30B0 + (pvars->sound_slot << 7), *(void **)(slot + 0xDC) == self)
                && slot[0xD0] != 0) {
                func_003A4F28(pvars->sound_slot);
            }
            pvars->sound_slot = -1;
            func_L01_004450F0(self, 1, -1);
        } else {
            *(f32 *)(self + 0x18) = func_003C3BE8(pvars->home_z, pvars->home_z + 5.0f, (f32)pvars->timer * pvars->rate);
        }
        break;
    }
    }
}
/* localdecomp:end func_L09_003CE7A0 */
