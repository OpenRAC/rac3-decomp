#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/pad.h"
extern struct Pad *hero_pad_us;
extern void obani_laser_beam_draw_us(struct Moby *);
extern void moby_set_triggered(void *, s32);

/* localdecomp:start func_L11_00350058 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u8 *m;
    /* 0x1C */ u8 pad1C[4];
    /* 0x20 */ vu0_v4 pos;
} LaserCollHit;
extern LaserCollHit D_L11_001E84C0_00350058;
extern u8 D_L11_001D66B0_00350058[8];
extern u8 *D_L11_0021E558_00350058[];
extern struct Hero hero_us;
extern vu0_v4 hero_position_us;
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void fx_beam(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void hero_teleport(void *, void *, s32, s32);
extern u8 *redirected_beam_spawn();
extern struct Particle *particle_spawn_darkening_smoke_us(void *, void *, s32, f32);
extern struct Particle *particle_spawn_ranged_ember_smoke_us(void *, void *, s32, s32, f32);
extern void particle_spawn_ash_flake_us(void *, void *, s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x100];
    /* 0x100 */ vu0_v4 unk_100;
} ObaniLaserBeamDrawVars;


/* Draws and traces the laser from the emitter towards its target, up to 16 segments. Mirrors
   redirect it, a redirected segment moby continues it, a receiver is triggered, and a wall makes
   sparks. When it hits the hero while the button with pad bit 0x20 is down and he has a gadget
   out, the gadget sends it on in the direction it points. */
void obani_laser_beam_draw_us(struct Moby *a0)
{
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 hit;
    vu0_v4 mtx[4];
    vu0_v4 p;
    s32 color = 0x3F2020FF;
    s32 n = 0;
    struct Moby *m;
    struct Particle *r;
    vu0_v4 *pp;
    s16 id;

    from = a0->position;
    to = ((ObaniLaserBeamDrawVars *)a0->pvar)->unk_100;
    do {
        if (coll_line_us(&from, &to, 0, a0, 0) == 0) {
            goto miss;
        }
        pp = &D_L11_001E84C0_00350058.pos;
        hit = *pp;
        fx_beam(&from, &hit, 0xE, 1, color, color, color, color, 0.1f, 1.0f, 0.5f);
        m = ((u8 **)pp)[-2];
        if (m == 0) {
            goto sparks;
        }
        if (m == hero_us.body_moby && color != 0x3FFF2020) {
            if ((hero_pad_us->released & 0x20) || (hero_pad_us->raw_held & 0x20)) {
                if (hero_us.item_slots[0].moby != 0) {
                    moby_joint_matrix_us(hero_us.item_slots[0].moby, 0, mtx);
                    from = mtx[3];
                    vec_set_length_us(&hit, &mtx[1], -100.0f);
                    vec_add_ab(&to, &hit, &from);
                    if (hero_pad_us->released & 0x20) {
                        p = hero_us.pos;
                        p.z += 2.0f;
                        hero_teleport(&p, &hero_us.rot, 0, 1);
                        redirected_beam_spawn(mtx, &from, &to);
                    }
                    goto next;
                }
            }
            vec_sub_ab(&hit, &hero_position_us, &D_L11_001E84C0_00350058.pos);
            vec_set_length_us(&hit, &hit, 1.0f);
            return;
        }
        m = D_L11_001E84C0_00350058.m;
        id = m->oclass;
        if (id == 0x168D) {
            from = D_L11_001E84C0_00350058.pos;
            vec_set_length_us(&hit, m->matrix, 100.0f);
            color = 0x3F2020FF;
        } else if (id == 0x1695) {
            struct ObaniLaserBeamVars *q = m->pvar;
            color = 0x3FFF2020;
            from = q->from;
            to = q->unk_50;
            goto next;
        } else if (id == 0x1682) {
            if (hero_pad_us->raw_held & 0x20) {
                goto next;
            }
            moby_set_triggered(m, 1);
            return;
        } else {
            from = D_L11_001E84C0_00350058.pos;
            vec_set_length_us(&hit, m->matrix, 100.0f);
        }
        vec_add_ab(&to, &hit, &from);
        goto next;
sparks:
            hit = *(vu0_v4 *)D_L11_001D66B0_00350058;
            hit.z = 0.01250000111758709f;
            r = particle_spawn_darkening_smoke_us(pp, &hit, 0x44, 0.1f);
            if (r != 0) {
                r->texture = *D_L11_0021E558_00350058[0x170 / 4];
            }
            r = particle_spawn_ranged_ember_smoke_us(pp, D_L11_001D66B0_00350058, 0x44, 0x32, 0.3f);
            if (r != 0) {
                r->texture = *D_L11_0021E558_00350058[0x170 / 4];
            }
            hit = *(vu0_v4 *)D_L11_001D66B0_00350058;
            hit.z = -0.02500000223517418f;
            particle_spawn_ash_flake_us(pp, &hit, 0x19);
            return;
miss:
    fx_beam(&from, &to, 0xE, 1, color, color, color, color, 0.1f, 1.0f, 0.5f);
    return;
next:
        n++;
    } while (n < 16);
}
/* localdecomp:end func_L11_00350058 */
