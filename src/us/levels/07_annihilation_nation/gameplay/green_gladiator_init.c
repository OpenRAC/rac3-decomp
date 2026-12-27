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
    struct GreenGladiatorRecord2 *p = &v->health;
    f32 factor = annihilation_mode_scale(mode);
    p->health = v->unk_34 * factor;
    v->health = p->health;
    p->unk_14 = v->unk_44 * factor;
    p->unk_15 = v->unk_45 * factor;
    p->unk_16 = v->unk_46 * factor;
    if (mode == 1 || mode == 3) moby_class_change(self, 0x1D8C, 0x195E);
    p->unk_28 = 20;
    p->unk_2A = 14;
    p->unk_10 = 1.25f;
    p->unk_0F = 0;
    p->unk_09 = 1;
    v->unk_80 = 5;
    v->unk_240 = 0xB0;
    v->unk_241 = 0x50;
    v->unk_242 = 0x80;
    v->unk_244 = v->unk_243 = 0xE0;
    v->unk_B8 = 255;
    v->unk_120 = 1.0f;
    v->unk_124 |= 1;
    v->unk_150 = 0.65f;
    v->unk_A4 = v->unk_A0 = 0.5f;
    v->unk_154 = v->unk_AC = 0.15f;
    v->unk_15C = v->unk_158 = 0.5f;
    v->unk_160 = 3.1415927f;
    v->unk_180 = 0.7853982f;
    v->unk_17C = 0.0027222224f;
    v->unk_184 = 0.2f;
    walker_set_params(self, 0.0013888889f, 0.03666667f, 0.0034906587f, 0.104719765f);
    v->unk_28D = 5;
    v->unk_498 = 0;
    v->unk_264 = 0;
    v->unk_494 = 0;
    v->unk_274 = green_gladiator_activate;
    v->unk_278 = green_gladiator_spawn;
    v->unk_27C = -1;
    v->unk_28F = 7;
    v->unk_260 = 0;
    green_gladiator_spawn(self);
}
/* localdecomp:end func_L07_003A38B8 */
