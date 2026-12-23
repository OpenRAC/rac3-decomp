#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[16];
    s32 unk10;
} C39E3B8;
typedef struct {
    u8 pad0[220];
    s32 unkDC;
} V39E3B8;
typedef struct {
    u8 pad0[36];
    C39E3B8 *unk24;
    u8 pad28[52 - 40];
    u16 unk34;
    u8 pad36[104 - 54];
    V39E3B8 *pVars;
    u8 pad6C[152 - 108];
    s32 unk98;
    u8 pad9C[256 - 156];
} M39E3B8;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} V_003A0200;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} C_003A0200;
typedef struct {
    u8 pad0[0x36];
    s16 f36;
    u8 pad38[0x100 - 0x38];
} M_003A0200;
typedef struct {
    u8 pad0[0x24];
    C_003A0200 *f24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[0x43 - 0x30];
    u8 f43;
    u8 pad44[0x68 - 0x44];
    V_003A0200 *f68;
} O_003A0200;

/* localdecomp:start func_L02_0039FAF0 */
typedef struct {
    s32 item_index;
    s32 alt_item_index;
    f32 progress;
    f32 helix_tighten;
    f32 helix_angle;
    u8 pad14[3];
    u8 auto_start;
    u8 use_alt;
    u8 b19;
    u8 pad1A[2];
    s32 parent_index;
    f32 parent_offset[4];
} St_0039FAF0;
typedef struct Obj_0039FAF0 Obj_0039FAF0;
struct Obj_0039FAF0 {
    u8 pad0[0x10];
    f32 pos[4];
    u8 b20;
    u8 pad21[0x31 - 0x21];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x43 - 0x36];
    u8 b43;
    u8 pad44[0x60 - 0x44];
    u8 b60;
    u8 pad61[7];
    St_0039FAF0 *p68;
    u8 pad6C[0x95 - 0x6C];
    u8 b95;
    u8 pad96[0xB0 - 0x96];
    u8 bB0;
    u8 padB1[0xC0 - 0xB1];
    vu0_q m[3];
    u8 padF0[0x100 - 0xF0];
};
typedef struct {
    u8 pad0[0xDC];
    s32 wDC;
} V_0039FAF0;

extern Obj_0039FAF0 *D_L02_001DE99C;
extern s32 D_001D545C;
extern u8 D_001BBC40[][16];
extern s32 func_L01_0044C108(void *);
extern void func_L02_003A0030_0039FAF0(void *);
extern void func_0038D000(void *, void *, void *);
extern void func_L02_003A02D8(void *, s32);
extern void func_L02_00335DB0(void *);
extern void func_L02_003A0158(s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L02_003A0C18(void *);
extern void func_L02_003A0058(void *, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00404808(void *, void *);
extern void func_L02_003A0498(u8 *);
extern s32 func_00382468(s32);
extern void func_L02_003A0978(void *);
extern s32 func_L01_004561B8(void *);

/* Update function of a machine that produces one of two item mobys. It follows a parent moby if
   it has one, starts production on request or on its own, plays the build-up effects while
   growing the item into shape, and releases it. */
void func_L02_0039FAF0(Obj_0039FAF0 *moby) {
    St_0039FAF0 *pvars;
    Obj_0039FAF0 *m;
    Obj_0039FAF0 *item;
    f32 offset[4];
    f32 angle;
    V_0039FAF0 *item_pvars;

    if (func_L01_0044C108(moby->pos) == 0) {
        return;
    }
    func_L02_003A0030_0039FAF0(moby);
    pvars = moby->p68;
    if (pvars->parent_index >= 0) {
        m = D_L02_001DE99C;
        m = m + pvars->parent_index;
        func_0038D000(offset, pvars->parent_offset, m->m);
        vec_add_ba(moby->pos, offset, m->pos);
        moby->h34 |= 0x100;
        moby->m[0] = m->m[0];
        moby->m[1] = m->m[1];
        moby->m[2] = m->m[2];
    }
    switch (moby->b95) {
    case 1:
        if (pvars->auto_start != 0 && moby->b31 == 0) {
            if (pvars->b19 == 0 || (D_001BBC40[D_001D545C][moby->bB0] & 0x80) == 0) {
                func_L02_003A02D8(moby, 0);
            }
        }
        break;
    case 2:
        if (moby->b60 & 2) {
            m = &D_L02_001DE99C[pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index];
            func_L02_00335DB0(m);
            func_L02_003A0158(pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index, 2);
            *(vu0_q *)m->pos = *(vu0_q *)moby->pos;
            m->pos[2] += -1.1f;
            if (moby->b43 != 2) {
                func_003C3A10(moby, 2, 0, 0);
            }
            func_L01_004450F0(moby, 2, 3);
        }
        break;
    case 3:
        if (moby->b60 & 2) {
            if (moby->b43 != 0) {
                func_003C3A10(moby, 0, 0, 0);
            }
            moby->b95 = 1;
        }
        break;
    }
    switch (moby->b20) {
    case 1:
        break;
    case 2:
        angle = func_0038DAB8(pvars->helix_angle, 0.0628318563f);
        pvars->helix_angle = angle;
        pvars->progress += 0.030000001f;
        if (pvars->progress >= 1.0f) {
            pvars->progress = 1.0f;
        }
        if (pvars->progress > 0.5f) {
            pvars->helix_tighten += 0.060000002f;
            if (pvars->helix_tighten >= 1.0f) {
                pvars->helix_tighten = 1.0f;
                func_L02_003A0C18(moby);
                func_L01_004450F0(moby, 3, -1);
            }
        }
        func_L02_003A0058(moby, pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index, 1.0f, 0.1f, 1.0f, 3.0f, -0.55f, 3.0f, pvars->progress);
        func_L01_00404808(func_L02_003A0498, moby);
        if (func_00382468(3) == 0) {
            func_L02_003A0978(moby);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            pvars->progress = 0;
        }
        pvars->progress += 0.18f;
        if (pvars->progress >= 1.0f) {
            pvars->progress = 1.0f;
            func_L01_004450F0(moby, 4, -1);
        }
        func_L02_003A0058(moby, pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index, 0.1f, 2.0f, 3.0f, 0.5f, 3.0f, 3.0f, pvars->progress);
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            pvars->progress = 0;
        }
        pvars->progress += 0.096f;
        if (pvars->progress >= 1.0f) {
            func_L02_003A0158(pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index, 0);
            pvars->progress = 1.0f;
            func_L01_004450F0(moby, 5, -1);
        }
        func_L02_003A0058(moby, pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index, 2.0f, 1.0f, 0.5f, 1.0f, 3.0f, 3.0f, pvars->progress);
        break;
    case 5:
        item = &D_L02_001DE99C[pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index];
        if (fabs_asm(item->pos[2] - moby->pos[2]) < 0.1f) {
            item_pvars = (V_0039FAF0 *)item->p68;
            if (pvars->parent_index < 0) {
                item_pvars->wDC = 2;
            } else {
                item_pvars->wDC = 0;
            }
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L02_0039FAF0 */
