#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L39_005515E8 */
void sniper_shot_draw_mp(struct Moby *);
extern s32 sniper_trail_update_mp(struct Moby *);
extern s32 sniper_beam_update_mp(struct Moby *);
extern void moby_remove(struct Moby *);
extern void draw_callback_add(void *, struct Moby *);

/* Advances the shot's trail and beam and queues their drawing; once both have faded and the shot
   has ended (state 2), removes the moby. */
void sniper_shot_effects_update_mp(struct Moby *moby) {
    s32 trail_alive = sniper_trail_update_mp(moby);
    s32 beam_alive = sniper_beam_update_mp(moby);
    if (trail_alive == 0 && beam_alive == 0) {
        if (moby->state == 2) {
            moby_remove(moby);
        }
    } else {
        draw_callback_add(sniper_shot_draw_mp, moby);
    }
}
/* localdecomp:end func_L39_005515E8 */

/* localdecomp:start func_L39_00551660 */
void sniper_trail_draw_mp(void);
void sniper_beam_draw_mp(void *);

/* Draw callback of a live shot: draws its ribbon trail and its beam. Skips mobys in state 0xFE
   or 0xFD. */
void sniper_shot_draw_mp(struct Moby *moby) {
    if (moby != 0) {
        u8 state = moby->state;
        if (state != 0xFE) {
            if (state == 0xFD) {
                return;
            }
            sniper_trail_draw_mp();
            sniper_beam_draw_mp(moby);
        }
    }
}
/* localdecomp:end func_L39_00551660 */

/* localdecomp:start func_L39_005516B0 */

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    f32 angle;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
} SniperTrailPoint;

extern u8 sniper_trail_points_mp[];
extern void sniper_trail_place_point_mp(u8 *rec, s32 index);
extern f32 angle_wrap(f32);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} SniperShotEffectsUpdateMpOffset;


/* Appends a point to the shot's trail at the given position, with a starting angle that follows
   its index, a random spin and drift, and radius 0.25. */
void sniper_trail_add_point_mp(struct Moby *moby, vu0_q *point) {
    struct SniperVars *shot = moby->pvar;
    s32 index = shot->count;
    s32 slot = shot->slot;
    s32 offset;
    SniperTrailPoint *rec;
    f32 angle;

    offset = slot * 0x12C0 + index * 0x30;
    *(vu0_q *)&((SniperShotEffectsUpdateMpOffset *)(sniper_trail_points_mp + offset))->unk_10 = *point;
    angle = angle_wrap((f32)index * 0.69813168f);
    offset = slot * 0x12C0;
    rec = (SniperTrailPoint *)(sniper_trail_points_mp + (index * 0x30 + offset));
    rec->angle = angle;
    /* BUG: both limits are the same, so this is always 3.0. */
    rec->unk_28 = rand_range_mp(3.0f, 3.0f) * 0.017453292f;
    rec->unk_24 = 0.25f;
    rec->unk_2C = rand_range_signed_mp(0.01f, 0.2f) * 0.020000001f;
    sniper_trail_place_point_mp(sniper_trail_points_mp + offset, index);
    shot->count += 1;
}
/* localdecomp:end func_L39_005516B0 */
