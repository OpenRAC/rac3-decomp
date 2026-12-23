#include "common.h"
#include "names/levels/data_36.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L36_0037BDF0 */
typedef struct { u8 pad0[0x10]; vu0_v4 pos; } VidcomicHoloShieldMoby;
typedef struct { u8 pad[0x18]; u8 kind, count; u16 id; u8 tail[0x14]; } VidcomicHoloShieldDamage;
typedef struct { vu0_v4 point; vu0_v4 pad; vu0_v4 surface_normal; } VidcomicCollisionContact;
typedef struct { f32 r,g,b,zero; vu0_v4 pos; } VidcomicPointLight;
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
extern void draw_callback_add(void *, u8 *);
extern void vidcomic_holo_shield_flight_draw(u8 *);
extern void vidcomic_holo_shield_particles(u8 *, vu0_v4 *, vu0_v4 *);
extern f32 rand_range(f32, f32);
extern s32 holo_shield_slots_full(void);
extern void holo_shield_slot_add(void *);
extern void vidcomic_holo_shield_wall_animate(u8 *, s32);
extern s32 timer_tick(void *);
/* Updates the vid-comic's Holo Shield. State 0 flies until it hits something, 1 scatters the 28
   wall points and takes a shield slot, 2 stands, 3 reacts to a hit until a short timer runs out,
   and 4 removes it after 17 more frames. */
void vidcomic_holo_shield_update(u8 *shield) {
    vu0_v4 old_position, point, velocity;
    VidcomicHoloShieldDamage damage;
    u8 *pvars = *(u8 **)(shield + 0x68);
    s32 i;
    f32 speed;
    VidcomicHoloShieldMoby *body = (VidcomicHoloShieldMoby *)shield;

    switch (shield[0x20]) {
    case 0:
        old_position = body->pos;
        speed = vec_length(pvars);
        vec_add_ab(&body->pos, pvars, &body->pos);
        *(f32 *)(pvars + 0x40) = angle_add(*(f32 *)(pvars + 0x40), 0.69813174f);
        vec_set_length(pvars + 0x10, pvars + 0x10, fast_sin(*(f32 *)(pvars + 0x40)) * 0.05f);
        vec_set_length(pvars + 0x20, pvars + 0x20, fast_sin(*(f32 *)(pvars + 0x40)) * 0.05f);
        vec_add_ab(pvars, pvars + 0x10, pvars);
        vec_add_ab(pvars, pvars + 0x20, pvars);
        vec_set_length(pvars, pvars, speed);
        /* The speed decays to 0.76 of its old value every frame. */
        vec_set_length(pvars, pvars, speed * 0.76f);
        if (body->pos.x < 2.0f || body->pos.x > 1021.0f ||
            body->pos.y < 2.0f || body->pos.y > 1021.0f ||
            body->pos.z < 2.0f || body->pos.z > 1021.0f) {
            if (*(s32 *)(pvars + 0x48) != -1) light_remove(*(s32 *)(pvars + 0x48));
            *(s32 *)(pvars + 0x48) = -1;
            holo_shield_slot_remove(shield);
            moby_remove(shield);
            break;
        }
        (*(s32 *)(pvars + 0x34))++;
        if (coll_line(&old_position, &body->pos, 0, shield, 0)) {
            body->pos = coll_contact_point_vidcomic_l36[0].point;
            point = coll_contact_point_vidcomic_l36[0].surface_normal;
            vec_set_length(&point, &point, 0.5f);
            vec_add_ab(&body->pos, &body->pos, &point);
            *(s32 *)(pvars + 0x34) = 0;
            moby_set_state(shield, 1, -1);
            velocity = *(vu0_v4 *)pvars;
            vec_scale(&velocity, &velocity, 3.0f);
            velocity.w = 5627.925f;
            damage_info_fill(&damage, shield, 0x10000, 5.0f, &velocity);
            damage.count = 1;
            damage.id = *(u16 *)(shield + 0xAA);
            damage.kind = 0;
            if (*(s32 *)((u8 *)coll_contact_point_vidcomic_l36 - 8) != 0) {
                if (*(s32 *)((u8 *)coll_contact_point_vidcomic_l36 - 8) != *(s32 *)(pvars + 0x38)) {
                    ball_damage(coll_contact_point_vidcomic_l36, 0, shield, &damage, 1.0f);
                }
            } else {
                ball_damage(coll_contact_point_vidcomic_l36, 0, shield, &damage, 1.0f);
            }
        }
        if (*(s32 *)(pvars + 0x48) == -1) {
            *(s32 *)(pvars + 0x48) = light_add_floats(&body->pos, 5.0f, 0.0f, 0.5f, 0.25f, 0.125f);
        } else {
            VidcomicPointLight *light = &point_lights[*(s32 *)(pvars + 0x48)];
            light->pos = body->pos;
            light->pos.w = 5.0f;
            light->r = 0.5f;
            light->g = 0.25f;
            light->b = 0.125f;
            light->zero = 0.0f;
        }
        point = body->pos;
        point.w = 0.5f;
        if (sphere_frustum_classify(&point, 96.0f) > 0) {
            draw_callback_add(vidcomic_holo_shield_flight_draw, shield);
            velocity = body->pos;
            vidcomic_holo_shield_particles(shield, &velocity, &old_position);
        }
        if (*(s32 *)(pvars + 0x34) > 100) {
            *(s32 *)(pvars + 0x34) = 0;
            moby_set_state(shield, 1, -1);
        }
        break;
    case 1:
        for (i = 0; i < 28; i++) {
            point.x = body->pos.x + rand_range(-0.5f, 0.5f);
            point.y = body->pos.y + rand_range(-0.5f, 0.5f);
            point.z = body->pos.z + rand_range(-0.5f, 0.5f);
            ((vu0_v4 *)(pvars + 0x60))[i] = point;
            ((f32 *)(pvars + 0x220))[i] = rand_range(0.10471976f, 0.19198623f);
        }
        if (!holo_shield_slots_full()) holo_shield_slot_add(shield);
        moby_set_state(shield, 2, -1);
        break;
    case 2:
        if (++*(s32 *)(pvars + 0x34) > 2500) {
            *(s32 *)(pvars + 0x34) = 0;
            moby_set_state(shield, 4, -1);
        }
        point = body->pos;
        point.w = 0.5f;
        if (sphere_frustum_classify(&point, 96.0f) > 0) vidcomic_holo_shield_wall_animate(shield, 0);
        break;
    case 3:
        if (++*(s32 *)(pvars + 0x34) > 2500) {
            *(s32 *)(pvars + 0x34) = 0;
            moby_set_state(shield, 4, -1);
        }
        if (timer_tick(pvars + 0x58)) {
            moby_set_state(shield, 2, -1);
            *(s32 *)(pvars + 0x58) = 25;
        }
        point = body->pos;
        point.w = 0.5f;
        if (sphere_frustum_classify(&point, 96.0f) > 0) vidcomic_holo_shield_wall_animate(shield, 1);
        break;
    case 4:
        if (++*(s32 *)(pvars + 0x34) > 17) {
            if (*(s32 *)(pvars + 0x48) != -1) light_remove(*(s32 *)(pvars + 0x48));
            *(s32 *)(pvars + 0x48) = -1;
            holo_shield_slot_remove(shield);
            moby_remove(shield);
        }
        break;
    }
}

/* localdecomp:end func_L36_0037BDF0 */

/* localdecomp:start func_L36_0037C440 */
extern long fx_tex0(s32);
extern f32 fast_sin(f32);
extern void fx_billboard(u8 *, s32, s32, s32, f32, f32, f32);
extern void vidcomic_holo_shield_distort_quad_draw(u8 *, u8 *, s32, s32, f32, f32, f32, f32);
/* Draw callback for the standing Holo Shield: at each of its 28 wall points draws two billboards
   rolled in opposite directions and a quad that distorts the picture behind it. */
void vidcomic_holo_shield_wall_draw(u8 *shield) {
    u8 *pvars = *(u8 **)(shield + 0x68);
    u8 *point;
    f32 *angle;
    s32 i;
    *(long *)(pvars + 0x50) = fx_tex0(-1);
    angle = (f32 *)(pvars + 0x290);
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
extern long fx_tex0(s32);
extern f32 fast_sin(f32);
extern void fx_billboard(u8 *, s32, s32, s32, f32, f32, f32);
extern void vidcomic_holo_shield_distort_quad_draw(u8 *, u8 *, s32, s32, f32, f32, f32, f32);
/* The same draw as `vidcomic_holo_shield_wall_draw` with a different billboard color, used while the Holo
   Shield reacts to a hit. */
void vidcomic_holo_shield_hit_draw(u8 *shield) {
    u8 *pvars = *(u8 **)(shield + 0x68);
    u8 *point;
    f32 *angle;
    s32 i;
    *(long *)(pvars + 0x50) = fx_tex0(-1);
    angle = (f32 *)(pvars + 0x290);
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
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern f32 rand_range(f32, f32);
extern void draw_callback_add(void *, u8 *);
extern void vidcomic_holo_shield_hit_draw(u8 *);
extern void vidcomic_holo_shield_wall_draw(u8 *);
/* Animates the Holo Shield's 28 wall points (turns each 5 degrees about the up axis through the
   shield and bobs it) and queues the draw callback; hit picks the hit-reaction color. */
void vidcomic_holo_shield_wall_animate(u8 *shield, s32 hit) {
    u8 *pvars = *(u8 **)(shield + 0x68);
    vu0_v4 up, offset, turned;
    u8 *point;
    f32 *angle;
    s32 i;
    f32 bob;
    gravity_up(shield + 0x10, &up);
    angle = (f32 *)(pvars + 0x290);
    point = pvars + 0x60;
    i = 0x1B;
    do {
        vec_sub_ab(&offset, point, shield + 0x10);
        vec_rotate_axis(&turned, &offset, &up, 0.0872664626f);
        i--;
        vec_add_ab(point, &turned, shield + 0x10);
        /* The 28 floats just before the angles are each point's turn rate. */
        *angle = angle_add(angle[0], angle[-28]);
        bob = fast_sin(*angle);
        angle++;
        bob = bob * rand_range(0.01f, 0.015f);
        *(f32 *)(point + 8) += bob;
        point += 0x10;
    } while (i >= 0);
    if (hit != 0) {
        draw_callback_add(vidcomic_holo_shield_hit_draw, shield);
    } else {
        draw_callback_add(vidcomic_holo_shield_wall_draw, shield);
    }
}
/* localdecomp:end func_L36_0037C740 */

/* localdecomp:start func_L36_0037C880 */
extern f32 angle_add(f32, f32);
extern f32 rand_angle(void);
extern void fx_billboard(u8 *, s32, s32, s32, f32, f32, f32);
/* Draws the Holo Shield in flight: six billboards on top of each other, rolling at different
   rates from a phase in its pvars that it advances each call. */
void vidcomic_holo_shield_flight_draw(u8 *shield) {
    u8 *pvars = *(u8 **)(shield + 0x68);
    f32 phase;
    u8 *position;
    phase = angle_add(*(f32 *)(pvars + 0x30), 0.017453292f);
    *(f32 *)(pvars + 0x30) = phase;
    position = shield + 0x10;
    fx_billboard(position, 0x39, 0x40505050, 1, 0.5f, 0.08f, angle_add(phase * 2.5f, 0.0f));
    fx_billboard(position, 0x2A, 0x2040207F, 1, 0.5f, 0.08f, angle_add(-*(f32 *)(pvars + 0x30) * 1.5f, 0.0f));
    fx_billboard(position, 0x2C, 0x2040207F, 1, 0.5f, 0.08f, angle_add(*(f32 *)(pvars + 0x30), 0.0f));
    fx_billboard(position, 0x31, 0x20007FFF, 1, 0.36f, 0.08f, *(f32 *)(pvars + 0x30) * 0.5f);
    fx_billboard(position, 0x31, 0x20007FFF, 1, 0.36f, 0.08f, *(f32 *)(pvars + 0x30) * -0.5f);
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
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 angle_add(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern s32 func_0013D3E0(void);
extern void vec_jitter(void *, f32);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
/* Emits the flying Holo Shield's particles: embers every 0.1 units between its old and new
   positions, an occasional fire puff in its first 50 frames, and three sprites on a turning
   triangle around it. */
void vidcomic_holo_shield_particles(u8 *shield, vu0_v4 *new_position, vu0_v4 *old_position) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 drift;
    vu0_v4 basis[3];
    vu0_v4 spot;
    u8 *pvars;
    f32 travelled;
    s32 steps;
    s32 i;
    s32 k = 0;

    from = *new_position;
    pvars = *(u8 **)(shield + 0x68);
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
        u8 *particle;
        f32 speed_roll = rand_range(0.1f, 0.2f);
        vec_scale(&vel, &hero_gravity_down, -(speed_roll * 0.020000001f));
        life = rand_int(3, 6);
        if (func_0013D3E0() & 2) {
            alpha = 0x40;
            color = 0x407FFF;
        } else {
            alpha = 0x60;
            color = 0x4040FF;
        }
        particle = particle_spawn_ember(&pos, &vel, (life * 5 + 2) / 6, alpha, color, spin, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (particle != 0) {
            particle[2] = *particle_texture_lists_vidcomic_l36[0x5C / 4];
            particle[3] = (alpha == 0x40) ? 0x48 : 0x44;
        }
    }
    if (*(s32 *)(pvars + 0x34) < 0x32 && rand_below(2)) {
        s32 puff_color;
        u8 *particle;
        vec_scale(&drift, pvars, -0.040000003f);
        puff_color = 0x7F80DFFF;
        vec_jitter(&drift, 0.120000005f);
        drift.z += 0.060000002f;
        if (rand_below(2)) {
            puff_color = 0x7F407FFF;
        }
        particle = particle_spawn_fire_puff(shield + 0x10, &drift, puff_color, 0xFF, rand_int(8, 0x11), 0, -1, -1, 0, 94500.0f);
        if (particle != 0) {
            *(f32 *)(particle + 0x2C) = 0.0024f;
            particle[2] = *particle_texture_lists_vidcomic_l36[0xD4 / 4];
        }
    }
    vidcomic_holo_shield_sprite_angles[0] = angle_add(vidcomic_holo_shield_sprite_angles[0], vidcomic_holo_shield_sprite_spin_x * 0.017453292f * 0.020000001f);
    vidcomic_holo_shield_sprite_angles[1] = angle_add(vidcomic_holo_shield_sprite_angles[1], vidcomic_holo_shield_sprite_spin_y * 0.017453292f * 0.020000001f);
    vidcomic_holo_shield_sprite_angles[2] = angle_add(vidcomic_holo_shield_sprite_angles[2], vidcomic_holo_shield_sprite_spin_z * 0.017453292f * 0.020000001f);
    mat3_from_euler_vu0(basis, vidcomic_holo_shield_sprite_angles);
    for (k = 0; k < 3; k++) {
        u8 *particle;
        vec_rotate_by_matrix(&spot, &vidcomic_holo_shield_sprite_offsets[k], basis);
        if (*(s32 *)(pvars + 0x34) >= 6) {
            vec_set_length(&spot, &spot, vidcomic_holo_shield_sprite_radius);
        } else {
            vec_set_length(&spot, &spot, 0.0f);
        }
        vec_add_ab(&spot, &spot, shield + 0x10);
        vec_sub_ab(&drift, &spot, shield + 0x10);
        vec_set_length(&drift, &drift, vidcomic_holo_shield_sprite_drift_speed * 0.020000001f);
        particle = particle_spawn_sprite(&spot, &drift, 0xC, 0x204080, (s32)rand_range_signed(2.0f, 5.0f), 0x6F,
                              0, 63000.004f, rand_range(0.119999997f, 0.180000007f) * 210000.0f, 0.0f, 6);
        if (particle != 0) {
            particle[3] = rand_below(4) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L36_0037CA40 */

/* localdecomp:start func_L36_0037CF50 */
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} VidcomicHoloShieldQuad;
extern vu0_v4 camera_position;
extern vu0_v4 hero_gravity_down;
extern vu0_v4 billboard_quad_corners[4];
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_quad_draw(void *, s32, s32);
extern void world_to_screen_uv(void *, f32 *, f32 *);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);

/* Draws a textured quad of the given size at pos, facing the point `camera_position` (probably the
   camera) and moved lift units towards it, then draws it again with the frame copy as its
   texture to distort what is behind. A nonzero widen samples an area twice the quad's size;
   jitter randomly offsets the sample points. */
void vidcomic_holo_shield_distort_quad_draw(u8 *shield, u8 *pos, s32 texture, s32 widen, f32 size, f32 lift, f32 roll, f32 jitter)
{
    VidcomicHoloShieldQuad quad;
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
    quad.u78 = *(unsigned long *)(*(u8 **)(shield + 0x68) + 0x50);
    quad.u80 = (0xFF90L << 32) | 0x260;
    quad.gif = (0x8000L << 24) | 0x54;
    quad.u70 = 0;
    packet_set_gs_register(0x47, 0x53001);
    fx_quad_draw(&quad, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L36_0037CF50 */
