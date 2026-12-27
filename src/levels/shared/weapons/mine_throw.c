#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/weapons_types.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern f32 rand_range_mp(f32, f32);
extern u8 *mp_player_objects[8] __attribute__((section(".sdata")));
extern u8 coll_hit_point_mp[];
extern s32 coll_line(f32 *, u8 *, s32, u8 *, s32);
extern void vec_scale(f32 *, void *, f32);

/* localdecomp:start func_L39_0053B810 */
#include "vu0.h"
__asm__(".extern D_L39_0024CE20, 32");
__asm__(".extern D_L39_0024ADA8, 4");
extern s32 mine_coll_line_flags;
extern void vec_set_length(void *, void *, f32);
extern s32 moby_moving_collision(s32);
extern void gravity_up_mp(struct MpHero *, u8 *, f32 *);
extern void vec_reflect(f32 *, f32 *, f32 *);


/* Throws the shot moby from position pos: adds a little random spread to its velocity (and the
   player's velocity on moving ground), sets its gravity direction and arming timer, and puts it
   on a wall it would otherwise pass through, reflecting and damping the velocity. */
void mine_throw(MineThrowPos *pos, struct Moby *moby, u8 *velocity) {
    struct MineThrowVars *pvars = moby->pvar;
    struct MpHero *player = 0;
    vu0_v4 d;
    vu0_v4 r;
    vu0_v4 w;

    if (pvars->mp_player_object_index < 8) {
        player = mp_player_objects[((s16)pvars->mp_player_object_index)];
    }
    if (player == 0) {
        return;
    }
    *(vu0_q *)&r = 0;
    r.x = rand_range_mp(-1.0f, 1.0f);
    r.y = rand_range_mp(-1.0f, 1.0f);
    r.z = rand_range_mp(-1.0f, 1.0f);
    moby->scale /= 0.65f;
    d = r;
    moby->state = 1;
    vec_set_length(&d, &d, rand_range_mp(0.000200000009f, 0.002f));
    vec_add_ba(pvars, &d, velocity);
    if (player->unk_2CC != 0 && moby_moving_collision(player->unk_2CC) != 0) {
        vec_add_ab(pvars, pvars, &player->outside_push);
    }
    pvars->unk_34 = 100;
    *(vu0_q *)&moby->position = *(vu0_q *)pos;
    pvars->unk_36 = (player != 0 && player->magnet_mode != 0) ? -1 : 1;
    gravity_up_mp(player, &moby->position, &pvars->unk_20.x);
    vec_set_length(&pvars->unk_20, &pvars->unk_20, 0.00472f);
    r = player->body_moby->position;
    r.z = pos->unk_08;
    if (coll_line(&r.x, pos, mine_coll_line_flags, (u8 *)player->body_moby, 0) != 0) {
        *(vu0_q *)&moby->position = *(vu0_q *)coll_hit_point_mp;
        vec_set_length(&w, coll_hit_point_mp + 0x20, 0.00388000021f);
        vec_add_ab(&moby->position, &moby->position, &w);
        vec_reflect((f32 *)pvars, (f32 *)pvars, (f32 *)(coll_hit_point_mp + 0x20));
        vec_scale((f32 *)pvars, pvars, 0.6f);
    }
}
/* localdecomp:end func_L39_0053B810 */
