#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `green_gladiator_init` in
 * src/levels/07_annihilation_nation/gameplay/green_gladiator_update.c, with regional timing
 * constants.
 */
/* localdecomp:start func_L07_003A38B8 */
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void green_gladiator_spawn(void *);
extern void green_gladiator_activate(void *);

/* Sets up the gladiator's pvars: scales health and damages by the arena mode's multiplier,
   switches to class 0x1D8C in modes 1 and 3, sets movement limits and callbacks, then resets it.
   */
void green_gladiator_init_us(struct Moby *self) {
    struct GreenGladiatorRecord *v = self->pvar;
    s32 mode = arena_get_mode();
    struct GreenGladiatorRecord2 *p = &v->damage_record.health;
    f32 factor = annihilation_mode_scale(mode);
    p->health = v->damage_record.max_health * factor;
    v->damage_record.health = p->health;
    p->unk_14 = v->damage_record.damage * factor;
    p->unk_15 = v->damage_record.damage2 * factor;
    p->unk_16 = v->damage_record.damage3 * factor;
    if (mode == 1 || mode == 3) moby_class_change(self, 0x1D8C, 0x195E);
    p->unk_28 = 20;
    p->unk_2A = 14;
    p->unk_10 = 1.25f;
    p->unk_0F = 0;
    p->unk_09 = 1;
    v->reaction.state = 5;
    v->unk_240 = 0xB0;
    v->unk_241 = 0x50;
    v->unk_242 = 0x80;
    v->unk_244 = v->unk_243 = 0xE0;
    v->reaction.behavior = 255;
    v->reaction.ground_snap = 1.0f;
    v->reaction.guard_flags |= 1;
    v->walker.radius = 0.65f;
    v->reaction.probe_offset = v->reaction.probe_range = 0.5f;
    v->walker.clearance = v->reaction.repel = 0.15f;
    v->walker.step_down = v->walker.step_up = 0.5f;
    v->walker.max_slope = DEG_TO_RAD(180.0f);
    v->walker.turn_limit = DEG_TO_RAD(45.0f);
    v->walker.gravity = 0.0027222224f;
    v->walker.stop_distance = 0.2f;
    walker_set_params(self, 0.0013888889f, 0.03666667f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    v->unk_28D = 5;
    v->rope = 0;
    v->unk_264 = 0;
    v->item_in_hand = 0;
    v->unk_274 = green_gladiator_activate;
    v->unk_278 = green_gladiator_spawn;
    v->unk_27C = -1;
    v->unk_28F = 7;
    v->unk_260 = 0;
    green_gladiator_spawn(self);
}
/* localdecomp:end func_L07_003A38B8 */
