#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L06_00351FA0 */
extern void vec3_lerp_us(void *, void *, void *, f32);
extern s32 coll_sphere_push(void *, f32, s32, struct Moby *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage_us(void *, f32, s32, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void megabot_turret_points(s32, u8 *, void *, void *);
extern struct CollOutputMegabot coll_output_megabot_us;
/* Pushes and damages around the ground point midway between the two thruster joints, knocking the
   hero away from the moby. */
void megabot_thruster_blast_us(struct Moby *a0, u8 *a1) {
    vu0_v4 l;
    vu0_v4 r;
    vu0_v4 mid;
    vu0_v4 p;
    MegabotDamage d;
    struct CollOutputMegabot *g;
    megabot_turret_points((s32)a0, a1, &l, &r);
    vec3_lerp_us(&mid, &l, &r, 0.5f);
    p = mid;
    p.z = a0->position.z + 0.3f;
    if (coll_sphere_push(&p, 3.0f, 1, a0)) {
        g = &coll_output_megabot_us;
        if (g->moby != 0 && g->moby != a0) {
            damage_info_fill(&d, a0, 0x10001, 1.0f, a1 + 0x110);
            d.unk_18 = 2;
            d.oclass = a0->oclass;
            vec_sub_ba(&d.dir, g->moby + 0x10, &a0->position);
            d.dir.z = 0.0f;
            vec_set_length_us(&d.dir, &d.dir, 3.3333334922790527f);
            d.dir.w = 5627.925f;
            d.flags |= 1;
            ball_damage_us(&p, 3.0f, 0, a0, &d);
        }
    }
}
/* localdecomp:end func_L06_00351FA0 */
