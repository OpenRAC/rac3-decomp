#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"

/* NTSC-U version of `lightning_barrier_update`. Constants changed from PAL to NTSC-U: 17 -> 20. */
#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L19_003227E8 */
__asm__(".extern D_L19_001DF71C_003227E8, 4");
__asm__(".extern D_L19_001DF800_003227E8, 4");
extern struct Moby *D_L19_001DF71C_003227E8;
extern Cuboid *D_L19_001DF800_003227E8;
extern s32 hero_max_health_us[];
extern u8 *D_L19_001E8E58_003227E8[];
extern u8 sound_slots_base_us[];
extern u8 D_L19_001D66F0_003227E8[8];
extern char D_L19_001D64E0_003227E8[] __attribute__((section(".sdata")));
extern void moby_remove_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);
extern void fx_curve_wobble_init_us(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, struct Moby *);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void curve_handles_wobble(void *, void *);
extern void draw_callback_add(void *, void *);
extern int lightning_barrier_draw(char *a);
extern s32 timer_tick_us(void *);
extern s32 damage_scale_for_armor(s32 a);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);

/* Steps a beam moby between two endpoints taken from tables or the moby: on spawn it sets its
 * midpoint and colour, then keeps a looping sound and spawns sparkle particles at both ends. */
void lightning_barrier_update_us(struct Moby *obj) {
    struct LightningBarrierVars *v = obj->pvar;
    vu0_v4 m;
    struct SoundSlot *s;

    switch (obj->state) {
    case 0:
        if (v->moby_a != -1)
            v->end_a = D_L19_001DF71C_003227E8[v->moby_a].position;
        else if (v->cuboid_a != -1)
            v->end_a = D_L19_001DF800_003227E8[v->cuboid_a].position;
        else
            v->end_a = obj->position;
        if (v->moby_b != -1)
            v->end_b = D_L19_001DF71C_003227E8[v->moby_b].position;
        else if (v->cuboid_b != -1)
            v->end_b = D_L19_001DF800_003227E8[v->cuboid_b].position;
        else {
            moby_remove_us(obj);
            return;
        }
        vec_add_ba(&m, &v->end_a, &v->end_b);
        vec_scale_us(&m, &m, 0.5f);
        obj->position = m;
        refresh_moby_spatial_bounds_from_basis_us(obj);
        obj->in_view = 0;
        obj->mode_flags |= 1;
        v->unk_90 = -1;
        v->curve_start = v->end_a;
        v->curve_end = v->end_b;
        v->unk_98 = (v->unk_33 << 24) | (v->unk_32 << 16) | (v->unk_31 << 8) | v->unk_30;
        v->unk_9C = (v->unk_33 << 24) | (v->unk_32 << 16) | (v->unk_31 << 8) | v->unk_30;
        v->unk_94 = -1;
        fx_curve_wobble_init_us(&v->curve_start, D_L19_001D64E0_003227E8);
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (v->sound_slot == -1 || (s = sound_slots_base_us + (v->sound_slot << 7), s->owner != obj) || s->state == 0)
            v->sound_slot = moby_play_sound_us(0, 4, obj);
        particle_spawn_sparkle(&v->end_a, 1, 1.0f, 1.0f, (v->unk_33 << 24) | (v->unk_32 << 16) | (v->unk_31 << 8) | v->unk_30,
                          0, 0, D_L19_001D66F0_003227E8, 0.0f, 0);
        particle_spawn_sparkle(&v->end_b, 1, 1.0f, 1.0f, (v->unk_33 << 24) | (v->unk_32 << 16) | (v->unk_31 << 8) | v->unk_30,
                          0, 0, D_L19_001D66F0_003227E8, 0.0f, 0);
        curve_handles_wobble(&v->curve_start, D_L19_001D64E0_003227E8);
        draw_callback_add(lightning_barrier_draw, obj);
        timer_tick_us(&v->hit_sound_timer);
        if (coll_line_damage(obj, &v->end_a, &v->end_b, 0x410001, 0, 1, 0,
                              (f32)damage_scale_for_armor(hero_max_health_us[0] / 5 + 1), 1.0f) != 0
            && D_L19_001E8E58_003227E8[0] != 0 && v->hit_sound_timer <= 0) {
            moby_play_sound_us(1, 0, obj);
            v->hit_sound_timer = 0x14;
        }
        break;
    }
}
/* localdecomp:end func_L19_003227E8 */
