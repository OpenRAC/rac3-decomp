/* NTSC-U counterpart of func_L01_003F08C8 (src/levels/shared/L01_003EB9C8.c). */
#include "common.h"
#include "vu0.h"
extern s32 D_001D545C;
extern s32 (**func_L01_0043B568(s32, s32, s32))(void *);
#include "vu0.h"
extern s32 D_L01_001D6694;
extern s32 D_L01_001D6694;
#include "vu0.h"
extern s32 D_001D545C;
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_003EE988 */
typedef struct { u8 b0; u8 pad1[0xF]; s32 w10; u8 pad14[0xF0 - 0x14]; } Row_3F08C8;
typedef struct { u8 pad0[0x14]; s32 w14; u8 pad18[0x40 - 0x18]; s16 h40; } Obj142660_3F08C8;
typedef struct { u8 pad0[0x18]; s32 w18; u8 pad1C[0x26 - 0x1C]; s16 h26; s16 h28; s16 h2A; s16 h2C; u8 pad2E[2]; s32 w30; } Obj16C580_3F08C8;
typedef struct { u8 pad0[0x1228]; s32 w1228; u8 pad122C[0x25F2 - 0x122C]; u8 b25F2; } Obj1A4BE0_3F08C8;
extern s32 D_001D4B60;
extern s32 D_001D4B90;
extern s32 D_001D4BA0;
extern s32 D_001D4C40;
extern u8 D_001D5470[8];
extern u16 D_001D54D2;
extern s32 D_001D54D0;
extern s32 D_001D4CF0_sda;
__asm__(".extern D_001D4CF0_sda, 4");
extern s32 D_001D545C;
extern u8 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 1");
extern u8 D_001D5570[8];
extern Obj1A4BE0_3F08C8 D_001A4BE0;
extern Obj16C580_3F08C8 D_0016C580;
extern Obj142660_3F08C8 D_00142660;
extern u8 D_001425C0[];
extern Row_3F08C8 D_L01_002C5640[];
extern s32 D_00143950[];
extern u8 D_001A9318[];
extern u8 D_00142724[];
extern unsigned long D_001D4AC0;
extern s32 D_L01_001D6694;
extern s32 D_L01_001D6694_001D6694;
__asm__(".extern D_L01_001D6694_001D6694, 4");
extern s32 D_L01_001D6690;
extern s32 D_L01_001D668C;
extern s32 D_L01_001D6698;
extern s32 D_L01_001DFBC4;
extern f32 D_L01_001DFBCC;
extern s32 D_L01_001DFBD4;
extern s32 D_L01_001DFBD4_001DFB54;
__asm__(".extern D_L01_001DFBD4_001DFB54, 4");
extern s32 D_L01_001DFBC8;
extern s32 D_L01_001D6674;
extern s32 D_L01_001DF9C8_001DF948;
extern s32 D_L01_001DF9C8;
__asm__(".extern D_L01_001DF9C8, 4");
extern u8 D_L01_001D672E;
__asm__(".extern D_L01_001D672E, 1");
extern s32 D_001D56C0_sda;
__asm__(".extern D_001D56C0_sda, 4");
extern s32 D_001D56C4_sda;
__asm__(".extern D_001D56C4_sda, 4");
extern s32 D_001D52E8_sda;
__asm__(".extern D_001D52E8_sda, 4");
extern s32 D_001D52F0_sda;
__asm__(".extern D_001D52F0_sda, 4");
extern s32 D_001D52F4_sda;
__asm__(".extern D_001D52F4_sda, 4");
extern s32 func_0012C908(s32);
extern void func_0013B620(void);
extern void func_0013CA20();
extern void func_L01_003EF248();
extern void func_L01_003EF2D8();
extern void func_L01_003EF538();
extern void func_L01_003EF6C0();
extern void func_L01_003EF740();
extern void func_L01_003EFA78();
extern void func_L01_003EFF28();
extern void func_L01_003F00C0();
extern void func_L01_003F07A0();
extern void func_00380AB0();
extern void func_00383A90();
extern void func_L01_004017F8();
extern void func_L01_00401820();
extern void func_L01_00401848();
extern void func_L01_00401878();
extern void func_L01_004018D8();
extern void func_L01_00401918();
extern void func_00385B60();
extern void func_00386210();
extern void func_L01_00405580();
extern void func_0038DA80();
extern void func_0038DB98();
extern void func_0038DF10();
extern void func_003DCD08();
extern s32 func_L01_00417920();
extern void func_L01_004198E0();
extern void func_L01_0041FE18();
extern void func_L01_00420360();
extern void func_L01_00420380();
extern void func_00393A18();
extern void func_L01_00422D70(s32);
extern void func_00393DC8();
extern void func_00393E90();
extern void func_L01_00423238();
extern void func_L01_00428750();
extern void func_00395C48();
extern void func_L01_0042AD60();
extern void func_0039AAF0();
extern void func_00395FF0();
extern void func_00397490();
extern void func_003A9EF0();
extern void func_L01_00433708();
extern void func_00399F90();
extern void func_L01_00449AE8();
extern void func_L01_0044ECE0();
extern void func_L01_00456C70();
extern void func_L01_00457248();
extern void func_0039BEC0_003EE988();
extern void func_0039C8A8();
extern void func_L01_0045BF98();
extern void func_0039CC78();
extern s32 func_0039D6C8();
extern void func_L01_0045E370();
extern void func_L01_00474978();
extern void func_L01_00474DB0();
extern void func_003AE368();
extern void func_L01_0047AED8();
extern void func_L01_004A9F80();
extern void func_L01_004AB708();
extern void func_003A2460();
extern void func_003A30E0();
extern void func_003A35C0();
extern void func_003E0068();
extern void func_L01_004B5368();
extern void func_L01_004B5B50();
extern void func_L01_004B66E0();
extern void func_L01_004BA3E0();
extern void func_L01_004BCCE0();
extern void func_003A3BB8_003EE988();
extern void func_003A3C00();
extern void func_003A3C80();
extern void func_003A3DA0();
extern void func_L01_004C6C60();
extern void func_L01_004C6CC0();
void func_L01_003EE988(void) {
    s32 a;
    s32 b;
    s32 old;
    s32 x;
    s32 flag;
    s32 v;
    func_L01_003EF248();
    func_003A30E0();
    D_L01_001D6694 = 0;
    D_L01_001D6690 = -2;
    D_L01_001D668C = 0;
    D_L01_001DFBC8 = 0;
    func_L01_0041FE18();
    if (D_001D4B60 != D_00142660.h40) {
        func_00393A18(D_00142660.h40);
    }
    {
        s32 status = func_L01_00417920();
        if (D_001D4B90 != status) {
            func_L01_00422D70(status);
        }
    }
    if (D_001D4BA0 != D_001D5470[5]) {
        func_L01_00423238(D_001D5470[5]);
    }
    v = D_001D54D2;
    if (D_0016C580.w30 != (v & 0x1F)) {
        func_00393E90(v & 0x1F);
    }
    x = D_001D54D0 & 3;
    if (D_0016C580.w18 != x) {
        func_00393DC8(x);
    }
    if (D_L01_002C5640[D_001425C0[D_001A4BE0.w1228]].b0 == 0) {
        func_L01_00449AE8(9);
    }
    func_L01_00428750(1, 0);
    func_L01_0042AD60();
    func_L01_004198E0();
    func_L01_00433708();
    func_L01_00474DB0();
    func_L01_003F00C0();
    if (D_0016C580.h2C != 0) {
        func_00385B60(10);
        D_0016C580.h2C = 0;
    }
    func_L01_003EFF28();
    D_0016C580.h2A = 1;
    if (D_0016C580.h28 != 0) {
        D_0016C580.h28 = 0;
    }
    x = D_001D545C;
    flag = 1;
    if (x == 1 || x >= 0x17 || x == 0xC || x == 0x12 || x == 0x14) {
        flag = 0;
    }
    if (D_001D5570[x] == 0) {
        if (x == 9 || x == 0xD) {
            flag = 0;
        }
    }
    if (x == 3) {
        if (D_001D5570[3] == 0 || (u32)(D_001D4CF0_sda - 0x1F) < 5) {
            flag = 0;
        }
    }
    if (flag != 0) {
        func_0039BEC0_003EE988(6, 1, 6, 0, 0);
    }
    D_0016C580.h26 = 0;
    D_001D52E8_sda = 0;
    if (D_001D545C < 0x25) {
        if (D_001D5570[D_001D545C] == 0) {
            D_001D5570[D_001D545C] = 1;
            func_00399F90();
        }
    }
    func_00385B60(4);
    D_L01_001DF9C8 = 0;
    func_0039C8A8(0, 1, 0x400);
    func_L01_0045BF98(0);
    func_0013CA20();
    func_0039D6C8(1);
    {
        Row_3F08C8 *r = &D_L01_002C5640[D_001425C0[D_001D4C40]];
        func_00395C48(r->w10);
    }
    func_0039D6C8(1);
    {
        Row_3F08C8 *r = &D_L01_002C5640[D_001425C0[D_00142660.w14]];
        func_00395C48(r->w10);
    }
    func_0039D6C8(1);
    func_L01_00456C70();
    if (D_L01_001D6694 == 0) {
        func_0039CC78();
    }
    while (D_L01_001D6674 == 0) {
        D_001D4AC0 += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        D_L01_001DFBD4 = 0;
        a = 0;
        b = 0;
        old = D_L01_001D6694_001D6694;
        func_L01_00405580();
        func_003A3C80();
        func_003A3C00();
        func_0038DB98();
        if (D_L01_001D6694 == 0 || D_L01_001D6694 == 2) {
            func_0038DF10(1);
        } else {
            func_0038DF10(1);
        }
        func_0038DA80();
        func_0013B620();
        v = D_L01_001D6694;
        switch (v) {
        case -1:
        case 0:
            switch (D_L01_001D6698) {
            case 0:
                D_001D52F4_sda = 0;
                D_001D52F0_sda = 0;
                func_L01_0045E370();
                func_L01_004B5368();
                if (D_001D56C0_sda == 1) {
                    D_001D4AC0 += *(volatile u32 *)0x10000800;
                    *(volatile u32 *)0x10000800 = 0;
                    func_L01_0045E370();
                    func_L01_004B5368();
                }
                func_L01_004017F8();
                break;
            case 1:
            case 2:
            case 3:
                func_L01_003EFA78();
                break;
            }
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        case 8:
            func_L01_0045E370();
            func_L01_004C6CC0();
            func_L01_004C6C60();
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        case 14:
            func_L01_0045E370();
            func_L01_004B5368();
            func_L01_00401820();
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        case 18:
            func_003AE368();
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        case 10:
        case 11:
        case 12:
        case 16:
            func_L01_0045E370();
            func_0039BEC0_003EE988(0, 2, 0, 0, 0);
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        case 7:
            func_L01_0045E370();
            func_L01_004B5B50();
            func_L01_004018D8();
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        case 17:
            if (D_L01_001DFBC8 >= 0x1F5) {
                func_L01_0044ECE0(0x1DB2, 2, 0);
            }
            func_003A9EF0();
            func_003E0068();
            func_00380AB0();
            func_L01_004017F8();
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        case 1:
            func_003A35C0();
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        case 2:
            func_L01_0045E370();
            func_L01_004B66E0();
            func_L01_00401848();
            func_00386210();
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        case 3:
            func_L01_0045E370();
            func_L01_0047AED8();
            func_L01_00401918();
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        case 4:
            func_L01_0045E370();
            func_003DCD08();
            func_L01_00401878();
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        case 5:
            func_L01_0045E370();
            func_L01_004BA3E0();
            func_L01_004BCCE0();
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        case 6:
            func_L01_0045E370();
            func_L01_004A9F80();
            func_L01_004AB708();
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        case 9:
            func_L01_0045E370();
            func_L01_00420360();
            func_L01_00420380();
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        case -2:
        case 13:
        case 15:
        case 19:
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        default:
            D_L01_001DFBC8 = D_L01_001DFBC8 + 1;
            break;
        }
        func_L01_00457248();
        if (D_L01_001D6694 == 0) {
            func_L01_003F07A0();
        }
        func_00397490();
        func_00395FF0();
        func_L01_003EF2D8();
        func_003A3DA0(1);
        D_L01_001DFBCC = (f32)*(volatile u32 *)0x10000800 / (D_00143950[0] != 0 ? 11520.0f : 9600.0f);
        if (D_001A4BE0.b25F2 == 0 && D_L01_001DFBD4_001DFB54 == 0) {
            if (D_L01_001D6694_001D6694 == 0) {
                func_L01_003EF538();
                func_L01_00474978();
            } else if (D_L01_001D6694_001D6694 == 2) {
                func_L01_003EF6C0();
                func_L01_00474978();
            } else {
                func_0012C908(0);
                D_001D56C0_sda = 0;
                D_001D56C4_sda = 0;
                D_L01_001DF9C8 = D_L01_001DF9C8_001DF948 + 1;
                func_L01_00474978();
            }
            if (D_L01_001D6694 != 3) {
                D_L01_001D672E = 0;
            }
        }
        func_00383A90();
        if (D_L01_001D6694 == 0 && D_001A4BE0.b25F2 != 0) {
            a = 1;
            if (D_001A4BE0.b25F2 != 2) {
                b = a;
            }
        }
        if (a != 0) {
            func_L01_003EF740(b);
        } else {
            func_L01_00456C70();
            if (D_L01_001D6694 != old) {
                D_L01_001DFBC8 = 0;
            }
            if (D_L01_001DFBD4 != 0) {
                func_003A3BB8_003EE988();
            }
        }
    }
    func_0039AAF0(D_001A9318 + (D_001D545C << 11));
    if (D_L01_001DFBC4 != D_001D545C) {
        D_00142724[0] = D_001D545C_sda;
    }
    func_003A2460();
}
/* localdecomp:end func_L01_003EE988 */
