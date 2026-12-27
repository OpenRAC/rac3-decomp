#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
extern void moby_gravity_up(void *, void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 vec3_cross_us(void *, void *, void *);
extern void obani_trooper_shot_draw_glows_us(struct Moby *);

/* localdecomp:start func_L11_003AD290 */
extern u8 D_L11_001D66B0_003AD290;
extern u8 *D_L11_0021E6C8_003AD290[];
extern void rand_direction_us(void *, f32, f32);
extern void particle_spawn_ray_us(void *, void *, s32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Emits sparks and ray particles at both ends of a line along the moby's direction, with random
 * jitter, using particle_spawn_ember and particle_spawn_ray. */
void obani_trooper_shot_draw_glows_us(struct Moby *a0)
{
    struct CameraVehicleAimRecord *v = a0->pvar;
    vu0_v4 mtx;
    vu0_v4 dir;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 p;
    vu0_v4 r;
    vu0_v4 s;
    f32 sc;
    struct Particle *q;

    moby_gravity_up(a0, &mtx, 1);
    vec3_cross_us(&dir, &mtx, v);
    vec_set_length_us(&a, &dir, v->unk_10.z);
    vec_add_ab(&a, &a, &a0->position);
    vec_set_length_us(&b, &dir, -v->unk_10.z);
    vec_add_ab(&b, &b, &a0->position);
    p = a;
    rand_direction_us(&r, 0.025f, 0.15f);
    vec_add_ba(&r, &r, &p);
    vec_sub_ab(&s, &p, &r);
    vec_set_length_us(&s, &s, 0.012500001f);
    particle_spawn_ray_us(&r, &s, 7, 1.0f);
    sc = (rand_range_signed_us(0.0f, 0.15f) + 0.75f) * 210000.0f;
    if (rand_below_us(2) != 0) {
        q = particle_spawn_ember_us(&p, &D_L11_001D66B0_003AD290, 7, 6, 0x904020, (s32)rand_range_signed_us(1.0f, -1.0f), sc * 3.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (q != 0) {
            q->texture = D_L11_0021E6C8_003AD290[0][1];
        }
    }
    p.x += rand_range_signed_us(0.0f, 0.04f);
    p.y += rand_range_signed_us(0.0f, 0.04f);
    p.z += rand_range_signed_us(0.0f, 0.04f);
    if (rand_below_us(2) != 0) {
        q = particle_spawn_ember_us(&p, &D_L11_001D66B0_003AD290, 7, 0x6F, 0x804020, (s32)rand_range_signed_us(1.0f, -1.0f), sc * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (q != 0) {
            q->blend = rand_below_us(2) != 0 ? 0x48 : 0x44;
            q->texture = D_L11_0021E6C8_003AD290[0][0];
        }
        q = particle_spawn_ember_us(&p, &D_L11_001D66B0_003AD290, 7, 0x6F, 0x802080, (s32)rand_range_signed_us(1.0f, -1.0f), sc * 1.25f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (q != 0) {
            q->blend = rand_below_us(2) != 0 ? 0x48 : 0x44;
            q->texture = D_L11_0021E6C8_003AD290[0][0];
        }
    }
    p = b;
    rand_direction_us(&r, 0.025f, 0.15f);
    vec_add_ba(&r, &r, &p);
    vec_sub_ab(&s, &p, &r);
    vec_set_length_us(&s, &s, 0.012500001f);
    particle_spawn_ray_us(&r, &s, 7, 1.0f);
    sc = (rand_range_signed_us(0.0f, 0.15f) + 0.75f) * 210000.0f;
    if (rand_below_us(2) != 0) {
        q = particle_spawn_ember_us(&p, &D_L11_001D66B0_003AD290, 7, 6, 0x904020, (s32)rand_range_signed_us(1.0f, -1.0f), sc * 3.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (q != 0) {
            q->texture = D_L11_0021E6C8_003AD290[0][1];
        }
    }
    p.x += rand_range_signed_us(0.0f, 0.04f);
    p.y += rand_range_signed_us(0.0f, 0.04f);
    p.z += rand_range_signed_us(0.0f, 0.04f);
    if (rand_below_us(2) != 0) {
        q = particle_spawn_ember_us(&p, &D_L11_001D66B0_003AD290, 7, 0x6F, 0x804020, (s32)rand_range_signed_us(1.0f, -1.0f), sc * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (q != 0) {
            q->blend = rand_below_us(2) != 0 ? 0x48 : 0x44;
            q->texture = D_L11_0021E6C8_003AD290[0][0];
        }
        q = particle_spawn_ember_us(&p, &D_L11_001D66B0_003AD290, 7, 0x6F, 0x802080, (s32)rand_range_signed_us(1.0f, -1.0f), sc * 1.25f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (q != 0) {
            q->blend = rand_below_us(2) != 0 ? 0x48 : 0x44;
            q->texture = D_L11_0021E6C8_003AD290[0][0];
        }
    }
}
/* localdecomp:end func_L11_003AD290 */
