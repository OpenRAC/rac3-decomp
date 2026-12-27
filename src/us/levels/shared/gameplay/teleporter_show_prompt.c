#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L02_00318578 */
extern struct Hero hero_us;
extern u8 particle_type_textures_florana_us[];
extern u8 hero_volume_table_florana_us[];
extern void moby_random_volume_point(void *, void *, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);


/* Spawns 24 pairs of sprite particles at points taken from the hero's moby, moving along the
   pad's up axis. The strength at pvars +0x14 scales their speed and lifetime and grows a little
   on each call, up to 1. */
void teleporter_pad_hero_sparks_us(struct Moby *self, s32 *col) {
    vu0_q v[2];
    TeleporterShowPromptPvars *st;
    s32 i;
    s32 a;
    f32 f;
    struct Particle *p;
    struct Hero *h;
    TeleporterShowPromptFxTable *g;

    st = self->pvar;
    for (i = 0; i < 24; i++) {
        h = &hero_us;
        moby_random_volume_point(h->body_moby, hero_volume_table_florana_us, &v[0], 0, 0.0f);
        v[1] = *(vu0_q *)&self->matrix[2];
        vec_set_length_us(&v[1], &v[1], st->unk_14 * 0.033333335f);
        a = (s32)rand_range_signed_us(2.0f, 5.0f);
        f = rand_range_us(0.05f, 0.1f);
        particle_spawn_sprite_us(&v[0], &v[1], (s32)((f32)rand_int_us(20, 25) * st->unk_14), col[0], a, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.00083333335f, 1);
        a = -(a * 2);
        p = particle_spawn_sprite_us(&v[0], &v[1], (s32)((f32)rand_int_us(20, 25) * st->unk_14), col[1], a, 0x30, 0x30, f * 4.0f * 210000.0f, 4200.0f, -0.00083333335f, 0);
        if (p != 0) {
            g = particle_type_textures_florana_us;
            p->texture = *g->unk_D4;
        }
    }
    st->unk_14 = st->unk_14 + 0.029166669f;
    if (st->unk_14 > 1.0f) {
        st->unk_14 = 1.0f;
    }
}
/* localdecomp:end func_L02_00318578 */
