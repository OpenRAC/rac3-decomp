#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

LINKER_REMNANT("asm/levels", func_L04_0046FF78);

/* localdecomp:start func_L04_0046FFA0 */
extern struct Hero hero;
extern s32 game_mode_current;
extern s32 frame_counter;
extern f32 vec_distance(u8 *a0, u8 *a1);
/* Returns whether the moby may act on the nearby hero now: false in certain hero states or
   cameras, when he is not grounded, or when he is farther than 2r; otherwise true once the
   counter at `frame_counter` has reached a1. */
s32 moby_hero_interact_ready(struct Moby *moby, s32 min_count, f32 radius) {
    struct Hero *hero_data = &hero;
    if (hero_data->state == 28) {
        return 0;
    }
    if (hero_data->state == 49) {
        return 0;
    }
    if (hero_data->health == 0) {
        return 0;
    }
    if (hero_data->ground_frames == 0) {
        return 0;
    }
    if (hero_data->air_frames != 0) {
        return 0;
    }
    if (hero_data->state_type == 3) {
        return 0;
    }
    if (game_mode_current != 0) {
        return 0;
    }
    if (vec_distance(&moby->position, &hero_data->pos) > radius * 2.0f) {
        return 0;
    }
    return frame_counter >= min_count;
}
/* localdecomp:end func_L04_0046FFA0 */

/* localdecomp:start func_L04_00470060 */
extern char map_saved_icon_positions[];

/* from rac2-decomp's func_L01_003246A0, renamed */
void map_saved_icon_mark_used(int index) {
    char *table = map_saved_icon_positions;
    char *entry;
    table = table + 0xC;
    entry = table + index * 16;
    if (*(int *)entry == 0)
        *(int *)entry = 1;
}
/* localdecomp:end func_L04_00470060 */
