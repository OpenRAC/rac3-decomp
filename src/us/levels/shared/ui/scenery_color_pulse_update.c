#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00319F00 (src/levels/shared/L01_00314158.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_00319AA8;
extern void draw_callback_add(void (*)(u8 *), u8 *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_00319AA8;
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_00319AA8;
extern s32 level_current_us;
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_00319AA8;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_00319AA8 */
#include "vu0.h"
extern s32 level_current_us;
extern s32 game_mode_current_us;
__asm__(".extern D_L01_001D6694, 4");
extern f32 frame_load_veldin_us;
__asm__(".extern D_L01_001DFBD0, 4");
extern f32 frame_load_ratio_l01_us;
extern s32 tie_group_count_us;
extern s16 **D_L01_001D6764_001D6764;
__asm__(".extern D_L01_001D6764_001D6764, 4");
extern s16 **tie_groups_us;
typedef struct { u8 bytes[0x20]; } PulseTieBounds;
typedef struct { u8 bytes[0x30]; vu0_v4 position; } PulseTieInstance;
extern PulseTieBounds *tie_bounds_us;
extern PulseTieInstance *tie_instances_us;
__asm__(".extern D_L01_001E0F5C, 4");
extern vu0_v4 D_L01_001E2A40_00319AA8;
extern void scenery_glows_draw(u8 *self);

void scenery_color_pulse_update_us(u8 *obj) {
    extern s32 level_chunk_is_current_at(void *);
    extern void func_003BD360(u8 *);
    extern f32 func_00389410(f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388978(f32);
    extern s32 func_003894A0(s32, s32, f32);
    extern void draw_callback_add(void (*)(u8 *), u8 *);
    extern s32 func_0037E0F0(void *, s32, s32);
    extern void tie_set_colour(void *, s32, s32, s32);
    extern void func_00388830(f32 *, f32 *, f32);
    extern f32 func_00388730(f32 *, f32 *);
    u8 *p = *(u8 **)(obj + 0x68);
    vu0_v4 direction;

    if (level_current_us == 7 && !level_chunk_is_current_at(obj + 0x10)) return;
    if (*(s32 *)(p + 0x80)) return;
    if (*(s32 *)(p + 0x84) && game_mode_current_us) return;
    if (obj[0x20] && (frame_load_veldin_us > 0.98f || frame_load_ratio_l01_us > 0.98f)) return;
    switch (obj[0x20]) {
    case 0:
        if (*(s32 *)p >= tie_group_count_us || !D_L01_001D6764_001D6764[*(s32 *)p] || *(s32 *)p == -1) {
            func_003BD360(obj);
            return;
        }
        *(f32 *)(p + 8) = func_00389410(*(f32 *)(p + 8) * 0.017453292f);
        *(f32 *)(p + 4) = *(f32 *)(p + 4) * 0.017453292f * 0.0166666675f;
        *(s32 *)(p + 0x14) = (p[0x22] << 16) | (p[0x21] << 8) | p[0x20];
        *(s32 *)(p + 0x18) = (p[0x25] << 16) | (p[0x24] << 8) | p[0x23];
        if (*(s32 *)(p + 0x68)) obj[0x30] = p[0x68];
        else obj[0x30] = 255;
        if (*(s32 *)(p + 0x1C)) {
            if (*(f32 *)(p + 0x7C) == 0.0f) obj[0x20] = 1;
            else obj[0x20] = 2;
            return;
        }
        *(s32 *)(p + 0x30) = (p[0x29] << 24) | (p[0x28] << 16) | (p[0x27] << 8) | p[0x26];
        *(s32 *)(p + 0x34) = (p[0x2D] << 24) | (p[0x2C] << 16) | (p[0x2B] << 8) | p[0x2A];
        if (*(f32 *)(p + 0x40) == 0.0f && *(f32 *)(p + 0x44) == 0.0f && *(f32 *)(p + 0x48) == 0.0f) {
            *(s32 *)(p + 0x6C) = 1;
        }
        draw_callback_add(scenery_glows_draw, obj);
        obj[0x20] = 3;
        return;
    case 1: {
        s16 *item;
        s32 old, red, green, blue;
        PulseTieBounds *target;
        f32 phase;
        if (*(s32 *)(p + 0x64) != -1 && !func_0037E0F0(&D_L01_001E2A40_00319AA8, *(s32 *)(p + 0x64), 0)) break;
        phase = func_00389380(*(f32 *)(p + 0xC), *(f32 *)(p + 4));
        *(f32 *)(p + 0xC) = phase;
        old = *(s32 *)(p + 0x10);
        if (*(f32 *)(p + 8) != 0.0f) {
            s32 selected = *(s32 *)(p + 0x14);
            if (phase > *(f32 *)(p + 8)) selected = *(s32 *)(p + 0x18);
            *(s32 *)(p + 0x10) = func_003894A0(old, selected, 0.100000001f);
        } else {
            *(s32 *)(p + 0x10) = func_003894A0(*(s32 *)(p + 0x14), *(s32 *)(p + 0x18), func_00388978(phase) * 0.5f + 0.5f);
        }
        if (*(s32 *)(p + 0x10) != old) {
            red = *(s32 *)(p + 0x10) & 255;
            green = (*(s32 *)(p + 0x10) >> 8) & 255;
            blue = (*(s32 *)(p + 0x10) >> 16) & 255;
            for (item = tie_groups_us[*(s32 *)p]; item; item++) {
                if (item[-1] < 0 && item != tie_groups_us[*(s32 *)p]) break;
                target = &tie_bounds_us[*item & 0x7FFF];
                if (!target) break;
                tie_set_colour(target, red, green, blue);
            }
        }
        return;
    }
    case 2: {
        s16 *item;
        PulseTieBounds *target;
        PulseTieInstance *source;
        u16 index;
        f32 angle, blend;
        if (*(s32 *)(p + 0x64) != -1 && !func_0037E0F0(&D_L01_001E2A40_00319AA8, *(s32 *)(p + 0x64), 0)) break;
        *(vu0_q *)&direction = *(vu0_q *)(p + 0x70);
        func_00388830(&direction.x, &direction.x, 1.0f / direction.w);
        angle = func_00389380(*(f32 *)(p + 0xC), *(f32 *)(p + 4));
        {
            s32 group = *(s32 *)p;
            s16 **groups = tie_groups_us;
            *(f32 *)(p + 0xC) = angle;
            item = groups[group];
        }
        for (;;) {
            goto test_item;
        next_item:
            index = *item;
            source = &tie_instances_us[index & 0x7FFF];
            if (!source) return;
            angle = func_00389410(*(f32 *)(p + 0xC) - func_00388730(&source->position.x, &direction.x) * 6.2831855f);
            if (*(f32 *)(p + 8) != 0.0f) {
                blend = angle - *(f32 *)(p + 8) + 1.0f;
                if (angle > 2.1415927f) blend = 3.1415927f - angle;
                if (blend > 1.0f) blend = 1.0f;
                else if (blend < 0.0f) blend = 0.0f;
                *(s32 *)(p + 0x10) = func_003894A0(*(s32 *)(p + 0x18), *(s32 *)(p + 0x14), blend);
            } else {
                *(s32 *)(p + 0x10) = func_003894A0(*(s32 *)(p + 0x14), *(s32 *)(p + 0x18), func_00388978(angle) * 0.5f + 0.5f);
            }
            tie_set_colour(target, p[0x10], p[0x11], p[0x12]);
            item++;
        test_item:
            if (!item) return;
            if (item[-1] < 0 && item != tie_groups_us[*(s32 *)p]) return;
            index = *item;
            target = &tie_bounds_us[index & 0x7FFF];
            if (!target) return;
            goto next_item;
        }
    }
    case 3:
        if (*(s32 *)(p + 0x64) != -1 && !func_0037E0F0(&D_L01_001E2A40_00319AA8, *(s32 *)(p + 0x64), 0)) break;
        draw_callback_add(scenery_glows_draw, obj);
        return;
    }
}
/* localdecomp:end func_L01_00319AA8 */
