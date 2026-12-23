#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_0053B6B0 */
extern u8 *mp_player_objects[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");
extern u8 coll_hit_point_mp[];
extern s32 hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern s32 coll_line(f32 *, u8 *, s32, u8 *, s32);
extern void vec_scale(f32 *, void *, f32);
extern s32 projectile_path_trace(u8 *, f32, u8 *, u8 *, u8 *, u8 *, s32, s32, s32, s32, s32);
extern void mine_aim_marker_draw(u8 *);
extern void draw_callback2_add(void *, void *);

/* While a shot is still in the hand (state 0) of a local player, works out where the throw would
   land, stores the point and surface direction in the shot's pvars, and queues the aim marker.
   Returns nonzero if there is a landing point; once thrown it only sets the +0x36 flag. */
s32 mine_aim_predict(u8 *pvars, u8 *moby, u8 *launch_pos) {
    u8 *player = 0;
    s32 found;
    f32 eye[4];
    if (*(u16 *)(pvars + 0x7C) < 8) {
        player = mp_player_objects[*(s16 *)(pvars + 0x7C)];
    }
    if (player == 0) {
        return 0;
    }
    if (moby[0x20] != 0) {
        *(s16 *)(pvars + 0x36) = 1;
        return 0;
    }
    found = 0;
    if (player[0x1A14] != 0) {
        hero_point_local_mp(player, eye, 1, 0.0f, 0.0f, 0.37f);
        if (coll_line(eye, launch_pos, 0x32, moby, 0) != 0) {
            found = 1;
            vec_scale((f32 *)(pvars + 0x20), coll_hit_point_mp + 0x20, 0.0009765625f);
            *(u128_t *)(pvars + 0x10) = *(u128_t *)coll_hit_point_mp;
        } else {
            found = projectile_path_trace(player, 0.00472f, launch_pos, pvars, pvars + 0x10, pvars + 0x20, *(s32 *)(moby + 0xB8), 1, 0, (s32)(pvars + 0x78), 0);
        }
    }
    if (found != 0) {
        draw_callback2_add(mine_aim_marker_draw, moby);
    }
    return found;
}
/* localdecomp:end func_L39_0053B6B0 */
