#include "common.h"

typedef int Q_00597230 __attribute__((mode(TI)));
typedef struct { unsigned long v : 9; unsigned long r : 55; } FB_00597230;
typedef struct {
    unsigned long dx : 12;
    unsigned long dy : 11;
    unsigned long magh : 4;
    unsigned long magv : 2;
    unsigned long p0 : 3;
    unsigned long dw : 12;
    unsigned long dh : 11;
    unsigned long p1 : 9;
} DI_00597230;
typedef struct {
    unsigned long nloop : 15;
    unsigned long eop : 1;
    unsigned long p0 : 16;
    unsigned long id : 14;
    unsigned long pre : 1;
    unsigned long prim : 11;
    unsigned long flg : 2;
    unsigned long nreg : 4;
    unsigned long regs0 : 4;
    unsigned long regs : 60;
} GT_00597230;
typedef struct {
    u8 p0[0x10];
    FB_00597230 q10;
    DI_00597230 q18;
    u8 p20[0x10];
    GT_00597230 t30;
    FB_00597230 q40;
    unsigned long q48;
    unsigned long q50;
    u8 p58[0x68];
    GT_00597230 tC0;
    FB_00597230 qD0;
    unsigned long qD8;
    unsigned long qE0;
    u8 pE8[0x68];
    s16 draw_width, draw_height, draw_psm, draw_page, display_width, display_height, display_psm, display_page;
    s16 h160, h162, h164, h166, display_x, display_y, z_psm, z_page;
    s32 w170;
} E_00597230;

extern E_00597230 *D_L39_00240408;
extern s32 D_L39_002413A0;
extern unsigned long D_L39_00228F20[];
extern u8 D_L39_001A58BD[];

/* localdecomp:start func_L39_00597058 */
/* Builds the packet of 16 vertical strips that copies the drawn frame to the display buffer, at
   full height or squeezed to 0x73/0xA0 of it. With use_argument zero the saved setting chooses,
   otherwise full_height. */
void func_L39_00597058(s32 use_argument, s32 full_height) {
    unsigned long *packet = D_L39_00228F20;
    s32 index;
    s32 half_height;
    s32 i;
    packet[0] = (0xC22DUL << 46) | 1;
    packet[1] = 0xEEE;
    packet[2] = 0x30000;
    packet[3] = 0x47;
    packet[4] = (0x8000UL << 17) | 0x261;
    packet[5] = 0x14;
    packet[6] = ((long)D_L39_00240408->draw_page << 5) | ((long)(((u16)D_L39_00240408->draw_width >> 6) & 0x3F) << 14) | ((long)D_L39_00240408->draw_psm << 20) | (0xEA80UL << 20);
    packet[7] = 6;
    packet[8] = (0x8800UL << 47) | 0x8010;
    packet[9] = 0x5353;
    if (use_argument == 0) {
        full_height = D_L39_001A58BD[0] != 0;
    }
    if (full_height) {
        half_height = D_L39_00240408->display_height;
    } else {
        half_height = D_L39_00240408->display_height * 0x73 / 0xA0;
    }
    index = 10;
    for (i = 0; i < 16; i++) {
        if (D_L39_002413A0 != 0) {
            s32 left = i * 0x280 + 0x6BF8;
            s32 right = (i + 1) * 0x280 + 0x6BF8;
            packet[index++] = i * D_L39_00240408->draw_width;
            packet[index++] = left | ((long)(0x7FF8 - (half_height << 3)) << 16);
            packet[index++] = ((i + 1) * D_L39_00240408->draw_width) | 0x1A000000;
            packet[index++] = right | ((long)((half_height << 3) + 0x7FF8) << 16);
        } else {
            s32 left = i * 0x200 + 0x6FF8;
            s32 right = (i + 1) * 0x200 + 0x6FF8;
            packet[index++] = i * D_L39_00240408->draw_width;
            packet[index++] = left | ((long)(0x7FF8 - (half_height << 3)) << 16);
            packet[index++] = ((i + 1) * D_L39_00240408->draw_width) | 0x1A000000;
            packet[index++] = right | ((long)((half_height << 3) + 0x7FF8) << 16);
        }
    }
}
/* localdecomp:end func_L39_00597058 */

/* localdecomp:start func_L39_00597230 */

extern E_00597230 D_L39_00228580[];
extern E_00597230 *D_L39_00240408;
extern s32 D_001FC450[];
extern s32 D_L39_002413A0;
extern u8 D_L39_0024139D;
extern s32 D_L39_00240430;
extern s32 D_L39_00240434;
extern s32 D_L39_00240438;
extern s32 D_L39_0024043C;
extern s32 D_L39_00240440;
extern s32 D_L39_00240444;
extern s32 D_L39_00240448;
extern s32 D_L39_0024044C;
extern s32 D_L39_00240450;
extern s32 D_L39_00240454;
extern s32 D_L39_00240458;
extern s32 D_L39_0024045C;
extern unsigned long D_L39_00228C90[];
extern unsigned long D_L39_00228A30[];
extern unsigned long D_L39_00229170[];
extern unsigned long D_L39_002292C0[];
extern unsigned long D_L39_001A3800[];
extern unsigned long D_L39_001A3940[];
extern unsigned long D_L39_001A3A80[];
extern unsigned long D_L39_001A3D70[];
extern unsigned long D_L39_001A4060[];
extern void func_00139638(void *, s32, s16, s16, s16, s16);
extern void func_00139B38(s32, s32, s32, s32, s32, s32);
extern void func_00391398(void);
extern void func_L39_00597058(s32, s32);
extern void func_0038CC88(void *, void *, s32);
extern void func_001264E0(s32);
/* Sets up the display and draw environments for a w by h frame shown at display_width by
   display_height with offset (display_x, display_y), then builds the fixed GS packets that
   depend on those sizes: screen copies, clears, full-screen fills and buffer-to-texture copies.
   From the US draft of func_00391A58 (nonmatching/boot_elf/func_00391A58.c; rac3-uya-decomp
   func_00391998). */
void func_L39_00597230(s32 w, s32 h, s32 display_width, s32 display_height, s32 display_x, s32 display_y) {
    unsigned long *packet;
    s32 display_page = D_001FC450[0] >> 13;
    D_L39_00228580->draw_width = w;
    D_L39_00228580->draw_height = h;
    D_L39_00228580->display_psm = 1;
    D_L39_00228580->z_psm = 0x31;
    D_L39_00228580->display_page = display_page;
    D_L39_00228580->draw_page = D_001FC450[1] >> 13;
    D_L39_00228580->z_page = D_001FC450[2] >> 13;
    D_L39_00240408 = D_L39_00228580;
    D_L39_00228580->w170 = 0;
    D_L39_00228580->display_width = display_width;
    D_L39_00228580->display_height = display_height;
    D_L39_00228580->display_x = display_x;
    D_L39_00228580->display_y = display_y;
    D_L39_00228580->draw_psm = 0;
    D_L39_00228580->h164 = 0;
    func_00139638(D_L39_00228580, 1, display_width, display_height, display_x, display_y);
    D_L39_00240408->q10.v = D_L39_00228580->display_page;
    if (D_L39_002413A0 != 0) {
        *(unsigned long *)&D_L39_00240408->q18 = 0x1BF4FF00834140UL;
    }
    if (D_L39_0024139D == 0) {
        D_L39_00240430 = *(unsigned long *)((u8 *)D_L39_00240408 + 0x18) & 0xFFF;
        D_L39_00240434 = (*(unsigned long *)((u8 *)D_L39_00240408 + 0x18) >> 12) & 0x7FF;
    }
    D_L39_00240438 = (*(unsigned long *)((u8 *)D_L39_00240408 + 0x18) >> 23) & 0xF;
    D_L39_0024043C = (*(unsigned long *)((u8 *)D_L39_00240408 + 0x18) >> 27) & 0x3;
    D_L39_00240440 = (*(unsigned long *)((u8 *)D_L39_00240408 + 0x18) >> 32) & 0xFFF;
    D_L39_00240444 = (*(unsigned long *)((u8 *)D_L39_00240408 + 0x18) >> 44) & 0x7FF;
    D_L39_00240448 = D_L39_00240430;
    D_L39_0024044C = D_L39_00240434;
    D_L39_00240450 = D_L39_00240438;
    D_L39_00240454 = D_L39_0024043C;
    D_L39_00240458 = D_L39_00240440;
    D_L39_0024045C = D_L39_00240444;
    if (D_L39_0024139D != 0) {
        func_00391398();
    }
    func_00139B38((s32)&D_L39_00240408->q40, D_L39_00228580->draw_psm, D_L39_00228580->draw_width, D_L39_00228580->draw_height, 3, D_L39_00228580->z_psm);
    D_L39_00240408->q40.v = D_L39_00228580->draw_page;
    *(unsigned long *)((u8 *)D_L39_00240408 + 0x50) = D_L39_00228580->z_page | ((long)(D_L39_00228580->z_psm & 0xF) << 24);
    *(Q_00597230 *)((u8 *)D_L39_00240408 + 0x30) = 0;
    {
        E_00597230 *p = D_L39_00240408;
        p->t30.nloop = 8;
        p->t30.eop = 1;
        p->t30.nreg = 1;
        p->t30.regs0 = 0xE;
        func_00139B38((s32)&p->qD0, D_L39_00228580->display_psm, D_L39_00228580->display_width, D_L39_00228580->display_height, 0, 0);
    }
    {
        E_00597230 *p = D_L39_00240408;
        p->qD0.v = D_L39_00228580->display_page;
        *(unsigned long *)((u8 *)p + 0xE0) = 0x8000UL << 17;
    }
    *(Q_00597230 *)((u8 *)D_L39_00240408 + 0xC0) = 0;
    {
        E_00597230 *p = D_L39_00240408;
        p->tC0.nloop = 8;
        p->tC0.eop = 1;
        p->tC0.nreg = 1;
        p->tC0.regs0 = 0xE;
    }
    packet = D_L39_00228C90;
    packet[0] = (((0x8156UL << 16) | 0x8000) << 31) | 1;
    packet[1] = 0xEEEE;
    packet[2] = 0x30000;
    packet[3] = 0x47;
    packet[4] = 5;
    packet[5] = 8;
    packet[6] = (0x8000UL << 17) | 0x261;
    packet[7] = 0x14;
    packet[8] = ((long)D_L39_00240408->draw_page << 5) | ((long)(((u16)D_L39_00240408->draw_width >> 6) & 0x3F) << 14) | ((long)D_L39_00240408->draw_psm << 20) | (0xEA80UL << 20);
    packet[9] = 6;
    packet[10] = (0x8800UL << 47) | 0x8010;
    packet[11] = 0x5353;
    if (D_L39_002413A0 != 0) {
        s32 n = 12;
        s32 i;
        for (i = 0; i < 16; i++) {
            s32 xa = i * 0x280 + 0x7FF8;
            s32 xb = (i + 1) * 0x280 + 0x7FF8;
            packet[n++] = i * D_L39_00240408->draw_width;
            packet[n++] = (xa - (D_L39_00240408->display_width << 3)) | ((long)(0x7FF8 - (D_L39_00240408->display_height << 3)) << 16);
            packet[n++] = ((i + 1) * D_L39_00240408->draw_width) | ((long)D_L39_00240408->draw_height << 20);
            packet[n++] = (xb - (D_L39_00240408->display_width << 3)) | ((long)((D_L39_00240408->display_height << 3) + 0x7FF8) << 16);
        }
    } else {
        s32 n = 12;
        s32 i;
        for (i = 0; i < 16; i++) {
            packet[n++] = i * D_L39_00240408->draw_width;
            {
                s32 w = D_L39_00240408->display_width;
                s32 t = i * w + 0x7FF8;
                packet[n++] = (t - (w << 3)) | ((long)(0x7FF8 - (D_L39_00240408->display_height << 3)) << 16);
            }
            packet[n++] = ((i + 1) * D_L39_00240408->draw_width) | ((long)D_L39_00240408->draw_height << 20);
            {
                s32 w = D_L39_00240408->display_width;
                s32 t = (i + 1) * w + 0x7FF8;
                packet[n++] = (t - (w << 3)) | ((long)((D_L39_00240408->display_height << 3) + 0x7FF8) << 16);
            }
        }
    }
    packet[0x4C] = (0x8800UL << 47) | 0x8001;
    packet[0x4D] = 0x4410;
    packet[0x4E] = 0x181;
    packet[0x4F] = 0x8000UL << 16;
    packet[0x50] = (0x7FF8 - (D_L39_00240408->display_width << 3)) | ((long)(0x7FF8 - (D_L39_00240408->display_height << 3)) << 16);
    packet[0x51] = (0x7FF8 - (D_L39_00240408->display_width << 3)) | ((long)((D_L39_00240408->display_height << 3) + 0x7FF8) << 16);
    func_L39_00597058(0, 0);
    packet = D_L39_00228A30;
    packet[0] = (((0x8116UL << 16) | 0x8000) << 31) | 1;
    packet[1] = 0xEEEE;
    packet[2] = 0x31001;
    packet[3] = 0x47;
    packet[4] = 5;
    packet[5] = 8;
    packet[6] = (0x8000UL << 17) | 0x261;
    packet[7] = 0x14;
    packet[8] = ((long)D_L39_00240408->draw_page << 5) | ((long)(((u16)D_L39_00240408->draw_width >> 6) & 0x3F) << 14) | ((long)D_L39_00240408->draw_psm << 20) | (0xEA80UL << 20);
    packet[9] = 6;
    packet[10] = (0x8800UL << 47) | 0x8010;
    packet[11] = 0x5353;
    {
        s32 n = 12;
        s32 i;
        for (i = 0; i < 16; i++) {
            packet[n++] = i << 9;
            packet[n++] = (0x6FFC + i * 0x200) | ((long)(0x7FFC - (D_L39_00240408->draw_height << 3)) << 16);
            packet[n++] = (0x200 + i * 0x200) | ((long)D_L39_00240408->draw_height << 20);
            packet[n++] = (0x71FC + i * 0x200) | ((long)((D_L39_00240408->draw_height << 3) + 0x7FFC) << 16);
        }
    }
    packet = D_L39_00229170;
    packet[0] = (0x8000UL << 45) | 1;
    packet[1] = 0xE;
    packet[2] = 0x30000;
    packet[3] = 0x47;
    packet[4] = (0x9000UL << 46) | 0x8001;
    packet[5] = 0x10;
    packet[6] = 0x106;
    packet[7] = 0x8000UL << 16;
    packet[8] = (0x9000UL << 46) | 0x8010;
    packet[9] = 0x44;
    {
        s32 n = 10;
        s32 i;
        for (i = 0; i < 16; i++) {
            packet[n++] = (0x6FF8 + i * 0x200) | ((long)(0x7FF8 - (D_L39_00240408->draw_height << 3)) << 16);
            packet[n++] = (0x6FF8 + (i + 1) * 0x200) | ((long)((D_L39_00240408->draw_height << 3) + 0x7FF8) << 16);
        }
    }
    func_0038CC88(D_L39_002292C0, D_L39_00229170, 0x150);
    packet = D_L39_001A3800;
    {
        s32 n = 8;
        s32 i;
        for (i = 0; i < 16; i++) {
            packet[n++] = (0x6FF8 + i * 0x200) | ((long)(0x7FF8 - (D_L39_00240408->draw_height << 3)) << 16);
            packet[n++] = (0x6FF8 + (i + 1) * 0x200) | ((long)((D_L39_00240408->draw_height << 3) + 0x7FF8) << 16);
        }
    }
    packet = D_L39_001A3940;
    {
        s32 n = 8;
        s32 i;
        for (i = 0; i < 16; i++) {
            if (D_L39_002413A0 != 0) {
                packet[n++] = (i * 0x280 + 0x6BF8) | ((long)(0x7FF8 - (D_L39_00240408->display_height << 3)) << 16);
                packet[n++] = ((i + 1) * 0x280 + 0x6BF8) | ((long)((D_L39_00240408->display_height << 3) + 0x7FF8) << 16);
            } else {
                packet[n++] = ((i << 9) + 0x6FF8) | ((long)(0x7FF8 - (D_L39_00240408->display_height << 3)) << 16);
                packet[n++] = (((i + 1) << 9) + 0x6FF8) | ((long)((D_L39_00240408->display_height << 3) + 0x7FF8) << 16);
            }
        }
    }
    packet = D_L39_001A3A80;
    {
        s32 n = 0x18;
        s32 i;
        u32 u, v;
        v = 0;
        u = 0;
        for (i = 0; i < 16; i++) {
            packet[n++] = u;
            packet[n++] = v;
            u += 0x200;
            packet[n++] = u | ((long)D_L39_00240408->draw_height << 20);
            v += 0x100;
            packet[n++] = v | 0x10000000;
        }
    }
    packet = D_L39_001A3D70;
    {
        s32 n = 0x18;
        s32 i;
        u32 u, v;
        v = 0;
        u = 0;
        for (i = 0; i < 16; i++) {
            packet[n++] = u;
            packet[n++] = v;
            u += 0x200;
            packet[n++] = u | ((long)D_L39_00240408->draw_height << 20);
            v += 0x40;
            packet[n++] = v | 0x4000000;
        }
    }
    {
        s32 x = D_001FC450[1];
        D_L39_001A4060[2] = ((long)x >> 13) | (((((0xFFFFUL << 16) | 0xFF00) << 20) | 0x8000) << 4);
        D_L39_001A4060[10] = (long)((x >> 8) | 0x24020000) | (0xC800UL << 19);
    }
    func_001264E0(0);
}
/* localdecomp:end func_L39_00597230 */
