#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"

/* localdecomp:start func_L01_003F6F10 */
extern s32 reticle_marker_count[];

/* Empties the queue of screen markers. */
void reticle_markers_clear(void) {
    reticle_marker_count[0] = 0;
}
/* localdecomp:end func_L01_003F6F10 */

/* localdecomp:start func_L01_003F6F20 */
typedef int u128_3F6F20 __attribute__((mode(TI)));

typedef struct {
    u128_3F6F20 point;  /* the world point, projected each frame */
    f32 scale;
    u32 rgba;
    s32 texture;
    f32 angle;
    s32 owner;
    u8 has_point;       /* 1: at point, 0: at the screen point */
    u8 player;
    s16 shrink;
    f32 step;
    s32 kind;
    f32 sx;             /* the screen point */
    f32 sy;
    f32 w;
    f32 h;
} ReticleMarker;

typedef struct {
    ReticleMarker items[14];
    s32 count;
} ReticleMarkerQueue;

__asm__(".extern D_L01_001D6078, 4");
extern s32 game_mode_current;
extern ReticleMarkerQueue reticle_marker_queue;
extern s32 reticle_marker_alpha_max;
extern f32 vec_distance(void *, void *);

/* reticle_marker_add: queues a screen marker for this frame (14 at most), unless the owner
   already has one at the same screen point or world point; its alpha is capped. */
void reticle_marker_add(s32 player, s32 owner, f32 scale, u32 rgba, u128_3F6F20 *world,
                       f32 angle, f32 step, f32 sx, f32 sy, f32 w, f32 h, s32 texture, s32 kind) {
    ReticleMarker *m;
    s32 i;

    if (game_mode_current == 2) {
        return;
    }
    if (reticle_marker_queue.count >= 14) {
        return;
    }
    for (i = 0; i < reticle_marker_queue.count; i++) {
        if (reticle_marker_queue.items[i].owner != owner) {
            continue;
        }
        if (world == 0 && reticle_marker_queue.items[i].has_point == 0 &&
            reticle_marker_queue.items[i].sx == sx && reticle_marker_queue.items[i].sy == sy) {
            return;
        }
        if (world != 0 && reticle_marker_queue.items[i].has_point == 1 &&
            vec_distance(&reticle_marker_queue.items[i], world) == 0.0f) {
            return;
        }
    }
    m = &reticle_marker_queue.items[reticle_marker_queue.count];
    m->owner = owner;
    m->scale = scale;
    m->texture = texture;
    m->angle = angle;
    m->w = w;
    m->h = h;
    m->rgba = rgba;
    m->player = player;
    if ((s32)(rgba >> 24) > reticle_marker_alpha_max) {
        m->rgba = (rgba & 0xFFFFFF) | (reticle_marker_alpha_max << 24);
    }
    m->sx = sx;
    m->sy = sy;
    if (world != 0) {
        m->point = *world;
        m->has_point = 1;
    } else {
        m->has_point = 0;
    }
    if (kind == -1) {
        m->kind = 2;
        m->step = 1.5707964f; /* pi / 2 */
        m->shrink = 0;
    } else {
        m->kind = kind;
        m->step = step;
        m->shrink = 4;
    }
    reticle_marker_queue.count++;
}
/* localdecomp:end func_L01_003F6F20 */
