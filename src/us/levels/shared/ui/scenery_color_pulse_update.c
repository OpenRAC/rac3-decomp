#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_00319AA8;
extern void draw_callback_add(void (*)(u8 *), struct Moby *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 level_current_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_moby.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L01_00319AA8 */
#include "vu0.h"
extern s32 game_mode_current_us;
__asm__(".extern D_L01_001D6694, 4");
extern f32 frame_load_veldin_us;
__asm__(".extern D_L01_001DFBD0, 4");
extern f32 frame_load_ratio_l01_us;
extern s32 tie_group_count_us;
extern s16 **D_L01_001D6764_001D6764;
__asm__(".extern D_L01_001D6764_001D6764, 4");
extern s16 **tie_groups_us;
extern PulseTieBounds *tie_bounds_us;
extern struct TieInstances *tie_instances_us;
__asm__(".extern D_L01_001E0F5C, 4");
extern void scenery_glows_draw(u8 *self);

/* Update of a scenery color controller for the instance group in pvars[0]: mode 1 pulses all
   instances between two colors, mode 2 runs that pulse as a wave along a direction, mode 3 only
   draws glows at them. Can be limited to when the camera is inside a cuboid. */
void scenery_color_pulse_update_us(struct Moby *obj) {
    extern s32 level_chunk_is_current_at(void *);
    extern void moby_remove_us(struct Moby *);
    extern f32 angle_wrap_us(f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_sin_us(f32);
    extern s32 colour_lerp_us(s32, s32, f32);
    extern void draw_callback_add(void (*)(u8 *), struct Moby *);
    extern s32 point_in_cuboid_us(void *, s32, s32);
    extern void tie_set_colour(void *, s32, s32, s32);
    extern void vec_set_length_us(f32 *, f32 *, f32);
    extern f32 vec3_dot_us(f32 *, f32 *);
    struct SceneryColorPulseVars *p = obj->pvar;
    vu0_v4 direction;

    if (level_current_us == 7 && !level_chunk_is_current_at(&obj->position)) return;
    if (p->unk_80) return;
    if (p->unk_84 && game_mode_current_us) return;
    if (obj->state && (frame_load_veldin_us > 0.98f || frame_load_ratio_l01_us > 0.98f)) return;
    switch (obj->state) {
    case 0:
        if (p->group_0 >= tie_group_count_us || !D_L01_001D6764_001D6764[p->group_0] || p->group_0 == -1) {
            moby_remove_us(obj);
            return;
        }
        p->angle2 = angle_wrap_us(p->angle2 * DEG_TO_RAD(1.0f));
        p->angle = p->angle * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        p->selected_14 = (p->blue << 16) | (p->green << 8) | p->red;
        p->selected_18 = (p->blue2 << 16) | (p->green2 << 8) | p->red2;
        if (p->update_dist) obj->update_dist = *(u8 *)&p->update_dist;
        else obj->update_dist = 255;
        if (p->unk_1C) {
            if (p->direction.w == 0.0f) obj->state = 1;
            else obj->state = 2;
            return;
        }
        p->unk_30 = (p->unk_29 << 24) | (p->unk_28 << 16) | (p->unk_27 << 8) | p->unk_26;
        p->unk_34 = (p->unk_2D << 24) | (p->unk_2C << 16) | (p->unk_2B << 8) | p->unk_2A;
        if (p->unk_40 == 0.0f && p->unk_44 == 0.0f && p->unk_48 == 0.0f) {
            p->unk_6C = 1;
        }
        draw_callback_add(scenery_glows_draw, obj);
        obj->state = 3;
        return;
    case 1: {
        s16 *item;
        s32 old, red, green, blue;
        PulseTieBounds *target;
        f32 phase;
        if ((s32)(void *)(void *)p->cuboid_index != -1 && !point_in_cuboid_us(&D_L01_001E2A40_00319AA8, (s32)(void *)(void *)p->cuboid_index, 0)) break;
        phase = angle_add_us(p->phase, p->angle);
        p->phase = phase;
        old = p->color;
        if (p->angle2 != 0.0f) {
            s32 selected = p->selected_14;
            if (phase > p->angle2) selected = p->selected_18;
            p->color = colour_lerp_us(old, selected, 0.100000001f);
        } else {
            p->color = colour_lerp_us(p->selected_14, p->selected_18, fast_sin_us(phase) * 0.5f + 0.5f);
        }
        if (p->color != old) {
            red = p->color & 255;
            green = (p->color >> 8) & 255;
            blue = (p->color >> 16) & 255;
            for (item = tie_groups_us[p->group_0]; item; item++) {
                if (item[-1] < 0 && item != tie_groups_us[p->group_0]) break;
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
        struct TieInstances *source;
        u16 index;
        f32 angle, blend;
        if ((s32)(void *)(void *)p->cuboid_index != -1 && !point_in_cuboid_us(&D_L01_001E2A40_00319AA8, (s32)(void *)(void *)p->cuboid_index, 0)) break;
        direction = p->direction;
        vec_set_length_us(&direction.x, &direction.x, 1.0f / direction.w);
        angle = angle_add_us(p->phase, p->angle);
        {
            s32 group = p->group_0;
            s16 **groups = tie_groups_us;
            p->phase = angle;
            item = groups[group];
        }
        for (;;) {
            goto test_item;
        next_item:
            index = *item;
            source = &tie_instances_us[index & 0x7FFF];
            if (!source) return;
            angle = angle_wrap_us(p->phase - vec3_dot_us(&source->x, &direction.x) * 6.2831855f);
            if (p->angle2 != 0.0f) {
                blend = angle - p->angle2 + 1.0f;
                if (angle > 2.1415927f) blend = 3.1415927f - angle;
                if (blend > 1.0f) blend = 1.0f;
                else if (blend < 0.0f) blend = 0.0f;
                p->color = colour_lerp_us(p->selected_18, p->selected_14, blend);
            } else {
                p->color = colour_lerp_us(p->selected_14, p->selected_18, fast_sin_us(angle) * 0.5f + 0.5f);
            }
            tie_set_colour(target, (u8)p->color, ((u8 *)(struct SceneryColorPulseVars *)p)[0x11], ((u8 *)(struct SceneryColorPulseVars *)p)[0x12]);
            item++;
        test_item:
            if (!item) return;
            if (item[-1] < 0 && item != tie_groups_us[p->group_0]) return;
            index = *item;
            target = &tie_bounds_us[index & 0x7FFF];
            if (!target) return;
            goto next_item;
        }
    }
    case 3:
        if ((s32)(void *)(void *)p->cuboid_index != -1 && !point_in_cuboid_us(&D_L01_001E2A40_00319AA8, (s32)(void *)(void *)p->cuboid_index, 0)) break;
        draw_callback_add(scenery_glows_draw, obj);
        return;
    }
}
/* localdecomp:end func_L01_00319AA8 */
