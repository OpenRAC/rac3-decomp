#include "common.h"
#include "names/us/mp_core.h"
#include "structs/gameplay_types.h"

/* NTSC-U version of func_00294560 (src/mp_core/transition/run_level_transition.c): func_U_0027EC58(6) where PAL passes 5; D_U_0024145C is not small data; after the first loop it repeats the frame until the record at D_U_001A4560 is in state 2 with +0x164 negative, where PAL runs one more frame */

extern void mp_run_level_transition_us(void);

/* localdecomp:start func_U_00294518 */
typedef struct ViewFogSettings {
    u8 pad0[0x228];
    f32 unk_228;
    f32 unk_22C;
    u8 pad230[8];
    f32 unk_238;
    f32 unk_23C;
    u8 pad240[0x10];
    s32 unk_250;
    s32 unk_254;
    s32 unk_258;
} ViewFogSettings;

typedef struct {
    /* 0x000 */ u8 unk_00[0x15C];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ u8 unk_160[4];
    /* 0x164 */ s32 unk_164;
} S_1A43E0;
extern S_1A43E0 D_U_001A4560;
extern s32 D_U_002444C0;
extern s32 mp_menu_load_state_us;
extern s32 D_U_0024145C;
__asm__(".extern D_U_0024145C, 16");
extern s32 D_U_002444EC;
extern u8 mp_stream_state_us[];
extern u8 D_U_001FE1A0[];
extern ViewFogSettings D_U_00246200;
extern u8 D_U_002443E4;
extern u8 D_U_002443E5;
extern u8 D_U_002443E6;
extern f32 D_U_002443E8;
extern f32 D_U_002443EC;
extern f32 D_U_002443F0;
extern f32 D_U_002443F4;
extern char D_U_0024F280[];

extern s32 func_U_00295A18(void);
extern void func_U_0027EC58(s32);
extern void func_U_001264E0(s32);
extern void func_U_00194CB8(s32, s32, s32, s32, s32);
extern void func_U_00194760(void);
extern s32 func_U_00193680(void);
extern void func_U_00294338(void);
extern void func_U_0028CE18(void);
extern void func_U_00193C70(s32);
extern void func_U_00193C40(void);
extern void func_U_002842C8(s32, s32, s32);
extern void func_U_00195048(s32, char *);
extern void func_U_00139E08(s32);
extern void func_U_00288C70(void);
extern void func_U_00287B18(void);
extern void net_update_us(void);
extern s32 func_U_00287770(void);
extern s32 func_U_00194C78(s32);
extern s32 func_U_00194B28(s32);
extern void func_U_00299480(void);

/* Try the animated transition first. Otherwise stop playback, release the six sound banks and
   pump card and audio services until the menu loader completes. */
void mp_run_level_transition_us(void) {
    s32 i;

    if (func_U_00295A18() != 0) {
        return;
    }
    if (D_U_002444C0 != 0x27) {
        func_U_0027EC58(6);
    }
    mp_menu_load_state_us = 0;
    D_U_0024145C = D_U_002444C0;
    func_U_001264E0(0);
    func_U_00194CB8(2, 0, 0, 0, 0);
    func_U_00194760();
    func_U_00193680();
    func_U_00294338();
    func_U_0028CE18();
    mp_stream_state_us[7] = 1;
    for (i = 0; i < 6; i++) {
        if (((SoundStateBankHandles *)D_U_001FE1A0)->slots[i] != 0) {
            func_U_00193C70(((SoundStateBankHandles *)D_U_001FE1A0)->slots[i]);
            func_U_00193C40();
            D_U_002444EC = 0;
            ((SoundStateBankHandles *)D_U_001FE1A0)->slots[i] = 0;
        }
    }
    D_U_00246200.unk_258 = 0x10;
    D_U_00246200.unk_250 = 0;
    D_U_00246200.unk_254 = 0;
    D_U_00246200.unk_228 = 0;
    D_U_00246200.unk_22C = 524288.0f;
    D_U_00246200.unk_238 = 255.0f;
    D_U_00246200.unk_23C = 128.0f;
    D_U_002443E4 = D_U_00246200.unk_250;
    D_U_002443E5 = D_U_00246200.unk_254;
    D_U_002443E6 = D_U_00246200.unk_258;
    D_U_002443E8 = D_U_00246200.unk_228;
    D_U_002443EC = 524288.0f;
    D_U_002443F0 = 255.0f;
    D_U_002443F4 = 128.0f;
    func_U_002842C8(0, 0, 0);
    func_U_00195048(D_U_0024145C, D_U_0024F280);
    mp_stream_state_us[7] = 1;
    do {
        func_U_001264E0(0);
        func_U_00139E08(0);
        func_U_00288C70();
        func_U_00287B18();
        net_update_us();
    } while (func_U_00287770() == 0);
    while (D_U_001A4560.unk_15C != 2 || D_U_001A4560.unk_164 >= 0) {
        func_U_001264E0(0);
        func_U_00139E08(0);
        func_U_00288C70();
        func_U_00287B18();
        net_update_us();
    }
    while (func_U_00193680() != 0) {
    }
    func_U_00193C40();
    func_U_00194C78(0);
    func_U_00194B28(0);
    func_U_00194B28(0);
    mp_stream_state_us[7] = 0;
    func_U_00299480();
}
/* localdecomp:end func_U_00294518 */
