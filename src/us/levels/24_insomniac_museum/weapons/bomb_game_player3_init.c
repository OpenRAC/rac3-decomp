#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"

extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void bomb_game_player3_init_us(struct Moby *);

/* localdecomp:start func_L24_003B61F0 */
extern s32 D_L24_001DD5C4_003B61F0;
__asm__(".extern D_L24_001DD5C4_003B61F0, 16");
extern f32 D_L24_001DD5C0_003B61F0;
__asm__(".extern D_L24_001DD5C0_003B61F0, 16");
extern f32 D_L24_001DD5BC;
__asm__(".extern D_L24_001DD5BC, 16");

/* Sets up player 4 of the bomb-dropping game: clears two mode bits, sets walker settings, bomb
   limit and size, remembers the start position in pvars+0x300, then goes to state 1. */
void bomb_game_player3_init_us(struct Moby *a0) {
    BombGamePlayer3Class *obj;
    BombGamePlayer3InitBombGamePlayer3Vars *p;

    a0->mode_flags &= ~0x41;
    obj = *(BombGamePlayer3Class **)&a0->pclass;
    p = *(BombGamePlayer3InitBombGamePlayer3Vars **)&a0->pvar;
    a0->mode_flags |= obj->unk_44 & 0x1000;
    a0->collision = obj->collision;
    p->unk_70 = 0.5f;
    p->unk_74 = 0.1f;
    p->unk_78 = 0.5f;
    p->unk_7C = 1.0f;
    p->unk_80 = DEG_TO_RAD(45.0f);
    p->unk_A0 = DEG_TO_RAD(20.0f);
    p->unk_9C = 0.0027222224f;
    p->unk_93C = D_L24_001DD5C4_003B61F0;
    p->unk_960 = D_L24_001DD5C0_003B61F0;
    *(vu0_q *)&p->start_position = *(vu0_q *)&a0->position;
    walker_set_params(a0, D_L24_001DD5BC, D_L24_001DD5BC, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
    if (a0->cur_seq != 0) moby_anim_blend_us(a0, 0, 0, 4);
    moby_set_state(a0, 1, -1);
}
/* localdecomp:end func_L24_003B61F0 */
