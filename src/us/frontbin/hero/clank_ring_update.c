#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U version of func_00394F90 (frontbin): 150 -> 180 */
#include "common.h"





extern s32 quick_select_page_frontbin_us;
extern s32 ring_closed_timer_us;
extern s32 ring_closed_selection_us;
extern s32 ring_closed_frame_us;
extern void quick_select_pause_start_countdown_front(void);
extern void quick_select_pause_close(void);
extern s32 level_sound_play(s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern s32 remove_hud_item(s32);
typedef struct { u8 p0[0x64]; s32 f64; u8 p68[4]; s32 f6C; u8 b70[4]; s32 f74; s32 f78; s32 f7C; } QuickSelectRing;
typedef struct { u8 p0[0x148]; f32 f148; f32 f14C; u8 p150[0x70]; s32 f1C0; s32 f1C4; s32 f1C8; s32 f1CC; } ClankRingPad;
typedef struct { u8 p0[8]; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; } QuickSelectSlot;
typedef struct { u8 p0[0x286C]; s32 f286C; } ClankRingHeroView;
extern ClankRingPad *D_001D52FC_00394F90;
extern s16 clank_ring_bot_count_frontbin_us;
extern s16 clank_ring_choice_6_available_frontbin_us;
extern s16 clank_ring_choice_5_available_frontbin_us;
extern s16 clank_ring_choice_7_available_frontbin_us;
extern s32 D_U_001D9F68_00394F90;
extern s32 D_U_001D9F70_00394F90;
extern s32 D_U_001D9C48_00394F90;
extern s32 ring_closed_frame_us;
extern s32 ring_closed_timer_us;
extern s32 ring_closed_selection_us;
extern u8 quick_select_pause_us[];
extern ClankRingHeroView D_001A4BE0_00394F90;
extern void quick_select_pause_start_countdown_front(void);
extern f32 fast_atan2(f32, f32);
extern s32 level_sound_play(s32, s32, s32);
extern void quick_select_pause_close(void);
extern s32 remove_hud_item(s32);
/* localdecomp:start func_U_00390730 */
#include "vu0.h"
/* nav defaults: `quick_select_start_slot_left_us`..0C (func_00393C40's menu) and `clank_ring_start_slot_left_us`..2C (this one) */
extern s32 D_U_001D5D00_00394F90[12] __attribute__((section(".sdata")));
extern s32 pulse_color_us(s32, s32, s32, s32, s32, s32);
void clank_ring_update_frontbin_us(QuickSelectRing *p) {
    u8 *b = p->b70;
    f32 x, y, len, ang;
    s32 old;
    quick_select_pause_start_countdown_front();
    p->f7C = 180;
    p->f6C = 24;
    {
        ClankRingPad *pd = D_001D52FC_00394F90;
        pd->f1CC = 2;
        x = pd->f148;
        y = pd->f14C;
    }
    len = sqrt_asm(x * x + y * y);
    if (len != 0.0f) {
        x = x / len;
        y = y / len;
    }
    ang = fast_atan2(x, y);
    if ((p->f78 >> 24) == 0 && clank_ring_bot_count_frontbin_us != 0) {
        if ((D_001D52FC_00394F90->f1C4 & 0xF000) || len < 0.5f || (p->f78 = p->f78 - 1) == -1) {
            p->f74 = -1;
            p->f78 = 0x10000FF;
        }
    }
    old = p->f74;
    if (((s8 *)&p->f78)[3] == 1) {
        if (0.0f < len) {
            if (0.9f < len) {
                s32 n;
                f32 a;
                a = ang + 3.1415927f;
                n = D_U_001D9F68_00394F90;
                a = a + 3.1415927f;
                p->f74 = (s32)((a + 1.5707964f + 3.1415927f / (f32)n) * ((f32)n / 6.2831855f)) % n;
            }
        } else {
            if (D_001D52FC_00394F90->f1C4 & 0xF000) {
                s32 sel = old;
                s32 t;
                if (D_001D52FC_00394F90->f1C4 & 0x1000) {
                    if (sel == -1) t = D_U_001D5D00_00394F90[10]; else t = ((QuickSelectSlot *)(((s32 *)D_U_001D9F70_00394F90)[quick_select_page_frontbin_us] + sel * 0x1C))->f10; sel = t;
                }
                if (D_001D52FC_00394F90->f1C4 & 0x4000) {
                    if (sel == -1) t = D_U_001D5D00_00394F90[11]; else t = ((QuickSelectSlot *)(((s32 *)D_U_001D9F70_00394F90)[quick_select_page_frontbin_us] + sel * 0x1C))->f14; sel = t;
                }
                if (D_001D52FC_00394F90->f1C4 & 0x8000) {
                    if (sel == -1) t = D_U_001D5D00_00394F90[8]; else t = ((QuickSelectSlot *)(((s32 *)D_U_001D9F70_00394F90)[quick_select_page_frontbin_us] + sel * 0x1C))->f8; sel = t;
                }
                if (D_001D52FC_00394F90->f1C4 & 0x2000) {
                    if (sel == -1) t = D_U_001D5D00_00394F90[9]; else t = ((QuickSelectSlot *)(((s32 *)D_U_001D9F70_00394F90)[quick_select_page_frontbin_us] + sel * 0x1C))->fC; sel = t;
                }
                p->f74 = sel;
            }
        }
    }
    if (p->f74 != old) {
        pulse_color_us(0, 0, 1, 0, 1, 0);
        b[1] = 0;
        level_sound_play(3, 0, 0);
    } else {
        if (b[1] < 8) b[1]++;
    }
    if (!(D_001D52FC_00394F90->f1C0 & 0x10)) {
        if (D_001D52FC_00394F90->f1C8 & 0x10) {
            if (p->f74 == -1) D_001A4BE0_00394F90.f286C = 0;
            else D_001A4BE0_00394F90.f286C = ((QuickSelectSlot *)(((s32 *)D_U_001D9F70_00394F90)[quick_select_page_frontbin_us] + p->f74 * 0x1C))->f18;
        }
        if (quick_select_pause_us[0] != 0) quick_select_pause_close();
        if (b[0]) b[0]--;
    } else {
        if (b[0] < 8) b[0]++;
    }
    if (D_001A4BE0_00394F90.f286C == 6 && clank_ring_choice_6_available_frontbin_us == 0) D_001A4BE0_00394F90.f286C = 0;
    if (D_001A4BE0_00394F90.f286C == 7 && clank_ring_choice_7_available_frontbin_us == 0) D_001A4BE0_00394F90.f286C = 0;
    if (D_001A4BE0_00394F90.f286C == 5 && clank_ring_choice_5_available_frontbin_us == 0) D_001A4BE0_00394F90.f286C = 0;
    if (b[0] == 0) {
        ring_closed_selection_us = p->f74;
        ring_closed_timer_us = p->f78;
        remove_hud_item(p->f64);
        p->f6C = -6;
        ring_closed_frame_us = D_U_001D9C48_00394F90;
    }
}
/* localdecomp:end func_U_00390730 */
