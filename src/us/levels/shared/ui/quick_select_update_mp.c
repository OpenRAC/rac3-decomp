#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00675908 (src/levels/shared/L39_00675908.c) */
typedef struct MpQuickSelectItem {
    u8 pad0[0x48];
    s16 h48;
    s16 h4A;
    u8 pad4C[0xC];
    s32 w58;
    s32 w5C;
    u8 pad60[0x10];
    s32 w70;
    s32 w74;
    s32 w78;
    u8 pad7C[0x14];
} MpQuickSelectItem;
extern MpQuickSelectItem mp_hud_item_table_us[];
extern u8 quick_select_second_page_timers_mp_us[8];
extern u8 *hero_local_get(s32);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern void mp_quick_select_fill(u8 *);

/* localdecomp:start func_L39_00672F70 */
#include "vu0.h"

typedef struct MpQuickSelectPad {
    u8 pad0[0x148];
    f32 f148;
    f32 f14C;
    u8 pad150[0x70];
    u32 w1C0;
    u32 w1C4;
    u8 pad1C8[4];
    s32 w1CC;
    u8 pad1D0[8];
    s32 w1D8;
} MpQuickSelectPad;

typedef struct MpQuickSelectHero {
    u8 pad0[0x19E6];
    u8 b19E6;
    u8 pad19E7[0x2A];
    u8 b1A11;
    u8 pad1A12[0xA92];
    u8 b24A4;
    u8 pad24A5[0x8F];
    MpQuickSelectPad *q2534;
    u8 pad2538[0xC];
    s32 w2544;
} MpQuickSelectHero;

typedef struct MpQuickSelectRing {
    u8 pad0[0x64];
    s32 w64;
    u8 pad68[4];
    s32 w6C;
    u8 b70;
    u8 b71;
    u8 pad72[2];
    s32 w74;
    union {
        s32 w;
        s8 b[4];
    } u78;
    s32 w7C;
    u8 pad80[0x10];
} MpQuickSelectRing;

typedef struct MpQuickSelectSlot {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wC;
    s32 w10;
    s32 w14;
    s32 w18;
} MpQuickSelectSlot;

extern MpQuickSelectSlot mp_request_slots_us[];
extern u8 hero_value_decode_table_us[];
extern s32 quick_select_slot_count_mp_us;
extern MpQuickSelectSlot **mp_quick_select_slot_pages_us[] __attribute__((section(".sdata")));
extern MpQuickSelectSlot quick_select_center_slot_mp_us __attribute__((section(".sdata")));
extern s32 camera_requested_mode_us[] __attribute__((section(".sdata")));
extern s32 D_L39_0024D0D8_00672F70[] __attribute__((section(".sdata")));
extern s32 D_L39_0024D0C8_00672F70[] __attribute__((section(".sdata")));
extern s32 quick_select_closed_frame_mp_us[] __attribute__((section(".sdata")));
extern u32 mp_menu_frame_count_us;
extern u8 quick_select_second_page_timers_mp_us[8];
extern s32 D_L39_00246680_00672F70[2];
extern f32 D_L39_002466A8_00672F70;
typedef struct MpQuickSelectMenus {
    u8 pad0[0x18A0];
    u8 arr[4][0xB50];
} MpQuickSelectMenus;
typedef struct MpQuickSelectGui {
    u8 pad0[0x1FCA8];
    MpQuickSelectMenus rooms;
} MpQuickSelectGui;
extern MpQuickSelectGui *mp_hud_gui_us;
__asm__(".extern D_L39_00246690, 8");
__asm__(".extern D_L39_00246680_00672F70, 8");
__asm__(".extern D_L39_002466A8_00672F70, 4");
__asm__(".extern D_L39_00242BD0, 4");

extern s32 hero_pad_button_for_mp_us(s32, s32);
extern void quick_select_hold_start_mp(s32);
extern s32 quick_select_hold_done_mp(s32);
extern void quick_select_hold_reset_mp(s32);
extern void quick_select_cancel_clear_mp(s32);
extern s32 fast_subtract_rotations_cf(void *);
extern void quick_select_close_mp(u8 *, s32);
extern s32 func_003883C8(void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_00389468(f32, f32);
extern f32 func_00389410(f32);
extern void level_sound_play_mp(s32, s32, s32);
extern s32 func_0038EC80(s32);
extern void hero_weapon_request_mp(void *, s32);

/* reads a byte value stored scrambled through the `hero_value_decode_table_us` tables */
static __inline__ u32 decode_00675908(u8 *kp) {
    u8 buf[8];
    u8 b;
    s32 b1;
    s32 k;
    u8 *d;
    u32 base;

    if (*kp == 0) {
        return 0;
    }
    b = *kp;
    b1 = b + 1;
    d = buf;
    base = ((u32)kp - b) & 7;
    for (k = 0; k < 40; k += 5) {
        *d++ = hero_value_decode_table_us[b1 + ((base + k) & 7) * 255];
    }
    ((u32 *)buf)[0] ^= (u32)kp;
    ((u32 *)buf)[1] ^= ((u32 *)buf)[0];
    return ((u32 *)buf)[1];
}

void quick_select_update_mp_us(MpQuickSelectRing *p) {
    s32 i = (MpQuickSelectItem *)p - mp_hud_item_table_us - 8;
    MpQuickSelectHero *s = (MpQuickSelectHero *)hero_local_get(i);
    MpQuickSelectPad *q;
    s32 flag = 0;
    s32 g;
    s32 h;
    s32 cur;
    f32 ang;
    f32 len;
    f32 x;
    f32 y;
    u8 *t;

    if (mp_request_slots_us[s->w2544].w0 != 0 || (decode_00675908(&s->b19E6) ^ 0x14) == 0) {
        flag = 1;
    }
    t = &p->b70;
    g = 1;
    quick_select_hold_start_mp(i);
    if (quick_select_hold_done_mp(i) == 0 || flag) g = 0;
    if (!flag && (s->q2534->w1C0 & (hero_pad_button_for_mp_us(8, s->w2544) | 2))) {
        if (quick_select_second_page_timers_mp_us[i] == 0) {
            quick_select_second_page_timers_mp_us[i] = 5;
            mp_quick_select_fill((u8 *)s);
        }
    } else if (!flag && (s->q2534->w1C0 & 0x10)) {
        if (fast_subtract_rotations_cf(&quick_select_second_page_timers_mp_us[i])) {
            mp_quick_select_fill((u8 *)s);
        }
    }
    if (g && mp_hud_gui_us != 0) {
        MpQuickSelectMenus *rooms = &mp_hud_gui_us->rooms;
        quick_select_close_mp(rooms->arr[i], 2);
    }
    p->w7C = 0xB4;
    p->w6C = 0x18;
    if (!flag && func_003883C8(&s->b24A4) != 0 && g) {
        s->q2534->w1CC = 2;
    }
    q = s->q2534;
    x = q->f148;
    y = q->f14C;
    len = sqrt_asm(x * x + y * y);
    if (len != 0.0f) {
        x /= len;
        y /= len;
    }
    ang = func_00388A28(x, y);
    if ((p->u78.w >> 24) == 0) {
        if ((s->q2534->w1C4 & 0xF000) || len < 0.5f || --p->u78.w == -1) {
            p->w74 = -1;
            p->u78.w = 0x10000FF;
        }
    }
    h = 0;
    cur = p->w74;
    if (p->u78.b[3] == 1 && (s->q2534->w1C0 & 0x10) && g) {
        q = s->q2534;
        if (len > 0.9f) {
            f32 pi = 3.1415927f;
            f32 n = (f32)quick_select_slot_count_mp_us;
            f32 a22 = ang + pi + pi + 1.5707964f + pi / n;
            f32 a20 = (f32)cur * 6.2831855f / n - pi;
            f32 a21 = a22 * (n / 6.2831855f);
            if (cur == -1 || func_00389468(a20, func_003893C8(ang, 1.5707964f)) > 0.5890486f) {
                s32 n2 = (s32)a21;
                s32 r = n2 % quick_select_slot_count_mp_us;
                if ((r ^ 1) & 1) {
                    f32 fr = a21 - (f32)n2;
                    if (fr > 0.8f) r++;
                    else if (fr < 0.2f) r--;
                    r = (r + quick_select_slot_count_mp_us) % quick_select_slot_count_mp_us;
                }
                h = -1;
                p->w74 = r;
                D_L39_002466A8_00672F70 = func_00389410(a22 - ((f32)r * 0.7853982f + 0.3926991f));
                if (D_L39_002466A8_00672F70 > 0.0f) h = 1;
            }
        } else {
            if (q->w1D8 == 0 && (q->w1C4 & 0xF000)) {
                s32 c2 = cur;
                if (q->w1C4 & 0x1000) {
                    c2 = (c2 == -1) ? quick_select_center_slot_mp_us.w10 : mp_quick_select_slot_pages_us[i][D_L39_00246680_00672F70[i]][c2].w10;
                }
                if (s->q2534->w1C4 & 0x4000) {
                    c2 = (c2 == -1) ? quick_select_center_slot_mp_us.w14 : mp_quick_select_slot_pages_us[i][D_L39_00246680_00672F70[i]][c2].w14;
                }
                if (s->q2534->w1C4 & 0x8000) {
                    c2 = (c2 == -1) ? quick_select_center_slot_mp_us.w8 : mp_quick_select_slot_pages_us[i][D_L39_00246680_00672F70[i]][c2].w8;
                }
                if (s->q2534->w1C4 & 0x2000) {
                    c2 = (c2 == -1) ? quick_select_center_slot_mp_us.wC : mp_quick_select_slot_pages_us[i][D_L39_00246680_00672F70[i]][c2].wC;
                }
                p->w74 = c2;
            }
        }
        if (mp_quick_select_slot_pages_us[i][D_L39_00246680_00672F70[i]][p->w74].w0 == 0) {
            if (h != 0) {
                s32 nx = (p->w74 + h) % quick_select_slot_count_mp_us;
                if (mp_quick_select_slot_pages_us[i][D_L39_00246680_00672F70[i]][nx].w0 != 0) p->w74 = nx;
            }
        }
    }
    if (p->w74 != cur) {
        t[1] = 0;
        level_sound_play_mp(3, 0, 0);
    } else {
        if (t[1] < 8) t[1]++;
    }
    if ((s->q2534->w1C0 & 0x10) == 0 && !flag) {
        if (t[0] == 0 || --t[0] == 0) {
            if (p->w74 >= 0) {
                s32 e = mp_quick_select_slot_pages_us[i][D_L39_00246680_00672F70[i]][p->w74].w18;
                if (e != 0) {
                    switch (e) {
                    case -1:
                        s->b1A11 = 2;
                        break;
                    case -2:
                        camera_requested_mode_us[s->w2544] = 2;
                        break;
                    case -3:
                        camera_requested_mode_us[s->w2544] = 1;
                        break;
                    case -4:
                        camera_requested_mode_us[s->w2544] = 0;
                        break;
                    default:
                        hero_weapon_request_mp(s, e);
                        break;
                    }
                }
            }
        }
        quick_select_hold_reset_mp(i);
        quick_select_cancel_clear_mp(i);
    } else {
        if (t[0] < 8) t[0]++;
    }
    if (t[0] == 0 || flag) {
        D_L39_0024D0D8_00672F70[i] = p->w74;
        D_L39_0024D0C8_00672F70[i] = p->u78.w;
        func_0038EC80(p->w64);
        p->w6C = -6;
        quick_select_closed_frame_mp_us[i] = mp_menu_frame_count_us;
    }
}
/* localdecomp:end func_L39_00672F70 */
