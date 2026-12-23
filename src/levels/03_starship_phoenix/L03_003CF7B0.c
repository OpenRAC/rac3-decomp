#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L03_003CF7B0 */
extern u8 D_00142CBE[];
extern s32 D_001D6694;
extern s32 D_001A71A4[];
extern u8 D_001A4C60[];
extern void func_003C2880(void *);
extern void func_L03_003CFB90(u8 *);
extern void func_L03_003CFAE8(u8 *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_L03_004497E8(void *, s32, s32, s32);
extern s32 func_0038CAD0(void *);
extern s32 func_L02_003E71A8(f32, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern void func_L03_004495A8(void *, s32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_0045BD10(void *, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_L01_00459C50(s32);
extern void func_003C4A40(void *, void *);
extern void func_L01_0045A9F0(void *);
/* Update of a character that walks a path (removed unless the flag at D_00142CBE is set). State
   1 walks, turning back and pausing when the hero is within 5 units ahead; state 2 is the
   reaction to being hit, with a color flash. It is hidden while the word at 0x1D6694 is 2 or the
   hero is in state 0x65. */
void func_L03_003CF7B0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 state;
    f32 to_hero[4];
    s32 direction;
    if (D_00142CBE[0] == 0) {
        func_003C2880(moby);
        return;
    }
    if (D_001D6694 == 2 || D_001A71A4[0] == 0x65) {
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
    } else {
        moby[0x31] = 1;
        *(u16 *)(moby + 0x34) &= ~1;
    }
    state = moby[0x20];
    switch (state) {
    case 0:
        func_L03_003CFB90(moby);
        func_L01_004450F0(moby, 1, -1);
        if (moby[0x43] != 2) {
            func_003C3A10(moby, 2, 0, 10);
        }
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            func_L03_004497E8(moby, *(s32 *)(pvars + 0x2A0), 1, -1);
        }
        if (func_0038CAD0(pvars + 0x2C8) != 0) {
            if (func_L02_003E71A8(5.0f, moby + 0x10, D_001A4C60) != 0) {
                vec_sub_ba(to_hero, D_001A4C60, moby + 0x10);
                if (func_0038CE68(to_hero, pvars + 0xD0) > 0.0f) {
                    direction = -*(s32 *)(pvars + 0x2CC);
                    *(s32 *)(pvars + 0x2CC) = direction;
                    func_L03_004497E8(moby, *(s32 *)(pvars + 0x2A0), (direction == 1) ? 1 : -1, -1);
                }
                *(s32 *)(pvars + 0x2C8) = 0x53;
            }
        }
        if (*(s32 *)(pvars + 0x2C8) != 0) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 10);
            }
        } else {
            if (moby[0x43] != 2) {
                func_003C3A10(moby, 2, 0, 10);
            }
        }
        func_L03_004495A8(moby, *(s32 *)(pvars + 0x2A0));
        func_L01_0045BD10(moby, func_0038D160(*(f32 *)(pvars + 0xD0), *(f32 *)(pvars + 0xD4)));
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            moby[0xBC] = 0;
            *(s32 *)(pvars + 0x2D0) = (*(s32 *)(pvars + 0x2D4) != 0) ? 0xFA : 0x7D;
            if (moby[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 10);
            }
            *(s32 *)(pvars + 0x2D8) = *(s32 *)(pvars + 0x2D8) + 1;
            if (*(s32 *)(pvars + 0x2D8) < 6) {
                func_L01_00451E78(moby, 1, 0.0f);
            }
            if (*(s32 *)(pvars + 0x2D4) != 0) {
                func_L01_00459C50(5);
            }
            pvars[0x297] = 0xFF;
            func_003C4A40(moby, pvars + 0x290);
        }
        if (moby[0x60] & 2) {
            if (moby[0xBC] == 0 && *(s32 *)(pvars + 0x2D4) != 0) {
                moby[0xBC] = 1;
                if (moby[0x43] != 1) {
                    func_003C3A10(moby, 1, 0, 10);
                }
            } else {
                func_L01_004450F0(moby, 1, -1);
            }
        }
        func_L01_0045A9F0(moby);
        break;
    }
    func_L03_003CFAE8(moby);
}
/* localdecomp:end func_L03_003CF7B0 */

/* localdecomp:start func_L03_003CFAE8 */
extern s32 func_0038CAD0(void *);
extern void *func_L01_00447490(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_0044ABD0(void *, void *);
extern s32 D_001A71A4[];

/* Takes a pending hit on the walking character once its hit cooldown at pvars+0x2D0 has run out,
   noting at pvars+0x2D4 whether it came from class 0x47 with the hero not in state 0x15, and
   switches to state 2. Also runs its color pulse. */
void func_L03_003CFAE8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    void *hit;

    if (func_0038CAD0(pvars + 0x2D0) != 0) {
        s32 from_class_47;
        hit = func_L01_00447490(moby, 0x10000, 0);
        from_class_47 = 0;
        if (hit != 0) {
            void *attacker = *(void **)((u8 *)hit + 0x20);
            if (attacker != 0 && *(s16 *)((u8 *)attacker + 0xAA) == 0x47) {
                from_class_47 = D_001A71A4[0] != 0x15;
            }
        }
        *(s32 *)(pvars + 0x2D4) = from_class_47;
        if (hit != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
    }
    *(u8 *)(moby + 0xA8) = 0xFF;
    func_L01_0044ABD0(moby, pvars + 0x290);
}
/* localdecomp:end func_L03_003CFAE8 */

/* localdecomp:start func_L03_003CFB90 */
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L01_00477ED0(void *);

/* Sets up the walking character: its walker block's flags and tuning values, speed and turn
   limits, a path direction of 1, and func_L01_00477ED0 on the two words at pvars+0x2A0. */
void func_L03_003CFB90(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    void **p;
    s32 i;

    *(s32 *)(pvars + 0x68) |= 0x90;
    *(f32 *)(pvars + 0x30) = 0.3f;
    *(f32 *)(pvars + 0x38) = 0.8f;
    *(f32 *)(pvars + 0x34) = 0.3f;
    *(f32 *)(pvars + 0x64) = 0.2f;
    *(f32 *)(pvars + 0x3C) = 0.8f;
    *(f32 *)(pvars + 0x40) = 1.4835298f;
    *(f32 *)(pvars + 0x60) = 0.08726646f;
    *(f32 *)(pvars + 0x5C) = 0.00392f;
    func_L01_0045BD78(moby, 0.051200002f, 0.16000001f, 0.015079645f, 0.33510324f);
    *(s32 *)(pvars + 0x2CC) = 1;
    p = (void **)(pvars + 0x2A0);
    i = 1;
    do {
        i--;
        func_L01_00477ED0(*p);
        p++;
    } while (i >= 0);
}
/* localdecomp:end func_L03_003CFB90 */
