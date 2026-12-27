#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/insomniac_museum_records.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"
extern void moby_set_state(void *, s32, s32);
extern s32 bomb_game_player1_init_us();

/* localdecomp:start func_L24_003B48D0 */

__asm__(".extern D_L24_001DE840, 4");
extern f32 bomb_game_player1_scale_us;
extern s32 D_L24_001DD5C4_003B48D0;
extern f32 D_L24_001DD5C0_003B48D0;
extern f32 D_L24_001DD5BC;


extern BombGamePlayer1Moby *moby_spawn_us(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);

/* Sets up the first player: health, walker settings, spawns the attached moby of class 0x1B5C,
   copies the bomb size and limit, and goes to state 1. Returns 0. */
s32 bomb_game_player1_init_us(struct Moby *arg) {
    BombGamePlayer1Moby *a0 = (BombGamePlayer1Moby *)arg;
    BombGamePlayer1InitBombGamePlayer1Vars *p = arg->pvar;
    BombGamePlayer1Moby *e;
    p->unk_70 = 0.5f;
    p->unk_74 = 0.1f;
    p->unk_78 = 0.5f;
    p->unk_7C = 1.0f;
    p->unk_80 = 0.785398185f;
    p->unk_A0 = 0.34906584f;
    p->unk_9C = 0.0027222223579883575f;
    if (p->unk_34 == 0) {
        p->unk_34 = 100;
        p->unk_30 = 100.0f;
    }
    p->unk_39 = 1;
    p->unk_40 = 2.0f;
    p->unk_58 = 0x14;
    p->unk_5A = 0xE;
    moby_follow_parent(p->unk_8DC = moby_spawn_us(0x1B5C, 0x80), a0);
    a0->scale = ((struct BombGamePlayer1Record *)a0->pclass)->unk_24 * bomb_game_player1_scale_us;
    p->unk_8F0 = 0x4096006B;
    p->unk_8F4 = 0x450030;
    p->unk_8E4 = 2.0f;
    p->unk_8E8 = 2.0f;
    e = p->unk_8DC;
    e->scale = ((struct BombGamePlayer1Record *)e->pclass)->unk_24 * 0.300000012f * bomb_game_player1_scale_us;
    a0->mode_flags &= 0xFFBE;
    a0->mode_flags |= ((struct BombGamePlayer1Record *)a0->pclass)->unk_44 & 0x1000;
    a0->collision = ((struct BombGamePlayer1Record *)a0->pclass)->collision;
    p->unk_8DC->mode_flags &= 0xFFBE;
    p->unk_8DC->mode_flags |= ((struct BombGamePlayer1Record *)p->unk_8DC->pclass)->unk_44 & 0x1000;
    p->unk_8DC->collision = ((struct BombGamePlayer1Record *)p->unk_8DC->pclass)->collision;
    p->unk_90C = D_L24_001DD5C4_003B48D0;
    p->unk_930 = D_L24_001DD5C0_003B48D0;
    walker_set_params(a0, D_L24_001DD5BC, D_L24_001DD5BC, 0.41887906f, 0.41887906f);
    p->unk_940 = a0->position;
    moby_set_state(a0, 1, -1);
    return 0;
}
/* localdecomp:end func_L24_003B48D0 */
