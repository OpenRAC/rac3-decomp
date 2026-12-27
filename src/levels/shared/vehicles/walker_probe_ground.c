#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/walker_probe_ground.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_vehicles_records.h"
#include "structs/globals_gameplay.h"
#include "structs/enemy.h"


/* declared by functions of L01_0045B538.c, which this file was cut from */
extern void walker_probe_ground(struct Moby *, struct WalkerRecord *, f32);
extern struct HitReaction *moby_reaction_vars(struct Moby *);

/* localdecomp:start func_L01_0045B6C8 */
#include "vu0.h"

typedef union {
    vu0_q q;
    f32 f[4];
} WalkerProbePoint;
extern struct CollResult coll_result;
extern f32 coll_hit_normal[];
extern s32 coll_line(WalkerProbePoint *, WalkerProbePoint *, s32, struct Moby *, s32);
extern s32 collision_hit_material(void);
extern void vec_set_length(f32 *, f32 *, f32);

/* from rac2-decomp's func_002B5BC0 (rac3 adds the ground-type re-probe) */
/* Probes the ground under a walker, from its step-up height down to depth below the moby (or to
   its step-down depth when depth is 0), and records the ground height, moby, material and
   normal. Ground materials 0 and 3 are probed a second time with an extra flag. */
void walker_probe_ground(struct Moby *moby, struct WalkerRecord *walker, f32 depth) {
    WalkerProbePoint top;
    WalkerProbePoint bottom;
    s32 flags;
    struct HitReaction *zone;

    top.q = *(vu0_q *)&moby->position;
    top.f[2] += walker->step_up + 0.1f;
    if (depth != 0.0f) {
        bottom.q = *(vu0_q *)&moby->position;
        bottom.f[2] -= depth;
    } else {
        bottom.q = *(vu0_q *)&moby->position;
        bottom.f[2] -= walker->step_down + 0.1f;
        /* flags is only set on this path, yet the re-probe below reads it on both. */
        flags = 2;
    }
    if (coll_line(&top, &bottom, 2, moby, 0)) {
        walker->ground_z = coll_result.pos.z;
        walker->ground_moby = (s32)coll_result.moby;
        walker->ground_surface = coll_result.surface;
        walker->ground_material = collision_hit_material();
        if (walker->ground_material != -1) {
            zone = moby_reaction_vars(moby);
            if (zone != 0 && zone->checks_ground != 0 && zone->lethal_materials != 0 &&
                ((zone->lethal_materials >> walker->ground_material) & 1)) {
                if (0.3f < moby->position.z - walker->ground_z) {
                    walker->ground_material = -1;
                    walker->ground_z = 0.0f;
                    walker->ground_moby = 0;
                    walker->ground_surface = 0;
                }
            } else if (walker->ground_material == 0 || walker->ground_material == 3) {
                if (coll_line(&top, &bottom, flags | 0x20, moby, 0)) {
                    walker->ground_z = coll_result.pos.z;
                    walker->ground_moby = (s32)coll_result.moby;
                    walker->ground_surface = coll_result.surface;
                    walker->ground_material = collision_hit_material();
                } else {
                    walker->ground_z = 0.0f;
                    walker->ground_moby = 0;
                    walker->ground_surface = 0;
                    walker->ground_material = -1;
                    qzero(&walker->ground_normal);
                }
            }
        }
        vec_set_length(&walker->ground_normal.x, coll_hit_normal, 1.0f);
    } else {
        walker->ground_z = 0.0f;
        walker->ground_moby = 0;
        walker->ground_surface = 0;
        walker->ground_material = -1;
        qzero(&walker->ground_normal);
    }
}
/* localdecomp:end func_L01_0045B6C8 */
