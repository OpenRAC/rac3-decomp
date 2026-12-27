#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_render.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* localdecomp:start func_L08_003C50F0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u8 *unk_10;
} S_003C73B8;
__asm__(".extern D_L08_001DE8B8, 4");
__asm__(".extern D_L08_001DE8BC, 4");
__asm__(".extern D_L08_001DE8C0, 4");
__asm__(".extern D_L08_001DE8C4, 4");
__asm__(".extern D_L08_001DE8C8, 4");
__asm__(".extern D_L08_001DE8CC, 4");
__asm__(".extern D_L08_001DE8D0, 4");
__asm__(".extern D_L08_001DE8D4, 4");
__asm__(".extern D_L08_001DE8D8, 4");
__asm__(".extern D_L08_001DE8DC, 4");
__asm__(".extern D_L08_001DE8E0, 4");
extern s32 sprite_jet_sprites_per_frame_us;
extern s32 sprite_jet_sprite_life_ticks_us;
extern s32 sprite_jet_glare_life_ticks_us;
extern s32 sprite_jet_sprite_color_us;
extern s32 sprite_jet_sprite_end_color_us;
extern s32 sprite_jet_sprite_alt_color_us;
extern f32 sprite_jet_sprite_start_size_us;
extern f32 sprite_jet_sprite_end_size_us;
extern f32 sprite_jet_spread_us;
extern f32 sprite_jet_sprite_speed_us;
extern f32 sprite_jet_sprite_gravity_us;
extern S_003C73B8 D_L08_0021EB18_003C50F0;
extern void rand_direction_us(void *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void particle_spawn_glare_us(void *, void *, s32, f32);

/* Emits one frame of spinning sprites around a point, thrown in random directions on top of a
   base velocity and fading in over the first 50 counts of pvars +0x10; about one call in six also
   throws a glare. */
void sprite_jet_emit_us(struct Moby *m, vu0_v4 *a, vu0_v4 *b) {
    vu0_v4 pos;
    vu0_v4 vel;
    struct SpriteJetEmitVars *p;
    s32 i;
    s32 col;
    u8 alpha;
    f32 t;
    struct Particle *e;

    p = m->pvar;
    pos = *a;
    if (p->unk_10 < 50) {
        alpha = (p->unk_10 * 127.0f) / 50.0f;
    } else {
        alpha = 127;
    }
    for (i = 0; i < sprite_jet_sprites_per_frame_us; i++) {
        t = sprite_jet_spread_us * p->unk_14;
        rand_direction_us(&vel, t * 0.5f, t);
        vec_add_ab(&vel, &vel, b);
        vec_set_length_us(&vel, &vel, rand_range_us(sprite_jet_sprite_speed_us * 0.5f, sprite_jet_sprite_speed_us) * 0.016666668f);
        if (rand_below_us(4) != 0) {
            col = sprite_jet_sprite_alt_color_us;
        } else {
            col = sprite_jet_sprite_color_us;
        }
        col |= alpha << 24;
        e = particle_spawn_spinning_sprite(&pos, &vel, sprite_jet_sprite_life_ticks_us, rand_int_us(-2, 2), col, sprite_jet_sprite_end_color_us,
                              sprite_jet_sprite_start_size_us * 210000.0f, sprite_jet_sprite_end_size_us * 210000.0f,
                              rand_range_us(sprite_jet_sprite_gravity_us * 0.3f, sprite_jet_sprite_gravity_us), 0);
        if (e != 0) {
            e->texture = *D_L08_0021EB18_003C50F0.unk_10;
            e->blend = rand_below_us(2) ? 0x48 : 0x44;
        }
    }
    if (rand_below_us(6) == 0) {
        particle_spawn_glare_us(&pos, &vel, rand_int_us(sprite_jet_glare_life_ticks_us - 5, sprite_jet_glare_life_ticks_us), rand_range_us(40.0f, 80.0f) * 0.00027777778f);
    }
}
/* localdecomp:end func_L08_003C50F0 */
