#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L19_00323000 */
__asm__(".extern D_L19_001DF71C, 4");
__asm__(".extern D_L19_001DF800, 4");
extern struct Moby *moby_array;
extern Cuboid *cuboids;
extern s32 hero_max_health[];
extern u8 *coll_hit_moby[];
extern u8 sound_slots_base[];
extern u8 zero_vector[8];
extern char jagged_curve_params_thran[] __attribute__((section(".sdata")));
extern void moby_remove(void *);
extern void vec_scale(void *, void *, f32);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern void fx_curve_wobble_init(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, struct Moby *);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void curve_handles_wobble(void *, void *);
extern void draw_callback_add(void *, void *);
extern int lightning_barrier_draw(struct Moby *a);
extern s32 timer_tick(void *);
extern s32 damage_scale_for_armor(s32 a);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);

/* Update of a damaging beam between two points, each a moby or a cuboid: draws jagged curves and
   sparkles between them, loops a sound, and tests a collision line whose damage grows with the
   hero's maximum health, with a sound at most every 17 frames on a hit. */
void lightning_barrier_update(struct Moby *moby) {
    struct LightningBarrierVars *pvars = moby->pvar;
    vu0_v4 middle;
    struct SoundSlot *slot;

    switch (moby->state) {
    case 0:
        if (pvars->moby_a != -1)
            pvars->end_a = moby_array[pvars->moby_a].position;
        else if (pvars->cuboid_a != -1)
            pvars->end_a = cuboids[pvars->cuboid_a].position;
        else
            pvars->end_a = moby->position;
        if (pvars->moby_b != -1)
            pvars->end_b = moby_array[pvars->moby_b].position;
        else if (pvars->cuboid_b != -1)
            pvars->end_b = cuboids[pvars->cuboid_b].position;
        else {
            moby_remove(moby);
            return;
        }
        vec_add_ba(&middle, &pvars->end_a, &pvars->end_b);
        vec_scale(&middle, &middle, 0.5f);
        moby->position = middle;
        refresh_moby_spatial_bounds_from_basis(moby);
        moby->in_view = 0;
        moby->mode_flags |= 1;
        pvars->unk_90 = -1;
        pvars->curve_start = pvars->end_a;
        pvars->curve_end = pvars->end_b;
        pvars->unk_98 = (pvars->unk_33 << 24) | (pvars->unk_32 << 16) | (pvars->unk_31 << 8) | pvars->unk_30;
        pvars->unk_9C = (pvars->unk_33 << 24) | (pvars->unk_32 << 16) | (pvars->unk_31 << 8) | pvars->unk_30;
        pvars->unk_94 = -1;
        fx_curve_wobble_init(&pvars->curve_start, jagged_curve_params_thran);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (pvars->sound_slot == -1 || (slot = sound_slots_base + (pvars->sound_slot << 7), slot->owner != moby) || slot->state == 0)
            pvars->sound_slot = moby_play_sound(0, 4, moby);
        particle_spawn_sparkle(&pvars->end_a, 1, 1.0f, 1.0f, (pvars->unk_33 << 24) | (pvars->unk_32 << 16) | (pvars->unk_31 << 8) | pvars->unk_30,
                          0, 0, zero_vector, 0.0f, 0);
        particle_spawn_sparkle(&pvars->end_b, 1, 1.0f, 1.0f, (pvars->unk_33 << 24) | (pvars->unk_32 << 16) | (pvars->unk_31 << 8) | pvars->unk_30,
                          0, 0, zero_vector, 0.0f, 0);
        curve_handles_wobble(&pvars->curve_start, jagged_curve_params_thran);
        draw_callback_add(lightning_barrier_draw, moby);
        timer_tick(&pvars->hit_sound_timer);
        if (coll_line_damage(moby, &pvars->end_a, &pvars->end_b, 0x410001, 0, 1, 0,
                              (f32)damage_scale_for_armor(hero_max_health[0] / 5 + 1), 1.0f) != 0
            && coll_hit_moby[0] != 0 && pvars->hit_sound_timer <= 0) {
            moby_play_sound(1, 0, moby);
            pvars->hit_sound_timer = 0x11;
        }
        break;
    }
}
/* localdecomp:end func_L19_00323000 */

/* localdecomp:start func_L19_00323398 */
extern int jagged_curve_draw(void *, void *);
/* Draw callback for the beam above: draws the jagged curve stored at pvars +0x70. */
int lightning_barrier_draw(struct Moby *moby)
{
    return jagged_curve_draw((s8 *)moby->pvar + 0x70, jagged_curve_params_thran);
}
/* localdecomp:end func_L19_00323398 */
