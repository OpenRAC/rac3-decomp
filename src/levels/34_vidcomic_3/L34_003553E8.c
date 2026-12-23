#include "common.h"

/* localdecomp:start func_L34_003553E8 */
#include "vu0.h"

typedef struct {
    f32 bottom_z;
    f32 top_z;
    f32 speed;
    s32 sound_slot;
} V_003553E8;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x20 - 0x1C];
    u8 f20;
    u8 pad21[0x68 - 0x21];
    V_003553E8 *f68;
} S_003553E8;

typedef struct {
    u8 pad0[0x80];
    f32 f80;
    f32 f84;
    f32 f88;
} G_003553E8;

extern u8 D_001A30B0[];
extern G_003553E8 D_001A4BE0;
extern void *D_001A4F3C[];
extern f32 D_L34_001DD9F8;
extern f32 D_L34_001DD9FC;
extern f32 D_L34_001DDA00;
extern f32 D_L34_001DDA04;
__asm__(".extern D_L34_001DD9F8, 4");
__asm__(".extern D_L34_001DD9FC, 4");
__asm__(".extern D_L34_001DDA00, 4");
__asm__(".extern D_L34_001DDA04, 4");
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_L01_004482A0(f32 *, f32, f32 *, f32, f32, f32);

/* Update of a lift: standing on it sends it up toward height 144.5 (state 2), it moves only
   while the hero's x is between two limits, and returns to its start height (state 3) when the
   hero drops below it. */
void func_L34_003553E8(S_003553E8 *moby) {
    V_003553E8 *pvars = moby->f68;
    u8 *sound;

    switch (moby->f20) {
    case 0:
        pvars->bottom_z = moby->f18;
        pvars->top_z = 144.5f;
        pvars->sound_slot = -1;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (pvars->sound_slot != -1) {
            sound = D_001A30B0 + (pvars->sound_slot << 7);
            if (*(void **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                func_003A4F28(pvars->sound_slot);
            }
        }
        pvars->sound_slot = -1;
        if (D_001A4F3C[0] == moby && moby->f18 < pvars->top_z - 1.0f) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (D_L34_001DDA00 < D_001A4BE0.f80 && D_001A4BE0.f80 < D_L34_001DDA04) {
            if (pvars->sound_slot == -1) {
                pvars->sound_slot = func_003A52A0(0, 4, moby);
            } else {
                sound = D_001A30B0 + (pvars->sound_slot << 7);
                if (*(void **)(sound + 0xDC) != moby || sound[0xD0] == 0) {
                    pvars->sound_slot = func_003A52A0(0, 4, moby);
                }
            }
            if (func_L01_004482A0(&moby->f18, pvars->top_z, &pvars->speed, 0.00040000002f, 0.00040000002f, D_L34_001DD9FC * 0.020000001f) < 0.01f) {
                func_L01_004450F0(moby, 1, -1);
            }
        } else {
            if (pvars->sound_slot != -1) {
                sound = D_001A30B0 + (pvars->sound_slot << 7);
                if (*(void **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    func_003A4F28(pvars->sound_slot);
                }
            }
            pvars->sound_slot = -1;
        }
        if (D_001A4BE0.f88 < moby->f18) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        if (pvars->sound_slot == -1) {
            pvars->sound_slot = func_003A52A0(0, 4, moby);
        } else {
            sound = D_001A30B0 + (pvars->sound_slot << 7);
            if (*(void **)(sound + 0xDC) != moby || sound[0xD0] == 0) {
                pvars->sound_slot = func_003A52A0(0, 4, moby);
            }
        }
        if (D_001A4F3C[0] == moby) {
            func_L01_004450F0(moby, 2, -1);
        }
        if (fabs_asm(func_L01_004482A0(&moby->f18, pvars->bottom_z, &pvars->speed, 0.008f, 0.004f, D_L34_001DD9F8 * 0.020000001f)) < 0.01f) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L34_003553E8 */
