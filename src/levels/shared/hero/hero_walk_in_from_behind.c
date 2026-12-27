#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"



/* declared by functions of L01_0050F9E8.c, which this file was cut from */
extern struct Hero hero;

/* localdecomp:start func_L01_00512D38 */
#include "vu0.h"

extern void vec_scale(void *, void *, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void hero_move_to(vu0_q *, s32, f32);

/* Finds the ground 0.75 units behind the hero and, if it is within 0.3 of his height, moves him
   there and sends him walking back to where he stood. */
void hero_walk_in_from_behind(void) {
    vu0_v4 spot;
    struct Hero *ratchet = &hero;
    vu0_q *ratchet_position = &ratchet->pos;

    vec_scale(&spot, ratchet, -0.75f);
    vec_add_ab(&spot, &spot, &ratchet->pos);
    spot.z += 0.5f;
    spot.z = raycast_down_height_front(&spot, 0, 0, 0.5f);
    if (0.3f < fabs_asm(ratchet->pos.z - spot.z)) {
        return;
    }
    hero_move_to(ratchet_position, 1, ratchet->rot.z);
    *ratchet_position = *(vu0_q *)&spot;
}
/* localdecomp:end func_L01_00512D38 */
