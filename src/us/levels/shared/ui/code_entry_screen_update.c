#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003A3838 (src/levels/shared/L03_003A3838.c). */
/* localdecomp:start func_L03_003A1EE8 */
extern s32 D_L03_001D67C8;
extern u8 *hero_pad_us;
extern u8 code_entry_accepted_us[16];
extern s32 D_L03_001DD678;
__asm__(".extern D_L03_001DE438, 4");
__asm__(".extern D_L03_001DE43C, 4");
__asm__(".extern D_L03_001DE440, 4");
__asm__(".extern D_L03_001DE444, 4");
__asm__(".extern D_L03_001DE448, 4");
__asm__(".extern D_L03_001DE44C, 4");
__asm__(".extern D_L03_001DE450, 4");
__asm__(".extern D_L03_001DE454, 4");
__asm__(".extern D_L03_001DE458, 4");
__asm__(".extern D_L03_001DE45C, 4");
__asm__(".extern D_L03_001DE460, 4");
__asm__(".extern D_L03_001DE464, 4");
__asm__(".extern D_L03_001DE468, 4");
__asm__(".extern D_L03_001DE46C, 4");
__asm__(".extern D_L03_001DE470, 4");
extern s32 D_L03_002BA380[];
extern f32 D_L03_001DE438;
extern f32 D_L03_001DE43C;
extern f32 D_L03_001DE440;
extern f32 D_L03_001DE444;
extern f32 D_L03_001DE448;
extern f32 D_L03_001DE44C;
extern f32 D_L03_001DE450;
extern f32 D_L03_001DE454;
extern f32 D_L03_001DE458;
extern f32 D_L03_001DE45C;
extern f32 D_L03_001DE460;
extern f32 D_L03_001DE464;
extern f32 D_L03_001DE468;
extern f32 D_L03_001DE46C;
extern f32 D_L03_001DE470;
__asm__(".extern D_L03_001D67C8, 16");
__asm__(".extern D_001D52FC, 16");

extern void moby_sounds_stop(u8 *, s32);
extern u8 func_L01_004D4C50(void);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void func_L03_004FFAE0(s32);
extern s32 func_003AFAA8(s32);
extern s32 func_003E3988(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E3BD0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_0037DF98(s32);
extern s32 func_003E3B50(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 func_003E3700(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E3630(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E2DE0(s32, s32);
extern s32 hero_change_state_us(s32, s32);
extern s32 gui_slot_release(s32);
extern void func_0038E5B8(s32, s32);
extern void func_L01_004D75F8(void);
extern s32 pause_menu_vidcomic_screen(void);
extern s32 gui_screen_set_next(s32);

void func_L03_003A1EE8(u8 *a0) {
    s32 *s1;
    s32 s2;
    s32 i;

    *(s32 *)(a0 + 0x98) = 0;
    s1 = *(s32 **)(a0 + 0x68);
    *(u16 *)(a0 + 0x34) = (*(u16 *)(a0 + 0x34) | 0x41) & 0xEFFF;
    moby_sounds_stop(a0, 1);
    if (func_L01_004D4C50() != 0) {
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
    }
    if (*(u8 *)(a0 + 0x20) == 0 && D_L03_001D67C8 != 0 && func_L01_004D4C50() != 0) {
        func_L03_004FFAE0(0);
        func_003AFAA8(0xB0000);
        func_003AFAA8(0xB0001);
        func_003AFAA8(0xB0002);
        func_003AFAA8(0xB0003);
        func_003E3988(0xB0004, 0xC, 0x332299DE, D_L03_001DE438, D_L03_001DE440, -1.0f, 1.0f, D_L03_001DE470);
        func_003E3988(0xB0005, 0xC, 0x332299DE, D_L03_001DE43C, D_L03_001DE440, 1.0f, 1.0f, D_L03_001DE470);
        func_003E3988(0xB0006, 0xD, 0x332299DE, D_L03_001DE43C, D_L03_001DE440, 1.0f, 1.0f, D_L03_001DE470);
        func_003E3988(0xB0008, 0xD, 0x332299DE, D_L03_001DE438, D_L03_001DE440, -1.0f, 1.0f, D_L03_001DE470);
        func_003E3988(0xB0009, 0xD, 0x332299DE, D_L03_001DE43C, D_L03_001DE444, 1.0f, -1.0f, D_L03_001DE470);
        func_003E3988(0xB000A, 0xD, 0x332299DE, D_L03_001DE438, D_L03_001DE444, -1.0f, -1.0f, D_L03_001DE470);
        func_003E3BD0(0xB0021, 0x331465B7, 0, 0.5f, 0.4655f, 0.36f, 0.23f);
        for (i = 7; i >= 0; i--) {
            s1[4 + i] = 0;
        }
        func_003E3B50(0xB000E, func_0037DF98(0x18C2), 0x7075D5FF, D_L03_001DE448, D_L03_001DE44C, 0.95f, 0.95f, 0.005f, 0.005f);
        func_003E3B50(0xB000F, func_0037DF98(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        func_003E3B50(0xB0010, func_0037DF98(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458 * 2.0f, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        func_003E3B50(0xB0011, func_0037DF98(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458 * 3.0f, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        func_003E3B50(0xB0012, func_0037DF98(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458 * 4.0f, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        func_003E3B50(0xB0013, func_0037DF98(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458 * 5.0f, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        func_003E3B50(0xB0014, func_0037DF98(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458 * 6.0f, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        func_003E3B50(0xB0015, func_0037DF98(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458 * 7.0f, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        func_003E3B50(0xB0016, func_0037DF98(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458 * 8.0f, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        func_003E3B50(0xB0017, D_L03_002BA380[s1[4]], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        func_003E3B50(0xB0018, D_L03_002BA380[s1[5]], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458 * 2.0f, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        func_003E3B50(0xB0019, D_L03_002BA380[s1[6]], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458 * 3.0f, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        func_003E3B50(0xB001A, D_L03_002BA380[s1[7]], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458 * 4.0f, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        func_003E3B50(0xB001B, D_L03_002BA380[s1[8]], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458 * 5.0f, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        func_003E3B50(0xB001C, D_L03_002BA380[s1[9]], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458 * 6.0f, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        func_003E3B50(0xB001D, D_L03_002BA380[s1[10]], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458 * 7.0f, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        func_003E3B50(0xB001E, D_L03_002BA380[s1[11]], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458 * 8.0f, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        gui_element_set_colour(0xB0021, 0x60804040);
        func_003E3700(0xB0000, 0xB0021, 0xB0004, 0xB0005, 0xB0006, 0xB0008, 0xB0009, 0xB000A);
        func_003E2DE0(0, 0xB0000);
        func_003E3700(0xB0001, 0xB000E, 0xB000F, 0xB0010, 0xB0011, 0xB0012, 0xB0013, 0xB0014);
        func_003E2DE0(1, 0xB0001);
        func_003E3630(0xB0002, 0xB0015, 0xB0016, 0xB0017, 0xB0018, 0xB0019, 0xB001A);
        func_003E2DE0(2, 0xB0002);
        func_003E3630(0xB0003, 0xB001D, 0xB001E, 0xB001F, 0xB0020, 0xB001B, 0xB001C);
        func_003E2DE0(3, 0xB0003);
        *(u8 *)(a0 + 0x20) = 1;
        hero_change_state_us(0x74, 1);
        s1[2] = 0;
        s1[0] = 0xB000F;
        s1[1] = 0xB0017;
        func_L03_004FFAE0(0);
    }
    s2 = *(u8 *)(a0 + 0x20);
    if (s2 == 1) {
        s32 fl;
        gui_element_set_colour(s1[0], 0x70FFFFFF);
        gui_element_set_colour(s1[1], 0x70FFFFFF);
        gui_element_set_text(0xB0017, D_L03_002BA380[s1[4]]);
        gui_element_set_text(0xB0018, D_L03_002BA380[s1[5]]);
        gui_element_set_text(0xB0019, D_L03_002BA380[s1[6]]);
        gui_element_set_text(0xB001A, D_L03_002BA380[s1[7]]);
        gui_element_set_text(0xB001B, D_L03_002BA380[s1[8]]);
        gui_element_set_text(0xB001C, D_L03_002BA380[s1[9]]);
        gui_element_set_text(0xB001D, D_L03_002BA380[s1[10]]);
        gui_element_set_text(0xB001E, D_L03_002BA380[s1[11]]);
        fl = *(s32 *)(hero_pad_us + 0x1A4);
        if (fl & 0x2000) {
            if (s1[0] <= 0xB0015) {
                gui_element_set_colour(s1[0], 0x7075D5FF);
                gui_element_set_colour(s1[1], 0x7075D5FF);
                s1[0] = s1[0] + 1;
                s1[1] = s1[1] + 1;
                s1[2] = s1[2] + 1;
            }
        } else if (fl & 0x8000) {
            if (s1[0] > 0xB000F) {
                gui_element_set_colour(s1[0], 0x7075D5FF);
                gui_element_set_colour(s1[1], 0x7075D5FF);
                s1[0] = s1[0] - 1;
                s1[1] = s1[1] - 1;
                s1[2] = s1[2] - 1;
            }
        } else if (fl & 0x1000) {
            s32 *b4 = s1 + 4;
            s32 *e = &b4[s1[2]];
            if (*e < 0x1A) {
                *e = *e + 1;
            } else if (*e == 0x1A) {
                *e = 0;
            }
        } else if (fl & 0x4000) {
            s32 *b4 = s1 + 4;
            s32 *e = &b4[s1[2]];
            if (*e > 0) {
                *e = *e - 1;
            } else if (*e == 0) {
                *e = 0x1A;
            }
        } else if (fl & 0x800) {
            if (s1[4] == 0 && s1[5] == 0xD && s1[6] == 5 && s1[7] == 7 && s1[8] == 8 && s1[9] == s2 && s1[10] == 0xE && s1[11] == 0) {
                gui_slot_release(0);
                gui_slot_release(1);
                gui_slot_release(2);
                gui_slot_release(3);
                code_entry_accepted_us[0] = s2;
                *(u8 *)(a0 + 0x20) = 2;
                func_0038E5B8(0x18, 1);
            }
            if (s1[4] == 0x19 && s1[5] == 9 && s1[6] == 0xE && s1[7] == 7 &&
                s1[8] == 0 && s1[9] == 0x14 && s1[10] == 0x1A && s1[11] == 0x15) {
                gui_slot_release(0);
                gui_slot_release(1);
                gui_slot_release(2);
                gui_slot_release(3);
                code_entry_accepted_us[0] = 2;
                *(u8 *)(a0 + 0x20) = 2;
                func_0038E5B8(0x18, 1);
            }
        } else if (fl & 0x10) {
            hero_change_state_us(0, 1);
            gui_slot_release(0);
            gui_slot_release(1);
            gui_slot_release(2);
            gui_slot_release(3);
            func_L01_004D75F8();
            gui_screen_set_next(pause_menu_vidcomic_screen());
            *(u8 *)(a0 + 0x20) = 0;
            *(u8 *)(a0 + 0xBC) = 0;
        }
    } else if (s2 == 2 || code_entry_accepted_us[0] != 0) {
        if (*(s32 *)(hero_pad_us + 0x1A4) & 0x800) {
            D_L03_001DD678 = 0;
        }
    }
}
/* localdecomp:end func_L03_003A1EE8 */
