#include "common.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/kerwan_records.h"
#include "structs/gameplay_types.h"

typedef struct KerwanBreakableWreckClass {
    u8 pad00[0x10];
    s32 collision;
} KerwanBreakableWreckClass;

/* localdecomp:start func_L16_003E2518 */
extern int flutter_pieces_spawn(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, s32);

/* Forwards to `flutter_pieces_spawn` with fixed values 1.0, 0.3 and 0.013, passing on the moby,
   point, piece kinds, count, sizes and flags; callers use it to throw pieces from a point. */
void kerwan_breakable_flutter_pieces_throw(s32 moby, s32 point, s32 a2, s32 a3, s32 count, u8 a5, u8 a6, f32 f12, f32 f13) {
    flutter_pieces_spawn(moby, point, count, a6, a2, a3, 1.0f, 0.3f, 0.013f, f12, f13, a5);
}
/* localdecomp:end func_L16_003E2518 */

/* localdecomp:start func_L16_003E2578 */
extern void moby_class_bangles(u8 *, u16 *, u16 *);
extern s32 damage_queue_get(u8 *, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void kerwan_breakable_parts_damage(u8 *, s32);

/* Update of a damageable object with breakable parts: state 0 records its full part mask, part
   count and health, and state 1 applies any queued hit. */
void kerwan_breakable_parts_update(struct Moby *moby) {
    struct KerwanBreakablePartsVars *pvars;
    u16 part_mask;
    s32 part_count;
    s32 hit;
    s32 state;

    state = moby->state;
    pvars = moby->pvar;
    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                moby_class_bangles(moby, &part_mask, (u16 *)&part_count);
                moby->bangles = part_mask;
                pvars->unk_04 = pvars->unk_40;
                *(f32 *)pvars = (f32)*(s32 *)&pvars->unk_40;
                pvars->unk_36 = *(u16 *)&part_count;
                moby_set_state(moby, 1, -1);
            }
        }
    } else {
        hit = damage_queue_get(moby, 1, 1);
        if (hit != 0) {
            kerwan_breakable_parts_damage(moby, hit);
        }
    }
    moby->hit = 0xFF;
}
/* localdecomp:end func_L16_003E2578 */

/* localdecomp:start func_L16_003E2638 */
extern struct Moby *moby_spawn_at_moby(struct Moby *, s32, s32);
extern void kerwan_breakable_parts_shed(struct Moby *, KerwanBreakableHit *);

/* Subtracts a hit's damage from the object's health. While health and parts remain it sheds
   parts; otherwise it spawns moby 0x1C7B in its place, turns off its own collision and goes to
   state 2. */
void kerwan_breakable_parts_damage(u8 *moby_ptr, s32 hit_ptr) {
    struct Moby *moby = (struct Moby *)moby_ptr;
    KerwanBreakableHit *hit = (KerwanBreakableHit *)hit_ptr;
    f32 health;
    s32 id;
    struct Moby *wreck;

    health = **(f32 **)&moby->pvar - hit->unk_2C;
    **(f32 **)&moby->pvar = health;
    if (health > 0.0f && moby->bangles != 0) {
        kerwan_breakable_parts_shed(moby, hit);
        return;
    }
    id = 0x1C7B;
    wreck = moby_spawn_at_moby(moby, id, 0);
    if (wreck != 0) {
        KerwanBreakableWreckClass *s = wreck->pclass;
        u16 mode_flags = wreck->mode_flags;
        s32 collision = s->collision;
        mode_flags |= 1;
        wreck->collision = collision;
        wreck->mode_flags = mode_flags;
        wreck->in_view = 0;
    }
    moby->collision = 0;
    moby->bangles = 0;
    moby_set_state((u8 *)moby, 2, -1);
}
/* localdecomp:end func_L16_003E2638 */
