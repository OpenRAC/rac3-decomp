#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L11_00350EE0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_350EE0;
typedef struct { u8 pad0[0x10]; V4_350EE0 pos; u8 pad20[0xE0]; } LaserTargetMoby;
typedef struct { u8 pad0[0x30]; V4_350EE0 pos; u8 pad40[0x40]; } LaserTargetCuboid;
typedef struct { u8 pad0[0xF8]; f32 angle; } LaserEmitterMoby;
extern LaserTargetMoby *moby_array;
extern LaserTargetCuboid *cuboids;
extern u8 *hero_pad;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void obani_laser_beam_draw(u8 *);
extern void refractor_glow_draw(void);
extern s32 moby_is_triggered(void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void moby_set_triggered(void *, s32);

/* Update of a laser emitter. On the first frame it stores the beam's target (a cuboid, a moby,
   or 100 units straight ahead). Once triggered, or when two pad buttons (probably L2 and R2)
   were both pressed within 50 frames, it draws its beam every frame and sets off its linked
   moby. */
void obani_laser_emitter_update(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i, j;

    if (moby[0x20] == 0) {
        i = *(s32 *)(pvars + 0x118);
        if (i == -1) {
            j = *(s32 *)(pvars + 0x11C);
            if (j == -1) {
                *(f32 *)(pvars + 0x100) = fast_cos(*(f32 *)(moby + 0xF8)) * 100.0f;
                *(f32 *)(pvars + 0x104) = fast_sin(*(f32 *)(moby + 0xF8)) * 100.0f;
                *(s32 *)(pvars + 0x108) = 0;
                vec_add_ab(pvars + 0x100, pvars + 0x100, moby + 0x10);
            } else {
                ((LaserEmitterMoby *)moby)->angle = fast_atan2(moby_array[j].pos.x - *(f32 *)(moby + 0x10), moby_array[j].pos.y - *(f32 *)(moby + 0x14));
                *(V4_350EE0 *)(pvars + 0x100) = moby_array[*(s32 *)(pvars + 0x11C)].pos;
            }
        } else {
            ((LaserEmitterMoby *)moby)->angle = fast_atan2(cuboids[i].pos.x - *(f32 *)(moby + 0x10), cuboids[i].pos.y - *(f32 *)(moby + 0x14));
            *(V4_350EE0 *)(pvars + 0x100) = cuboids[*(s32 *)(pvars + 0x118)].pos;
        }
        moby_set_state(moby, 1, -1);
        return;
    }
    if (*(s32 *)(pvars + 0x114) != 0) {
        draw_callback2_add(obani_laser_beam_draw, moby);
        if (*(s32 *)(hero_pad + 0x1B0) & 0x20) {
            draw_callback2_add(refractor_glow_draw, moby);
        }
        return;
    }
    if (moby_is_triggered(moby) != 0 || (pad_pressed_within(1, 0x32, 0, 0) != 0 && pad_pressed_within(2, 0x32, 0, 0) != 0)) {
        *(s32 *)(pvars + 0x114) = 1;
        if (*(s32 *)(pvars + 0x120) != -1) {
            moby_set_triggered(&moby_array[*(s32 *)(pvars + 0x120)], 1);
        }
    }
}
/* localdecomp:end func_L11_00350EE0 */

/* localdecomp:start func_L11_003510D0 */
#include "vu0.h"
typedef struct { u8 pad0[0x18]; u8 *m; u8 pad1C[4]; vu0_v4 pos; } LaserCollHit;
typedef struct { u8 pad0[0x80]; vu0_v4 pos; u8 pad90[0x1200 - 0x90]; u8 *gadget; u8 pad1204[0x25C0 - 0x1204]; u8 *body_moby; } LaserHeroView;
extern LaserCollHit coll_hit_result;
extern u8 zero_vector[8];
extern u8 *particle_texture_lists_obani[];
extern LaserHeroView hero;
extern vu0_v4 hero_position;
extern u8 *hero_pad;
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void fx_beam(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void hero_teleport(void *, void *, s32, s32);
extern u8 *redirected_beam_spawn();
extern void moby_set_triggered(void *, s32);
extern u8 *particle_spawn_darkening_smoke(void *, void *, s32, f32);
extern u8 *particle_spawn_ranged_ember_smoke(void *, void *, s32, s32, f32);
extern void particle_spawn_ash_flake(void *, void *, s32);

/* Draws and traces the laser from the emitter towards its target, up to 16 segments. Mirrors
   redirect it, a redirected segment moby continues it, a receiver is triggered, and a wall makes
   sparks. When it hits the hero while the button with pad bit 0x20 is down and he has a gadget
   out, the gadget sends it on in the direction it points. */
void obani_laser_beam_draw(u8 *emitter)
{
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 hit;
    vu0_v4 mtx[4];
    vu0_v4 p;
    s32 color = 0x3F2020FF;
    s32 segment_count = 0;
    u8 *hit_moby;
    u8 *particle;
    vu0_v4 *pp;
    s16 class_id;

    from = *(vu0_v4 *)(emitter + 0x10);
    to = *(vu0_v4 *)(*(u8 **)(emitter + 0x68) + 0x100);
    do {
        if (coll_line(&from, &to, 0, emitter, 0) == 0) {
            goto miss;
        }
        pp = &coll_hit_result.pos;
        hit = *pp;
        fx_beam(&from, &hit, 0xE, 1, color, color, color, color, 0.1f, 1.0f, 0.5f);
        hit_moby = ((u8 **)pp)[-2];
        if (hit_moby == 0) {
            goto sparks;
        }
        if (hit_moby == hero.body_moby && color != 0x3FFF2020) {
            if ((*(s32 *)(hero_pad + 0x1A8) & 0x20) || (*(s32 *)(hero_pad + 0x1B0) & 0x20)) {
                if (hero.gadget != 0) {
                    moby_joint_matrix(hero.gadget, 0, mtx);
                    from = mtx[3];
                    vec_set_length(&hit, &mtx[1], -100.0f);
                    vec_add_ab(&to, &hit, &from);
                    if (*(s32 *)(hero_pad + 0x1A8) & 0x20) {
                        p = hero.pos;
                        p.z += 2.0f;
                        hero_teleport(&p, (u8 *)&hero + 0x90, 0, 1);
                        redirected_beam_spawn((void *)mtx, (void *)&from, (void *)&to);
                    }
                    goto next;
                }
            }
            vec_sub_ab(&hit, &hero_position, &coll_hit_result.pos);
            vec_set_length(&hit, &hit, 1.0f);
            return;
        }
        hit_moby = coll_hit_result.m;
        class_id = *(s16 *)(hit_moby + 0xAA);
        if (class_id == 0x168D) {
            from = coll_hit_result.pos;
            vec_set_length(&hit, hit_moby + 0xC0, 100.0f);
            color = 0x3F2020FF;
        } else if (class_id == 0x1695) {
            u8 *q = *(u8 **)(hit_moby + 0x68);
            color = 0x3FFF2020;
            from = *(vu0_v4 *)(q + 0x40);
            to = *(vu0_v4 *)(q + 0x50);
            goto next;
        } else if (class_id == 0x1682) {
            if (*(s32 *)(hero_pad + 0x1B0) & 0x20) {
                goto next;
            }
            moby_set_triggered(hit_moby, 1);
            return;
        } else {
            from = coll_hit_result.pos;
            vec_set_length(&hit, hit_moby + 0xC0, 100.0f);
        }
        vec_add_ab(&to, &hit, &from);
        goto next;
sparks:
            hit = *(vu0_v4 *)zero_vector;
            hit.z = 0.015000001f;
            particle = particle_spawn_darkening_smoke(pp, &hit, 0x44, 0.1f);
            if (particle != 0) {
                particle[2] = *particle_texture_lists_obani[0x170 / 4];
            }
            particle = particle_spawn_ranged_ember_smoke(pp, zero_vector, 0x44, 0x2A, 0.3f);
            if (particle != 0) {
                particle[2] = *particle_texture_lists_obani[0x170 / 4];
            }
            hit = *(vu0_v4 *)zero_vector;
            hit.z = -0.030000001f;
            particle_spawn_ash_flake(pp, &hit, 0x19);
            return;
miss:
    fx_beam(&from, &to, 0xE, 1, color, color, color, color, 0.1f, 1.0f, 0.5f);
    return;
next:
        segment_count++;
    } while (segment_count < 16);
}
/* localdecomp:end func_L11_003510D0 */

/* localdecomp:start func_L11_003514D8 */
extern char hero_pickup_point[];
extern void fx_billboard(void *, int, int, int, float, float, float);

/* Draws a blue glow billboard at the point `hero_pickup_point`, on the hero. */
void refractor_glow_draw(void) {
    fx_billboard(hero_pickup_point, 5, 0x3FFF2020, 1, 1.2f, 0.08f, 0.0f);
}
/* localdecomp:end func_L11_003514D8 */

/* localdecomp:start func_L11_00351528 */
typedef int u128_351528 __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
__asm__(".extern D_L11_001DD3A0, 4");
extern s32 redirected_beam_spawn_count_obani;

/* Spawns the moby (class 0x1695) that carries a redirected laser segment: its pvars get the
   first row of the matrix and the segment's two end points. Returns it, or 0. */
u8 *redirected_beam_spawn(u128_351528 *matrix, u128_351528 *from, u128_351528 *to)
{
    u128_351528 data[6];
    u8 *moby;
    u128_351528 *pvars;

    data[0] = matrix[0];
    data[1] = matrix[1];
    data[2] = matrix[2];
    data[3] = matrix[3];
    data[4] = *from;
    data[5] = *to;
    moby = moby_spawn(0x1695, 0x80);
    if (moby != 0) {
        moby[0x30] = 0xFF;
        *(u16 *)(moby + 0x32) = 0x40;
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u128_351528 *)(moby + 0x10) = *(u128_351528 *)hero_pickup_point;
        pvars = *(u128_351528 **)(moby + 0x68);
        pvars[0] = data[0];
        pvars[4] = data[4];
        pvars[5] = data[5];
        redirected_beam_spawn_count_obani++;
    }
    return moby;
}
/* localdecomp:end func_L11_00351528 */

/* localdecomp:start func_L11_003515E0 */
extern s32 damage_queue_get(void *, s32, s32);
extern void blast_effect_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32);
extern void moby_remove(void *);

/* When the moby takes damage, spawns a blue blast effect at it and removes it. */
void blast_on_damage_update_obani(u8 *moby) {
    if (damage_queue_get(moby, 0x10000, 0) != 0) {
        blast_effect_spawn(moby + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 2.0f, 1, 1, 0x3FFF2020);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L11_003515E0 */
