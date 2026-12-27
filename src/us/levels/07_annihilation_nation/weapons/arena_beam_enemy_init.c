#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `arena_beam_enemy_init` in
 * src/levels/07_annihilation_nation/weapons/arena_beam_enemy_update.c. Constants changed from PAL
 * to NTSC-U: 0.00392 -> 0.00272222; 0.0014 -> 0.000972222; 0.07 -> 0.0583333; 0.00502655 ->
 * 0.00349066; 0.125664 -> 0.10472.
 */
/* localdecomp:start func_L07_003A89E8 */
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
void arena_beam_enemy_reset(void *);
void arena_beam_enemy_activate(void *);

/* Initializes the beam enemy: scales health and damage by the arena mode (changing class in modes
   1 and 3), sets its movement and reaction tuning and its activate and reset callbacks, then
   resets it. */
void arena_beam_enemy_init_us(struct Moby *self) {
    struct ArenaBeamEnemyRecord *v = self->pvar;
    s32 mode = arena_get_mode();
    struct ArenaBeamEnemyHealthBlock *p = &v->unk_30;
    f32 factor = annihilation_mode_scale(mode);
    p->health = v->unk_34 * factor;
    v->unk_30 = p->health;
    p->unk_14 = v->unk_44 * factor;
    p->unk_15 = v->unk_45 * factor;
    p->unk_16 = v->unk_46 * factor;
    if (mode == 1 || mode == 3) moby_class_change(self, 0x1D8A, 0x19BD);
    p->unk_28 = 20;
    p->unk_2A = 14;
    p->unk_10 = 1.0f;
    p->unk_0F = 0;
    p->unk_09 = 0;
    v->unk_A0 = 1.0f;
    v->unk_A4 = 0.5f;
    v->unk_AC = 0.15f;
    v->unk_158 = 0.5f;
    v->unk_B8 = 255;
    v->unk_80 = 5;
    v->unk_120 = 1.0f;
    v->unk_124 |= 1;
    v->unk_150 = 0.9749999642372131f;
    v->unk_154 = 0.15f;
    v->unk_15C = 0.5f;
    v->unk_160 = 3.1415927f;
    v->unk_180 = 0.7853982f;
    v->unk_17C = 0.00272222236f;
    v->unk_23C = 0;
    (*(void (**)(void *))&v->unk_244) = arena_beam_enemy_activate;
    (*(void (**)(void *))&v->unk_248) = arena_beam_enemy_reset;
    v->unk_25D = 1;
    v->unk_24C = -1;
    v->unk_25F = 7;
    walker_set_params(self, 0.000972222246f, 0.0583333373f, 0.00349065871f, 0.104719765f);
    arena_beam_enemy_reset(self);
}
/* localdecomp:end func_L07_003A89E8 */
