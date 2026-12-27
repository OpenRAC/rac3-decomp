#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "vu0.h"

/* declared by functions of L39_00537998.c, which this file was cut from */

/* localdecomp:start func_L39_0053B6B0 */
extern u8 *mp_player_objects[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");
extern u8 coll_hit_point_mp[];
extern s32 hero_point_local_mp(struct MpHero *, f32 *, s32, f32, f32, f32);
extern s32 coll_line(f32 *, u8 *, s32, struct Moby *, s32);
extern void vec_scale(f32 *, void *, f32);
extern s32 projectile_path_trace(struct MpHero *, f32, u8 *, struct MineVars *, u8 *, u8 *, s32, s32, s32, s32, s32);
extern void mine_aim_marker_draw(u8 *);
extern void draw_callback2_add(void *, void *);

/* While a shot is still in the hand (state 0) of a local player, works out where the throw would
   land, stores the point and surface direction in the shot's pvars, and queues the aim marker.
   Returns nonzero if there is a landing point; once thrown it only sets the +0x36 flag. */
s32 mine_aim_predict(struct MineVars *pvars, struct Moby *moby, u8 *launch_pos) {
    struct MpHero *player = 0;
    s32 found;
    f32 eye[4];
    if (pvars->player_index < 8) {
        player = mp_player_objects[((s16)pvars->player_index)];
    }
    if (player == 0) {
        return 0;
    }
    if (moby->state != 0) {
        pvars->unk_36 = 1;
        return 0;
    }
    found = 0;
    if (player->is_local != 0) {
        hero_point_local_mp(player, eye, 1, 0.0f, 0.0f, 0.37f);
        if (coll_line(eye, launch_pos, 0x32, moby, 0) != 0) {
            found = 1;
            vec_scale((f32 *)&pvars->normal[16], coll_hit_point_mp + 0x20, 0.0009765625f);
            *(vu0_q *)pvars->normal = *(vu0_q *)coll_hit_point_mp;
        } else {
            found = projectile_path_trace(player, 0.00472f, launch_pos, pvars, pvars->normal, &pvars->normal[16], (s32)moby->parent, 1, 0, (s32)(pvars->unk_78), 0);
        }
    }
    if (found != 0) {
        draw_callback2_add(mine_aim_marker_draw, moby);
    }
    return found;
}
/* localdecomp:end func_L39_0053B6B0 */
