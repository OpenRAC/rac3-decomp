#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L08_003A8388 */
typedef struct {
    u8 p0[0x10];
    s32 w10;
} P_3A8388;

typedef struct {
    u8 p0[0x10];
    f32 x;
    f32 y;
    u8 p18[0x20 - 0x18];
    u8 state;
    u8 p21[3];
    P_3A8388 *p24;
    u8 p28[0x34 - 0x28];
    u16 h34;
    u8 p36[0x68 - 0x36];
    void *pvars;
    u8 p6C[0x98 - 0x6C];
    s32 w98;
    u8 p9C[0xAA - 0x9C];
    s16 class_id;
    u8 pAC[0xB0 - 0xAC];
    u8 bB0;
} M_3A8388;

typedef struct {
    u8 p0[0x80];
    f32 home_x;
    f32 home_y;
    u8 p88[0x90 - 0x88];
    s32 trigger_index;
    f32 start_x;
    f32 start_y;
} C_3A8388;

extern s32 D_001D545C;
__asm__(".extern D_001D545C, 4");
extern u8 D_001BBC40[];
extern u8 *D_L08_001DF21C;
__asm__(".extern D_L08_001DF21C, 16");
extern u8 *D_L08_001DF21C_003A8388;
__asm__(".extern D_L08_001DF21C_003A8388, 4");
extern s32 func_L01_0044C108(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00456230(void *, s32);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_004561B8(void *);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_004AA760(s32, void *);
extern void func_003C4DA8(void *, void *, void *, void *);

/* Update of a moby that starts hidden, shifted in x or y, and once its trigger moby fires slides
   back to its placed position at 0.1 a frame. It stays in place from the start if it has no
   trigger or its progress flag is set. */
void func_L08_003A8388(M_3A8388 *moby) {
    C_3A8388 *pvars;
    vu0_v4 movement;
    f32 step;
    f32 new_coord;

    if (func_L01_0044C108((u8 *)moby + 0x10) == 0) {
        return;
    }
    pvars = (C_3A8388 *)moby->pvars;
    switch (moby->state) {
    case 0:
        if (pvars->trigger_index == -1 || (D_001BBC40[moby->bB0 + (D_001D545C << 4)] & 0x80) != 0) {
            func_L01_004450F0(moby, 3, -1);
        } else {
            *(vu0_v4 *)((u8 *)pvars + 0x80) = *(vu0_v4 *)((u8 *)moby + 0x10);
            if (pvars->start_x != -1.0f) {
                moby->x = pvars->start_x;
                moby->w98 = 0;
                moby->h34 |= 0x41;
            } else if (pvars->start_y != -1.0f) {
                moby->y = pvars->start_y;
                moby->w98 = 0;
                moby->h34 |= 0x41;
            }
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        if (func_L01_00456250(D_L08_001DF21C + (pvars->trigger_index << 8)) != 0) {
            moby->h34 &= 0xFFBE;
            moby->w98 = moby->p24->w10;
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0 && D_001D545C == 8 && pvars->trigger_index != -1 &&
            *(s16 *)(D_L08_001DF21C_003A8388 + (pvars->trigger_index << 8) + 0xAA) != moby->class_id) {
            func_003A52A0(0, 0x14, moby);
        }
        if (pvars->start_x != -1.0f) {
            new_coord = moby->x + (pvars->start_x < pvars->home_x ? 0.1f : -0.1f);
            moby->x = new_coord;
            if (fabs_asm(new_coord - pvars->start_x) >= 1.95f) {
                func_L01_00456230(moby, 1);
            }
            if (fabs_asm(moby->x - pvars->home_x) < 0.05f) {
                func_L01_004AA760(0, moby);
                func_L01_004450F0(moby, 3, -1);
            }
        } else if (pvars->start_y != -1.0f) {
            new_coord = moby->y + (pvars->start_y < pvars->home_y ? 0.1f : -0.1f);
            moby->y = new_coord;
            if (fabs_asm(new_coord - pvars->start_y) >= 1.95f) {
                func_L01_00456230(moby, 1);
            }
            if (fabs_asm(moby->y - pvars->home_y) < 0.05f) {
                func_L01_004AA760(0, moby);
                func_L01_004450F0(moby, 3, -1);
            }
        }
        break;
    }
    /* Passes this frame's movement to the pvars record at +0x30, probably so that whatever
       stands on the moby is carried along. */
    vec_sub_ab(&movement, (u8 *)moby + 0x10, (u8 *)pvars + 0x70);
    func_003C4DA8((u8 *)pvars + 0x30, &movement, (u8 *)moby + 0xF0, (u8 *)moby + 0xF0);
    *(vu0_v4 *)((u8 *)pvars + 0x70) = *(vu0_v4 *)((u8 *)moby + 0x10);
}
/* localdecomp:end func_L08_003A8388 */
