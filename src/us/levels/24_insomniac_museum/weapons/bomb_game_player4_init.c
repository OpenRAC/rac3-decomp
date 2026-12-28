#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/insomniac_museum.h"
#include "structs/weapons_types.h"

extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 D_L24_001DD5C4_003B6568;
extern f32 D_L24_001DD5C0_003B6568;
extern f32 D_L24_001DD5BC;
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void bomb_game_player4_init_us(struct Moby *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x190];
    /* 0x190 */ vu0_q unk_190;
} BombGamePlayer4InitData;


/* localdecomp:start func_L24_003B6568 */

/* Sets up player 4 of the bomb-dropping game: clears two mode bits, sets walker settings, bomb
   limit and size, remembers the start position in pvars+0x190, then goes to state 1. */
void bomb_game_player4_init_us(struct Moby *a0) {
    struct Moby *m = a0;
    BombGamePlayer4InitBombGamePlayer4Vars *p;
    m->mode_flags &= ~0x41;
    m->mode_flags |= ((BombGamePlayerClass *)m->pclass)->unk_44 & 0x1000;
    m->collision = ((BombGamePlayerClass *)m->pclass)->collision;
    p = m->pvar;
    p->walker.clearance = 0.1f;
    p->walker.radius = 0.5f;
    p->walker.step_up = 0.5f;
    p->walker.step_down = 1.0f;
    p->walker.max_slope = DEG_TO_RAD(45.0f);
    p->walker.turn_limit = DEG_TO_RAD(20.0f);
    p->walker.gravity = 0.0027222223579883575f;
    p->unk_168 = D_L24_001DD5C4_003B6568;
    p->unk_16C = D_L24_001DD5C0_003B6568;
    *(vu0_q *)&((BombGamePlayer4InitData *)p)->unk_190 = *(vu0_q *)&a0->position;
    walker_set_params(m, D_L24_001DD5BC, D_L24_001DD5BC, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
    if (m->cur_seq != 0) moby_anim_blend_us(m, 0, 0, 4);
    moby_set_state(m, 1, -1);
}
/* localdecomp:end func_L24_003B6568 */
