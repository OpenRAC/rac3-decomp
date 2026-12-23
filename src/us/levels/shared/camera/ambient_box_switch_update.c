#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003F02D8 (src/levels/shared/L01_003EB9C8.c). */
#include "common.h"
#include "vu0.h"
typedef int s128_003ED620 __attribute__((mode(TI)));
extern s128_003ED620 D_L01_001E2A40_003EE398[];
extern s32 (**func_L01_0043B568(s32, s32, s32))(void *);
#include "vu0.h"
extern s32 func_L01_004A74A0(s32, s32, void *, s32);
extern s32 func_L01_004A74A0(s32, s32, void *, s32);
#include "vu0.h"
#include "vu0.h"
extern s32 func_L01_004A74A0(s32, s32, void *, s32);
extern s32 func_L01_004A74A0(s32, s32, void *, s32);
#include "vu0.h"
extern s32 func_L01_004A74A0(s32, s32, void *, s32);

/* localdecomp:start func_L01_003EE398 */
typedef struct SwitchBoxSoundDef {
    f32 f0;
    f32 f4;
    u8 pad8[4];
    s32 fC;
    u8 pad10[8];
    u8 f18;
    u8 pad19[7];
} SwitchBoxSoundDef;

typedef struct AmbientBoxSwitchVars {
    s32 ids[4];
    s32 s10;
    s32 s14;
    s32 s18;
    s32 sA;
    s32 sB;
    s32 k;
    s32 pad28;
    s32 w2C;
} AmbientBoxSwitchVars;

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

void ambient_box_switch_update(u8 *self)
{
    AmbientBoxSwitchVars *sub = *(AmbientBoxSwitchVars **)(self + 8);
    vu0_v4 d;
    vu0_v4 v;
    vu0_v4 w;
    SwitchBoxSoundDef *ent;
    s32 inside;
    s32 flags;
    f32 scale;
    f32 len;
    s32 a;
    s32 b;

    if (sub->w2C != -1) {
        {
            s32 idx = sub->sA;
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_0039FB08(idx);
            }
        }
        sub->sA = -1;
        {
            s32 idx = sub->sB;
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_0039FB08(idx);
            }
        }
        sub->k = sub->w2C;
        sub->sB = -1;
        sub->w2C = -1;
    }
    vec_sub_ba(&d, D_L01_001E2A40_003EE398, self + 0x40);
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
    ent = (SwitchBoxSoundDef *)(sub->ids[sub->k] * 32 + D_L01_001DFBEC);
    flags = 0;
    if (ent->f18) flags |= 4;
    if (inside == 1) {
        {
            s32 idx = sub->sA;
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_0039FB08(idx);
            }
        }
        sub->sA = -1;
        {
            s32 idx = sub->sB;
            u8 *slot;

            if (idx == -1 || (slot = sound_slots_base_us + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
                if (func_00388398(&sub->s18)) {
                    sub->sB = func_L01_004A74A0(sub->ids[sub->k], flags | 0x110, self, 0x400);
                    if (sub->s14 > 0) {
                        sub->s18 = (s32)((sub->s10 + func_0037E1D8(sub->s14 - sub->s10)) * 60.0f);
                    }
                }
            }
        }
        return;
    }
    scale = 1.0f;
    func_003888C8(&v, &v, self + 0x10);
    vec_add_ba(&v, &v, self + 0x40);
    vec_sub_ab(&w, D_L01_001E2A40_003EE398, &v);
    len = func_00388770(&w);
    if (ent->f4 < len) {
        {
            s32 idx = sub->sA;
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_0039FB08(idx);
            }
        }
        sub->sA = -1;
        {
            s32 idx = sub->sB;
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_0039FB08(idx);
            }
        }
        sub->sB = -1;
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
            s32 idx = sub->sB;
            u8 *slot;

            if (idx == -1 || (slot = sound_slots_base_us + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
                sub->sB = func_L01_004A74A0(sub->ids[sub->k], flags | 0x110, self, 0x400);
            }
        }
        func_0039FFC8(sub->sB, b);
    } else {
        {
            s32 idx = sub->sB;
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) {
                    func_0039FB08(idx);
                    sub->sB = -1;
                }
            }
        }
        a = ent->fC * (1.0f - scale);
    }
    {
        s32 idx = sub->sA;
        u8 *slot;

        if (idx == -1 || (slot = sound_slots_base_us + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
            if (a > 0) sub->sA = func_L01_004A74A0(sub->ids[sub->k], flags | 0x10, self, 0x400);
        }
    }
    if (sub->sA != -1) {
        *(vu0_q *)(sound_slot_positions + (sub->sA << 7)) = *(vu0_q *)&v;
    }
    func_0039FFC8(sub->sA, a);
}
/* localdecomp:end func_L01_003EE398 */
