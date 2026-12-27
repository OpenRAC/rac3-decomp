#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L39_0053C2A0 */
extern f32 vec3_dot(void *, void *);
extern void mine_offset_up(void *, void *, f32);

/* Removes from the shot's velocity its component along the shot's up direction. */
void mine_flatten_velocity(struct Moby *moby) {
    f32 up[4];
    struct Mine2Vars *velocity = moby->pvar;
    vec_set_length(up, &velocity->unk_20, 1.0f);
    mine_offset_up(moby, velocity, -vec3_dot(velocity, up));
}
/* localdecomp:end func_L39_0053C2A0 */
