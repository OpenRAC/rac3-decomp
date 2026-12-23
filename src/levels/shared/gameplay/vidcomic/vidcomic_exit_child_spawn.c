#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"

/* declared by functions of L33_003BD2E8.c, which this file was cut from */
extern void vidcomic_exit_request_completion();
extern void vidcomic_exit_wait_after_fade(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* localdecomp:start func_L33_003BD6C8 */
__asm__(".extern D_L33_001DF184, 4");
typedef int u128_003BD6C8 __attribute__((mode(TI)));
extern s32 vidcomic_exit_child_frames;
extern u8 *moby_spawn(s32, s32);
extern void get_moby_color(u8 *, s32 *, s32 *, s32 *);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);

/* Spawns a class 0x1E79 child moby with the parent's position, rotation and color, sets up its
   pvars and puts it in state 4; returns it, or 0 if none is free. */
u8 *vidcomic_exit_child_spawn(u8 *parent) {
    u8 *child;
    s32 *pvars;
    s32 r, g, b;
    s32 duration;

    child = moby_spawn(0x1E79, 0x20);
    if (child == 0) {
        return 0;
    }
    child[0x30] = 0xFF;
    *(s16 *)(child + 0x32) = 0xFF;
    pvars = *(s32 **)(child + 0x68);
    *(u128_003BD6C8 *)(child + 0x10) = *(u128_003BD6C8 *)(parent + 0x10);
    *(u128_003BD6C8 *)(child + 0xF0) = *(u128_003BD6C8 *)(parent + 0xF0);
    get_moby_color(parent, &r, &g, &b);
    moby_set_colour(child, r, g, b);
    duration = vidcomic_exit_child_frames;
    pvars[0] = -1;
    pvars[1] = 0;
    pvars[2] = -1;
    pvars[3] = 1;
    pvars[4] = duration;
    pvars[5] = duration - 1;
    moby_set_state(child, 4, -1);
    return child;
}
/* localdecomp:end func_L33_003BD6C8 */

/* localdecomp:start func_L33_003BD798 */
extern u8 vidcomic_level_request[];
extern s32 moby_state_entered(void);

/* State 1: on entering the state, sets the byte at `vidcomic_level_request`. */
void vidcomic_exit_request_completion(void) {
    if (moby_state_entered()) {
        vidcomic_level_request[0] = 1;
    }
}
/* localdecomp:end func_L33_003BD798 */

/* localdecomp:start func_L33_003BD7C8 */
extern s32 moby_state_entered(void);
extern s32 vidcomic_exit_wait_frames;
extern void light_release(u8 *);
extern s32 timer_tick(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* State 3: on entry starts the fade timer and resets the emitter; when the timer runs out the
   moby returns to state 1. */
void vidcomic_exit_wait_after_fade(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    if (((s32 (*)(u8 *))moby_state_entered)(moby)) {
        *(s32 *)(pvars + 20) = vidcomic_exit_wait_frames;
        light_release(pvars + 8);
    }
    if (timer_tick(pvars + 20)) {
        moby_set_state(moby, 1, -1);
    }
}
/* localdecomp:end func_L33_003BD7C8 */
