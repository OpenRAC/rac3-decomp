#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003D4C08 (src/levels/shared/L01_003D0D48.c) */
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
extern u8 *func_003BCFB0(s32, s32);

/* localdecomp:start func_L01_003D31A8 */
typedef struct {
    u8 pad0[0x20];
    u32 color0, color1, color2, color3;
    u8 pad30[0xC0 - 0x30];
    s32 time0, time1;
    u8 *second;
    u8 padCC[4];
    u8 *first;
    u8 padD4[0xE0 - 0xD4];
} ArcRecord;
typedef struct { u8 pad[0x1C]; f32 width, height; } ArcStyle;
typedef struct {
    ArcRecord pairs[3];
    ArcStyle *style;
    s32 count;
} ArcEffectVars;
typedef struct { u8 pad0[0x20]; u8 state; u8 pad21[0x30-0x21]; u8 opacity; u8 pad31; u16 group; u16 flags; u8 pad36[0x68-0x36]; ArcEffectVars *data; u8 pad6C[0x98-0x6C]; s32 update; } ArcEffectMoby;
__asm__(".extern D_L01_001DF400, 4");
__asm__(".extern D_L01_001DF3F8, 4");
__asm__(".extern D_L01_001DF3FC, 4");
extern ArcStyle arc_style_us __attribute__((section(".sdata")));
extern u32 arc_core_color_us;
extern u32 arc_edge_color_us;
u8 *arc_effect_spawn(s32 count, u8 **objects, s32 mode, s32 maximum, s32 ticks, f32 scale) {
    extern u8 *func_003BCFB0(s32, s32);
    extern void moby_sounds_stop(u8 *, s32);
    ArcEffectMoby *m;
    s32 pair = 0;
    s32 limit;
    ArcEffectVars *data;
    s32 index;
    s32 accepted;
    ArcRecord *entry;
    u8 *object;
    m = (ArcEffectMoby *)func_003BCFB0(0x1BE6, 0x2B0);
    if (m != 0) {
        data = m->data;
        m->group = 255;
        m->opacity = 255;
        m->state = 0;
        data->style = &arc_style_us;
        data->style->height = scale * 0.02f;
        data->style->width = scale * 0.05f;
        limit = maximum < 4 ? maximum : 3;
        data->count = limit;
        index = 0;
        accepted = 0;
        while (accepted < count && pair < data->count) {
            object = objects[index];
            if (object == 0 || object[0x20] == 0xFE || object[0x20] == 0xFD || (*(u16 *)(object + 0x34) & 2)) goto next;
            entry = &data->pairs[pair];
            if (entry->first == 0) {
                entry->first = object;
                switch (mode) {
                case 1: arc_core_color_us = 0xFF0086FF; arc_edge_color_us = 0x200057FF; break;
                case 4: arc_core_color_us = 0xFFEB86C9; arc_edge_color_us = 0x20BA008D; break;
                case 5: arc_core_color_us = 0xFFBEDB6B; arc_edge_color_us = 0x200057FF; break;
                case 2: arc_core_color_us = 0xFFD1C0FF; arc_edge_color_us = 0x204500FF; break;
                case 3:
                default: arc_core_color_us = 0xFFE6925B; arc_edge_color_us = 0x20A40032; break;
                }
                {
                    ArcRecord *color = &data->pairs[pair];
                    color->color0 = arc_core_color_us;
                    color->color2 = arc_edge_color_us;
                    color->color1 = arc_core_color_us;
                    color->color3 = arc_edge_color_us;
                }
            } else {
                entry->second = object;
                entry->time1 = ticks;
                entry->time0 = ticks;
                pair++;
            }
            accepted++;
next:
            index++;
        }
        m->update = 0;
        m->flags = (m->flags | 0x41) & 0xEFFF;
        moby_sounds_stop((u8 *)m, 1);
    }
    return (u8 *)m;
}
/* localdecomp:end func_L01_003D31A8 */
