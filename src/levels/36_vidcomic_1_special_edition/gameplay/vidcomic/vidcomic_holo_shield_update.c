#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_36.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_1_special_edition.h"
#include "structs/moby.h"
#include "structs/vidcomic_1_special_edition_records.h"
#include "vu0.h"
#include "pvars/shared_weapons.h"
#include "structs/gameplay_types.h"
#include "structs/render_types.h"

/* localdecomp:start func_L36_0037BDF0 */
typedef struct {
    /* 0x00 */ vu0_v4 point;
    /* 0x10 */ vu0_v4 pad;
    /* 0x20 */ vu0_v4 surface_normal;
} VidcomicCollisionContact;
extern VidcomicCollisionContact coll_contact_point_vidcomic_l36[];
extern VidcomicPointLight point_lights[];
extern f32 vec_length(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void light_remove(s32);
extern void holo_shield_slot_remove(void *);
extern void moby_remove(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void ball_damage(void *, s32, void *, void *, f32);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern s32 sphere_frustum_classify(void *, f32);
extern void draw_callback_add(void *, struct Moby *);
extern void vidcomic_holo_shield_flight_draw(struct Moby *);
extern void vidcomic_holo_shield_particles(struct Moby *, vu0_v4 *, vu0_v4 *);
extern f32 rand_range(f32, f32);
extern s32 holo_shield_slots_full(void);
extern void holo_shield_slot_add(void *);
extern void vidcomic_holo_shield_wall_animate(struct Moby *, s32);
extern s32 timer_tick(void *);
/* Updates the vid-comic's Holo Shield. State 0 flies until it hits something, 1 scatters the 28
   wall points and takes a shield slot, 2 stands, 3 reacts to a hit until a short timer runs out,
   and 4 removes it after 17 more frames. */
void vidcomic_holo_shield_update(struct Moby *shield) {
    vu0_v4 old_position, point, velocity;
    VidcomicHoloShieldDamage damage;
    struct VidcomicHoloShieldVars *pvars = shield->pvar;
    s32 i;
    f32 speed;
    struct Moby *body = shield;

    switch (shield->state) {
    case 0:
        old_position = body->position;
        speed = vec_length(pvars);
        vec_add_ab(&body->position, pvars, &body->position);
        pvars->angle2 = angle_add(pvars->angle2, 0.69813174f);
        vec_set_length(&pvars->unk_10, &pvars->unk_10, fast_sin(pvars->angle2) * 0.05f);
        vec_set_length(&pvars->unk_20, &pvars->unk_20, fast_sin(pvars->angle2) * 0.05f);
        vec_add_ab(pvars, &pvars->unk_10, pvars);
        vec_add_ab(pvars, &pvars->unk_20, pvars);
        vec_set_length(pvars, pvars, speed);
        /* The speed decays to 0.76 of its old value every frame. */
        vec_set_length(pvars, pvars, speed * 0.76f);
        if (body->position.x < 2.0f || body->position.x > 1021.0f ||
            body->position.y < 2.0f || body->position.y > 1021.0f ||
            body->position.z < 2.0f || body->position.z > 1021.0f) {
            if (pvars->unk_48 != -1) light_remove(pvars->unk_48);
            pvars->unk_48 = -1;
            holo_shield_slot_remove(shield);
            moby_remove(shield);
            break;
        }
        (pvars->counter)++;
        if (coll_line(&old_position, &body->position, 0, shield, 0)) {
            body->position = coll_contact_point_vidcomic_l36[0].point;
            point = coll_contact_point_vidcomic_l36[0].surface_normal;
            vec_set_length(&point, &point, 0.5f);
            vec_add_ab(&body->position, &body->position, &point);
            pvars->counter = 0;
            moby_set_state(shield, 1, -1);
            velocity = pvars->velocity;
            vec_scale(&velocity, &velocity, 3.0f);
            velocity.w = 5627.925f;
            damage_info_fill(&damage, shield, 0x10000, 5.0f, &velocity);
            damage.count = 1;
            damage.oclass = shield->oclass;
            damage.kind = 0;
            if (*(s32 *)((u8 *)coll_contact_point_vidcomic_l36 - 8) != 0) {
                if (*(s32 *)((u8 *)coll_contact_point_vidcomic_l36 - 8) != pvars->unk_38) {
                    ball_damage(coll_contact_point_vidcomic_l36, 0, shield, &damage, 1.0f);
                }
            } else {
                ball_damage(coll_contact_point_vidcomic_l36, 0, shield, &damage, 1.0f);
            }
        }
        if (pvars->unk_48 == -1) {
            pvars->unk_48 = light_add_floats(&body->position, 5.0f, 0.0f, 0.5f, 0.25f, 0.125f);
        } else {
            VidcomicPointLight *light = &point_lights[pvars->unk_48];
            light->pos = body->position;
            light->pos.w = 5.0f;
            light->r = 0.5f;
            light->g = 0.25f;
            light->b = 0.125f;
            light->zero = 0.0f;
        }
        point = body->position;
        point.w = 0.5f;
        if (sphere_frustum_classify(&point, 96.0f) > 0) {
            draw_callback_add(vidcomic_holo_shield_flight_draw, shield);
            velocity = body->position;
            vidcomic_holo_shield_particles(shield, &velocity, &old_position);
        }
        if (pvars->counter > 100) {
            pvars->counter = 0;
            moby_set_state(shield, 1, -1);
        }
        break;
    case 1:
        for (i = 0; i < 28; i++) {
            point.x = body->position.x + rand_range(-0.5f, 0.5f);
            point.y = body->position.y + rand_range(-0.5f, 0.5f);
            point.z = body->position.z + rand_range(-0.5f, 0.5f);
            ((vu0_v4 *)((u8 *)pvars + 0x60))[i] = point;
            ((f32 *)((u8 *)pvars + 0x220))[i] = rand_range(0.10471976f, 0.19198623f);
        }
        if (!holo_shield_slots_full()) holo_shield_slot_add(shield);
        moby_set_state(shield, 2, -1);
        break;
    case 2:
        if (++pvars->counter > 2500) {
            pvars->counter = 0;
            moby_set_state(shield, 4, -1);
        }
        point = body->position;
        point.w = 0.5f;
        if (sphere_frustum_classify(&point, 96.0f) > 0) vidcomic_holo_shield_wall_animate(shield, 0);
        break;
    case 3:
        if (++pvars->counter > 2500) {
            pvars->counter = 0;
            moby_set_state(shield, 4, -1);
        }
        if (timer_tick(&pvars->timer)) {
            moby_set_state(shield, 2, -1);
            pvars->timer = 25;
        }
        point = body->position;
        point.w = 0.5f;
        if (sphere_frustum_classify(&point, 96.0f) > 0) vidcomic_holo_shield_wall_animate(shield, 1);
        break;
    case 4:
        if (++pvars->counter > 17) {
            if (pvars->unk_48 != -1) light_remove(pvars->unk_48);
            pvars->unk_48 = -1;
            holo_shield_slot_remove(shield);
            moby_remove(shield);
        }
        break;
    }
}

/* localdecomp:end func_L36_0037BDF0 */

/* localdecomp:start func_L36_0037C440 */
extern long fx_tex0(s32);
extern void fx_billboard(u8 *, s32, s32, s32, f32, f32, f32);
extern void vidcomic_holo_shield_distort_quad_draw(struct Moby *, u8 *, s32, s32, f32, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ long tex0;
} VidcomicHoloShieldUpdatePvars;

/* Draw callback for the standing Holo Shield: at each of its 28 wall points draws two billboards
   rolled in opposite directions and a quad that distorts the picture behind it. */
void vidcomic_holo_shield_wall_draw(struct Moby *shield) {
    u8 *pvars = shield->pvar;
    u8 *point;
    f32 *angle;
    s32 i;
    ((VidcomicHoloShieldUpdatePvars *)pvars)->tex0 = fx_tex0(-1);
    angle = (pvars + 0x290);
    point = pvars + 0x60;
    i = 0x1B;
    do {
        i--;
        fx_billboard(point, 0x39, 0x207F7F8F, 1, fast_sin(angle[0]) * 0.25f + 0.5f, -0.1f, angle[0]);
        fx_billboard(point, 0x39, 0x207F7F8F, 1, fast_sin(angle[0]) * 0.25f + 0.5f, -0.1f, -angle[0]);
        vidcomic_holo_shield_distort_quad_draw(shield, point, 0x3B, 1, (fast_sin(angle[0]) * 0.7f + 0.75f) * 0.1f, 0.2f, 0.0f, 0.005f);
        angle++;
        point += 0x10;
    } while (i >= 0);
}
/* localdecomp:end func_L36_0037C440 */

/* localdecomp:start func_L36_0037C5C0 */
/* The same draw as `vidcomic_holo_shield_wall_draw` with a different billboard color, used while the Holo
   Shield reacts to a hit. */
void vidcomic_holo_shield_hit_draw(struct Moby *shield) {
    u8 *pvars = shield->pvar;
    u8 *point;
    f32 *angle;
    s32 i;
    ((VidcomicHoloShieldUpdatePvars *)pvars)->tex0 = fx_tex0(-1);
    angle = (pvars + 0x290);
    point = pvars + 0x60;
    i = 0x1B;
    do {
        i--;
        fx_billboard(point, 0x39, 0x207F7FFF, 1, fast_sin(angle[0]) * 0.25f + 0.5f, -0.1f, angle[0]);
        fx_billboard(point, 0x39, 0x207F7FFF, 1, fast_sin(angle[0]) * 0.25f + 0.5f, -0.1f, -angle[0]);
        vidcomic_holo_shield_distort_quad_draw(shield, point, 0x3B, 1, (fast_sin(angle[0]) * 0.7f + 0.75f) * 0.1f, 0.2f, 0.0f, 0.005f);
        angle++;
        point += 0x10;
    } while (i >= 0);
}
/* localdecomp:end func_L36_0037C5C0 */

/* localdecomp:start func_L36_0037C740 */
#include "vu0.h"
extern void gravity_up(u8 *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vidcomic_holo_shield_hit_draw(struct Moby *);
extern void vidcomic_holo_shield_wall_draw(struct Moby *);
/* Animates the Holo Shield's 28 wall points (turns each 5 degrees about the up axis through the
   shield and bobs it) and queues the draw callback; hit picks the hit-reaction color. */
void vidcomic_holo_shield_wall_animate(struct Moby *shield, s32 hit) {
    struct VidcomicHoloShieldVars *pvars = shield->pvar;
    vu0_v4 up, offset, turned;
    struct GalacticRangerShotVars *point;
    f32 *angle;
    s32 i;
    f32 bob;
    gravity_up(&shield->position, &up);
    angle = (f32 *)((u8 *)pvars + 0x290);
    point = (struct GalacticRangerShotVars *)((u8 *)pvars + 0x60);
    i = 0x1B;
    do {
        vec_sub_ab(&offset, point, &shield->position);
        vec_rotate_axis(&turned, &offset, &up, 0.0872664626f);
        i--;
        vec_add_ab(point, &turned, &shield->position);
        /* The 28 floats just before the angles are each point's turn rate. */
        *angle = angle_add(angle[0], angle[-28]);
        bob = fast_sin(*angle);
        angle++;
        bob = bob * rand_range(0.01f, 0.015f);
        point->pvar.z += bob;
        point = (struct GalacticRangerShotVars *)&point->previous_head;
    } while (i >= 0);
    if (hit != 0) {
        draw_callback_add(vidcomic_holo_shield_hit_draw, shield);
    } else {
        draw_callback_add(vidcomic_holo_shield_wall_draw, shield);
    }
}
/* localdecomp:end func_L36_0037C740 */

/* localdecomp:start func_L36_0037C880 */
extern f32 rand_angle(void);
/* Draws the Holo Shield in flight: six billboards on top of each other, rolling at different
   rates from a phase in its pvars that it advances each call. */
void vidcomic_holo_shield_flight_draw(struct Moby *shield) {
    struct VidcomicHoloShieldVars *pvars = shield->pvar;
    f32 phase;
    u8 *position;
    phase = angle_add(pvars->angle, 0.017453292f);
    pvars->angle = phase;
    position = &shield->position;
    fx_billboard(position, 0x39, 0x40505050, 1, 0.5f, 0.08f, angle_add(phase * 2.5f, 0.0f));
    fx_billboard(position, 0x2A, 0x2040207F, 1, 0.5f, 0.08f, angle_add(-pvars->angle * 1.5f, 0.0f));
    fx_billboard(position, 0x2C, 0x2040207F, 1, 0.5f, 0.08f, angle_add(pvars->angle, 0.0f));
    fx_billboard(position, 0x31, 0x20007FFF, 1, 0.36f, 0.08f, pvars->angle * 0.5f);
    fx_billboard(position, 0x31, 0x20007FFF, 1, 0.36f, 0.08f, pvars->angle * -0.5f);
    fx_billboard(position, 0x2F, 0x507F7F7F, 1, 0.11f, 0.08f, rand_angle());
}
/* localdecomp:end func_L36_0037C880 */

/* localdecomp:start func_L36_0037CA40 */
#include "vu0.h"
__asm__(".extern D_L36_001DE1D0, 4");
__asm__(".extern D_L36_001DE1D4, 4");
__asm__(".extern D_L36_001DE1E0, 4");
extern vu0_v4 hero_gravity_down;
__asm__(".extern D_L36_001DE1A0, 4");
extern vu0_v4 vidcomic_holo_shield_sprite_offsets[] __attribute__((section(".sdata")));
extern f32 vidcomic_holo_shield_sprite_radius;
extern f32 vidcomic_holo_shield_sprite_drift_speed;
extern f32 vidcomic_holo_shield_sprite_spin_x;
extern f32 vidcomic_holo_shield_sprite_spin_y;
extern f32 vidcomic_holo_shield_sprite_spin_z;
extern f32 vidcomic_holo_shield_sprite_angles[] __attribute__((section(".sdata")));
extern u8 *particle_texture_lists_vidcomic_l36[];
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 rand_range_signed(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern s32 random_next(void);
extern void vec_jitter(void *, f32);
extern struct VidcomicHoloShieldParticle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern struct VidcomicHoloShieldParticle *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern struct VidcomicHoloShieldParticle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
/* Emits the flying Holo Shield's particles: embers every 0.1 units between its old and new
   positions, an occasional fire puff in its first 50 frames, and three sprites on a turning
   triangle around it. */
void vidcomic_holo_shield_particles(struct Moby *shield, vu0_v4 *new_position, vu0_v4 *old_position) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 drift;
    vu0_v4 basis[3];
    vu0_v4 spot;
    struct VidcomicHoloShieldVars *pvars;
    f32 travelled;
    s32 steps;
    s32 i;
    s32 k = 0;

    from = *new_position;
    pvars = shield->pvar;
    to = *old_position;
    travelled = vec_length(pvars);
    pos = to;
    vec_sub_ab(&step, &from, &to);
    steps = travelled / 0.1f;
    vec_set_length(&step, &step, travelled / (f32)steps);
    for (i = 0; i < steps; i++) {
        s32 spin = (s32)rand_range_signed(1.0f, 3.0f);
        s32 life;
        s32 alpha;
        s32 color;
        struct VidcomicHoloShieldParticle *particle;
        f32 speed_roll = rand_range(0.1f, 0.2f);
        vec_scale(&vel, &hero_gravity_down, -(speed_roll * 0.020000001f));
        life = rand_int(3, 6);
        if (random_next() & 2) {
            alpha = 0x40;
            color = 0x407FFF;
        } else {
            alpha = 0x60;
            color = 0x4040FF;
        }
        particle = particle_spawn_ember(&pos, &vel, (life * 5 + 2) / 6, alpha, color, spin, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (particle != 0) {
            particle->unk_02 = *particle_texture_lists_vidcomic_l36[0x5C / 4];
            particle->unk_03 = (alpha == 0x40) ? 0x48 : 0x44;
        }
    }
    if (pvars->counter < 0x32 && rand_below(2)) {
        s32 puff_color;
        struct VidcomicHoloShieldParticle *particle;
        vec_scale(&drift, pvars, -0.040000003f);
        puff_color = 0x7F80DFFF;
        vec_jitter(&drift, 0.120000005f);
        drift.z += 0.060000002f;
        if (rand_below(2)) {
            puff_color = 0x7F407FFF;
        }
        particle = particle_spawn_fire_puff(&shield->position, &drift, puff_color, 0xFF, rand_int(8, 0x11), 0, -1, -1, 0, 94500.0f);
        if (particle != 0) {
            particle->unk_2C = 0.0024f;
            particle->unk_02 = *particle_texture_lists_vidcomic_l36[0xD4 / 4];
        }
    }
    vidcomic_holo_shield_sprite_angles[0] = angle_add(vidcomic_holo_shield_sprite_angles[0], vidcomic_holo_shield_sprite_spin_x * 0.017453292f * 0.020000001f);
    vidcomic_holo_shield_sprite_angles[1] = angle_add(vidcomic_holo_shield_sprite_angles[1], vidcomic_holo_shield_sprite_spin_y * 0.017453292f * 0.020000001f);
    vidcomic_holo_shield_sprite_angles[2] = angle_add(vidcomic_holo_shield_sprite_angles[2], vidcomic_holo_shield_sprite_spin_z * 0.017453292f * 0.020000001f);
    mat3_from_euler_vu0(basis, vidcomic_holo_shield_sprite_angles);
    for (k = 0; k < 3; k++) {
        struct VidcomicHoloShieldParticle *particle;
        vec_rotate_by_matrix(&spot, &vidcomic_holo_shield_sprite_offsets[k], basis);
        if (pvars->counter >= 6) {
            vec_set_length(&spot, &spot, vidcomic_holo_shield_sprite_radius);
        } else {
            vec_set_length(&spot, &spot, 0.0f);
        }
        vec_add_ab(&spot, &spot, &shield->position);
        vec_sub_ab(&drift, &spot, &shield->position);
        vec_set_length(&drift, &drift, vidcomic_holo_shield_sprite_drift_speed * 0.020000001f);
        particle = particle_spawn_sprite(&spot, &drift, 0xC, 0x204080, (s32)rand_range_signed(2.0f, 5.0f), 0x6F,
                              0, 63000.004f, rand_range(0.119999997f, 0.180000007f) * 210000.0f, 0.0f, 6);
        if (particle != 0) {
            particle->unk_03 = rand_below(4) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L36_0037CA40 */

/* localdecomp:start func_L36_0037CF50 */
extern vu0_v4 camera_position;
extern vu0_v4 billboard_quad_corners[4];
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec3_cross(void *, void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_quad_draw(void *, s32, s32);
extern void world_to_screen_uv(void *, f32 *, f32 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ unsigned long tex;
} VidcomicHoloShieldDistortQuadDrawVars;


/* Draws a textured quad of the given size at pos, facing the point `camera_position` (probably the
   camera) and moved lift units towards it, then draws it again with the frame copy as its
   texture to distort what is behind. A nonzero widen samples an area twice the quad's size;
   jitter randomly offsets the sample points. */
void vidcomic_holo_shield_distort_quad_draw(struct Moby *shield, u8 *pos, s32 texture, s32 widen, f32 size, f32 lift, f32 roll, f32 jitter)
{
    BigBlastQuad quad;
    vu0_v4 to_camera;
    vu0_v4 right;
    vu0_v4 up;
    vu0_v4 position;
    vu0_v4 tmp;
    vu0_v4 c;
    vu0_v4 corner;
    vu0_v4 w;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    fx_quad_setup(&quad, texture, 1, 0x80);
    quad.gif = (0x8000L << 24) | 0x4A;
    position = *(vu0_v4 *)pos;
    quad.col[3] = 0x80808080;
    quad.col[2] = 0x80808080;
    quad.col[1] = 0x80808080;
    quad.col[0] = 0x80808080;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    vec_sub_ab(&to_camera, &camera_position, &position);
    vec_set_length(&to_camera, &to_camera, 1.0f);
    vec3_cross(&right, &to_camera, &hero_gravity_down);
    vec_set_length(&right, &right, 1.0f);
    vec3_cross(&up, &right, &to_camera);
    if (roll != 0.0f) {
        *(vu0_q *)&tmp = 0;
        tmp.x = roll;
        mat3_from_euler_vu0(&c, &tmp);
        matrix_multiply(&to_camera, &to_camera, &c);
    }
    vec_scale(&tmp, &to_camera, lift);
    vec_add_ab(&position, &position, &tmp);
    for (i = 0; i < 4; i++) {
        vec_scale(&quad.v[i], &billboard_quad_corners[i], size);
        vec4_transform(&quad.v[i], &quad.v[i], &to_camera);
    }
    packet_set_gs_register(0x47, 0x31001);
    fx_quad_draw(&quad, 0, 0);
    if (widen != 0) {
        c = quad.v[0];
        for (k = 1; k < 4; k++) {
            vec_add_ba(&c, &c, &quad.v[k]);
        }
        vec_scale(&c, &c, 0.25f);
        for (j = 0; j < 4; j++) {
            vec_sub_ba(&corner, &quad.v[j], &c);
            vec_scale(&corner, &corner, 2.0f);
            vec_add_ab(&corner, &c, &corner);
            world_to_screen_uv(&corner, &quad.uv[j][0], &quad.uv[j][1]);
            /* BUG: a random number below 1 is always 0, here and below. */
            if (rand_below(1) == 0) {
                quad.uv[j][0] += rand_range(-jitter, jitter);
                quad.uv[j][1] += rand_range(-jitter, jitter);
            }
            if (1.0f < quad.uv[j][0]) {
                quad.uv[j][0] = 1.0f;
            } else if (quad.uv[j][0] < 0.0f) {
                quad.uv[j][0] = 0.0f;
            }
            if (1.0f < quad.uv[j][1]) {
                quad.uv[j][1] = 1.0f;
            } else if (quad.uv[j][1] < 0.0f) {
                quad.uv[j][1] = 0.0f;
            }
        }
    } else {
        for (n = 0; n < 4; n++) {
            world_to_screen_uv(&quad.v[n], &quad.uv[n][0], &quad.uv[n][1]);
            if (rand_below(1) == 0) {
                quad.uv[n][0] += rand_range(-jitter, jitter);
                quad.uv[n][1] += rand_range(-jitter, jitter);
            }
            if (1.0f < quad.uv[n][0]) {
                quad.uv[n][0] = 1.0f;
            } else if (quad.uv[n][0] < 0.0f) {
                quad.uv[n][0] = 0.0f;
            }
            if (1.0f < quad.uv[n][1]) {
                quad.uv[n][1] = 1.0f;
            } else if (quad.uv[n][1] < 0.0f) {
                quad.uv[n][1] = 0.0f;
            }
        }
    }
    /* The second pass uses the texture register the caller saved in the pvars (the frame copy). */
    quad.tex0 = ((VidcomicHoloShieldDistortQuadDrawVars *)shield->pvar)->tex;
    quad.unk_80 = (0xFF90L << 32) | 0x260;
    quad.gif = (0x8000L << 24) | 0x54;
    quad.unk_70 = 0;
    packet_set_gs_register(0x47, 0x53001);
    fx_quad_draw(&quad, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L36_0037CF50 */
