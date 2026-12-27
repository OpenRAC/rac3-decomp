#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
extern void vec_scale_us(void *, void *, f32);

/* localdecomp:start func_L39_00544D38 */
#include "vu0.h"

extern f32 hover_bomb_gravity_us;
__asm__(".extern D_L39_0024AFDC, 4");
extern void moby_point_position_us(void *, s32, void *);
extern f32 vec_length_us(void *);
extern u8 *moby_1099_piece_spawn_us(void *, void *, void *, void *, s32, u32);
extern s32 shot_event_send_us(void *, s32, void *, s32, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ s32 unk_74;
} HoverVehicleDropBombVarsView;


/* Drops a bomb from a vehicle's gunner seat onto a target, alternating between points 13 and 14
   and choosing the horizontal speed so that it lands there under gravity. A local shot
   (shooter_id -1) also sends the network event and starts the cooldown. */
void hover_vehicle_drop_bomb_us(struct Moby *o, u8 *v, u32 t) {
    struct HoverVehicleDropBombRecord *ex;
    struct Moby *r;
    f32 p[4] __attribute__((aligned(16)));
    f32 d[4] __attribute__((aligned(16)));
    f32 f;
    f32 spd;
    f32 s;
    f32 *dp;

    ex = o->pvar;
    if ((s32)((struct HoverVehicleDropBombRecord2 *)ex->unk_384)->unk_2DC != 0) {
        moby_point_position_us(o, ex->unk_381 + 0xD, p);
        f = p[2] - ((vu0_v4 *) v)->z;
        vec_sub_ba(d, v, p);
        d[2] = 0.0f;
        spd = sqrt_asm((f + f) / hover_bomb_gravity_us);
        f = vec_length_us(d);
        s = f / spd;
        if (0.0f < f) {
            s = s / f;
            vec_scale_us(d, d, s);
        } else {
            qzero(d);
        }
        r = moby_1099_piece_spawn_us(o, ((struct HoverVehicleDropBombRecord2 *)ex->unk_384)->unk_2DC, p, d, 1, t);
        if (r != 0) {
            if (t == 0xFFFFFFFF) {
                if ((s32)((struct HoverVehicleDropBombRecord2 *)ex->unk_384)->unk_2DC != 0) {
                    ((HoverVehicleDropBombVarsView *)r->pvar)->unk_74 = shot_event_send_us(((struct HoverVehicleDropBombRecord2 *)ex->unk_384)->unk_2DC, 9, r, 0, v);
                }
                ex->unk_3B8 = 0x2D;
            }
            ex->unk_381 ^= 1;
        }
    }
}
/* localdecomp:end func_L39_00544D38 */
