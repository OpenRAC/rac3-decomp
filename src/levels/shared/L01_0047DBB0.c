#include "common.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[32];
    s32 saved_image;
    u8 pad36[96];
    s32 image_state;
} S_47A458;
typedef struct {
    s32 pad[3];
    s32 a[4];
} S_47A608;
typedef struct { s32 x0; s32 x4; s32 next; s32 arr[4]; } Struct002E9FD8;
typedef struct {
    s32 state;
    u8 pad4[24];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    u8 pad2C[68];
    u8 unk70;
} S_002E9FD8;
typedef struct {
    u8 pad0[112];
    u8 x70;
    u8 pad71[3];
    s32 x74;
} S_0047B230;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8[2];
} T_0047B230;

typedef struct {
    u8 pad0[0x1C0];
    s32 w1C0;
    s32 w1C4;
} S_0047E680;

typedef struct {
    u8 pad0[0x24];
    u32 key1;
    u32 key2;
} S_0047EDC0;
typedef struct {
    u32 address;
    s32 is_large;
} Chunk_0047EDC0;

/* localdecomp:start func_L01_0047DBB0 */
typedef int Quad_0047DBB0 __attribute__((mode(TI)));
extern char D_L01_002E9F98_0047DBB0[];
extern int D_L01_001DF948;
extern int D_001D4BC4;
extern int D_001D4BB4;
__asm__(".extern D_001D4BB4, 4");
/* Uploads the pause menu's saved image from RAM back into video memory, 16 KB at a time: to the
   address in D_001D4BB4, or against the top of video memory when from_end is set. Records which
   in the state word at +0x84. */
void func_L01_0047DBB0(int from_end)
{
    extern void func_003A92F0(int);
    extern int func_0012C908(int);
    extern void func_0012C9A0(void *, short, int, int, int, int, int, int);
    extern void func_0011F0A0(int);
    extern void func_0012CCC8(void *, char *);
    extern void func_0012A9F0(int, int);
    Quad_0047DBB0 load_packet[6];
    int remaining;
    int vram_addr;
    char *buffer;
    char *state = D_L01_002E9F98_0047DBB0;

    *(int *)(state + 0x84) = from_end != 0 ? 2 : 1;
    func_003A92F0(1);
    func_0012C908(0);
    D_L01_001DF948++;
    remaining = D_001D4BC4 * 0x600;
    buffer = *(char **)(state + 0x20);
    vram_addr = D_001D4BB4;
    if (from_end != 0)
        vram_addr = 0x3FB000 - remaining;
    for (; remaining >= 0; remaining -= 0x4000) {
        func_0012C9A0(&load_packet, vram_addr >> 8, 1, 0, 0, 0, 64, 64);
        vram_addr += 0x4000;
        func_0011F0A0(0);
        func_0012CCC8(&load_packet, buffer);
        buffer += 0x4000;
        func_0012A9F0(0, 0);
    }
}
/* localdecomp:end func_L01_0047DBB0 */

/* localdecomp:start func_L01_0047DCB8 */


extern S_47A458 D_L01_002E9F98;
extern s32 D_L01_001DF948;
extern s32 D_001D4BC4;
extern s32 D_001D4BB4;
extern void func_003A92F0(s32);
extern void func_0012C908(s32);
extern void func_0012CB88(void *, s16, s32, s32, s32, s32, s32, s32);
extern void func_0011F0A0(s32);
extern void func_0012CE48(void *, s32);
extern void func_0012A9F0(s32, s32);

/* Copies the image that func_L01_0047DBB0 placed in video memory back into the RAM buffer, 16 KB
   at a time, then clears the state word at +0x84. */
void func_L01_0047DCB8(void) {
    s128 store_packet[7];
    s32 remaining;
    s32 vram_addr;
    s32 buffer;

    func_003A92F0(1);
    func_0012C908(0);
    D_L01_001DF948++;
    remaining = D_001D4BC4 * 1536;
    buffer = D_L01_002E9F98.saved_image;
    vram_addr = D_001D4BB4;
    if (D_L01_002E9F98.image_state >= 2) {
        vram_addr = 0x3FB000 - remaining;
    }
    for (; remaining >= 0; remaining -= 16384) {
        func_0012CB88(store_packet, vram_addr >> 8, 1, 0, 0, 0, 64, 64);
        vram_addr += 16384;
        func_0011F0A0(0);
        func_0012CE48(store_packet, buffer);
        buffer += 16384;
        func_0012A9F0(0, 0);
    }
    D_L01_002E9F98.image_state = 0;
}
/* localdecomp:end func_L01_0047DCB8 */

LINKER_REMNANT("asm/levels", func_L01_0047DDC0);

/* localdecomp:start func_L01_0047DDC8 */
extern S_002E9FD8 D_L01_002E9F98_0047DDC8;
extern void func_L01_003F1F10_0047DDC8(s32);
extern void func_L01_00459EF0(void);
extern void func_0013C1A0(s32);
extern void func_L01_0045F328(s32);
extern void func_0013B620(void);
extern void *func_L01_0047EB88(void);
extern s32 func_003E8440(void *);
extern void func_003A5348(s32, s32, s32);
extern void func_003A2CD8(void *);
__asm__(".extern D_L01_001D8224_0047DDC8, 1");
extern u8 D_L01_001D8224_0047DDC8;
extern S_0047E680 *D_001D52FC;

/* Opens the pause menu on the given screen: pauses sound and music, stores the screen number
   (unless the menu is being re-entered), queues the root menu screen and clears the pad input. */
void func_L01_0047DDC8(s32 screen_id) {
    func_L01_003F1F10_0047DDC8(screen_id);
    func_L01_00459EF0();
    func_0013C1A0(0x4D);
    func_L01_0045F328(0);
    func_0013B620();
    if (D_L01_002E9F98_0047DDC8.unk70 == 0) {
        D_L01_002E9F98_0047DDC8.state = screen_id;
    }
    func_003E8440(func_L01_0047EB88());
    if (D_L01_001D8224_0047DDC8 != 0) {
        D_L01_001D8224_0047DDC8 = 0;
        func_003A5348(0x12, 0, 0);
    }
    if (D_001D52FC != 0) {
        func_003A2CD8(D_001D52FC);
    }
}
/* localdecomp:end func_L01_0047DDC8 */

/* localdecomp:start func_L01_0047DE68 */
extern S_47A458 D_L01_002E9F98;
extern void func_0038CB78(s32, s32, s32);
/* Zeroes the pause menu's four 2 KB text buffers. */
void func_L01_0047DE68(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        func_0038CB78((*(S_47A608 *)&D_L01_002E9F98).a[i], 0, 2048);
    }
}
/* localdecomp:end func_L01_0047DE68 */

/* localdecomp:start func_L01_0047DEC0 */
extern S_47A458 D_L01_002E9F98;
extern void func_L01_0047DE68(void);
/* Carves four 2 KB buffers out of the pause menu's allocation pointer at +0x8 and zeroes them. */
void func_L01_0047DEC0(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        (*(Struct002E9FD8 *)&D_L01_002E9F98).arr[i] = (*(Struct002E9FD8 *)&D_L01_002E9F98).next;
        (*(Struct002E9FD8 *)&D_L01_002E9F98).next += 2048;
    }
    func_L01_0047DE68();
}
/* localdecomp:end func_L01_0047DEC0 */

/* localdecomp:start func_L01_0047DF10 */
extern S_47A458 D_L01_002E9F98;
/* Forgets the pause menu's four 2 KB buffers. */
void func_L01_0047DF10(void) {
    s32 i;
    for (i = 3; i >= 0; i--) {
        (*(Struct002E9FD8 *)&D_L01_002E9F98).arr[i] = 0;
    }
}
/* localdecomp:end func_L01_0047DF10 */

/* localdecomp:start func_L01_0047DF40 */
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 padC[0x10];
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    u8 x2C[35];
    u8 pad4F;
    s32 x50[4];
    s32 x60[4];
    u8 x70;
    u8 x71;
    u8 x72;
    u8 pad73;
    s32 x74;
    u8 pad78[8];
    s32 x80;
} S_0047DF40;
typedef struct {
    u8 pad0[0xC];
    s32 xC;
    s32 x10;
} H_0047DF40;
typedef struct {
    u8 pad0[0x42C];
    s32 x42C;
    s32 x430;
    s32 x434[4];
} T_0047DF40;
typedef struct {
    s32 x0;
    s32 x4;
} B_0047DF40;

extern S_0047DF40 D_L01_002E9F98_0047DF40;
extern H_0047DF40 D_L01_001EA940_0047DF40;
extern T_0047DF40 D_L01_001F3FA0_0047DF40;
extern B_0047DF40 D_001A1ED0_0047DF40 __attribute__((section(".data")));
extern s32 D_L01_001E1070;
extern s32 D_L01_001D66A4;
extern T_0047B230 D_L01_001E15E0;
extern T_0047B230 *func_003E6C08(void);
extern void *func_003E6DE8(T_0047B230 *);
extern void func_L01_00514DD0(void *, s32, s32);
extern s32 func_L01_00479200(void);
extern s32 func_L01_0047B3D8(void);
extern s32 func_L01_0047B948(void);
extern void func_L01_00514720(s32 *);
extern s32 func_L01_00514D78(void *, s32, u8 *);
extern void func_L01_0048D930(s32, s32);
extern void func_L01_0047EDC0(s32);
extern void func_L01_0047DEC0(void);
extern void func_L01_0047DCB8(void);
extern void func_003A9108(void);
extern void func_0039EF28(void);
extern void func_L01_0042DF90(s32 *, s32 *);
extern void func_L01_0041C4A0(s32);
extern void func_L01_0041C170(s32, u8 *, void *);
extern void func_L01_004C5F70(s32, s32, s32);
extern void func_003E6FF0(s32, s32);

/* Start callback of the pause menu's root screen. Unless the menu is being re-entered it hides
   the HUD, notes the equipped items, lays out the menu's memory buffers (screen 2 gets a
   different layout), loads the HUD banks and sets up video memory addresses; it then marks the
   screen as started. */
void func_L01_0047DF40(s32 screen) {
    s32 i;
    s32 is_screen_2;

    if (D_L01_002E9F98_0047DF40.x70 == 0 || D_L01_002E9F98_0047DF40.x71 != 0) {
        func_L01_00479200();
        func_L01_0047B3D8();
        func_L01_0047B948();
        func_L01_00514720(D_L01_002E9F98_0047DF40.x60);
        func_L01_00514720(D_L01_002E9F98_0047DF40.x50);
        if (D_L01_002E9F98_0047DF40.x70 == 0 && D_L01_002E9F98_0047DF40.x74 != 5) {
            u8 visible;
            void *page;
            T_0047B230 *manager;

            visible = 0;
            if (D_L01_001E15E0.x4 != 0) {
                manager = &D_L01_001E15E0;
            } else {
                manager = func_003E6C08();
            }
            page = func_003E6DE8(manager);
            for (i = 0; i < 35; i++) {
                D_L01_002E9F98_0047DF40.x2C[i] = 0;
                if (page != 0) {
                    func_L01_00514D78(page, i, &visible);
                    D_L01_002E9F98_0047DF40.x2C[i] = visible;
                    func_L01_00514DD0(page, i, 0);
                }
            }
        }
        func_003A92F0(1);
        ((s32 (*)(s32))func_0012C908)(0);
        D_L01_001DF948++;
        D_L01_002E9F98_0047DF40.x80 = D_001D4BB4;
        func_L01_0048D930(0, -1);
        is_screen_2 = D_L01_002E9F98_0047DF40.x0 == 2;
        if (is_screen_2) {
            D_L01_001E1070 = 0x30000;
            D_L01_002E9F98_0047DF40.x4 = D_L01_001EA940_0047DF40.xC + 0x30000;
            D_L01_002E9F98_0047DF40.x8 = D_L01_001EA940_0047DF40.x10 + 0x30000;
            func_L01_0047DEC0();
            D_L01_002E9F98_0047DF40.x1C = D_L01_002E9F98_0047DF40.x4;
            D_L01_002E9F98_0047DF40.x4 += 0x3C000;
            D_L01_002E9F98_0047DF40.x20 = D_L01_002E9F98_0047DF40.x8;
            D_L01_002E9F98_0047DF40.x8 += 0xE0000;
            D_L01_002E9F98_0047DF40.x24 = D_L01_002E9F98_0047DF40.x4;
            D_L01_002E9F98_0047DF40.x4 += 0x12C00;
            D_L01_002E9F98_0047DF40.x28 = D_L01_002E9F98_0047DF40.x8;
            D_L01_002E9F98_0047DF40.x8 += 0x12C00;
            func_L01_0047EDC0(0);
        } else {
            D_L01_001E1070 = 0x30000;
            D_L01_002E9F98_0047DF40.x4 = D_L01_001EA940_0047DF40.xC + 0x30000;
            D_L01_002E9F98_0047DF40.x8 = D_L01_001EA940_0047DF40.x10 + 0x30000;
            func_L01_0047DEC0();
            D_L01_002E9F98_0047DF40.x4 += 0xC000;
            D_L01_002E9F98_0047DF40.x8 += 0xC000;
            D_L01_002E9F98_0047DF40.x1C = D_L01_002E9F98_0047DF40.x4;
            D_L01_002E9F98_0047DF40.x4 += 0x30000;
            D_L01_002E9F98_0047DF40.x20 = D_L01_002E9F98_0047DF40.x8;
            D_L01_002E9F98_0047DF40.x8 += 0xE0000;
            D_L01_002E9F98_0047DF40.x24 = D_L01_002E9F98_0047DF40.x4;
            D_L01_002E9F98_0047DF40.x4 += 0xD6400;
            D_L01_002E9F98_0047DF40.x28 = D_L01_002E9F98_0047DF40.x8;
            D_L01_002E9F98_0047DF40.x8 += 0x61C00;
            func_L01_0047EDC0(1);
        }
        D_L01_001D66A4 = 0x2000;
        func_003A9108();
        if (is_screen_2) {
            func_0039EF28();
            func_L01_0042DF90(&D_L01_002E9F98_0047DF40.x4, &D_L01_002E9F98_0047DF40.x8);
        }
        func_L01_0041C4A0(0);
        if (is_screen_2) {
            func_L01_0041C170(1, (u8 *)D_L01_002E9F98_0047DF40.x1C, (void *)D_L01_002E9F98_0047DF40.x20);
        } else {
            func_L01_0041C170(0, (u8 *)D_L01_002E9F98_0047DF40.x1C, (void *)D_L01_002E9F98_0047DF40.x20);
        }
        func_L01_004C5F70(D_L01_002E9F98_0047DF40.x20, D_001A1ED0_0047DF40.x4, D_001D4BC4 << 11);
        if (is_screen_2) {
            s32 j;
            D_L01_001F3FA0_0047DF40.x42C = D_001D4BB4;
            D_001D4BB4 += 0x40000;
            D_L01_001F3FA0_0047DF40.x430 = D_001D4BB4;
            D_001D4BB4 += 0x400;
            for (j = 0; j < 4; j++) {
                D_L01_001F3FA0_0047DF40.x434[j] = D_001D4BB4;
                D_001D4BB4 += 0x4000;
            }
        } else {
            s32 k;
            D_L01_001F3FA0_0047DF40.x42C = 0;
            D_L01_001F3FA0_0047DF40.x430 = 0;
            for (k = 3; k >= 0; k--) {
                D_L01_001F3FA0_0047DF40.x434[k] = 0;
            }
        }
    }
    if (D_L01_002E9F98_0047DF40.x70 != 0 && (u32)(D_L01_002E9F98_0047DF40.x0 - 20) < 2) {
        func_L01_0047DCB8();
    }
    D_L01_002E9F98_0047DF40.x72 = 0;
    D_L01_002E9F98_0047DF40.x70 = 0;
    D_L01_002E9F98_0047DF40.x71 = 0;
    D_L01_002E9F98_0047DF40.x74 = 0;
    func_003E6FF0(screen, 1);
}
/* localdecomp:end func_L01_0047DF40 */

/* localdecomp:start func_L01_0047E330 */
extern void *func_L01_0047EBE0(void);
extern void *func_L01_00495030(void);
extern void *func_L01_00496378(void);
extern void *func_L01_0047FE28(void);
extern void *func_L01_00484028(void);
extern void *func_L01_00484AA0(void);
extern void *func_L01_0048FB98(void);
extern void *func_L01_0048A028(void);
extern void *func_L01_00496868(void);
extern void *func_L01_0049B4F8(void);
extern void *func_L01_004800D8(void);
extern void *func_L01_0049C630(void);
extern void *func_L01_0049B550(void);
extern void *func_L01_00492870(void);
extern void func_L01_00517748(void *);
extern void func_L01_00516090_0047E330(s32);
extern S_002E9FD8 D_L01_002E9F98_0047E330;

/* Update callback of the pause menu's root screen: queues the screen that matches the menu's
   screen number (the exit screen by default) and resets this one. */
void func_L01_0047E330(s32 screen) {
    switch (D_L01_002E9F98_0047E330.state) {
    case 16:
        func_L01_00517748(func_L01_0047EBE0());
        break;
    case 14:
        func_L01_00517748(func_L01_00495030());
        break;
    case 15:
        func_L01_00517748(func_L01_00496378());
        break;
    case 1:
        func_L01_00517748(func_L01_0047FE28());
        break;
    case 5:
        func_L01_00517748(func_L01_00484028());
        break;
    case 6:
        func_L01_00517748(func_L01_00484AA0());
        break;
    case 2:
        func_L01_00517748(func_L01_0048FB98());
        break;
    case 4:
        func_L01_00517748(func_L01_0048A028());
        break;
    case 17:
        func_L01_00517748(func_L01_00496868());
        break;
    case 18:
        func_L01_00517748(func_L01_0047EBE0());
        break;
    case 19:
        func_L01_00517748(func_L01_0049B4F8());
        break;
    case 7:
        func_L01_00517748(func_L01_004800D8());
        break;
    case 20:
        func_L01_00517748(func_L01_0049C630());
        break;
    case 21:
        func_L01_00517748(func_L01_0049B550());
        break;
    case 22:
        func_L01_00517748(func_L01_00492870());
        break;
    default:
        func_L01_00517748(func_L01_0047EBE0());
        break;
    }
    func_L01_00516090_0047E330(screen);
}
/* localdecomp:end func_L01_0047E330 */

/* localdecomp:start func_L01_0047E490 */
extern u8 D_L01_002EA00A[];

/* Sets the pause menu flag at +0x72. */
void func_L01_0047E490(void) {
    D_L01_002EA00A[0] = 1;
}
/* localdecomp:end func_L01_0047E490 */

/* localdecomp:start func_L01_0047E4A0 */
extern u8 D_L01_002EA00A[];
/* Returns the pause menu flag at +0x72. */
u8 func_L01_0047E4A0(void) {
    return D_L01_002EA00A[0];
}
/* localdecomp:end func_L01_0047E4A0 */

/* localdecomp:start func_L01_0047E4B0 */
/* Does nothing; the empty stop callback of the pause menu's root screen. */
void func_L01_0047E4B0(void) {

}
/* localdecomp:end func_L01_0047E4B0 */

/* localdecomp:start func_L01_0047E4B8 */
/* Does nothing; used as an empty draw callback by the menu screens. */
void func_L01_0047E4B8(void) {

}
/* localdecomp:end func_L01_0047E4B8 */

/* localdecomp:start func_L01_0047E4C0 */
extern void *D_L01_002E9FB8[];
extern s32 D_L01_001D6694;
extern s32 D_001A1ED4[];
extern s32 D_001D4BC4;
extern void func_L01_004C6030(void *a0, s32 a1, s32 a2);
extern void func_0038AE20(s32 a0, s32 a1, s32 a2, s32 a3);
/* In game mode 3, draws the image saved when the pause menu opened and darkens it with a
   translucent black layer. */
void func_L01_0047E4C0(void) {
    void *image = D_L01_002E9FB8[0];
    if (image != 0 && D_L01_001D6694 == 3) {
        func_L01_004C6030(image, D_001A1ED4[0], D_001D4BC4 << 11);
        func_0038AE20(0, 0, 0, 96);
    }
}
/* localdecomp:end func_L01_0047E4C0 */

/* localdecomp:start func_L01_0047E520 */
extern void func_003B98A0();
extern void func_L01_0047EDB8_0047E520();

 
/* Second draw callback of the menu screens: draws the open popup, if any. */
void func_L01_0047E520(void) {
    func_L01_0047EDB8_0047E520();
    func_003B98A0();
}
/* localdecomp:end func_L01_0047E520 */

/* localdecomp:start func_L01_0047E548 */
extern void func_L01_0047E4B8_0047E548();
 
/* First draw callback of the pause menu's screens; only calls an empty function. */
void func_L01_0047E548(void) {
    func_L01_0047E4B8_0047E548();
}
/* localdecomp:end func_L01_0047E548 */

/* localdecomp:start func_L01_0047E568 */
extern S_47A458 D_L01_002E9F98;

extern s32 D_L01_001D6690;
extern s32 D_L01_001D6694;
extern u8 D_L01_001D672E;
extern void func_L01_0047DBB0(s32);
extern void func_003A9050(void);
extern void func_L01_0047DF10(void);
extern void func_0013C1D0(s32);
extern s32 func_L01_0041A4C0(void);
extern void func_003A1D00(void);
extern void func_0013B620(void);
extern s32 func_003A4288(void);
extern void func_L01_004606A8(s32);
extern void func_L01_0041A008(s32);
extern void func_003A5348(s32, s32, s32);
extern void func_L01_0047DAC8(void);

/* Closes the pause menu: restores the saved image where needed, releases the menu's buffers,
   resumes sound and music unless game mode 5 is current or requested, and clears the close
   request. */
void func_L01_0047E568(void)
{
    if ((u32)(((S_002E9FD8 *)&D_L01_002E9F98)[0].state - 20) < 2) {
        func_L01_0047DBB0(1);
    }
    func_003A9050();
    ((S_002E9FD8 *)&D_L01_002E9F98)[0].unk24 = 0;
    ((S_002E9FD8 *)&D_L01_002E9F98)[0].unk28 = 0;
    func_L01_0047DF10();
    ((S_002E9FD8 *)&D_L01_002E9F98)[0].unk1C = 0;
    if (((S_002E9FD8 *)&D_L01_002E9F98)[0].unk70 == 0 || (u32)(((S_002E9FD8 *)&D_L01_002E9F98)[0].state - 20) >= 2) {
        ((S_002E9FD8 *)&D_L01_002E9F98)[0].unk20 = 0;
    }
    if (D_L01_001D6690 != 5 && D_L01_001D6694 != 5) {
        func_0013C1D0(77);
    }
    if (func_L01_0041A4C0() == 0 && D_L01_001D6690 != 5 && D_L01_001D6694 != 5) {
        func_003A1D00();
    }
    func_0013B620();
    func_003A4288();
    func_L01_004606A8(0);
    D_L01_001D672E = 0;
    func_L01_0041A008(0);
    if (D_L01_001D6690 == 0) {
        func_003A5348(20, 0, 0);
    }
    func_L01_0047DAC8();
}
/* localdecomp:end func_L01_0047E568 */

/* localdecomp:start func_L01_0047E680 */
__asm__(".extern D_L01_001E05E4, 4");
__asm__(".extern D_L01_001E05E0, 4");
__asm__(".extern D_L01_001E05EC, 4");
__asm__(".extern D_L01_001E05E8, 4");
__asm__(".extern D_L01_001D826C, 4");
__asm__(".extern D_L01_001D8264, 4");
__asm__(".extern D_L01_001D8268, 4");
extern S_0047E680 *D_001D52FC;
extern s32 D_L01_001E05E4;
extern s32 D_L01_001E05E0;
extern s32 D_L01_001E05EC;
extern s32 D_L01_001E05E8;
extern s32 D_L01_001D826C;
extern s32 D_L01_001D8264;
extern s32 D_L01_001D8268;

/* Button auto-repeat for menus: while the same buttons stay held, it re-reports the directions
   in mask D_L01_001D8264 as newly pressed after a first delay and then at a shorter period. */
void func_L01_0047E680(void) {
    s32 held;
    s32 frames_left;

    if (D_L01_001E05E4 == 0) {
        D_L01_001E05E4 = 1;
        D_L01_001E05E0 = D_L01_001D826C;
    }
    if (D_L01_001E05EC == 0) {
        D_L01_001E05EC = 1;
        D_L01_001E05E8 = D_001D52FC->w1C0 & D_L01_001D8264;
    }
    held = D_001D52FC->w1C0;
    if (held != 0 && held == D_L01_001E05E8) {
        frames_left = D_L01_001E05E0 - 1;
        D_L01_001E05E0 = frames_left;
        if (frames_left == 0 || frames_left == 0xFF) {
            D_L01_001E05E0 = D_L01_001D8268;
            D_001D52FC->w1C4 = held & D_L01_001D8264;
        }
    } else {
        D_L01_001E05E0 = D_L01_001D826C;
    }
    D_L01_001E05E8 = D_001D52FC->w1C0;
}
/* localdecomp:end func_L01_0047E680 */

/* localdecomp:start func_L01_0047E738 */
extern void func_L01_00478898(void);
extern void func_L01_004788D0(s32);
extern s32 func_003A4288(void);
extern void func_L01_0047DAA0_0047E738(void);
extern S_0047E680 *D_001D52FC;
extern s32 D_L01_001D8220;
extern u8 D_L01_001D672E_0047E738;
extern u8 D_L01_001D672E;
extern u32 D_001D4CEC;
__asm__(".extern D_L01_001D8220, 4");
__asm__(".extern D_L01_001D672E_0047E738, 4");

/* Per-frame menu housekeeping: button repeat, GUI and HUD updates, sound, and an idle countdown
   of 1500 frames that any activity in the pad word at +0x1A0 restarts. */
void func_L01_0047E738(void) {
    s32 n;

    func_L01_0047E680();
    func_L01_00478898();
    func_L01_004788D0(0);
    func_003A4288();
    n = *(s32 *)((u8 *)D_001D52FC + 0x1A0);
    if (n != 0) {
        n = 0x5DC;
        D_L01_001D8220 = n;
    }
    D_L01_001D8220--;
    if (D_L01_001D8220 <= 0) {
        D_L01_001D8220 = 0;
        D_L01_001D672E_0047E738 = 1;
    } else {
        D_L01_001D672E = 0;
    }
    /* This bit raises the request to close the menu. */
    if (D_001D4CEC & 1) {
        func_L01_0047DAA0_0047E738();
    }
}
/* localdecomp:end func_L01_0047E738 */

/* localdecomp:start func_L01_0047E7C8 */
/* Does nothing; the empty start callback of the pause menu's exit screen. */
void func_L01_0047E7C8(void) {

}
/* localdecomp:end func_L01_0047E7C8 */

/* localdecomp:start func_L01_0047E7D0 */
typedef struct {
    u8 pad0[0x50];
    s32 a50;
    u8 pad54[0xC];
    s32 a60;
    u8 pad64[0x1C];
    s32 a80;
} S_0047E7D0;
typedef struct {
    u8 pad0[0x74];
    s32 x74;
    u8 pad78[8];
    s32 x80;
    s32 x84;
} T_0047E7D0;
typedef struct {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[0xDC];
} E_0047E7D0;

extern S_0047E7D0 D_L01_002E9F98_0047E7D0;
extern u8 D_001425C0[];
extern E_0047E7D0 D_L01_002C5600_0047E7D0[];
extern T_0047E7D0 *D_L01_001DFD18_0047E7D0;
extern int D_001D4BB4;
__asm__(".extern D_001D4BB4, 4");
extern void func_003A2750(s32);
extern void func_0039AA38(s32);
extern void func_L01_005078C0_0047E7D0(s32);
extern void func_003A92F0(s32);
extern void func_003A9108(void);
extern void func_00393168(s32, s32, s32);
extern void func_L01_0041C4A0_0047E7D0(s32);
extern void func_003A91D0(void);
extern void func_L01_005178A0_0047E7D0(s32 *);
extern void func_L01_00517830_0047E7D0(s32);
extern void func_L01_00516090_0047E7D0(s32);

/* Update callback of the exit screen: preloads the gadget of a newly chosen item, restores the
   video memory address saved on opening, reloads the HUD texture banks, cancels the screen's
   place and resets the screen. */
void func_L01_0047E7D0(s32 screen) {
    s32 place;

    if (D_L01_002E9F98_0047E7D0.a50 != 0 && D_L01_002E9F98_0047E7D0.a60 != D_L01_002E9F98_0047E7D0.a50) {
        func_003A2750(1);
        func_0039AA38(((E_0047E7D0 *)((u8 *)D_L01_002C5600_0047E7D0 + D_001425C0[D_L01_002E9F98_0047E7D0.a50] * 0xF0))->x10);
        func_L01_005078C0_0047E7D0(D_L01_002E9F98_0047E7D0.a50);
        func_003A2750(1);
    }
    func_003A92F0(1);
    func_003A9108();
    D_001D4BB4 = D_L01_002E9F98_0047E7D0.a80;
    func_00393168(0, D_L01_001DFD18_0047E7D0->x74, 0);
    func_L01_0041C4A0_0047E7D0(2);
    if (D_L01_001DFD18_0047E7D0->x80 != 0) {
        func_L01_0041C4A0_0047E7D0(3);
    }
    if (D_L01_001DFD18_0047E7D0->x84 != 0) {
        func_L01_0041C4A0_0047E7D0(4);
    }
    func_003A91D0();
    func_003A92F0(1);
    place = 0;
    func_L01_005178A0_0047E7D0(&place);
    func_L01_00517830_0047E7D0(place);
    func_L01_00516090_0047E7D0(screen);
}
/* localdecomp:end func_L01_0047E7D0 */

/* localdecomp:start func_L01_0047E908 */
typedef struct {
    s32 x0;
    u8 pad4[0x6C];
    u8 x70;
    u8 x71;
    u8 pad72[2];
    s32 x74;
    s32 x78;
    s32 x7C;
} S_0047E908;

extern S_0047E908 D_L01_002E9F98_0047E908;
extern u8 D_L01_001EA7C0[];
extern void func_003A8F50(void);
extern void func_00392DF0(s32, s32);
extern s32 func_003A0F98(s32, s32);
extern void func_L01_004C0FD0(s32);
extern s32 func_003A0EC0(s32, s32, s32, s32, u8 *);
extern s32 func_00392C78(void *);

/* Carries out the action chosen for after the pause menu (+0x74): for example changing level,
   switching to another screen or reopening the menu on a given screen. */
void func_L01_0047E908(void) {
    switch (D_L01_002E9F98_0047E908.x74) {
    case 7:
        func_003A8F50();
        func_003A0F98(0, 0);
        break;
    case 3:
        func_003A0EC0(4, 1, 11, 0, 0);
        break;
    case 1:
        func_00392DF0(D_L01_002E9F98_0047E908.x78, 0);
        func_003A0F98(0, 0);
        break;
    case 0:
        func_003A0F98(0, 0);
        break;
    case 2:
        func_L01_004C0FD0(D_L01_002E9F98_0047E908.x0);
        func_003A0EC0(5, 1, 0, 0, 0);
        break;
    case 4:
        func_L01_004C0FD0(D_L01_002E9F98_0047E908.x0);
        func_003A0EC0(5, 1, 0, 0, 0);
        break;
    case 11:
        func_L01_004C0FD0(7);
        func_003A0EC0(4, 1, 1, 0, 0);
        break;
    case 5:
        func_L01_004C0FD0(22);
        func_003A0EC0(5, 1, 5, 0, 0);
        break;
    case 6:
        D_L01_002E9F98_0047E908.x0 = 18;
        D_L01_002E9F98_0047E908.x70 = 1;
        D_L01_002E9F98_0047E908.x71 = 0;
        func_003A0EC0(18, 1, D_L01_002E9F98_0047E908.x7C, 0, 0);
        break;
    case 8:
        D_L01_002E9F98_0047E908.x0 = 20;
        D_L01_002E9F98_0047E908.x71 = 1;
        D_L01_002E9F98_0047E908.x70 = 1;
        func_00392C78(D_L01_001EA7C0);
        break;
    case 9:
        D_L01_002E9F98_0047E908.x0 = 21;
        D_L01_002E9F98_0047E908.x71 = 1;
        D_L01_002E9F98_0047E908.x70 = 1;
        func_003A0EC0(9, 1, 0, 0, 0);
        break;
    case 10:
        func_003A0F98(0, 0);
        break;
    }
}
/* localdecomp:end func_L01_0047E908 */

/* localdecomp:start func_L01_0047EA90 */
extern S_47A458 D_L01_002E9F98;


extern u8 D_L01_002E9FC4[];
extern u8 D_L01_002E9FE8[];
extern T_0047B230 D_L01_001E15E0;

extern T_0047B230 *func_003E6C08(void);
extern void *func_003E6DE8(T_0047B230 *);
extern void func_L01_00514DD0(void *, s32, s32);
extern void func_L01_00479280(void);
extern void func_L01_0047B420(void);
extern void func_L01_0047B990(void);
extern void func_L01_00514750(void *);
extern void func_L01_0047E908(void);

/* Stop callback of the exit screen: restores which HUD slots were visible and the HUD pieces,
   applies the equipped item changes to the hero and runs the exit action. */
void func_L01_0047EA90(void) {
    void *page;
    s32 i;

    if ((*(S_0047B230 *)&D_L01_002E9F98).x70 == 0 && (*(S_0047B230 *)&D_L01_002E9F98).x74 != 5) {
        page = func_003E6DE8(D_L01_001E15E0.x4 != 0 ? &D_L01_001E15E0 : func_003E6C08());
        for (i = 0; i < 35; i++) {
            if (page != 0) {
                func_L01_00514DD0(page, i, D_L01_002E9FC4[i]);
            }
        }
        if ((*(S_0047B230 *)&D_L01_002E9F98).x74 != 10) {
            func_L01_00479280();
            func_L01_0047B420();
            func_L01_0047B990();
        }
    }
    func_L01_00514750(D_L01_002E9FE8);
    func_L01_0047E908();
}
/* localdecomp:end func_L01_0047EA90 */

/* localdecomp:start func_L01_0047EB88 */
__asm__(".extern D_L01_001E05F0, 8");
__asm__(".extern D_L01_001E0608, 4");
extern s32 D_L01_001E05F0;
extern s32 D_L01_001E0608;
extern s32 D_L01_0047DF40[];
extern s32 D_L01_0047E4B0[];
extern s32 D_L01_0047E330[];
extern s32 D_L01_0047E548[];
s32 func_L01_00515FB8_0047EB88(void *a0, void *a1, void *a2, void *a3, void *a4, s32 a5);

/* Returns the pause menu's root screen record, setting up its callbacks on the first call. */
void *func_L01_0047EB88(void) {
    if (D_L01_001E0608 == 0) {
        func_L01_00515FB8_0047EB88(&D_L01_001E05F0, D_L01_0047DF40, D_L01_0047E4B0, D_L01_0047E330, D_L01_0047E548, 0);
        D_L01_001E0608 = 1;
    }
    return &D_L01_001E05F0;
}
/* localdecomp:end func_L01_0047EB88 */

/* localdecomp:start func_L01_0047EBE0 */
__asm__(".extern D_L01_001E0610_0047EBE0, 8");
__asm__(".extern D_L01_001E0628_0047EBE0, 4");
extern s32 D_L01_001E0610_0047EBE0;
extern s32 D_L01_001E0628_0047EBE0;
extern void func_L01_0047E7D0(s32);
extern void func_L01_0047E7C8_0047EBE0(void);
extern void func_L01_0047EA90(void);
extern void func_L01_0047E548_0047EBE0(void);
s32 func_L01_00515FB8_0047EBE0(void *a0, void *a1, void *a2, void *a3, void *a4, s32 a5);

/* Returns the pause menu's exit screen record, setting up its callbacks on the first call.
   Queuing it leaves the menu. */
void *func_L01_0047EBE0(void) {
    if (D_L01_001E0628_0047EBE0 == 0) {
        func_L01_00515FB8_0047EBE0(&D_L01_001E0610_0047EBE0, func_L01_0047E7C8_0047EBE0, func_L01_0047EA90, func_L01_0047E7D0, func_L01_0047E548_0047EBE0, 0);
        D_L01_001E0628_0047EBE0 = 1;
    }
    return &D_L01_001E0610_0047EBE0;
}
/* localdecomp:end func_L01_0047EBE0 */

/* localdecomp:start func_L01_0047EC38 */
typedef struct {
    u8 pad0[0x50];
    s32 a50[8];
} S_0047EC38;
typedef struct {
    u8 pad0[8];
    s32 x8;
    u8 padC[0xF0 - 0xC];
} E_0047EC38;
extern S_0047EC38 D_L01_002E9F98_0047EC38;
extern E_0047EC38 D_L01_002C5600_0047EC38[];
extern u8 D_001425C0[];

/* Records item as the one chosen for its equip slot (from its weapon table row); 0 is ignored.
   It is equipped when the menu closes. */
void func_L01_0047EC38(s32 item) {
    if (item != 0) {
        D_L01_002E9F98_0047EC38.a50[((E_0047EC38 *)((u8 *)D_L01_002C5600_0047EC38 + D_001425C0[item] * 0xF0))->x8] = item;
    }
}
/* localdecomp:end func_L01_0047EC38 */

/* localdecomp:start func_L01_0047EC88 */
extern void func_L01_0047ECB8_0047EC88();
extern void func_L01_0047ECB0_0047EC88();

 
/* Calls two empty functions. */
void func_L01_0047EC88(void) {
    func_L01_0047ECB0_0047EC88();
    func_L01_0047ECB8_0047EC88();
}
/* localdecomp:end func_L01_0047EC88 */

/* localdecomp:start func_L01_0047ECB0 */
/* Does nothing. */
void func_L01_0047ECB0(void) {

}
/* localdecomp:end func_L01_0047ECB0 */

/* localdecomp:start func_L01_0047ECB8 */
/* Does nothing. */
void func_L01_0047ECB8(void) {

}
/* localdecomp:end func_L01_0047ECB8 */

/* localdecomp:start func_L01_0047ECC0 */
extern S_0047E680 *D_001D52FC;
extern s32 D_L01_001D82B4_0047ECC0;
__asm__(".extern D_L01_001D82B4_0047ECC0, 4");
__asm__(".extern D_L01_001D8290_0047ECC0, 4");
extern s32 D_L01_001D8290_0047ECC0[] __attribute__((section(".sdata")));
extern u8 D_001426E0[];
extern u8 D_001D5470[10] __attribute__((section(".sdata")));
extern void func_0039EF28(void);
extern void func_003A5348(s32, s32, s32);
extern void *func_L01_0047EBE0_0047ECC0(void);
extern void *func_L01_0047FE28_0047ECC0(void);
extern void func_L01_00517748_0047ECC0(void *);
extern void func_L01_00516090_0047ECC0(void *);

/* Watches for a button-sequence cheat code on the main menu (the list at D_L01_001D8290, ended
   by -1). Entering it toggles the flag at D_001426E0+0xC1, plays a sound and reopens the menu. */
void func_L01_0047ECC0(void) {
    s32 pressed = D_001D52FC->w1C4;

    if (pressed & 0xF0A0) {
        if (pressed == D_L01_001D8290_0047ECC0[D_L01_001D82B4_0047ECC0]) {
            D_L01_001D82B4_0047ECC0++;
            if (D_L01_001D8290_0047ECC0[D_L01_001D82B4_0047ECC0] == -1) {
                if (D_001426E0[0xC1] != 0) {
                    D_001426E0[0xC1] = 0;
                    func_0039EF28();
                    D_001D5470[9] = 0;
                } else {
                    D_001426E0[0xC1] = 1;
                    func_0039EF28();
                    D_001D5470[9] = 1;
                }
                func_003A5348(4, 0, 0);
                D_L01_001D82B4_0047ECC0 = 0;
                func_L01_00517748_0047ECC0(func_L01_0047EBE0_0047ECC0());
                func_L01_00516090_0047ECC0(func_L01_0047FE28_0047ECC0());
            }
        } else {
            D_L01_001D82B4_0047ECC0 = 0;
            if (pressed == D_L01_001D8290_0047ECC0[0]) {
                D_L01_001D82B4_0047ECC0 = 1;
            }
        }
    }
}
/* localdecomp:end func_L01_0047ECC0 */

/* localdecomp:start func_L01_0047EDB0 */
/* Does nothing. */
void func_L01_0047EDB0(void) {

}
/* localdecomp:end func_L01_0047EDB0 */

/* localdecomp:start func_L01_0047EDB8 */
/* Does nothing. */
void func_L01_0047EDB8(void) {

}
/* localdecomp:end func_L01_0047EDB8 */

/* localdecomp:start func_L01_0047EDC0 */
extern Chunk_0047EDC0 D_L01_001E0630[1];

/* Fills the seven-entry buffer pool from the menu's two buffer areas. The full layout has three
   small buffers in the first area and one in the second, then two large ones in the first and
   one in the second; otherwise there is just one small buffer in each. is_large marks the large
   ones. */
void func_L01_0047EDC0(s32 full_layout)
{
    u32 next_a = (*(S_0047EDC0 *)&D_L01_002E9F98).key1;
    u32 next_b = (*(S_0047EDC0 *)&D_L01_002E9F98).key2;
    s32 i, end;
    s32 small_count, large_a_count, large_b_count;

    if (!full_layout) {
        small_count = 1;
        large_a_count = 0;
        large_b_count = 0;
    } else {
        small_count = 3;
        large_a_count = 2;
        large_b_count = 1;
    }
    i = 0;
    end = small_count;
    while (i < end) {
        D_L01_001E0630[i].is_large = 0;
        D_L01_001E0630[i].address = next_a;
        next_a += 0x12C00;
        i++;
    }
    end += 1;
    while (i < end) {
        D_L01_001E0630[i].is_large = 0;
        D_L01_001E0630[i].address = next_b;
        next_b += 0x12C00;
        i++;
    }
    end += large_a_count;
    while (i < end) {
        D_L01_001E0630[i].address = next_a;
        D_L01_001E0630[i].is_large = 1;
        next_a += 0x4F000;
        i++;
    }
    end += large_b_count;
    while (i < end) {
        D_L01_001E0630[i].address = next_b;
        D_L01_001E0630[i].is_large = 1;
        next_b += 0x4F000;
        i++;
    }
    while (i < 7) {
        D_L01_001E0630[i].is_large = 0;
        D_L01_001E0630[i].address = 0;
        i++;
    }
}
/* localdecomp:end func_L01_0047EDC0 */
