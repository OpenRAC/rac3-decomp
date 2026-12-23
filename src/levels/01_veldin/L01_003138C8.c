#include "common.h"

/* localdecomp:start func_L01_003138C8 */
#include "vu0.h"

typedef struct {
    u8 p00[4];
    s32 w4;
    s32 w8;
    s32 wC;
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    s32 w30;
    s32 w34;
    s16 h38;
    s16 h3A;
    f32 f3C;
    s32 w40;
    s32 w44;
    s32 w48;
} S17;

typedef struct {
    u8 p0[0x60];
    u16 h60;
    u8 p62[0x1C0 - 0x62];
    s32 w1C0;
} S7C10;

extern u8 D_001BBC40[];
extern s32 D_L01_001D6694_003138C8;
extern u8 D_001A4C60[];
extern u8 D_001A7C10[];
extern u8 D_001A7E18[];
extern u32 D_001A7FA0[];
extern u32 D_001A7F88[];
extern u32 D_001A7FB8[];
extern u32 D_001A7F48[];
extern u32 D_001A8528[];
extern u32 D_001A8D14[];
extern u32 D_001A8120[];
extern u16 D_001A8520[];
extern u8 D_001426E0_003138C8[];
extern u32 D_00142C04[];
extern u8 D_00142C04_b[];
extern u8 D_00142BA0[];
extern u16 *D_L01_0021DE20_003138C8[];
extern u8 *D_L01_001E001C_003138C8;
extern u8 *D_001E001C_sda;
extern s32 D_001D545C;
extern s32 D_001D4C38_sda;
extern s32 D_001E0058_sda;
extern u8 D_001DC740_sda;
extern f32 D_001DC720_sda;
extern f32 D_001DC730_sda;
extern u8 D_001DC710[8];
extern f32 D_L01_001DC724;
extern f32 D_L01_001DC728;
extern f32 D_L01_001DC734;
extern f32 D_L01_001DC738;
__asm__(".extern D_L01_001E001C_003138C8, 16");
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_L01_001D6694_003138C8, 16");
__asm__(".extern D_001E001C_sda, 4");
__asm__(".extern D_001D4C38_sda, 4");
__asm__(".extern D_001E0058_sda, 4");
__asm__(".extern D_001DC740_sda, 1");
__asm__(".extern D_001DC720_sda, 4");
__asm__(".extern D_001DC730_sda, 4");
__asm__(".extern D_001DC710, 8");
__asm__(".extern D_L01_001DC724, 16");
__asm__(".extern D_L01_001DC728, 16");
__asm__(".extern D_L01_001DC734, 16");
__asm__(".extern D_L01_001DC738, 16");
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_L01_004BA800(void);
extern s32 func_L01_003ECA10(s32);
extern void func_0039EC28(s32, s32);
extern void func_L01_0043B510(s32);
extern void func_L01_0041A5B0(s32, s32);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_00513EF0(void);
extern void func_0039EF28(void);
extern s32 func_L01_0041A4F0(void);
extern void func_L01_00419188(s32);
extern void func_L01_0044CD60(s32);
extern void func_L01_0041BE28(s32, s32);
extern s32 *func_L01_0043B568(s32, s32, s32);
extern void func_003C2880(u8 *);
extern s32 func_0038CB00(void *);
extern f32 func_003C3BE8(f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void *func_L01_003CE780(u8 *, void *, void *, f32, s32, s32);
extern s32 func_L01_003C8DC0(u8 *);
extern void func_L01_00456230(u8 *, s32);

/* Update for Veldin's scripted-events moby: queues help messages when the hero enters given
   cuboids, gives two items once their flags are set, wakes a moby group when a moby's interface
   flag is set, and repeatedly launches something (func_L01_003CE780) from D_001DC710 toward a
   point swept between two positions. */
void func_L01_003138C8(u8 *moby) {
    S17 *pvars;
    f32 launch_vector[4] __attribute__((aligned(16)));
    f32 blend;
    u8 *help_data;
    u8 *member_moby;
    u32 tt;
    unsigned long bits;
    unsigned long bits2; /* own variable: sharing `bits` moves the second lui to $v0 */
    u32 n;
    u8 *q1;
    u8 *q2;
    u16 *member;
    u32 m;
    s32 x;

    pvars = *(S17 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby[0x30] = 0xFF;
        pvars->h3A = 100;
        pvars->h38 = 8;
        pvars->f3C = 0.01f;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (!(D_001BBC40[pvars->w2C + D_001D545C * 16] & 0x80)) {
            if (D_L01_001D6694_003138C8 == 0 && func_L01_004BA800() == 0 && func_L01_003ECA10(pvars->w34) != 0) {
                if (*(u16 *)(moby + 0x96) >= 0x2B) {
                    func_0039EC28(0, -1);
                    func_L01_0043B510(pvars->w2C);
                }
                *(u16 *)(moby + 0x96) += 1;
            }
        } else {
            *(u16 *)(moby + 0x96) += 1;
        }
        if (*(u16 *)(moby + 0x96) >= 0x65 && !(D_001A8528[0] & (1 << D_001D545C))) {
            func_L01_0041A5B0(0xCEF, 0x96);
        }
        if (((S7C10 *)D_001A7C10)->h60 == 0) {
            if (pvars->w4 != -1 && func_00382380(D_001A4C60, pvars->w4, 0) && !(D_001A7FA0[0] & (1 << D_001D545C))) {
                func_L01_0041A5B0(0xB7D, 0x20);
            }
        }
        if (pvars->w8 != -1 && func_00382380(D_001A4C60, pvars->w8, 0) && !(D_001A7F88[0] & (1 << D_001D545C))) {
            func_L01_0041A5B0(0xB7B, 0x1E);
        }
        if (pvars->wC != -1 && func_00382380(D_001A4C60, pvars->wC, 0)) {
            if (func_L01_00513EF0() == 0) {
                if (!(D_001A7FB8[0] & (1 << D_001D545C))) {
                    func_L01_0041A5B0(0xB7F, 0x22);
                }
            } else {
                x = *(s32 *)(D_001A4C60 + 0x1630);
                if (x == 1 && !(D_001A8D14[0] & (x << D_001D545C))) {
                    func_L01_0041A5B0(0x1708, 0x13F);
                }
            }
        }
        if (pvars->w14 != -1 && func_00382380(D_001A4C60, pvars->w14, 0)) {
            D_001426E0_003138C8[3] = 1;
            func_0039EF28();
        }
        if (D_001426E0_003138C8[0] == 0) {
            if (func_L01_004BA800()) {
                D_001A8520[0] = 0xFFFF;
            }
            bits = D_00142C04[0];
            bits = (bits >> 6) & 1;
            if (bits && func_L01_004BA800() == 0) {
                if (func_L01_0041A4F0() == 0) {
                    func_L01_00419188(0x27);
                    func_L01_0044CD60(0x27);
                }
                D_001426E0_003138C8[0] = 1;
                func_0039EF28();
            }
        } else {
            n = 0x8000;
            help_data = D_001A7E18 + n;
            if (*(u16 *)(help_data + 0x9D0) == 0 && *(u16 *)(help_data + 0x19E4) == 0) {
                if (func_L01_00513EF0() == 0) {
                    func_L01_0041BE28(0xB7C, 0x1F);
                    if (*(u16 *)(help_data + 0x9D0) == 0) {
                        *(u16 *)(help_data + 0x9D0) = 1;
                    }
                } else {
                    func_L01_0041BE28(0xCD3, 0x7D);
                    if (*(u16 *)(help_data + 0x19E4) == 0) {
                        *(u16 *)(help_data + 0x19E4) = 1;
                    }
                }
            }
        }
        if (D_001426E0_003138C8[1] == 0) {
            bits2 = D_00142C04_b[0];
            bits2 = (bits2 >> 7) & 1;
            if (bits2 && func_L01_004BA800() == 0) {
                if (func_L01_0041A4F0() == 0) {
                    func_L01_00419188(0x77);
                    func_L01_0044CD60(0x77);
                }
                D_001426E0_003138C8[1] = 1;
                func_0039EF28();
            }
        } else if (!(D_001A8120[0] & (1 << D_001D545C))) {
            func_L01_0041A5B0(0xB9D, 0x40);
        }
        if (D_001DC740_sda == 0) {
            if (pvars->w20 != -1) {
                s32 *iface = func_L01_0043B568(0xF6E, 0, 4);
                if (iface != 0) {
                    u32 flag_bit = ((u32 (*)(u8 *))*iface)(D_001E001C_sda + (pvars->w20 << 8));
                    if (*(u32 *)(D_00142BA0 + ((flag_bit >> 2) << 2)) & (1 << (flag_bit & 0x1F))) {
                        for (member = D_L01_0021DE20_003138C8[pvars->w24];
                             (pvars->w24 & 0xFF) != 0xFF && D_001E0058_sda >= pvars->w24 && member != 0 &&
                             (*(s16 *)(member - 1) >= 0 || member == D_L01_0021DE20_003138C8[pvars->w24]);
                             member++) {
                            member_moby = D_L01_001E001C_003138C8 + ((member[0] & 0x7FFF) << 8);
                            if (member_moby == 0) {
                                break;
                            }
                            tt = member_moby[0x20];
                            if (tt != 0xFE) {
                                if (tt != 0xFD) {
                                    func_003C2880(member_moby);
                                }
                            }
                        }
                        D_001DC740_sda = 1;
                    }
                }
            }
        }
        if (pvars->w28 != -1 && func_L01_00513EF0() == 0) {
            if ((u32)((D_001D4C38_sda * 5 + 2) / 6 - ((S7C10 *)D_001A7C10)->w1C0) >= 0x5DD) {
                if (func_00382380(D_001A4C60, pvars->w28, 0)) {
                    if ((u32)((D_001D4C38_sda * 5 + 2) / 6 - D_001A7F48[0]) >= 0xBB9 || D_001A7F48[0] == 0) {
                        func_L01_0041A5B0(0xB76, 0x19);
                    }
                }
            }
        }
        if (func_L01_0041A4F0()) {
            m = 1 << D_001D545C;
            q1 = D_001A7E18;
            if (!(*(u32 *)(q1 + 0x61DC) & m)) {
                if (pvars->w30 != -1) {
                    u8 *watched_moby = D_001E001C_sda + (pvars->w30 << 8);
                    if (watched_moby == 0 || watched_moby[0x20] == 0xFE || watched_moby[0x20] == 0xFD) {
                        q2 = D_001A7E18;
                        if (!(*(u32 *)(q2 + 0x20) & (1 << D_001D545C))) {
                            func_L01_0041A5B0(0x827, 2);
                        }
                    }
                }
            }
        }
        if (pvars->w48 == 0 && func_00382380(D_001A4C60, pvars->w40, 0)) {
            pvars->w48 = 1;
        } else if (pvars->w48 == 1 && func_00382380(D_001A4C60, pvars->w44, 0)) {
            pvars->w48 = 2;
        }
        if ((pvars->h3A >= 0x3C && pvars->w48 == 1 && !func_0038CB00(&pvars->h3A)) || (pvars->w48 == 2 && !func_0038CB00(&pvars->h3A))) {
            if (func_0038CB00(&pvars->h38)) {
                blend = (f32)pvars->h3A * pvars->f3C;
                launch_vector[0] = func_003C3BE8(D_001DC720_sda, D_001DC730_sda, blend);
                launch_vector[1] = func_003C3BE8(D_L01_001DC724, D_L01_001DC734, blend);
                launch_vector[2] = func_003C3BE8(D_L01_001DC728, D_L01_001DC738, blend);
                launch_vector[3] = 0.0f;
                vec_sub_ba(launch_vector, launch_vector, D_001DC710);
                func_0038CF68(launch_vector, launch_vector, 0.64000005f);
                func_L01_003CE780(moby, D_001DC710, launch_vector, 1.0f, 0xF01038FF, 0xF0002080);
                pvars->h38 = 8;
            }
        }
        if (func_L01_003C8DC0(D_L01_001E001C_003138C8 + (pvars->w1C << 8))) {
            func_L01_00456230(moby, 1);
        }
        break;
    }
}
/* localdecomp:end func_L01_003138C8 */
