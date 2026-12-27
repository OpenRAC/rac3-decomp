#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* NTSC-U-only function (flags of its neighbours: @ps2as is not used here) */
/* localdecomp:start func_L07_003D7790 */
extern u8 voice_line_1c_heard[];
extern u8 voice_line_1b_heard[];
extern void sound_stream_queue_add(s32, s32, s32, s32);
extern s32 arena_lone_enemy_moby(s32, s32);
extern void enemy_hatch_place_member_us(struct Moby *, s32, s32, s32, f32);

/* Clears two words and three bytes in the moby's data, then, depending on its state bytes, plays
 * sound 0x1C or 0x1B and calls `enemy_hatch_place_member_us` once or twice with a looked-up value, a flag and a
 * +1 or -1 direction. */
void enemy_hatch_spawn_us(struct Moby *obj) {
    struct EnemyHatchL07Vars *sub = obj->pvar;
    s32 i;
    s32 j;
    u8 *p;

    for (i = 1; i >= 0; i--) {
        ((s32 *)(&sub->unk_16[10]))[i] = 0;
    }
    if (sub->unk_13 != 0) {
        if (voice_line_1c_heard[0] == 0) {
            sound_stream_queue_add(0x1C, sub->controller, 0, 0x78);
        }
        sub->unk_3C = 1;
        enemy_hatch_place_member_us(obj, arena_lone_enemy_moby(sub->controller, 0), sub->unk_3C, 0, 0.0f);
    } else if (sub->unk_14 != 0) {
        if (voice_line_1b_heard[0] == 0) {
            sound_stream_queue_add(0x1B, sub->controller, 0, 0x78);
        }
        sub->unk_3C = 1;
        enemy_hatch_place_member_us(obj, arena_lone_enemy_moby(sub->controller, 1), sub->unk_3C, 0, 1.0f);
        enemy_hatch_place_member_us(obj, arena_lone_enemy_moby(sub->controller, 2), sub->unk_3C, 1, -1.0f);
    }
    p = (u8 *)sub + 0x15;
    for (j = 2; j >= 0; j--) {
        *p = 0;
        p--;
    }
}
/* localdecomp:end func_L07_003D7790 */
