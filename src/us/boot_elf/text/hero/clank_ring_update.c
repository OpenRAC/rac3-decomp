#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/pad.h"
#include "structs/hero.h"

/* NTSC-U version of `clank_ring_update`: the menu timer starts at 180 frames. */
extern s32 quick_select_page_us;
extern s32 ring_closed_timer_us;
extern s32 ring_closed_selection_us;
extern s32 ring_closed_frame_us;
extern void quick_select_pause_start_countdown_front(void);
extern void quick_select_pause_close(void);
extern s32 level_sound_play(s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern s32 remove_hud_item(s32);
typedef struct {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 fade[4];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
} ClankRingWidget;
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 effect_;
} ClankRingSlot;
extern struct Pad *D_001D52FC_00395370;
extern s16 clank_ring_bot_count_us;
extern s16 clank_ring_choice_6_available_us;
extern s16 clank_ring_choice_5_available_us;
extern s16 clank_ring_choice_7_available_us;
extern s32 D_U_001D9F68_00395370;
extern s32 D_U_001D9F70_00395370;
extern s32 D_U_001D9C48_00395370;
extern u8 quick_select_pause[];
extern struct Hero D_001A4BE0_00395370;
/* localdecomp:start func_U_00395288 */
#include "vu0.h"
/* This menu reads the direction defaults at offsets 0x20 through 0x2C. */
extern s32 D_U_001D5D00_00395370[12] __attribute__((section(".sdata")));
extern s32 pulse_color_boot_us(s32, s32, s32, s32, s32, s32);
/* Updates Clank's four-slot ring: picks a slot with the stick or d-pad, stores the choice in the
   hero data when the button is released (dropping options that are not available) and then closes
   the widget. */
void clank_ring_update_us(ClankRingWidget *p) {
    u8 *b = p->fade;
    f32 x, y, len, ang;
    s32 old;
    quick_select_pause_start_countdown_front();
    p->unk_7C = 180;
    p->unk_6C = 24;
    {
        struct Pad *pd = D_001D52FC_00395370;
        pd->input_block = 2;
        x = pd->analog_unblocked[2];
        y = pd->analog_unblocked[3];
    }
    len = sqrt_asm(x * x + y * y);
    if (len != 0.0f) {
        x = x / len;
        y = y / len;
    }
    ang = fast_atan2(x, y);
    if ((p->unk_78 >> 24) == 0 && clank_ring_bot_count_us != 0) {
        if ((D_001D52FC_00395370->menu_pressed & 0xF000) || len < 0.5f || (p->unk_78 = p->unk_78 - 1) == -1) {
            p->unk_74 = -1;
            p->unk_78 = 0x10000FF;
        }
    }
    old = p->unk_74;
    if (((s8 *)&p->unk_78)[3] == 1) {
        if (0.0f < len) {
            if (0.9f < len) {
                s32 n;
                f32 a;
                a = ang + 3.1415927f;
                n = D_U_001D9F68_00395370;
                a = a + 3.1415927f;
                p->unk_74 = (s32)((a + 1.5707964f + 3.1415927f / (f32)n) * ((f32)n / DEG_TO_RAD(360.0f))) % n;
            }
        } else {
            if (D_001D52FC_00395370->menu_pressed & 0xF000) {
                s32 sel = old;
                s32 t;
                if (D_001D52FC_00395370->menu_pressed & 0x1000) {
                    if (sel == -1) {
                        t = D_U_001D5D00_00395370[10];
                    } else {
                        t = ((ClankRingSlot *)(((s32 *)D_U_001D9F70_00395370)[quick_select_page_us] + sel * 0x1C))->unk_10;
                    }
                    sel = t;
                }
                if (D_001D52FC_00395370->menu_pressed & 0x4000) {
                    if (sel == -1) {
                        t = D_U_001D5D00_00395370[11];
                    } else {
                        t = ((ClankRingSlot *)(((s32 *)D_U_001D9F70_00395370)[quick_select_page_us] + sel * 0x1C))->unk_14;
                    }
                    sel = t;
                }
                if (D_001D52FC_00395370->menu_pressed & 0x8000) {
                    if (sel == -1) {
                        t = D_U_001D5D00_00395370[8];
                    } else {
                        t = ((ClankRingSlot *)(((s32 *)D_U_001D9F70_00395370)[quick_select_page_us] + sel * 0x1C))->unk_08;
                    }
                    sel = t;
                }
                if (D_001D52FC_00395370->menu_pressed & 0x2000) {
                    if (sel == -1) {
                        t = D_U_001D5D00_00395370[9];
                    } else {
                        t = ((ClankRingSlot *)(((s32 *)D_U_001D9F70_00395370)[quick_select_page_us] + sel * 0x1C))->unk_0C;
                    }
                    sel = t;
                }
                p->unk_74 = sel;
            }
        }
    }
    if (p->unk_74 != old) {
        pulse_color_boot_us(0, 0, 1, 0, 1, 0);
        b[1] = 0;
        level_sound_play(3, 0, 0);
    } else {
        if (b[1] < 8) b[1]++;
    }
    if (!(D_001D52FC_00395370->menu_held & 0x10)) {
        if (D_001D52FC_00395370->menu_released & 0x10) {
            if (p->unk_74 == -1) D_001A4BE0_00395370.clank_effect = 0;
            else D_001A4BE0_00395370.clank_effect = ((ClankRingSlot *)(((s32 *)D_U_001D9F70_00395370)[quick_select_page_us] + p->unk_74 * 0x1C))->effect_;
        }
        if (quick_select_pause[0] != 0) quick_select_pause_close();
        if (b[0]) b[0]--;
    } else {
        if (b[0] < 8) b[0]++;
    }
    if (D_001A4BE0_00395370.clank_effect == 6 && clank_ring_choice_6_available_us == 0) D_001A4BE0_00395370.clank_effect = 0;
    if (D_001A4BE0_00395370.clank_effect == 7 && clank_ring_choice_7_available_us == 0) D_001A4BE0_00395370.clank_effect = 0;
    if (D_001A4BE0_00395370.clank_effect == 5 && clank_ring_choice_5_available_us == 0) D_001A4BE0_00395370.clank_effect = 0;
    if (b[0] == 0) {
        ring_closed_selection_us = p->unk_74;
        ring_closed_timer_us = p->unk_78;
        remove_hud_item(p->unk_64);
        p->unk_6C = -6;
        ring_closed_frame_us = D_U_001D9C48_00395370;
    }
}
/* localdecomp:end func_U_00395288 */
