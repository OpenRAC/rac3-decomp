#include "common.h"

/* localdecomp:start func_L39_005768C8 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x148];
    s32 f15C;
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 f17C;
} S_005768C8;
extern S_005768C8 D_001A43E0;
extern s32 D_001D5A18_sda;
extern s32 D_L39_002403F8;
__asm__(".extern D_L39_002403F8, 16");
extern s32 D_L39_002403FC;
__asm__(".extern D_L39_002403FC, 16");
extern s32 D_L39_0024B808 __attribute__((section(".sdata")));
extern s32 D_L39_0024B9C8;
__asm__(".extern D_L39_0024B9C8, 16");
extern u16 D_L39_002004A8[];
extern u16 D_L39_002005C8[];
extern void func_L39_005BF798(s32, s32, s32, s32, s32);
extern void func_L39_00589538(s32);
extern void func_003A9440(s32, unsigned long);
extern s32 func_00396968(s32, s32);
extern void func_00396C60(s32, s32, s32, s32, s32, s32);
extern unsigned long func_L39_0059C910(int);
extern void func_00397638(f32, f32, f32, f32, f32, s32, s32, long);
extern void func_00389370(void);

/* Draws the spinning icon in the corner for memory card activity and manages the prompts around
   it: opens a memory card dialog when the card state calls for one, and keeps the icon up for 25
   frames after the card stops being busy. */
void func_L39_005768C8(void) {
    s32 icon_frames;
    s32 spin_period;
    f32 icon_size;
    f32 angle;

    if ((u32)(D_001A43E0.f15C - 0xF) >= 2 && D_001A43E0.f164 != 0xF && D_L39_0024B808 == 0) {
        return;
    }
    if (D_001A43E0.f16C != 0 || D_001A43E0.f10 != 0) {
        D_001A43E0.f17C = 0;
        D_L39_002403F8 = 0x18;
        D_L39_002403FC = 0x40;
        D_L39_0024B808 = 0;
        if (D_001D5A18_sda == 0) {
            func_L39_005BF798(4, 1, 1, 0, 0);
        } else {
            func_L39_005BF798(4, 2, 1, 0, 0);
        }
        return;
    }
    icon_frames = D_L39_0024B808;
    if (icon_frames == -1) {
        if (D_001D5A18_sda != 0) {
            return;
        }
        if (D_L39_002004A8[0x90] != 0) {
            D_L39_0024B808 = 0;
            return;
        }
        D_L39_002004A8[0x90] = 1;
    } else {
        if (D_001D5A18_sda == 0 && D_L39_002005C8[0] == 0) {
            func_L39_005BF798(4, 1, 2, 0, 0);
            D_L39_0024B808 = -1;
            return;
        }
        if ((u32)(D_001A43E0.f15C - 0xF) < 2 || D_001A43E0.f164 == 0xF) {
            D_L39_0024B808 = 0x19;
        } else {
            D_L39_0024B808 = icon_frames - 1;
        }
        func_L39_00589538(0);
        spin_period = 0x37;
        icon_size = 272.0f;
        func_003A9440(0x47, 0x2004B);
        func_00396C60(func_00396968(0x755D, 0), 0x1A9, 0xFA, 0x40, 0x40, 0x80);
        angle = (f32)(D_L39_0024B9C8 % spin_period) * -6.2831855f / (f32)spin_period;
        func_00397638(7312.0f, 4512.0f, icon_size, icon_size, angle, 0x40, 0x40, func_L39_0059C910(func_00396968(0x755D, 1)));
        func_00389370();
        if (D_L39_002403F8 != 3) {
            return;
        }
    }
    D_L39_0024B808 = 0;
}
/* localdecomp:end func_L39_005768C8 */

/* localdecomp:start func_L39_00576B28 */
extern s32 D_001A5810[];
extern s8 D_L39_0025CF21[];
extern s32 D_L39_00241128[];
__asm__(".extern D_001D6330_sda, 4");
extern s32 D_001D6330_sda;
__asm__(".extern D_001D6334_sda, 4");
extern s32 D_001D6334_sda;
/* the frame counter D_L39_0024B9C8, stored here through $gp (the prelude's .extern 16 makes the plain name lui) */
__asm__(".extern D_L39_0024B9C8_00576B28, 4");
extern s32 D_L39_0024B9C8_00576B28;
extern void func_L01_00461818(void);
extern void func_L39_005FBF18(void);
extern void func_L39_005FC688(void);
extern void func_L39_00578048(void);
extern s32 func_00139E08(s32);

/* Ends a frame with a wait for vertical sync, using the hardware timer to detect frames that
   overrun their budget; a small state machine then redraws only every other wait, and counts
   game frames. */
void func_L39_00576B28(void) {
    s32 frame_budget;
    s32 timer_count;

    timer_count = *(volatile s32 *)0x10000800; /* T0_COUNT */
    frame_budget = 0x2580;
    if (D_001A5810[0] != 0) {
        frame_budget = 0x2D00;
    }
    if (D_001D6330_sda == 0) {
        if (frame_budget < timer_count) {
            D_001D6330_sda = 1;
            D_001D6334_sda = 0;
        }
    } else if (D_001D6330_sda == 1) {
        if (D_001D6334_sda >= 2) {
            D_001D6330_sda = 2;
            D_001D6334_sda = 0;
        }
    } else if (D_001D6330_sda == 2) {
        if (D_001D6334_sda >= 4 && !(frame_budget < timer_count)) {
            D_001D6330_sda = 3;
            D_001D6334_sda = 0;
        }
    } else if (D_001D6330_sda == 3) {
        D_001D6330_sda = 0;
        D_001D6334_sda = 0;
    }
    D_001D6334_sda++;
    if (D_001D6330_sda != 0) {
        if (D_001D6330_sda == 1) {
            D_L39_0024B9C8_00576B28 = D_L39_0024B9C8 + 1;
            return;
        } else if (D_001D6330_sda == 2) {
            if (frame_budget < timer_count) {
                D_001D6334_sda = 0;
            }
            if (D_L39_00241128[0] == 0) {
                func_L01_00461818();
                func_L39_005FBF18();
            } else if (D_L39_00241128[0] == 2 && D_L39_0025CF21[0] == 0) {
                func_L01_00461818();
                func_L39_005FC688();
            }
            func_L39_00578048();
        } else if (D_001D6330_sda == 3) {
            func_00139E08(0);
        } else {
            return;
        }
    }
    func_00139E08(0);
    D_L39_0024B9C8++;
}
/* localdecomp:end func_L39_00576B28 */

/* localdecomp:start func_L39_00576CB0 */
extern s32 D_001A5810[];
extern s8 D_L39_0025CF21[];
extern void func_L01_00461818(void);
extern void func_L39_005FC688(void);
extern void func_L39_00578048(void);
extern s32 func_00139E08(s32);

/* End-of-frame step for game mode 2: if the frame overran its time budget, does an extra update
   and draw, then updates rumble, waits for vertical sync and counts the frame. */
void func_L39_00576CB0(void) {
    s32 frame_budget = 0x2580;

    if (D_001A5810[0] != 0) {
        frame_budget = 0x2D00;
    }
    if (frame_budget < *(volatile s32 *)0x10000800 /* T0_COUNT */ && D_L39_0025CF21[0] == 0) {
        func_L01_00461818();
        func_L39_005FC688();
    }
    func_L39_00578048();
    func_00139E08(0);
    D_L39_0024B9C8++;
}
/* localdecomp:end func_L39_00576CB0 */
