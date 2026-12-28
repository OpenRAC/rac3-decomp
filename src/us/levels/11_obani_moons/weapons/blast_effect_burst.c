#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "structs/obani_moons_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/obani_moons.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L11_0034E638 */


__asm__(".extern D_L11_001D66B0_0034E638, 16");
extern u8 D_L11_001D66B0_0034E638;
extern u8 D_L11_001E15C0_0034E638[];
extern u8 *D_L11_0021E558_0034E638[];
extern u8 *D_L11_0021E6C8_0034E638[];
__asm__(".extern D_L11_001DD358, 4");
extern f32 blast_flame_start_size_obani_us;
__asm__(".extern D_L11_001DD35C, 4");
extern f32 blast_flame_end_size_obani_us;
__asm__(".extern D_L11_001DD360, 4");
extern s32 blast_flame_life_obani_us;

extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern void quat_rotate_vec_us(void *, void *, void *);
extern struct Particle *particle_spawn_glare_us(void *, void *, s32, f32);
extern void explosion_dome_spawn_us(f32, void *, void *, void *, s32, u8, u8, u8, u8);
extern void blast_pieces_spawn_us(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern struct Particle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void dir_from_angles_us(void *, f32, f32, f32);


/* Emits the opening burst of a blast effect moby: flame puffs, sprays of sprites and smoke thrown
   towards the camera's side, glares, an optional expanding dome and flying blast pieces, with
   counts, scale and color taken from its pvars. */
void blast_effect_burst_us(struct Moby *mb)
{
    struct Moby *m = mb;
    BlastEffectBurstBlastEffectVars *v = m->pvar;
    vu0_v4 pos, vel, tmp;
    struct Particle *r0;
    f32 fa, fb, heading, speed;

    fa = blast_flame_start_size_obani_us * v->unk_14 * 210000.0f;
    fb = blast_flame_end_size_obani_us * v->unk_14 * 210000.0f;
    r0 = particle_spawn_flame(&m->position.x, &D_L11_001D66B0_0034E638, blast_flame_life_obani_us,
                           v->color | 0x7F000000, 0, 0x64, 0, fa, fb, 0, 0.0f);
    if (r0 != 0) {
        r0->texture = D_L11_0021E6C8_0034E638[0][0];
    }
    r0 = particle_spawn_flame(&m->position.x, &D_L11_001D66B0_0034E638, blast_flame_life_obani_us,
                           v->color, 0, 0x64, 0, fa, fb, 0, 0.0f);
    if (r0 != 0) {
        r0->texture = D_L11_0021E6C8_0034E638[0][0];
    }
    {
        s32 j;
        for (j = 0; j < 2; j++) {
            r0 = particle_spawn_flame(&m->position.x, &D_L11_001D66B0_0034E638, blast_flame_life_obani_us,
                                   v->color | 0x7F000000, 0, 0x7F, 0, fa, fb, 0, 0.0f);
            if (r0 != 0) {
                r0->texture = D_L11_0021E558_0034E638[0x5C][5];
            }
        }
    }
    {
        s32 j;
        for (j = 0; j < 2; j++) {
            r0 = particle_spawn_flame(&m->position.x, &D_L11_001D66B0_0034E638, blast_flame_life_obani_us,
                                   v->color | 0x7F000000, 0, 0x7F, 0, fa, fb, 0, 0.0f);
            if (r0 != 0) {
                r0->texture = D_L11_0021E558_0034E638[0x5C][6];
            }
        }
    }
    {
        s32 i, n, r;
        f32 head, heading, mag;
        struct Particle *rr;
        for (i = 0; i < v->unk_20; i++) {
            struct BlastEffectBurstRecord *hp = (struct BlastEffectBurstRecord *)D_L11_001E15C0_0034E638;
            head = fast_atan2_us(hp->unk_140 - m->position.x,
                                 hp->unk_144 - m->position.y);
            r = (s32)rand_range_signed_us(2.0f, 5.0f);
            n = rand_int_us(30, 50);
            pos.x = m->position.x + rand_range_signed_us(0.0f, 0.1f) * v->unk_14;
            pos.y = m->position.y + rand_range_signed_us(0.0f, 0.1f) * v->unk_14;
            pos.z = m->position.z + rand_range_signed_us(0.0f, 0.1f) * v->unk_14;
            speed = rand_range_us(0.6f, 1.0f) * v->unk_14;
            mag = rand_range_us(9.0f, 12.0f) * v->unk_14;
            heading = angle_add_us(head, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
            mag = mag * NTSC_FRAME_TIME;
            vel.x = fast_cos_us(heading) * mag;
            vel.y = fast_sin_us(heading) * mag;
            vel.z = 0.0f;
            mag = rand_range_us(0.0f, 12.0f) * v->unk_14;
            vel.z = mag * NTSC_FRAME_TIME;
            particle_spawn_sprite_us(&pos, &vel, n, v->color,
                              r, 0x7F, 0x7F, speed * 210000.0f, v->unk_14 * 0.01f * 210000.0f, 0.0040555559f, 1);
            speed *= 6.0f;
            rr = particle_spawn_sprite_us(&pos, &vel, n, v->color & 0xFFFFFF,
                                   -(r * 2), 0x30, 0x30, speed * 210000.0f,
                                   v->unk_14 * 0.02f * 210000.0f, 0.0040555559f, 0);
            if (rr != 0) {
                rr->texture = D_L11_0021E558_0034E638[0x35][0];
            }
        }
    }
    {
        s32 i, n, r;
        f32 head, heading, mag;
        for (i = 0; i < v->unk_24; i++) {
            struct BlastEffectBurstRecord *hp = (struct BlastEffectBurstRecord *)D_L11_001E15C0_0034E638;
            head = fast_atan2_us(hp->unk_140 - m->position.x,
                                 hp->unk_144 - m->position.y);
            r = (s32)rand_range_signed_us(2.0f, 5.0f);
            n = rand_int_us(30, 50);
            pos.x = m->position.x + rand_range_signed_us(0.0f, 0.1f) * v->unk_14;
            pos.y = m->position.y + rand_range_signed_us(0.0f, 0.1f) * v->unk_14;
            pos.z = m->position.z + rand_range_signed_us(0.0f, 0.1f) * v->unk_14;
            speed = rand_range_us(0.75f, 1.5f) * v->unk_14;
            mag = rand_range_us(9.0f, 12.0f) * v->unk_14;
            heading = angle_add_us(head, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
            mag = mag * NTSC_FRAME_TIME;
            vel.x = fast_cos_us(heading) * mag;
            vel.y = fast_sin_us(heading) * mag;
            vel.z = 0.0f;
            mag = rand_range_us(0.0f, 12.0f) * v->unk_14;
            vel.z = mag * NTSC_FRAME_TIME;
            particle_spawn_sprite_us(&pos, &vel, n, v->color & 0xFFFFFF,
                              r, 0x7F, 0x7F, speed * 210000.0f, v->unk_14 * 0.01f * 210000.0f, 0.0040555559f, 5);
        }
    }
    {
        s32 i, n, r;
        f32 head, heading, mag;
        for (i = 0; i < v->unk_28; i++) {
            struct BlastEffectBurstRecord *hp = (struct BlastEffectBurstRecord *)D_L11_001E15C0_0034E638;
            head = fast_atan2_us(hp->unk_140 - m->position.x,
                                 hp->unk_144 - m->position.y);
            r = (s32)rand_range_signed_us(2.0f, 5.0f);
            n = rand_int_us(30, 50);
            pos.x = m->position.x + rand_range_signed_us(0.0f, 0.1f) * v->unk_14;
            pos.y = m->position.y + rand_range_signed_us(0.0f, 0.1f) * v->unk_14;
            pos.z = m->position.z + rand_range_signed_us(0.0f, 0.1f) * v->unk_14;
            speed = rand_range_us(0.6f, 1.0f) * v->unk_14;
            mag = rand_range_us(9.0f, 12.0f) * v->unk_14;
            heading = angle_add_us(head, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
            mag = mag * NTSC_FRAME_TIME;
            vel.x = fast_cos_us(heading) * mag;
            vel.y = fast_sin_us(heading) * mag;
            vel.z = 0.0f;
            mag = rand_range_us(0.0f, 12.0f) * v->unk_14;
            vel.z = mag * NTSC_FRAME_TIME;
            particle_spawn_sprite_us(&pos, &vel, n, v->color & 0xFFFFFF,
                              r, 0x7F, 0x7F, speed * 210000.0f, v->unk_14 * 2100.0f, 0.0040555559f, 3);
        }
    }
    {
        s32 i;
        f32 speed, qa, qb;
        for (i = 0; i < v->unk_30; i++) {
            struct Particle *rr;
            speed = rand_range_us(15.0f, 20.0f) * v->unk_14;
            vec_scale_us(&pos, &m->matrix[0], speed * NTSC_FRAME_TIME);
            qa = rand_range_signed_us(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(80.0f));
            qb = rand_range_signed_us(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(80.0f));
            quaternion_from_axis_angle_us(&tmp, &m->matrix[1], qa);
            quat_rotate_vec_us(&vel, &pos, &tmp);
            quaternion_from_axis_angle_us(&tmp, &m->matrix[0], qb);
            quat_rotate_vec_us(&vel, &vel, &tmp);
            rr = particle_spawn_glare_us(&m->position.x, &vel, rand_int_us(20, 35),
                                   0.0040555559f);
            if (rr != 0) {
                s32 flag = v->color | 0x7F000000;
                rr->color = flag;
                *(s32 *)&rr->size = flag;
            }
        }
    }
    if (v->unk_34 != 0) {
        *(vu0_q *)&vel = 0;
        vel.z = v->unk_14 * 8.0f * NTSC_FRAME_TIME;
        pos = vel;
        explosion_dome_spawn_us(v->unk_14 * 3.5f, mb, &m->position.x, &pos, 0x10,
                          v->color, ((BlastEffectBurstPvars *)v)->unk_39, ((BlastEffectBurstPvars *)v)->unk_3A, 0x2D);
    }
    {
        s32 i, r;
        f32 speed, tilt, angle;

        r = 1;
        blast_pieces_spawn_us(mb, &D_L11_001D66B0_0034E638, &m->position.x, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f,
                          -1, 0, 0, -1, 0, 0x1010001, 9.0f, 0.0f, v->unk_14 * 20.0f);
        {
            struct BlastEffectBurstRecord *hp = (struct BlastEffectBurstRecord *)D_L11_001E15C0_0034E638;
            heading = fast_atan2_us(hp->unk_140 - m->position.x,
                                    hp->unk_144 - m->position.y);
        }
        for (i = 0; i < v->unk_2C; i++) {
            struct Particle *rr;
            r = -r;
            pos.x = m->position.x + rand_range_signed_us(0.0f, 1.0f) * v->unk_14;
            pos.y = m->position.y + rand_range_signed_us(0.0f, 1.0f) * v->unk_14;
            pos.z = m->position.z + rand_range_signed_us(0.0f, 1.0f) * v->unk_14;
            speed = rand_range_us(NTSC_FRAME_TIME, 0.033333335f) * v->unk_14;
            tilt = rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f));
            angle = angle_add_us(heading, rand_range_signed_us(0.0f, DEG_TO_RAD(90.0f)));
            dir_from_angles_us(&vel, speed, angle, tilt);
            rr = particle_spawn_smoke_us(&pos, 0.0f, 1.0f, 1.01f, v->unk_14 * 1.5f * 210000.0f,
                                   r, &vel, v->color | 0x7F0000, 0);
            if (rr != 0) {
                SmokeData *q = &rr->data.smoke;
                rr->timer = rand_int_us(40, 70);
                rr->draw_range = 0x44;
                q->state = 3;
                q->drift.w = rand_int_us(1, 10);
                q->alpha = 0x40;
                q->fade_frames = rr->timer;
            }
        }
    }
}
/* localdecomp:end func_L11_0034E638 */
