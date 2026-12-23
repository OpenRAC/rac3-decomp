#include "common.h"

/* localdecomp:start func_L05_003CB758 */
__asm__(".extern D_L05_001DEE74_003CB758, 4");
__asm__(".extern D_L05_001DEE78_003CB758, 4");
__asm__(".extern D_L05_001DEE7C_003CB758, 4");
__asm__(".extern D_L05_001DFB9C, 4");
__asm__(".extern D_L05_001D6694, 4");
__asm__(".extern D_001D545C, 16");
extern s32 D_L05_001DEE74_003CB758;
extern s32 D_L05_001DEE78_003CB758;
extern s32 D_L05_001DEE7C_003CB758;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad1[0x30];
    u16 h44;
} S2_003CB758;
typedef struct {
    u8 pad0[0x24];
    S2_003CB758 *class_data;
    u8 pad1[0xC];
    u16 mode_bits;
    u8 pad2[0x62];
    s32 collision;
    u8 pad3[0x64];
} S1_003CB758;
extern S1_003CB758 *D_L05_001DFB9C;
extern s32 D_L05_001D6694;
extern u32 D_001D545C;
extern u32 D_001A8558[];
extern u32 D_001A8AEC[];
extern s16 D_001426A0[];
extern u8 D_001426E0[];
extern s32 D_001C5290[][16];
extern u8 D_001BBC40[][16];
extern u8 D_001A4C60[];
typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad1[0x44];
    s32 f6C;
    u8 pad2[0x6];
    s16 h76;
    u8 pad3[0x1C];
    s32 f94;
    s16 h98;
    u8 pad4[0x4];
    s16 h9E;
} S_3CB758;
extern S_3CB758 D_001CCFD0;
extern s32 func_L01_004BA800(void);
extern void func_L01_0041A5B0(s32, s32);
extern void func_0039EF28(void);
extern s32 func_00382380(void *, s32, s32);
extern void func_003A2B68(s32, s32);
extern void func_003A1798(void);
extern s32 func_0038CAD0(void *);

/* Plays the level's voice lines and help messages: fixed lines when the hero first enters some
   cuboids, a rotating set of five with a cooldown in another, and a help message after repeated
   deaths. Also restores a hidden moby once a progress flag is set. */
void func_L05_003CB758(u8 *moby) {
    s32 *pvars;
    s32 state;
    s32 first_flag;
    s32 voice_id;
    s32 line_index;
    s32 lines[5];

    state = moby[0x20];
    pvars = *(s32 **)(moby + 0x68);
    switch (state) {
    case 0:
        moby[0x30] = 0xFF;
        D_L05_001DEE78_003CB758 = 0;
        moby[0x20] = 1;
        break;
    case 1:
        if (D_L05_001D6694 != 6 && func_L01_004BA800() == 0 && (D_001A8558[0] & (state << D_001D545C)) == 0) {
            func_L01_0041A5B0(0xCF3, 0x9A);
        }
        first_flag = D_001BBC40[D_001D545C][pvars[0]] >> 7;
        if ((D_001BBC40[D_001D545C][pvars[1]] >> 7) != 0) {
            if (pvars[4] >= 0) {
                D_L05_001DFB9C[pvars[4]].mode_bits &= 0xFFBE;
                D_L05_001DFB9C[pvars[4]].mode_bits |= D_L05_001DFB9C[pvars[4]].class_data->h44 & 0x1000;
                D_L05_001DFB9C[pvars[4]].collision = D_L05_001DFB9C[pvars[4]].class_data->w10;
                pvars[4] = -1;
            }
            if (D_001426E0[0x7B] == 0) {
                D_001426E0[0x7B] = 1;
                func_0039EF28();
                D_001426E0[0x13] = 1;
                func_0039EF28();
            }
        }
        if (D_001C5290[5][pvars[0]] + D_001C5290[5][pvars[6]] >= 3 && D_001426A0[0] < 2
            && (D_001A8AEC[0] & (1 << D_001D545C)) == 0) {
            func_L01_0041A5B0(0x140F, 0x111);
        }
        if (moby[0x95] == 0) {
            if (D_001CCFD0.f6C == 0 && D_001CCFD0.f24 == -1 && D_001CCFD0.f94 == 0) {
                voice_id = -1;
                if (first_flag == 0) {
                    if (func_00382380(D_001A4C60, pvars[8], 0) != 0) {
                        voice_id = pvars[11];
                        pvars[8] = -1;
                    } else if (func_00382380(D_001A4C60, pvars[9], 0) != 0) {
                        voice_id = pvars[12];
                        pvars[9] = -1;
                    } else if (func_00382380(D_001A4C60, pvars[10], 0) != 0) {
                        voice_id = pvars[13];
                        pvars[10] = -1;
                    }
                }
                if (voice_id == -1) {
                    if (D_L05_001DEE78_003CB758 == 0 && func_00382380(D_001A4C60, pvars[5], 0) != 0) {
                        line_index = D_L05_001DEE7C_003CB758;
                        lines[0] = pvars[17];
                        lines[1] = pvars[14];
                        lines[2] = pvars[16];
                        lines[3] = pvars[15];
                        lines[4] = pvars[18];
                        voice_id = lines[line_index];
                        D_L05_001DEE7C_003CB758 = line_index + 1;
                        if (line_index + 1 >= 5) {
                            D_L05_001DEE7C_003CB758 = 0;
                        }
                        D_L05_001DEE78_003CB758 = D_L05_001DEE74_003CB758;
                    }
                    if (voice_id == -1) {
                        break;
                    }
                }
                func_003A2B68((voice_id & 0x3FFF) + 0x7D0, 0);
                moby[0x95] = 1;
            }
        } else if (moby[0x95] == 1) {
            if (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 0x1B58) {
                func_003A1798();
                moby[0x95] = 0;
            }
        }
        break;
    }
    func_0038CAD0(&D_L05_001DEE78_003CB758);
}
/* localdecomp:end func_L05_003CB758 */
