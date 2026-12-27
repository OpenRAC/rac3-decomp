#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/moby_types.h"

/* localdecomp:start func_U_L06_00351DA0 */
#include "vu0.h"
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern s32 coll_sphere_push(void *, f32, s32, struct Moby *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage_us(void *, f32, s32, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_queue(void *, void *);
extern struct CollOutputMegabot coll_output_megabot_us;
extern u8 *coll_touched_mobys_megabot[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x360];
    /* 0x360 */ s32 unk_360;
} MegabotThrusterWashData;


/* While the thruster flag (pvars +0x360) is set and the ground is less than 5 units below, pushes
   and damages whatever is near the ground point under the moby, knocking the hero away from it.
   */
void megabot_thruster_wash_us(struct Moby *a0, u8 *a1) {
    vu0_v4 pos;
    MegabotDamage d;
    struct CollOutputMegabot *g;
    u8 *c;
    f32 h;
    f32 dz;
    s32 n;
    s32 k;

    if (((MegabotThrusterWashData *)a1)->unk_360 == 0) {
        return;
    }
    h = raycast_down_height_us(&a0->position, 0, 0, 0.5f);
    dz = a0->position.z - h;
    if (0.0f < dz && dz < 5.0f) {
        pos = a0->position;
        pos.z = h + 0.5f;
        if (coll_sphere_push(&pos, 2.0f, 1, a0)) {
            g = &coll_output_megabot_us;
            if (g->moby != 0 && g->moby != a0) {
                damage_info_fill(&d, a0, 0x10001, 5.0f, a1 + 0x110);
                d.unk_18 = 5;
                d.oclass = a0->oclass;
                vec_sub_ba(&d.dir, g->moby + 0x10, &a0->position);
                d.dir.z = 0.0f;
                vec_set_length_us(&d.dir, &d.dir, 2.5000002f);
                d.dir.w = 5627.925f;
                d.flags |= 1;
                n = ball_damage_us(&pos, 2.0f, 0, a0, 0);
                for (k = 0; k < n; k++) {
                    c = ((struct Moby *)coll_touched_mobys_megabot[k])->pclass;
                    if (c != 0 && c[0x46] == 0x16) {
                        d.unk_1C = 9999.9f;
                    } else {
                        d.unk_1C = 5.0f;
                    }
                    damage_queue(coll_touched_mobys_megabot[k], &d);
                }
            }
        }
    }
}
/* localdecomp:end func_U_L06_00351DA0 */
