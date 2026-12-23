#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003EEA08 (src/levels/shared/L01_003EB9C8.c). */
#include "common.h"
#include "vu0.h"
typedef int s128_003ED620 __attribute__((mode(TI)));
extern s128_003ED620 D_L01_001E2A40_003ECAC8[];
extern s32 (**func_L01_0043B568(s32, s32, s32))(void *);
#include "vu0.h"
extern s32 func_L01_004A74A0(s32, s32, void *, s32);

/* localdecomp:start func_L01_003ECAC8 */
typedef struct Ent_003EEA08 {
    f32 f0;
    f32 f4;
    u8 pad8[4];
    s32 fC;
    u8 pad10[8];
    u8 f18;
    u8 pad19[7];
} Ent_003EEA08;

extern s32 D_L01_001DFBEC;
extern u8 sound_slots_base_us[];
extern u8 sound_slot_positions[];
extern void func_003888C8(void *, void *, void *);
extern f32 func_00388770(void *);
extern s32 func_00388398(void *);
extern s32 func_L01_004A74A0(s32, s32, void *, s32);
extern void func_0039FB08(s32);
extern s32 func_0039FFC8(u32, s32);
extern s32 func_0037E1D8(s32);

void ambient_box_update(u8 *self) {
    s32 *sub = *(s32 **)(self + 8);
    vu0_v4 d;
    vu0_v4 v;
    vu0_v4 w;
    Ent_003EEA08 *ent;
    s32 inside;
    s32 flags;
    f32 scale;
    f32 len;
    s32 a;
    s32 b;

    if (sub[6] == 0) return;
    if (sub[0] == -1) return;
    vec_sub_ba(&d, D_L01_001E2A40_003ECAC8, self + 0x40);
    d.w = 0;
    inside = 1;
    func_003888C8(&v, &d, self + 0x50);
    if (v.x > 1.0f) {
        v.x = 1.0f;
        inside = 0;
    }
    if (v.x < -1.0f) {
        v.x = -1.0f;
        inside = 0;
    }
    if (v.y > 1.0f) {
        v.y = 1.0f;
        inside = 0;
    } else if (v.y < -1.0f) {
        v.y = -1.0f;
        inside = 0;
    }
    if (v.z > 1.0f) {
        v.z = 1.0f;
        inside = 0;
    } else if (v.z < -1.0f) {
        v.z = -1.0f;
        inside = 0;
    }
    ent = (Ent_003EEA08 *)(sub[0] * 32 + D_L01_001DFBEC);
    flags = 0;
    if (ent->f18) flags |= 4;
    if (inside == 1) {
        {
            s32 idx = sub[4];
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_0039FB08(idx);
            }
        }
        sub[4] = -1;
        {
            s32 idx = sub[5];
            u8 *slot;

            if (idx == -1 || (slot = sound_slots_base_us + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
                if (func_00388398(sub + 3)) {
                    sub[5] = func_L01_004A74A0(sub[0], flags | 0x110, self, 0x400);
                    if (sub[2] > 0) {
                        sub[3] = (s32)((sub[1] + func_0037E1D8(sub[2] - sub[1])) * 60.0f);
                    }
                }
            } else {
                func_0039FFC8(idx, ent->fC);
            }
        }
        return;
    }
    scale = 1.0f;
    func_003888C8(&v, &v, self + 0x10);
    vec_add_ba(&v, &v, self + 0x40);
    vec_sub_ab(&w, D_L01_001E2A40_003ECAC8, &v);
    len = func_00388770(&w);
    if (ent->f4 < len) {
        {
            s32 idx = sub[4];
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_0039FB08(idx);
            }
        }
        sub[4] = -1;
        {
            s32 idx = sub[5];
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_0039FB08(idx);
            }
        }
        sub[5] = -1;
    } else {
        scale = len * (scale / (ent->f4 - ent->f0));
    }
    if (scale < 0.2f) {
        f32 t = (0.2f - scale) * 5.0f;
        f32 u = 1.0f - t;
        f32 k = ent->fC / sqrt_asm(t * t + u * u);

        b = t * k;
        a = u * k;
        {
            s32 idx = sub[5];
            u8 *slot;

            if (idx == -1 || (slot = sound_slots_base_us + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
                sub[5] = func_L01_004A74A0(sub[0], flags | 0x110, self, 0x400);
            }
        }
        func_0039FFC8(sub[5], b);
    } else {
        {
            s32 idx = sub[5];
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) {
                    func_0039FB08(idx);
                    sub[5] = -1;
                }
            }
        }
        a = ent->fC * (1.0f - scale);
    }
    {
        s32 idx = sub[4];
        u8 *slot;

        if (idx == -1 || (slot = sound_slots_base_us + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
            if (a > 0) sub[4] = func_L01_004A74A0(sub[0], flags | 0x10, self, 0x400);
        }
    }
    if (sub[4] != -1) {
        *(vu0_q *)(sound_slot_positions + (sub[4] << 7)) = *(vu0_q *)&v;
    }
    func_0039FFC8(sub[4], a);
}
/* localdecomp:end func_L01_003ECAC8 */
