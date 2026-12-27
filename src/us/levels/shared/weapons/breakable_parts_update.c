#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_0035D6E0 */
typedef struct {
    /* 0x00 */ s32 mask;
    /* 0x04 */ s32 bits;
    /* 0x08 */ s32 hit;
    /* 0x0C */ f32 time;
} BreakablePart;
typedef struct {
    /* 0x000 */ s32 pad[0x90 / 4];
    /* 0x090 */ BreakablePart e[8];
} BreakablePartsVars;
extern void moby_set_state(void *, s32, s32);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage_us(void *, void *);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern s32 func_L05_003F6048(void);
extern void func_003BF4F8(void *, void *);
extern void small_blast_spawn_us(void *, void *, s32, f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void explosion_l04_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void moby_remove_us(void *);
extern void moby_colour_pulse_update_us(void *, void *);

/* Update for a moby made of breakable parts. Damage on a part's collision spheres lowers its
   health once the parts shielding it are gone; a broken part sets its bits and throws debris. The
   moby explodes when no parts remain, if pvars+0x83 is set. */
void breakable_parts_update_us(struct Moby *a0)
{
    struct BreakablePartsVars *q = a0->pvar;
    BreakablePartsVars *s = (BreakablePartsVars *)q;
    struct MobyHit *t;
    f32 f;
    s32 sh;
    s32 i;
    s32 j;
    s32 bit;
    vu0_v4 v;

    switch (a0->state) {
    case 0:
        a0->ray_coll = 0;
        a0->bangles = 0;
        for (i = 0; i < q->reaction.state; i++) {
            if (s->e[i].mask != 0 && 0.0f < s->e[i].time)
                a0->bangles |= 1 << i;
        }
        if (q->reaction.idle_ticks != 0)
            a0->mode_flags |= 0x8000;
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        t = damage_queue_get(a0, -1, 0);
        f = moby_hit_damage_us(a0, t);
        if (t != 0 && f != 0.0f) {
            sh = -1;
            if (coll_sphere_push(t, 0.1f, 1, t->attacker))
                sh = func_L05_003F6048();
            for (j = 0; j < q->reaction.state; j++) {
                if (!((s->e[j].mask >> sh) & 1))
                    continue;
                if (s->e[j].hit & a0->bangles)
                    continue;
                func_003BF4F8(a0, &q->reaction);
                s->e[j].time -= t->damage;
                if (s->e[j].time <= 0.0f) {
                    s->e[j].time = 0.0f;
                    a0->ray_coll |= s->e[j].bits;
                    small_blast_spawn_us(a0, t, -1, 0.5f, 13.0f);
                    if ((s8)q->reaction.heavy_hit_sequence != -1)
                        moby_play_sound_us((s8)q->reaction.heavy_hit_sequence, 0, a0);
                    vec_set_length_us(&v, &t->momentum, 0.0666666701f);
                    bit = 1 << j;
                    crate_debris_spawn_us(a0, bit, &v, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                    a0->bangles &= ~bit;
                    while (q->reaction.state != 0 && s->e[q->reaction.state - 1].time == 0.0f)
                        q->reaction.state--;
                }
                a0->hit = 0xFF;
                break;
            }
        }
        a0->hit = 0xFF;
        if (q->reaction.state == 0 && q->reaction.unk_13 != 0) {
            if ((s8)q->reaction.light_hit_sequence != -1)
                moby_play_sound_us((s8)q->reaction.light_hit_sequence, 0, a0);
            explosion_l04_spawn_us(&a0->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.0f, 20.0f, 1, 1, 0, 0);
            moby_remove_us(a0);
            return;
        }
        break;
    case 2:
        break;
    }
    moby_colour_pulse_update_us(a0, &q->reaction);
}
/* localdecomp:end func_L05_0035D6E0 */
