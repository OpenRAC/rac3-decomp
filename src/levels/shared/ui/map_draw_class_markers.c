#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_00237800.h"

/* localdecomp:start func_L01_00431810 */
typedef struct {
    u8 pad[0x464];
    u8 spent[1];
} MapCollectedFlags;

extern s32 map_marker_class_ids[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7278, 4");
extern s32 map_marker_color;
__asm__(".extern D_L01_001D728C, 4");
extern u8 map_marker_alpha;
__asm__(".extern D_L01_001D7294, 1");
extern u8 map_marker_alpha_rise_step;
__asm__(".extern D_L01_001D7298, 1");
extern u8 map_marker_alpha_fall_step;
__asm__(".extern D_L01_001D729C, 1");
extern u8 map_marker_alpha_rising;
__asm__(".extern D_L01_001D72A0, 1");
extern s32 level_current;
extern u8 *moby_array;
extern u8 *moby_array_end;
extern MapCollectedFlags checkpoint_saved_record;
extern u8 moby_kill_counts[];
extern void map_world_to_map(f32 *a, f32 *b, s32 idx, s32 m, f32 x, f32 y);
extern s32 hud_get_texture(s32, s32);
extern void DrawHudSpriteSubpixel(int idx, int x, int y, int w, int h, int a, unsigned int col);

/* Draws a pulsing marker on the map for each live moby whose class is in the list at
   `map_marker_class_ids`, inside the map rectangle. Classes 0x199F and 0x19C2 are checked for having
   been collected already. */
void map_draw_class_markers(f32 x0, f32 x1, f32 y0, f32 y1, f32 scale) {
    s32 *classes = map_marker_class_ids;
    f32 map_pos[2];
    s32 i;
    u8 *moby;
    s16 class_id;
    u16 uid;
    s32 kill_byte;
    f32 sz;
    f32 size;
    s32 sprite;

    map_marker_alpha = map_marker_alpha_rising ? map_marker_alpha + map_marker_alpha_rise_step : map_marker_alpha - map_marker_alpha_fall_step;
    if (map_marker_alpha < 0x60 || map_marker_alpha > 0xF0) {
        map_marker_alpha_rising ^= 1;
        if (map_marker_alpha > 0xF0) {
            map_marker_alpha = 0xF0;
        }
        if (map_marker_alpha < 0x30) {
            map_marker_alpha = 0x30;
        }
    }

    size = 96.0f;
    for (i = 0; classes[i] != 0 && i < 10; i++) {
        for (moby = moby_array; moby < moby_array_end; moby += 0x100) {
            if (moby == 0) continue;
            class_id = *(s16 *)(moby + 0xAA);
            if (class_id != classes[i]) continue;
            if (moby[0x20] == 0xFE) continue;
            if (moby[0x20] == 0xFD) continue;
            if (((class_id == 0x199F || class_id == 0x19C2) &&
                 !(uid = *(u16 *)(moby + 0xB2), checkpoint_saved_record.spent[(s16)uid] ||
                   (kill_byte = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)], (uid & 1) ? (kill_byte >> 4) & 7 : kill_byte & 7))) ||
                (classes[i] != 0x199F && classes[i] != 0x19C2)) {
                ((void (*)(f32 *, f32 *, f32, f32, s32, s32))map_world_to_map)(&map_pos[0], &map_pos[1], *(f32 *)(moby + 0x10), *(f32 *)(moby + 0x14), level_current, -1);
            }
            /* The collected test only skips the position update, so the marker is still drawn
               here with the leftover position. */
            sz = scale * size;
            map_pos[0] = x0 + map_pos[0] * (x1 - x0);
            map_pos[1] = y0 + map_pos[1] * (y1 - y0);
            map_pos[0] -= sz * 0.5f;
            map_pos[1] -= sz * 0.5f;
            sprite = hud_get_texture(0xEAA2, 1);
            DrawHudSpriteSubpixel(sprite, map_pos[0], map_pos[1], sz + 24.0f, sz + 24.0f, map_marker_alpha, 0x80000000);
            DrawHudSpriteSubpixel(hud_get_texture(0xEAA2, 1), map_pos[0], map_pos[1], sz, sz, map_marker_alpha, map_marker_color);
        }
    }
}
/* localdecomp:end func_L01_00431810 */

/* localdecomp:start func_L01_00431B58 */
typedef struct {
    s32 cur;
    u8 pad4[8];
    s32 count;
} MapChunkCount;

extern s32 map_icon_class_ids[] __attribute__((section(".sdata")));
extern s32 map_icon_class_frames[] __attribute__((section(".sdata")));
extern s32 map_moby_icon_color;
__asm__(".extern D_L01_001D72A8, 4");
__asm__(".extern D_L01_001D72B8, 4");
__asm__(".extern D_L01_001D7290, 4");
extern s32 level_current;
extern u8 *moby_array;
extern u8 *moby_array_end;
extern u32 popup_seen_bits[];
extern u8 item_owned[];
extern MapChunkCount level_chunk_current;
extern u8 level_chunk_planes_veldin[][16];
extern s32 point_in_front_of_plane(void *, void *, void *);
extern s32 map_area_explored(void *, s32);
extern void map_world_to_map(f32 *a, f32 *b, s32 idx, s32 m, f32 x, f32 y);
extern s32 hud_get_texture(s32, s32);
extern void DrawHudSpriteSubpixel(int idx, int x, int y, int w, int h, int a, unsigned int col);

/* Draws an icon on the current level's map for every live moby of the classes listed at
   `map_icon_class_ids`, choosing the map chunk each one is in. Some classes show only once their spot
   is explored or a flag is set, unless item 5 is owned. */
void map_draw_moby_icons(f32 x0, f32 x1, f32 y0, f32 y1, f32 scale) {
    f32 map_pos[2];
    s32 i;
    s32 j;
    s32 chunk;
    u8 *moby;
    f32 sz;
    s32 sprite;

    i = 0;
    if (map_icon_class_ids[0] != 0) do {
        if (level_current == 3 && map_icon_class_ids[i] == 11) {
            continue;
        }
        for (moby = moby_array; moby < moby_array_end; moby += 0x100) {
            if (moby == 0) continue;
            if (*(s16 *)(moby + 0xAA) != map_icon_class_ids[i]) continue;
            if (moby[0x20] == 0xFE) continue;
            if (moby[0x20] == 0xFD) continue;
            if (*(s16 *)(moby + 0xAA) == 11) {
                if (!map_area_explored(moby + 0x10, 1) && !item_owned[5]) continue;
            } else if (*(s16 *)(moby + 0xAA) == 0x1F28) {
                if (!(popup_seen_bits[0x25] & 0x200000) && !item_owned[5]) continue;
            }
            chunk = 0;
            for (j = level_chunk_current.count - 1; j >= 0; j--) {
                if (point_in_front_of_plane(moby + 0x10, level_chunk_planes_veldin[j], level_chunk_planes_veldin[j + 2])) {
                    chunk = j + 1;
                    break;
                }
            }
            map_world_to_map(&map_pos[0], &map_pos[1], level_current, chunk, *(f32 *)(moby + 0x10), *(f32 *)(moby + 0x14));
            map_pos[0] = x0 + map_pos[0] * (x1 - x0);
            map_pos[1] = y0 + map_pos[1] * (y1 - y0);
            map_pos[0] -= scale * 64.0f;
            map_pos[1] -= scale * 64.0f;
            sprite = hud_get_texture(0xE99A, map_icon_class_frames[i]);
            sz = scale * 128.0f;
            DrawHudSpriteSubpixel(sprite, map_pos[0], map_pos[1], sz + 24.0f, sz + 24.0f, 100, 0x80000000);
            DrawHudSpriteSubpixel(hud_get_texture(0xE99A, map_icon_class_frames[i]), map_pos[0], map_pos[1], sz, sz, 100, map_moby_icon_color);
        }
    } while (map_icon_class_ids[++i] != 0 && i < 10);
}
/* localdecomp:end func_L01_00431B58 */
