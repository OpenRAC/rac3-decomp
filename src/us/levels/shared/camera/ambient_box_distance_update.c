#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003EF708 (src/levels/shared/L01_003EB9C8.c). */
#include "common.h"
#include "vu0.h"
extern s32 (**func_L01_0043B568(s32, s32, s32))(void *);
#include "vu0.h"
extern s32 func_L01_004A74A0(s32, s32, void *, s32);
extern s32 func_L01_004A74A0(s32, s32, void *, s32);
#include "vu0.h"
#include "vu0.h"
extern s32 func_L01_004A74A0(s32, s32, void *, s32);
extern s32 func_L01_004A74A0(s32, s32, void *, s32);

/* localdecomp:start func_L01_003ED7C8 */
#include "vu0.h"

typedef struct Ent_003EF708 {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[8];
    u8 f18;
    u8 pad19[7];
} Ent_003EF708;

extern s32 D_L01_001DFBEC;
extern u8 D_L01_001E2A40_003ED7C8[];
extern u8 sound_slots_base_us[];
extern u8 sound_slot_positions[];
extern void func_003888C8(void *, void *, void *);
extern f32 func_00388770(void *);
extern s32 func_00388398(void *);
extern s32 func_0039EA60(void *, s32, f32, f32, f32);
extern s32 func_0039FFC8(u32, s32);
extern s32 func_0037E1D8(s32);

void ambient_box_distance_update(u8 *self) {
    s32 *sub = *(s32 **)(self + 8);
    vu0_v4 d;
    vu0_v4 s;
    vu0_v4 v;
    vu0_v4 w;
    f32 lw;
    f32 lv;
    f32 r;
    s32 flags;
    s32 id;
    u8 *slot;
    vu0_q qa, qb;

    s.z = s.y = s.x = *(f32 *)(self + 0xC);
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)D_L01_001E2A40_003ED7C8));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(self + 0x40)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(d) : "j"(qa));
    d.w = 0;
    func_003888C8(&v, &d, self + 0x50);
    func_003888C8(&w, &s, self + 0x50);
    lw = func_00388770(&w);
    lv = func_00388770(&v);
    if (lv < lw) {
        flags = 0x10;
        if (fabs_asm(v.x) <= 1.0f && fabs_asm(v.y) <= 1.0f && fabs_asm(v.z) <= 1.0f) {
            id = ((Ent_003EF708 *)D_L01_001DFBEC)[sub[0]].fC;
        } else {
            if (v.x > 1.0f) {
                v.x = 1.0f;
            } else if (v.x < -1.0f) {
                v.x = -1.0f;
            }
            if (v.y > 1.0f) {
                v.y = 1.0f;
            } else if (v.y < -1.0f) {
                v.y = -1.0f;
            }
            if (v.z > 1.0f) {
                v.z = 1.0f;
            } else if (v.z < -1.0f) {
                v.z = -1.0f;
            }
            r = func_00388770(&v);
            id = func_0039EA60(&((Ent_003EF708 *)D_L01_001DFBEC)[sub[0]], 0, lv, r, lw);
        }
        if (((Ent_003EF708 *)D_L01_001DFBEC)[sub[0]].f18) {
            flags = 0x14;
        }
        slot = sound_slots_base_us + (sub[4] << 7);
        if (*(u8 **)(slot + 0x100) != self || slot[0xD0] == 0) {
            if (func_00388398(sub + 3)) {
                sub[4] = func_L01_004A74A0(sub[0], flags, self, id);
                if (sub[2] > 0) {
                    sub[3] = (s32)((sub[1] + func_0037E1D8(sub[2] - sub[1])) * 60.0f);
                }
            } else {
                sub[4] = -1;
            }
        }
        if (sub[4] != -1) {
            func_0039FFC8(sub[4], id);
            func_003888C8(&d, &v, self + 0x10);
            {
                vu0_q pa, pb, pr;

                __asm__("lqc2 %0, %1" : "=j"(pb) : "m"(*(vu0_v4 *)(self + 0x40)));
                __asm__("lqc2 %0, %1" : "=j"(pa) : "m"(d));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(pr) : "j"(pa), "j"(pb));
                __asm__("sqc2 %1, %0" : "=m"(d) : "j"(pr));
            }
            *(vu0_q *)(sound_slot_positions + (sub[4] << 7)) = *(vu0_q *)&d;
        }
    } else {
        s32 index = sub[4];
        if (index != -1) {
            u8 *slot2 = sound_slots_base_us + (index << 7);
            if (*(u8 **)(slot2 + 0x100) == self && slot2[0xD0]) {
                func_0039FB08(index);
            }
        }
        sub[4] = -1;
    }
}
/* localdecomp:end func_L01_003ED7C8 */
