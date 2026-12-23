#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0057C4D8 */
typedef struct { u8 p0[0x20]; u8 b20; } ReticleMarkerOwnerMp;
typedef struct { u8 p0[0x10]; f32 size; u8 p14[0xC]; ReticleMarkerOwnerMp *f20; u8 in_world; u8 view; u8 p26[0xA]; f32 screen_x, screen_y; u8 p38[8]; } ReticleMarkerMp;
typedef struct { ReticleMarkerMp e[14]; s32 count; } ReticleMarkerQueueMp;
extern ReticleMarkerQueueMp reticle_marker_queue;
extern s32 mp_last_local_player_index;
extern s32 screen_width_l39, screen_height_l39, screen_left_fixed, screen_top_fixed;
extern void world_to_screen(f32 *, void *);
extern void reticle_marker_draw(void *, f32, f32);
/* Draws the screen markers queued for one view. A marker is placed either by projecting its
   world position or by screen fractions. With `mp_last_local_player_index` set (probably split screen) markers
   are drawn at three quarters size and the queue is kept. */
void reticle_markers_draw_mp(s32 view) {
    f32 screen_pos[2];
    s32 i;
    ReticleMarkerMp *marker;
    if (reticle_marker_queue.count == 0) return;
    for (i = 0; i < reticle_marker_queue.count; i++) {
        marker = &reticle_marker_queue.e[i];
        if (marker->view != view || marker->f20 == 0 || marker->f20->b20 == 0xFE || marker->f20->b20 == 0xFD) continue;
        if (marker->in_world != 0) {
            world_to_screen(screen_pos, marker);
            screen_pos[0] = (screen_pos[0] - (f32)screen_left_fixed) * 0.0625f;
            screen_pos[1] = (screen_pos[1] - (f32)screen_top_fixed) * 0.0625f;
        } else {
            screen_pos[0] = (f32)screen_width_l39 * marker->screen_x;
            screen_pos[1] = (f32)screen_height_l39 * marker->screen_y;
        }
        if (mp_last_local_player_index != 0) marker->size *= 0.75f;
        reticle_marker_draw(marker, screen_pos[0], screen_pos[1]);
    }
    if (mp_last_local_player_index == 0) reticle_marker_queue.count = 0;
}
/* localdecomp:end func_L39_0057C4D8 */
