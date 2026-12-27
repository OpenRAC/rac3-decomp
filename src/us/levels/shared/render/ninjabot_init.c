#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_render.h"
#include "structs/moby.h"

#include "vu0.h"
extern s32 rand_below_us(s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
#include "vu0.h"
extern s32 ninjabot_init_us(struct Moby *);

/* localdecomp:start func_L06_0034ECC8 */
extern void moby_set_variant_colors(void *);
extern void moby_sounds_stop(void *, s32);
/* Sets up a new Ninjabot: remembers its start position, fills in its hit reaction and movement
   settings, gives it 20 health if none is set, picks at random one of three values for +0x176
   (255 makes it blow up as soon as its health runs out), and chooses the starting state from the
   flags in its pvars. Returns 0. */
s32 ninjabot_init_us(struct Moby *a) {
    struct NinjabotVars *d = a->pvar;
    { vu0_q t = *(vu0_q *)&a->position;
      *(vu0_q *)&d->unk_910 = t;
      d->unk_170 = 41; }
    d->unk_190 = 0.5f;
    d->unk_1A8 = 3;
    d->unk_194 = 0.5f;
    d->unk_19C = 0.15f;
    d->unk_171 = 22;
    d->unk_172 = 24;
    d->unk_176 = 26;
    if (!rand_below_us(3)) d->unk_176 = 25;
    else if (!rand_below_us(2)) d->unk_176 = 255;
    if (d->unk_176 == 25) {
        d->unk_1D3 = 12; d->unk_1D2 = 7;
        d->unk_17C = 0.9166666865f;
        d->unk_180 = 0.21666668f;
        d->unk_184 = 0.21666668f;
        d->unk_188 = 0.21666668f;
    }
    d->unk_AC = d->unk_97C;
    d->unk_1D7 = 1; d->unk_1A9 = 1;
    d->unk_70 = 0.65f; d->unk_74 = 0.2f;
    d->unk_78 = 0.5f; d->unk_7C = 1.5f;
    d->unk_80 = 1.5184364f; d->unk_A0 = 0.34906584f;
    d->unk_9C = 0.0027222223f;
    walker_set_params(a, 0.005f, 0.13333334f, 0.0069813174f, 0.20943953f);
    d->damage.unk_28 = 20; d->damage.unk_2A = 14;
    if (!d->damage.max_health) { d->damage.max_health = 20; d->damage.health = 20.0f; }
    d->damage.life_state = 1; d->damage.unk_09 = 0; d->damage.unk_0F = 0; d->damage.aim_height = 1.0f;
    moby_set_variant_colors(a);
    d->unk_934 = -1;
    moby_set_state(a, 1, 0);
    if (a->cur_seq) moby_anim_blend_us(a, 0, 0, 0);
    if (d->unk_94C) {
        moby_set_state(a, 31, -1);
        if (a->cur_seq != 5) moby_anim_blend_us(a, 5, 0, 4);
    }
    if (d->unk_954) {
        if (a->cur_seq != 6) moby_anim_blend_us(a, 6, 0, 6);
        moby_set_state(a, 4, -1);
    }
    if (d->unk_950 != -1) {
        moby_set_state(a, 5, -1);
        if (a->cur_seq != 6) moby_anim_blend_us(a, 6, 0, 10);
    }
    if (d->unk_958) {
        a->collision = 0;
        a->mode_flags = (a->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(a, 1);
        moby_set_state(a, 37, 5);
    }
    return 0;
}
/* localdecomp:end func_L06_0034ECC8 */
