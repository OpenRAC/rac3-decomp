#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern void spinning_decals_draw_mp(u8 *, u8 *, void *, s32, f32);
extern u8 *mp_moby_instances;
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L39_0053C2A0 */
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void mine_offset_up(void *, void *, f32);

/* Removes from the shot's velocity its component along the shot's up direction. */
void mine_flatten_velocity(u8 *moby) {
    f32 up[4];
    u8 *velocity = *(u8 **)(moby + 104);
    vec_set_length(up, velocity + 32, 1.0f);
    mine_offset_up(moby, velocity, -vec3_dot(velocity, up));
}
/* localdecomp:end func_L39_0053C2A0 */
