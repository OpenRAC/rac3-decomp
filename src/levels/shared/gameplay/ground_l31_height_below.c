#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/ground_l31_height_below.h"
#include "vu0.h"

/* localdecomp:start func_L31_003A51C8 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003A51C8;
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 coll_hit_point_vidcomic_l31[];

/* Casts a line downwards from dz above a point and returns the height of the collision it hits,
   or 0 if there is none. */
f32 ground_l31_height_below(V_003A51C8 *point, s32 flags, void *ignore_moby, f32 rise) {
    V_003A51C8 bottom;
    V_003A51C8 top;

    top = *point;
    bottom = top;
    top.z += rise;
    bottom.z = 0.01f;
    if (coll_line(&top, &bottom, flags, ignore_moby, 0) != 0) {
        return coll_hit_point_vidcomic_l31[2];
    }
    return 0.0f;
}
/* localdecomp:end func_L31_003A51C8 */

/* localdecomp:start func_L31_003A5238 */
#include "vu0.h"

extern u8 *damage_queue_get(void *, s32, s32);
extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern void moby_hit_flash_start_front(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_enemy_enter_state(u8 *a0, s32 a1);
extern void vidcomic_push_hero_out(void *, f32, f32);
extern u8 *hero_moby[];
extern f32 D_L31_001DE984_003A5238;
__asm__(".extern D_L31_001DE984_003A5238, 4");
extern f32 D_L31_001DE990_003A5238;
__asm__(".extern D_L31_001DE990_003A5238, 4");
extern f32 D_L31_001DE9DC_003A5238;
__asm__(".extern D_L31_001DE9DC_003A5238, 4");

/* Handles hits on the enemy: subtracts damage (class 0x15C6 kills outright), starts the hit
   flash and sounds, knocks it back and switches to the hit or death state. Also runs
   `vidcomic_push_hero_out` on its position while it is alive. */
void vidcomic_enemy_take_hits(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *hit = damage_queue_get(moby, 0x10000, 0);
    vu0_v4 push;

    timer_tick(vars + 0x174);
    moby_colour_pulse_update(moby, vars + 0x40);
    if (hit != 0) {
        if (*(f32 *)(hit + 0x2C) > 0.0f && moby[0x20] != 5 && moby[0x20] != 0x42 && *(s32 *)(vars + 0x174) == 0) {
            u8 *source = *(u8 **)(hit + 0x20);
            if (source != 0 && *(s16 *)(source + 0xAA) == 0x15C6) {
                *(f32 *)vars = 0.0f;
            } else {
                *(f32 *)vars -= *(f32 *)(hit + 0x2C);
            }
            *(s32 *)(vars + 0x174) = 0xC;
            vars[0x47] = 0xFF;
            moby_hit_flash_start_front(moby, vars + 0x40);
            moby_play_sound(5, 0, moby);
            moby_play_sound(6, 0, moby);
            if (*(f32 *)vars <= 0.0f) {
                vec_set_length(&push, hit + 0x10, D_L31_001DE990_003A5238);
                vec_add_ab(vars + 0x160, vars + 0x160, &push);
                vidcomic_enemy_enter_state(moby, 5);
            } else {
                if (*(u8 **)(hit + 0x20) == hero_moby[0]) {
                    vec_set_length(&push, hit + 0x10, D_L31_001DE984_003A5238);
                    vec_add_ab(vars + 0x160, vars + 0x160, &push);
                }
                vidcomic_enemy_enter_state(moby, 10);
            }
        }
        moby[0xA8] = 0xFF;
    }
    if (moby[0x20] != 0x42 && moby[0x20] != 5) {
        vidcomic_push_hero_out(moby + 0x10, D_L31_001DE9DC_003A5238, D_L31_001DE9DC_003A5238);
    }
}
/* localdecomp:end func_L31_003A5238 */
