#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by functions of L33_003BD2E8.c, which this file was cut from */
extern void vidcomic_exit_request_completion();
extern void vidcomic_exit_wait_after_fade(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);

/* localdecomp:start func_L33_003BD6C8 */
__asm__(".extern D_L33_001DF184, 4");
extern s32 vidcomic_exit_child_frames;
extern struct Moby *moby_spawn(s32, s32);
extern void get_moby_color(u8 *, s32 *, s32 *, s32 *);
extern void moby_set_colour(struct Moby *, s32, s32, s32);

/* Spawns a class 0x1E79 child moby with the parent's position, rotation and color, sets up its
   pvars and puts it in state 4; returns it, or 0 if none is free. */
struct Moby *vidcomic_exit_child_spawn(struct Moby *parent) {
    struct Moby *child;
    struct VidcomicExitChildVars *pvars;
    s32 r, g, b;
    s32 duration;

    child = moby_spawn(0x1E79, 0x20);
    if (child == 0) {
        return 0;
    }
    child->update_dist = 0xFF;
    child->draw_dist = 0xFF;
    pvars = child->pvar;
    child->position = parent->position;
    child->rotation = parent->rotation;
    get_moby_color(parent, &r, &g, &b);
    moby_set_colour(child, r, g, b);
    duration = vidcomic_exit_child_frames;
    pvars->unk_00 = -1;
    pvars->unk_04 = 0;
    pvars->unk_08 = -1;
    pvars->unk_0C = 1;
    pvars->duration = duration;
    pvars->unk_14 = duration - 1;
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
extern s32 vidcomic_exit_wait_frames;
extern void light_release(u8 *);
extern s32 timer_tick(u8 *);

/* State 3: on entry starts the fade timer and resets the emitter; when the timer runs out the
   moby returns to state 1. */
void vidcomic_exit_wait_after_fade(struct Moby *moby) {
    struct VidcomicExitWaitVars *pvars = moby->pvar;
    if (((s32 (*)(u8 *))moby_state_entered)(moby)) {
        pvars->unk_14 = vidcomic_exit_wait_frames;
        light_release(&pvars->light_handle);
    }
    if (timer_tick(&pvars->unk_14)) {
        moby_set_state(moby, 1, -1);
    }
}
/* localdecomp:end func_L33_003BD7C8 */
