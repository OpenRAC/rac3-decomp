#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/insomniac_museum.h"
#include "structs/weapons_types.h"

extern void bomb_game_player2_init_us(struct Moby *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* localdecomp:start func_L24_003B5E78 */
extern s32 D_L24_001DD5C4_003B5E78;
__asm__(".extern D_L24_001DD5C4_003B5E78, 16");
extern f32 D_L24_001DD5C0_003B5E78;
__asm__(".extern D_L24_001DD5C0_003B5E78, 16");
extern f32 D_L24_001DD5BC;
__asm__(".extern D_L24_001DD5BC, 16");
extern void walker_set_params(void *, f32, f32, f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x150];
    /* 0x150 */ vu0_q unk_150;
} BombGamePlayer2InitData;


/* Sets up player 2 of the bomb-dropping game: clears two mode bits, sets walker settings, bomb
   limit and size, remembers the start position in pvars+0x150, then goes to state 1. */
void bomb_game_player2_init_us(struct Moby *a0) {
    struct Moby *m = a0;
    BombGamePlayer2InitBombGamePlayer2Vars *p;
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
    p->unk_124 = D_L24_001DD5C4_003B5E78;
    p->unk_128 = D_L24_001DD5C0_003B5E78;
    *(vu0_q *)&((BombGamePlayer2InitData *)p)->unk_150 = *(vu0_q *)&a0->position;
    walker_set_params(m, D_L24_001DD5BC, D_L24_001DD5BC, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
    if (m->cur_seq != 0) moby_anim_blend_us(m, 0, 0, 4);
    moby_set_state(m, 1, -1);
}
/* localdecomp:end func_L24_003B5E78 */
