#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `arena_trail_enemy_init`. Constants changed from PAL to NTSC-U: 0.00392 ->
 * 0.00272222; 0.0014 -> 0.000972222; 0.07 -> 0.0583333; 0.00502655 -> 0.00349066; 0.125664 ->
 * 0.10472.
 */
/* localdecomp:start func_L07_003AAA78 */
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
void arena_trail_enemy_reset(void *);
void arena_trail_enemy_activate(void *);

/* Initializes the trail enemy: scales health and damage by the arena mode (changing class in
   modes 1 and 3), sets its movement and reaction tuning and its activate and reset callbacks,
   then resets it. */
void arena_trail_enemy_init_us(struct Moby *self) {
    struct ArenaTrailEnemyRecord *v = self->pvar;
    s32 mode = arena_get_mode();
    struct ArenaTrailEnemyHealthBlock *p = &v->damage.health;
    f32 factor = annihilation_mode_scale(mode);
    p->health = v->damage.max_health * factor;
    v->damage.health = p->health;
    p->unk_14 = v->damage.damage * factor;
    p->unk_15 = v->damage.damage2 * factor;
    p->unk_16 = v->damage.damage3 * factor;
    if (mode == 1 || mode == 3) moby_class_change(self, 0x1D89, 0x19BE);
    p->unk_28 = 20;
    p->unk_2A = 14;
    p->unk_10 = 1.0f;
    p->unk_0F = 0;
    p->unk_09 = 0;
    v->reaction.probe_range = 1.0f;
    v->reaction.probe_offset = 0.5f;
    v->reaction.repel = 0.15f;
    v->step_up = 0.5f;
    v->reaction.behavior = 255;
    v->reaction.state = 5;
    v->reaction.ground_snap = 1.0f;
    v->reaction.guard_flags |= 1;
    v->walker_radius = 0.9749999642372131f;
    v->clearance = 0.15f;
    v->step_down = 0.5f;
    v->max_slope = DEG_TO_RAD(180.0f);
    v->turn_limit = DEG_TO_RAD(45.0f);
    v->gravity = 0.00272222236f;
    v->unk_23C = 0;
    (*(void (**)(void *))&v->unk_244) = arena_trail_enemy_activate;
    (*(void (**)(void *))&v->unk_248) = arena_trail_enemy_reset;
    v->unk_25D = 0;
    v->unk_24C = -1;
    v->unk_25F = 7;
    v->timer = 0;
    walker_set_params(self, 0.000972222246f, 0.0583333373f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    arena_trail_enemy_reset(self);
}
/* localdecomp:end func_L07_003AAA78 */
