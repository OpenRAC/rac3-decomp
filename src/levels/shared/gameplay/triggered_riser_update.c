#include "common.h"

/* localdecomp:start func_L23_00332920 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} W_00332920;
typedef struct {
    u8 pad0[0x30];
    u8 b30[0x40];
    vu0_q v70;
    union {
        vu0_q q;
        f32 f[4];
    } v80;
    s32 w90;
    s32 w94;
    s32 w98;
    s32 w9C;
    s32 wA0;
} S_00332920;
typedef struct {
    u8 pad0[0x10];
    vu0_q v10;
    u8 b20;
    u8 b21;
    u8 pad22[2];
    W_00332920 *w24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[0x38];
    S_00332920 *p68;
    u8 pad6C[0x84];
    u8 bF0[1];
} O_00332920;

__asm__(".extern D_L23_001DCC74, 4");
__asm__(".extern D_L23_001DCC78, 4");
extern f32 D_L23_001DCC74;
extern f32 D_L23_001DCC78;
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern u8 D_001A30B0[];
extern s32 func_L01_00456250(void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_0038CAD0(void *);
extern void func_003C4DA8(void *, void *, void *, void *);

/* Update function of a triggered riser: it moves between its placed position and a lowered one
   near the ground, rising while its trigger is set and sinking otherwise, with a looping sound
   while it travels. Riders are carried by the movement. */
void func_L23_00332920(O_00332920 *moby) {
    S_00332920 *pvars;
    vu0_q previous_pos[1];
    vu0_q delta[1];
    vu0_q *position;
    f32 ground_z;
    f32 fraction;

    position = &moby->v10;
    pvars = moby->p68;
    previous_pos[0] = *position;
    if (moby->b21 != 0xFF) {
        pvars->w98 = func_L01_00456250(moby);
    }
    switch (moby->b20) {
    case 0:
        pvars->w9C = -1;
        pvars->v70 = moby->v10;
        pvars->v80.q = moby->v10;
        ground_z = func_003C3D30(position, 0, 0, 0.5f);
        pvars->v80.f[2] = ground_z + D_L23_001DCC74 * moby->f2C / moby->w24->f24;
        if (D_001D545C == 0x17) {
            pvars->v80.f[2] = pvars->v80.f[2] + D_L23_001DCC78;
        }
        pvars->w98 = pvars->w90;
        pvars->w94 = (s32)((f32)pvars->w94 * 50.0f);
        if (pvars->w98 != 0) {
            moby->v10 = pvars->v70;
            pvars->wA0 = pvars->w94;
        } else {
            moby->v10 = pvars->v80.q;
            pvars->wA0 = 0;
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (pvars->w98 != 0 && pvars->wA0 < pvars->w94) {
            func_L01_004450F0(moby, 2, -1);
        } else if (pvars->w98 == 0 && pvars->wA0 > 0) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 2: {
        s32 id = pvars->w9C;
        u8 *e;
        if (id == -1 || (e = D_001A30B0 + (id << 7), *(void **)(e + 0xDC) != moby) || e[0xD0] == 0) {
            pvars->w9C = func_003A52A0(0, 4, moby);
        }
        pvars->wA0 = pvars->wA0 + 1;
        fraction = (f32)pvars->wA0 / (f32)pvars->w94;
        vec_sub_ab(delta, &pvars->v70, &pvars->v80);
        func_0038CE20(delta, delta, fraction);
        vec_add_ba(&moby->v10, delta, &pvars->v80);
        if (pvars->w98 == 0) {
            func_L01_004450F0(moby, 3, -1);
        } else if (pvars->wA0 >= pvars->w94) {
            s32 id2;
            u8 *e2;
            pvars->wA0 = pvars->w94;
            id2 = pvars->w9C;
            if (id2 != -1) {
                e2 = D_001A30B0 + (id2 << 7);
                if (*(void **)(e2 + 0xDC) == moby && e2[0xD0] != 0) {
                    func_003A4F28(id2);
                }
            }
            pvars->w9C = -1;
            func_003A52A0(1, 0, moby);
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    case 3: {
        s32 id = pvars->w9C;
        u8 *e;
        if (id == -1 || (e = D_001A30B0 + (id << 7), *(void **)(e + 0xDC) != moby) || e[0xD0] == 0) {
            pvars->w9C = func_003A52A0(0, 4, moby);
        }
        func_0038CAD0(&pvars->wA0);
        fraction = (f32)pvars->wA0 / (f32)pvars->w94;
        vec_sub_ab(delta, &pvars->v70, &pvars->v80);
        func_0038CE20(delta, delta, fraction);
        vec_add_ba(&moby->v10, delta, &pvars->v80);
        if (pvars->w98 != 0) {
            func_L01_004450F0(moby, 2, -1);
        } else if (pvars->wA0 <= 0) {
            s32 id2;
            u8 *e2;
            pvars->wA0 = 0;
            id2 = pvars->w9C;
            if (id2 != -1) {
                e2 = D_001A30B0 + (id2 << 7);
                if (*(void **)(e2 + 0xDC) == moby && e2[0xD0] != 0) {
                    func_003A4F28(id2);
                }
            }
            pvars->w9C = -1;
            func_003A52A0(1, 0, moby);
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    }
    vec_sub_ba(delta, &moby->v10, previous_pos);
    func_003C4DA8(pvars->b30, delta, moby->bF0, moby->bF0);
}
/* localdecomp:end func_L23_00332920 */
