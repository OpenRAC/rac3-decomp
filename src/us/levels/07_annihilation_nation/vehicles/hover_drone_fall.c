#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

extern s32 D_L07_001E18B8_003E1430;
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L07_003E1430 */
#include "vu0.h"
__asm__(".extern D_L07_001E18B8_003E1430, 4");
/* Moves a shot-down drone under gravity while it spins; when its timer runs out or it hits
   something it explodes, drops bolts and is removed. The fifth such crash probably awards a skill
   point. */
void hover_drone_fall_us(struct Moby *moby) {
    extern f32 angle_wrap_us(f32);
    extern s32 timer_tick_short_us(void *);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern void skill_point_award(s32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void moby_debris_throw(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern void bolts_drop_level(void *, s32, f32);
    extern void moby_remove_us(void *);
    struct HoverDroneVars *p = moby->pvar;
    vu0_v4 temp;
    vu0_v4 *position = &moby->position;
    vu0_v4 *velocity = &p->velocity2;
    moby->rotation.y = angle_wrap_us(moby->rotation.y - 0.3f);
    p->velocity2.z -= 0.0041666668839752674f;
    __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
        : "=m"(*position) : "m"(*position), "m"(*velocity) : "vf1", "vf2");
    if (timer_tick_short_us(&p->timer) || coll_sphere_push(position, 0, moby, p->walker.radius)) {
        D_L07_001E18B8_003E1430++;
        if (D_L07_001E18B8_003E1430 >= 5) skill_point_award(11);
        vec_set_length_us(&temp, velocity, 0.083333335816860199f);
        moby_debris_throw(moby, 31, &temp, 5, 2, 255, 180, 0, 5.0f, 8.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f);
        moby_play_sound_us(0, 0, moby);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove_us(moby);
    }
}
/* localdecomp:end func_L07_003E1430 */
