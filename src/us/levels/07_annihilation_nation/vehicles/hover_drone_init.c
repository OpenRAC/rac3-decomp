#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "structs/annihilation_nation_records.h"
#include "vu0.h"

/* localdecomp:start func_L07_003E0FC0 */

extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern void hover_drone_deactivate(struct HoverDroneRecord3 *);
extern s32 hover_drone_destroyed_count;

/* Initialises a moby's data block: copies its position and rotation, sets a random angle and random
 * rates, writes spring constants and limits (+/-2.2), then calls `hover_drone_deactivate`. */
void hover_drone_init_us(struct HoverDroneRecord3 *a0) {
    struct HoverDroneRecord2 *s = a0->pvar;
    struct HoverDroneRecord *p;
    s32 t;

    s->position = a0->unk_10;
    s->rotation = a0->rotation;
    s->unk_220 = a0->unk_10;
    s->angle = rand_angle_us();
    s->unk_278 = rand_range_us(DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(240.0f) * NTSC_FRAME_TIME);
    s->unk_27C = rand_range_us(0.35f, 0.65f);
    p = &s->walker.radius;
    t = p->radius;
    hover_drone_destroyed_count = 0;
    p->unk_20 = 0.0013888889f;
    p->unk_28 = 0.16666667f;
    p->radius = t | 0x414;
    p->unk_24 = 0.0013888889f;
    p->unk_1C = DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME;
    p->unk_14 = DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME;
    p->unk_18 = DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME;
    s->walker.radius = 2.2f;
    p->unk_04 = -2.2f;
    hover_drone_deactivate(a0);
}
/* localdecomp:end func_L07_003E0FC0 */
