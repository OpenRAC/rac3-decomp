#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003BC088 */
extern void moby_set_class(struct Moby *moby, s32 class_id);
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void arena_blade_enemy_reset(void *);

/* Initialises a walker moby: sets its class to 0x19BE (and an extra class for some variants), fills
 * its data block with tuning constants and the starting position, calls walker_set_params and
 * `arena_blade_enemy_reset`. */
void arena_blade_enemy_init_us(struct Moby *a0) {
    struct ArenaBladeEnemyVars *p;
    struct ArenaBladeEnemyStats *r;
    struct ArenaBladeEnemyHitConfig *q;
    s32 k;
    f32 s;

    p = a0->pvar;
    moby_set_class(a0, 0x19BE);
    r = &p->damage;
    k = arena_get_mode();
    s = annihilation_mode_scale(k);
    r->health = (f32)p->damage.max_health * s;
    p->damage.health = (f32)r->health;
    r->unk_14 = (f32)p->damage.damage * s;
    r->unk_15 = (f32)p->damage.damage2 * s;
    r->unk_16 = (f32)p->damage.damage3 * s;
    if (k == 1 || k == 3) {
        moby_class_change(a0, 0x1D89, 0x19BE);
    }
    r->unk_28 = 0x14; r->unk_2A = 0xE; r->unk_10 = 1.0f; r->unk_0F = 0; r->unk_09 = 0;
    q = &p->reaction;
    q->unk_48 = 0xFF; q->unk_10 = 8; q->unk_3C = 0.15f; q->unk_58 = 0.35f; q->unk_30 = 1.0f; q->unk_34 = 0.5f; q->unk_B0 = 1.0f; q->unk_5C = 0.5f; q->unk_A8 = 0; q->unk_77 = 1;
    p->walker_radius = 1.0f; p->clearance = 0.3f; p->max_slope = DEG_TO_RAD(90.0f); p->turn_limit = DEG_TO_RAD(14.0f); p->gravity = 0.0027222224f; p->unk_23C = 0; p->step_up = 0.5f; p->step_down = 0.5f; p->stop_distance = 0.5f; p->timer_4F6 = 0;
    p->position = a0->position;
    p->rotation = a0->rotation;
    walker_set_params(a0, 0.0013888889f, 0.083333336f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    arena_blade_enemy_reset(a0);
}
/* localdecomp:end func_L07_003BC088 */
