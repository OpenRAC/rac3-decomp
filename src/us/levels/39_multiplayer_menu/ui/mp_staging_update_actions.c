#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006C2C40 (src/levels/39_multiplayer_menu/L39_006C20B0.c) */
/* localdecomp:start func_L39_006C0128 */
__asm__(".extern D_L39_002417C0, 16");
extern u8 *mp_match_settings_ptr_us;
typedef struct {
    char pad0[0xE0];
    s16 hE0[8];
    s16 hF0[1];
} StagingClientsData;
extern StagingClientsData *D_001D5F30_sda_006C0128;
extern s32 mp_footer_centre_element_us __attribute__((section(".data")));

typedef struct {
    char pad0[0x128];
    s32 w128;
    char pad12C[4];
    s32 w130;
    char pad134[0x34];
    u8 b168;
} StagingClockData;
extern StagingClockData mp_network_state_us __attribute__((section(".data")));

typedef struct StagingWidget9 StagingWidget9;
typedef struct {
    void (*fn[32])(StagingWidget9 *, ...);
} StagingWidgetMethods8;
struct StagingWidget9 {
    char pad[0x60];
    StagingWidgetMethods8 *vt;
};

extern s32 func_00120048(u8 *, u8 *, ...);
extern s32 func_0037DF98(s32);
extern f32 func_00388978(f32);
extern s32 func_003894A0(f32, u32, s32);
s32 gui_element_set_colour(s32, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_footer_centre_set(void *, s32, u32, f32, f32);
extern s32 mp_staging_local_row_us(void *, s32);
extern s32 mp_staging_row_to_slot(void *, s32);


/* Updates a menu screen's widgets: shows a text with a remaining-count number and enables or
 * disables buttons depending on global state, picks the title string, and pulses a highlight colour
 * with colour_lerp. */
void mp_staging_update_actions_us(u8 *obj) {
    u8 buf[64];
    s32 idx;
    s32 r;
    s32 flag;

    if (mp_match_settings_ptr_us != 0 && *(s16 *)(mp_match_settings_ptr_us + 0xF0) >= 7) {
        s32 n;
        StagingWidget9 *o;
        o = *(StagingWidget9 **)(obj + 0x124);
        o->vt->fn[7](o, 0, 0);
        o = *(StagingWidget9 **)(obj + 0x11C);
        o->vt->fn[7](o, 2, 0);
        o = *(StagingWidget9 **)(obj + 0x11C);
        o->vt->fn[19](o, 0x40, 0);
        n = (*(s32 *)(mp_match_settings_ptr_us + 0x174) - mp_network_state_us.w128) / 1000 + 1;
        func_00120048(buf, (u8 *)func_0037DF98(0x1876), n);
        o = *(StagingWidget9 **)(obj + 0x120);
        o->vt->fn[7](o, 1, 0);
        o = *(StagingWidget9 **)(obj + 0x120);
        o->vt->fn[16](o, 1);
        o = *(StagingWidget9 **)(obj + 0x120);
        o->vt->fn[19](o, 0x40, 1);
        o = *(StagingWidget9 **)(obj + 0x120);
        o->vt->fn[9](o, buf);
    } else if (mp_network_state_us.b168 != 0) {
        StagingWidget9 *o;
        if (obj[0x2A8] != 0) {
            o = *(StagingWidget9 **)(obj + 0x120);
            o->vt->fn[8](o, 3, 0);
            o = *(StagingWidget9 **)(obj + 0x120);
            o->vt->fn[19](o, 0x40, 1);
        } else {
            o = *(StagingWidget9 **)(obj + 0x120);
            o->vt->fn[8](o, 2, 0);
            o = *(StagingWidget9 **)(obj + 0x120);
            o->vt->fn[19](o, 0x40, 0);
        }
        o = *(StagingWidget9 **)(obj + 0x124);
        o->vt->fn[7](o, 0, 0);
    } else {
        StagingWidget9 *o;
        o = *(StagingWidget9 **)(obj + 0x124);
        o->vt->fn[7](o, 3, 0);
        o = *(StagingWidget9 **)(obj + 0x124);
        o->vt->fn[19](o, 0x40, 1);
        o = *(StagingWidget9 **)(obj + 0x120);
        o->vt->fn[7](o, 0, 0);
    }

    if (mp_network_state_us.w130 < *(s32 *)(obj + 0x2F8)) {
        StagingWidget9 *o;
        o = *(StagingWidget9 **)(obj + 0x11C);
        o->vt->fn[8](o, 3, 0);
        o = *(StagingWidget9 **)(obj + 0x11C);
        o->vt->fn[19](o, 0x40, 1);
    } else {
        StagingWidget9 *o;
        o = *(StagingWidget9 **)(obj + 0x11C);
        o->vt->fn[8](o, 2, 0);
        o = *(StagingWidget9 **)(obj + 0x11C);
        o->vt->fn[19](o, 0x40, 0);
    }

    idx = *(s32 *)(obj + 0x290) - 0xF;
    if ((u32)idx < 0x28) {
        StagingClientsData *g;
        if (mp_network_state_us.b168 != 0 && (g = D_001D5F30_sda_006C0128) != 0 && g->hE0[idx] == -1) {
            mp_menu_set_footer_left(obj, func_0037DF98(0x1669));
        } else {
            mp_menu_set_footer_left(obj, func_0037DF98(0x1254));
        }
    } else {
        mp_menu_set_footer_left(obj, func_0037DF98(0x124));
    }

    flag = 0;
    r = mp_staging_local_row_us(obj, 0);
    if (r >= 0) {
        StagingClientsData *g;
        s32 t;
        r = mp_staging_row_to_slot(obj, r);
        g = (StagingClientsData *)mp_match_settings_ptr_us;
        t = 0;
        if (g != 0 && r >= 0) {
            t = g->hF0[r] == 6;
        }
        flag = t;
    }

    mp_menu_footer_centre_set(obj, flag ? func_0037DF98(0x16D9) : func_0037DF98(0x1102), 0x706EC8FF, 1.0f, 1.0f);

    if (*(s32 *)(obj + 0x2BC) > 0xF0 && !flag) {
        f32 f = func_00388978((f32)((*(s32 *)(obj + 0x2BC) - 0xF0) % 45) / 45.0f * 6.2831855f - 3.1415927f);
        s32 c = func_003894A0(f * 0.5f + 0.5f, 0x706EC8FF, -1);
        gui_element_set_colour(mp_footer_centre_element_us, c);
    } else if (*(s32 *)(obj + 0x2BC) == 0) {
        gui_element_set_colour(mp_footer_centre_element_us, 0x706EC8FF);
    }
}
/* localdecomp:end func_L39_006C0128 */
