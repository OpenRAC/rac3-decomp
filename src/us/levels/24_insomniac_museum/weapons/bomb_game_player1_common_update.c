#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `bomb_game_player1_common_update` in
 * src/levels/24_insomniac_museum/weapons/bomb_game_player1_update.c. Constants changed from PAL to
 * NTSC-U: 0.12 -> 0.1.
 */
/* localdecomp:start func_L24_003B4728 */
extern s32 level_current_us;
extern s32 bomb_game_player1_init_us(void);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void bomb_game_player1_beams_draw(void);
extern void bomb_game_player1_trail_record(void *);
extern f32 moby_anim_frame_number(void *);
extern void approach_float_us(void *, f32, f32);

/* Per-frame update: returns 1 early on first frame when `bomb_game_player1_init_us` says so; otherwise
 * advances a counter, queues draw callbacks, eases two floats by animation frame, and sets height
 * to 101.86 or 48.84 by a global. */
s32 bomb_game_player1_common_update_us(struct Moby *a0) {
    struct BombGamePlayer1Vars *p = a0->pvar;
    f32 f1;
    if (a0->state == 0 && bomb_game_player1_init_us() != 0) {
        return 1;
    }
    if (p->unk_900 < 6) {
        p->unk_900 += 1;
    }
    if (p->owner != 0) {
        moby_attach_to_joint(a0, (s32)p->owner, 0, 0);
        draw_callback2_add(bomb_game_player1_beams_draw, a0);
        bomb_game_player1_trail_record(a0);
    }
    f1 = moby_anim_frame_number(a0);
    if (a0->cur_seq == 0 || (a0->prev_seq == 3 && f1 > 17.0f)) {
        approach_float_us(&p->unk_8E4, 2.0f, 0.100000009f);
        approach_float_us(&p->unk_8E8, 2.0f, 0.100000009f);
    } else if (a0->prev_seq == 5 && f1 > 16.0f) {
        approach_float_us(&p->unk_8E4, 3.5f, 0.100000009f);
        approach_float_us(&p->unk_8E8, 1.5f, 0.100000009f);
    }
    if (level_current_us == 0x18) {
        a0->position.z = 101.86f;
    } else {
        a0->position.z = 48.84f;
    }
    return 0;
}
/* localdecomp:end func_L24_003B4728 */
