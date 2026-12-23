#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/strand_obstacle_update.h"
#include "vu0.h"

/* localdecomp:start func_L19_00335470 */
#include "vu0.h"
extern u8 sound_slots_base[];
extern void route_node_set_enabled(s32, void *, s32);
extern void strand_obstacle_init(void *);
extern void strand_paths_recenter(void *);
extern void func_L19_00335F58(void);
extern void strand_obstacle_build_points(void *);
extern void strand_obstacle_draw(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 timer_tick(void *);
extern void draw_callback_add(void *, void *);
extern s32 moby_is_triggered(void *);
extern void *explosion_l04_spawn(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, void *, f32, f32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_00335470;

/* Update of an obstacle made of four waving strands that blocks a route node. It cycles through
   three timed phases, keeps a looping sound going, and when triggered bursts, reopens the node
   and removes itself. */
void strand_obstacle_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 flags;
    s32 sound_slot;
    u8 *sound;
    u8 *pos;

    switch (moby[0x20]) {
    case 0:
        pos = moby + 0x10;
        *(Vec_00335470 *)pvars = *(Vec_00335470 *)pos;
        if (*(s32 *)(pvars + 0x10) != -1 && *(s32 *)(pvars + 0x14) != 0) {
            route_node_set_enabled(*(s32 *)(pvars + 0x10), pos, 0);
        }
        strand_obstacle_init(moby);
        flags = *(s32 *)(pvars + 0x3C);
        if (flags & 1) {
            if (flags & 0x10) {
                strand_paths_recenter(moby);
            }
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            *(Vec_00335470 *)(moby + 0x10) = *(Vec_00335470 *)pvars;
        }
        if (timer_tick(pvars + 0x24) != 0) {
            *(s32 *)(pvars + 0x24) = *(s32 *)(pvars + 0x18);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (timer_tick(pvars + 0x24) != 0) {
            *(s32 *)(pvars + 0x24) = *(s32 *)(pvars + 0x1C);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (timer_tick(pvars + 0x24) != 0) {
            *(s32 *)(pvars + 0x24) = *(s32 *)(pvars + 0x20);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    /* Flag 0x20 stops the animation and drawing; 0x40 skips the noise update. */
    flags = *(s32 *)(pvars + 0x3C);
    if ((flags & 0x20) == 0) {
        if ((flags & 0x40) == 0) {
            func_L19_00335F58();
        }
        strand_obstacle_build_points(moby);
        draw_callback_add(strand_obstacle_draw, moby);
    }
    if (moby_is_triggered(moby) != 0) {
        Vec_00335470 burst_pos = { 0.0f, 0.0f, 1.0f, 0.0f };
        vec_add_ba(&burst_pos, &burst_pos, moby + 0x10);
        explosion_l04_spawn(&burst_pos, 0, 0, 0, 0, 20, 45, 1, 1, 0, 0, 0, 1.0f, 20.0f);
        if (*(s32 *)(pvars + 0x10) != -1 && *(s32 *)(pvars + 0x14) != 0) {
            route_node_set_enabled(*(s32 *)(pvars + 0x10), moby + 0x10, 1);
        }
        sound_slot = *(s32 *)(pvars + 0xD8);
        if (sound_slot != -1) {
            sound = sound_slots_base + (sound_slot << 7);
            if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                sound_stop(sound_slot);
            }
        }
        *(s32 *)(pvars + 0xD8) = -1;
        moby_play_sound(1, 0, moby);
        moby_remove(moby);
    } else {
        if (*(s32 *)(pvars + 0xD8) != -1) {
            sound = sound_slots_base + (*(s32 *)(pvars + 0xD8) << 7);
            if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                return;
            }
        }
        *(s32 *)(pvars + 0xD8) = moby_play_sound(0, 4, moby);
    }
}
/* localdecomp:end func_L19_00335470 */

/* localdecomp:start func_L19_00335748 */
__asm__(".extern D_L19_001DCD24, 4");
extern f32 moby_front_point_distance_l19;
extern void vec_scale(void *, void *, f32);

/* Writes the point at a fixed distance (`moby_front_point_distance_l19`) along the moby's forward row from its
   position. */
void moby_front_point_2(u8 *moby, u8 *out) {
    vec_scale(out, moby + 0xC0, moby_front_point_distance_l19);
    vec_add_ba(out, out, moby + 0x10);
}
/* localdecomp:end func_L19_00335748 */
