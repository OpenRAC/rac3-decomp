#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/variants/levels/shared/render/electric_arc_draw.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_render_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

typedef void (*Fn_33CA98)(u8 *);


/* localdecomp:start func_L01_0033E0C8 */
#include "vu0.h"
/* Draws one energy arc: lays 25 points along a cubic curve from the arc's start to its end, with
   the two orbit offsets as control points, jitters each one randomly and draws the ribbon. It is
   brighter while the arc's timer is 6 or more. */
void electric_arc_draw_l01(u8 *owner, void *arc_data) {
    extern void vec_cubic(void *, void *, void *, void *, void *, f32);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length_0033E0C8(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern void electric_arc_ribbon_draw_l01_0033E0C8(void *, s32, void *, s32);
    Effect *arc = arc_data;
    vu0_q points[25];
    vu0_v4 control_start, control_end, jitter;
    vu0_q *point = points;
    s32 i;
    for (i = 0; i < 24; i++, point++) {
        /* both ends go into VU0 registers first; the "j" class has only vf1 and vf2, so the second
           is spilled to the stack around the first sum (retail's sqc2/lqc2 at sp+0x1C0) */
        vu0_q start_q, end_q, control_start_q, control_end_q;
        __asm__("lqc2 %0, %1" : "=j"(start_q) : "m"(*(vu0_v4 *)arc->origin));
        __asm__("lqc2 %0, %1" : "=j"(end_q) : "m"(*(vu0_v4 *)arc->attached));
        *(vu0_q *)&control_start = *(vu0_q *)arc->pos;
        *(vu0_q *)&control_end = *(vu0_q *)arc->second;
        __asm__("lqc2 %0, %1" : "=j"(control_start_q) : "m"(*(vu0_v4 *)&control_start));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(control_start_q) : "j"(control_start_q), "j"(start_q));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&control_start) : "j"(control_start_q));
        __asm__("lqc2 %0, %1" : "=j"(control_end_q) : "m"(*(vu0_v4 *)&control_end));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(control_end_q) : "j"(control_end_q), "j"(end_q));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&control_end) : "j"(control_end_q));
        vec_cubic(point, arc->origin, arc->attached, &control_start, &control_end, (f32)i / 23.0f);
        jitter.w = 0.0f;
        jitter.x = rand_range(-1.0f, 1.0f);
        jitter.y = rand_range(-1.0f, 1.0f);
        jitter.z = rand_range(-1.0f, 1.0f);
        vec_set_length_0033E0C8(&jitter, &jitter, 0.075f);
        vec_add_ab(point, point, &jitter);
    }
    if (arc->timer >= 6) electric_arc_ribbon_draw_l01_0033E0C8(owner, rand_int(64, 128), points, 25);
    else electric_arc_ribbon_draw_l01_0033E0C8(owner, rand_int(0, 64), points, 25);
}
/* localdecomp:end func_L01_0033E0C8 */

/* localdecomp:start func_L01_0033E290 */
/* Overwrites the last of a list of points with a straight extrapolation of the two before it. */
void points_l01_extrapolate_last(vu0_v4 *points, s32 count) {
    vu0_v4 step;

    vec_sub_ab(&step, &points[count - 2], &points[count - 3]);
    vec_add_ab(&points[count - 1], &points[count - 2], &step);
}
/* localdecomp:end func_L01_0033E290 */


/* localdecomp:start func_L01_0033E2D0 */
extern f32 camera_position_0033E2D0[];
/* Draws a camera-facing ribbon through the points as two quad strips, a narrow core and a wider
   dimmer glow, with the texture coordinates advancing by a third per segment. brightness is the
   blend strength; the glow uses a third of it. */
void electric_arc_ribbon_draw_l01(s32 unused, s32 brightness, f32 (*points)[4], s32 count) {
    extern unsigned long fx_tex0(s32);
    extern void points_l01_extrapolate_last(vu0_v4 *, s32);
    extern void quad_packet_init(f32 *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    extern void vec4_transform(f32 *, f32 *, f32 *);
    extern void fx_quad_draw(f32 *, s32, s32);
    f32 core_quad[36] __attribute__((aligned(16)));
    f32 glow_quad[36] __attribute__((aligned(16)));
    f32 direction[4] __attribute__((aligned(16)));
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 side[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 core_half[4] __attribute__((aligned(16)));
    f32 glow_half[4] __attribute__((aligned(16)));
    s32 i;
    s32 edge_color = 0x8000FF00;
    unsigned long texture;
    f32 u, v;
    f32 u_step;
    texture = fx_tex0(43);
    *(unsigned long *)&core_quad[28] = 0;
    *(unsigned long *)&core_quad[32] = 0x0000FF9000000260UL;
    *(unsigned long *)&core_quad[34] = ((unsigned long)brightness << 32) | 104;
    *(s32 *)&core_quad[17] = 0x7FFFFFFF;
    *(s32 *)&core_quad[16] = 0x7FFFFFFF;
    *(unsigned long *)&core_quad[30] = texture;
    texture = fx_tex0(43);
    *(unsigned long *)&glow_quad[28] = 0;
    *(unsigned long *)&glow_quad[32] = 0x0000FF9000000260UL;
    *(unsigned long *)&glow_quad[34] = ((unsigned long)(u32)(brightness / 3) << 32) | 104;
    *(unsigned long *)&glow_quad[30] = texture;
    *(vu0_q *)core_half = 0;
    *(vu0_q *)glow_half = 0;
    core_half[2] = 0.05f;
    glow_half[2] = 0.2f;
    *(s32 *)&core_quad[17] = edge_color;
    *(s32 *)&glow_quad[16] = edge_color;
    core_half[3] = 1.0f; glow_half[3] = 1.0f;
    points_l01_extrapolate_last((vu0_v4 *)points, count);
    quad_packet_init(core_quad);
    quad_packet_init(glow_quad);
    core_quad[20]=0.0f; core_quad[21]=0.0f; core_quad[22]=0.0f; core_quad[23]=1.0f;
    core_quad[24]=1.0f; core_quad[25]=0.0f; core_quad[26]=1.0f; core_quad[27]=1.0f;
    glow_quad[20]=0.0f; glow_quad[21]=0.0f; glow_quad[22]=0.0f; glow_quad[23]=1.0f;
    glow_quad[24]=0.33f; glow_quad[25]=0.0f; glow_quad[26]=0.33f; glow_quad[27]=1.0f;
    vec_sub_ba(direction, points[1], points[0]);
    vec_set_length(direction, direction, 1.0f);
    vec_sub_ab(to_camera, &camera_position_0033E2D0, points[0]);
    vec3_cross(side, to_camera, direction);
    vec_set_length(side, side, 1.0f);
    vec3_cross(to_camera, direction, side);
    *(vu0_q *)pos = *(vu0_q *)points[0];
    *(vu0_q *)core_quad = *(vu0_q *)core_half;
    vec_scale(core_quad + 4, core_quad, -1.0f);
    vec4_transform(core_quad, core_quad, direction);
    vec4_transform(core_quad + 4, core_quad + 4, direction);
    *(vu0_q *)glow_quad = *(vu0_q *)glow_half;
    vec_scale(glow_quad + 4, glow_quad, -1.0f);
    vec4_transform(glow_quad, glow_quad, direction);
    vec4_transform(glow_quad + 4, glow_quad + 4, direction);
    for (i = 1; i < count - 1; i++) {
        *(vu0_q *)&core_quad[8] = *(vu0_q *)core_half;
        vec_scale(core_quad + 12, core_quad + 8, -1.0f);
        *(vu0_q *)&glow_quad[8] = *(vu0_q *)glow_half;
        vec_scale(glow_quad + 12, glow_quad + 8, -1.0f);
        vec_sub_ab(direction, points[i + 1], points[i]);
        vec_set_length(direction, direction, 1.0f);
        vec_sub_ab(to_camera, &camera_position_0033E2D0, points[i]);
        vec3_cross(side, to_camera, direction);
        vec_set_length(side, side, 1.0f);
        vec3_cross(to_camera, direction, side);
        *(vu0_q *)pos = *(vu0_q *)points[i];
        vec4_transform(core_quad + 8, core_quad + 8, direction);
        vec4_transform(core_quad + 12, core_quad + 12, direction);
        vec4_transform(glow_quad + 8, glow_quad + 8, direction);
        u_step = 0.33f;
        vec4_transform(glow_quad + 12, glow_quad + 12, direction);
        *(s32 *)&core_quad[19] = 0x7F7F7F7F;
        *(s32 *)&core_quad[18] = 0x7F7F7F7F;
        *(s32 *)&glow_quad[19] = edge_color;
        *(s32 *)&glow_quad[18] = edge_color;
        fx_quad_draw(core_quad, 0, 0);
        fx_quad_draw(glow_quad, 0, 0);
        u = i * u_step;
        v = u + u_step;
        if (u >= 1.0f) { u -= 1.0f; v -= 1.0f; }
        glow_quad[20] = u; glow_quad[24] = v; glow_quad[22] = u; glow_quad[26] = v;
        *(vu0_q *)core_quad = *(vu0_q *)&core_quad[8];
        *(vu0_q *)&core_quad[4] = *(vu0_q *)&core_quad[12];
        *(vu0_q *)glow_quad = *(vu0_q *)&glow_quad[8];
        *(vu0_q *)&glow_quad[4] = *(vu0_q *)&glow_quad[12];
    }
}
/* localdecomp:end func_L01_0033E2D0 */

LINKER_REMNANT("asm/levels", func_L01_0033E758);

/* localdecomp:start func_L01_0033E760 */
typedef struct {
    u8 pad0[4];
    s16 life_frames;
    s16 flight_frames;
    s16 charge_frames;
    s16 brake_frames;
    f32 spin_x;
    f32 spin_y;
    s32 timer14;
    u8 pad18[8];
    vu0_v4 brake_velocity;
    vu0_v4 velocity;
} ChargeOrbVars;
extern struct Hero hero_0033E760;
extern vu0_v4 hero_gravity_down;
extern u8 zero_vector_0033E760[8];
extern vu0_v4 coll_resolved_position[];
extern f32 charge_orb_gravity_scale;
extern s32 charge_orb_charge_frames;
extern s32 charge_orb_brake_frames;
extern s32 charge_orb_push_frames;
extern f32 charge_orb_push_radius_start;
extern f32 charge_orb_push_radius_end;
extern struct Moby *charge_orb_charging_moby;
__asm__(".extern D_L01_001DD024, 4");
__asm__(".extern D_L01_001DD02C, 4");
__asm__(".extern D_L01_001DD03C, 4");
__asm__(".extern D_L01_001DD040, 4");
__asm__(".extern D_L01_001DD044, 4");
__asm__(".extern D_L01_001DD048, 4");
__asm__(".extern D_L01_001DD04C, 4");
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern f32 vec3_dot(void *, void *);

/* Update of a thrown orb. It flies under gravity, bouncing off the world, then brakes to a stop;
   only one orb at a time may then charge, pushing outward as a shrinking or growing sphere while
   effects gather, and finally it bursts and is removed. It is also removed if its life runs out
   or it leaves the level bounds. */
void charge_orb_update(struct Moby *moby) {
    extern void offset_down_gravity(void *, void *, void *, f32);
    extern f32 angle_add(f32, f32);
    extern void charge_orb_collide();
    extern s32 timer_tick_short(void *);
    extern void charge_orb_arcs_reset(void *);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern void charge_orb_arcs_update(void *);
    extern void draw_callback_add(void *, void *);
    extern void charge_orb_draw(void *);
    extern void moby_remove(void *);
    extern void charge_orb_spawn_smoke_ring(void *);
    extern void charge_orb_pulses_update(void *);
    extern void charge_orb_spawn_gather_smoke(struct Moby *);
    extern void timer_tick(void *);
    extern void charge_orb_damage_touching(struct Moby *);
    extern void blast_pieces_spawn(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32,
                                  s32, s32, s32, s32, s32, s32, s32, s32, s32);
    vu0_v4 burst_dir;
    ChargeOrbVars *vars = moby->pvar;

    if ((hero_0033E760.item_slots[0].moby == 0 || hero_0033E760.item_slots[0].moby->oclass != 0xC0) && moby->state == 0) goto destroy;
    if (hero_0033E760.body_kind && moby->state == 0) { moby_remove(moby); return; }
    if ((hero_0033E760.look_cam_ready || hero_0033E760.no_hold) && moby->state == 0) moby->mode_flags |= 0x41;
    else moby->mode_flags &= 0xFFBE;
    switch (moby->state) {
    /* States: 1 flying, 2 braking, 3 charging, 90 spent. */
    case 1:
        burst_dir = moby->position;
        vec_add_ab(&moby->position, &moby->position, &vars->velocity);
        offset_down_gravity(&moby->position, &vars->velocity, &vars->velocity, charge_orb_gravity_scale * 0.00040000002f);
        moby->rotation.x = angle_add(moby->rotation.x, vars->spin_x);
        moby->rotation.y = angle_add(moby->rotation.y, vars->spin_y);
        charge_orb_collide(moby);
        if (timer_tick_short(&vars->life_frames)) goto destroy;
        if (moby->position.x < 2.0f || moby->position.x > 1021.0f || moby->position.y < 2.0f || moby->position.y > 1021.0f
            || moby->position.z < 2.0f || moby->position.z > 1021.0f) goto destroy;
        if (vec3_dot(&hero_gravity_down, &vars->velocity) > 0.0f && timer_tick_short(&vars->flight_frames)) {
            moby->state = 2;
            vars->charge_frames = (charge_orb_charge_frames * 5 + 2) / 6;
            vars->brake_frames = (charge_orb_brake_frames * 5 + 2) / 6;
            vars->brake_velocity = vars->velocity;
            charge_orb_arcs_reset(moby);
        }
        break;
    case 2:
        vec3_lerp(&vars->velocity, zero_vector_0033E760, &vars->brake_velocity,
                      (f32)vars->brake_frames / (f32)((charge_orb_brake_frames * 5 + 2) / 6));
        vec_add_ba(&moby->position, &moby->position, &vars->velocity);
        moby->rotation.x = angle_add(moby->rotation.x, vars->spin_x);
        moby->rotation.y = angle_add(moby->rotation.y, vars->spin_y);
        charge_orb_arcs_update(moby);
        draw_callback_add(charge_orb_draw, moby);
        if (coll_sphere_push(&moby->position, 0, hero_0033E760.body_moby, 0.25f)) moby->position = coll_resolved_position[0];
        if (moby->position.x < 2.0f || moby->position.x > 1021.0f || moby->position.y < 2.0f || moby->position.y > 1021.0f
            || moby->position.z < 2.0f || moby->position.z > 1021.0f) {
destroy:
            moby_remove(moby);
            return;
        }
        if (timer_tick_short(&vars->brake_frames) && charge_orb_charging_moby == 0) {
            moby->state = 3;
            vars->timer14 = (charge_orb_push_frames * 5 + 2) / 6;
            charge_orb_charging_moby = moby;
            charge_orb_spawn_smoke_ring(moby);
        }
        break;
    case 3:
        moby->rotation.x = angle_add(moby->rotation.x, vars->spin_x);
        moby->rotation.y = angle_add(moby->rotation.y, vars->spin_y);
        charge_orb_arcs_update(moby);
        charge_orb_pulses_update(moby);
        if (vars->charge_frames >= 50) charge_orb_spawn_gather_smoke(moby);
        draw_callback_add(charge_orb_draw, moby);
        timer_tick(&vars->timer14);
        if (vars->timer14) {
            f32 radius = charge_orb_push_radius_end + (charge_orb_push_radius_start - charge_orb_push_radius_end)
                * ((f32)vars->timer14 / (f32)((charge_orb_push_frames * 5 + 2) / 6));
            if (coll_sphere_push(&moby->position, 2, hero_0033E760.body_moby, radius)) moby->position = coll_resolved_position[0];
        }
        charge_orb_damage_touching(moby);
        if (timer_tick_short(&vars->charge_frames)) {
            qzero(&burst_dir);
            blast_pieces_spawn(moby, &burst_dir, &moby->position, 0.0f, 0.0f, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f,
                              5, 2, 4, -1, 1, 5, -1, 0, 0x1010001);
            charge_orb_charging_moby = 0;
            moby->state = 90;
        }
        break;
    case 90:
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L01_0033E760 */

LINKER_REMNANT("asm/levels", func_L01_0033ED28);

/* localdecomp:start func_L01_0033ED30 */
typedef struct {
    u8 pad0[0x30];
    vu0_v4 velocity;
} M_33ED30;
extern struct Hero hero;
extern s32 level_custom_gravity;
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_reflect(void *, void *, void *);

/* Keeps a flying moby out of the world: if its sphere overlaps something it is pushed out and
   its velocity reflected off the surface, leaving the vertical part unchanged. With
   `level_custom_gravity` set, vertical means toward the point at hero+0xB0 rather than the z axis. */
void charge_orb_collide(struct Moby *moby) {
    vu0_v4 up;
    vu0_v4 vertical;
    vu0_v4 horizontal;
    M_33ED30 *vars;
    f32 saved_z;
    f32 up_speed;

    vars = moby->pvar;
    if (coll_sphere_push(&moby->position, 0, hero.body_moby, 0.25f) != 0) {
        *(vu0_q *)&moby->position = *(vu0_q *)&coll_resolved_position[0];
        if (level_custom_gravity != 0) {
            vec_sub_ab(&up, &hero.gravity_point, &moby->position);
            vec_set_length(&up, &up, 1.0f);
            up_speed = vec3_dot(&up, &vars->velocity);
            vec_scale(&vertical, &up, up_speed);
            vec_sub_ab(&horizontal, &vars->velocity, &vertical);
            vec_reflect(&vars->velocity, &horizontal, &coll_resolved_position[1]);
            vec_add_ab(&vars->velocity, &vars->velocity, &vertical);
        } else {
            saved_z = vars->velocity.z;
            vars->velocity.z = 0.0f;
            vec_reflect(&vars->velocity, &vars->velocity, &coll_resolved_position[1]);
            vars->velocity.z = saved_z;
        }
    }
}
/* localdecomp:end func_L01_0033ED30 */

/* localdecomp:start func_L01_0033EE50 */
#include "vu0.h"

typedef struct {
    vu0_v4 v;
    u8 *owner;
    s32 flags;
    u8 unk_18;
    u8 unk_19;
    u16 oclass;
    s32 unk_1C;
    s32 unk_20;
} ChargeOrbDamage;

extern s32 frame_counter;
extern s32 hero_moby[];
extern f32 D_L01_001DD020_0033EE50;
__asm__(".extern D_L01_001DD020_0033EE50, 4");
extern u8 *moby_list_head;
__asm__(".extern D_L01_001E0028_0033EE50, 4");
extern s32 ball_damage(void *, s32, f32, s32, ChargeOrbDamage *);
extern f32 vec_distance(void *, void *);
extern void moby_empty_update_2(struct ChargeOrbDamageRecord *, struct Moby *);

/*
 * Every other frame, damages whatever a ball around the moby touches. It then walks the list at
 * `moby_list_head` and calls ``moby_empty_update_2``, which is empty, for each nearby entry whose
 * class byte is 0x13.
 */
void charge_orb_damage_touching(struct Moby *moby) {
    ChargeOrbDamage damage;
    struct ChargeOrbDamageRecord *entry;

    if (!(frame_counter & 1)) return;
    qzero(&damage.v);
    damage.flags = 0x10000;
    damage.unk_18 = 8;
    damage.oclass = moby->oclass;
    damage.v.w = 5627.9248f;
    damage.owner = moby;
    damage.unk_19 = 0;
    damage.unk_1C = 0;
    damage.unk_20 = 0;
    ball_damage(&moby->position, 0, D_L01_001DD020_0033EE50, hero_moby[0], &damage);
    if (!(frame_counter & 1)) return;
    for (entry = moby_list_head; entry != 0; entry = entry->entry) {
        if (entry->unk_20 == 0xFE) return;
        if (entry->unk_20 == 0xFD) return;
        if (entry != 0 && entry->unk_24 != 0 && ((u8 *)entry->unk_24)[0x46] == 0x13) {
            if (vec_distance(&entry->unk_10, &moby->position) < D_L01_001DD020_0033EE50) {
                moby_empty_update_2(entry, moby);
            }
        }
    }
}
/* localdecomp:end func_L01_0033EE50 */

/* localdecomp:start func_L01_0033EF90 */
#include "vu0.h"
extern vu0_v4 camera_position_0033EF90;
extern u8 zero_vector_0033EF90[8];
__asm__(".extern D_L01_001D66B0_0033EF90, 16");
extern f32 charge_orb_gather_smoke_size;
extern s32 charge_orb_gather_smoke_color;
extern s32 charge_orb_gather_smoke_frames;
extern f32 charge_orb_smoke_radius;
extern f32 charge_orb_still_smoke_size;
extern u32 charge_orb_still_smoke_color;
extern u32 charge_orb_still_smoke_alpha;
__asm__(".extern D_L01_001DD05C, 4");
__asm__(".extern D_L01_001DD060, 4");
__asm__(".extern D_L01_001DD064, 4");
__asm__(".extern D_L01_001DD068, 4");
__asm__(".extern D_L01_001DD06C, 4");
__asm__(".extern D_L01_001DD070, 4");
__asm__(".extern D_L01_001DD074, 4");
extern f32 rand_angle(void);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 rand_below(s32);
extern void vec_set_length_0033EF90(void *, void *, f32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);

/* Spawns a smoke particle at a random point on a camera-facing circle around the moby, moving
   inward, and one time in three a second still particle just behind the moby from the camera. */
void charge_orb_spawn_gather_smoke(struct Moby *moby) {
    vu0_v4 radius_vec;
    vu0_v4 to_camera;
    vu0_v4 offset;
    vu0_v4 spawn_pos;
    vu0_v4 velocity;
    s32 spin;
    s32 frames;
    struct ChargeOrbSpawnGatherSmokeParticle *particle;
    struct ChargeOrbSpawnStillVars *still_vars;
    struct ChargeOrbSpawnSmokeVars *smoke_vars;

    *(vu0_q *)&radius_vec = 0;
    radius_vec.z = charge_orb_smoke_radius;
    vec_sub_ab(&to_camera, &camera_position_0033EF90, &moby->position);
    vec_rotate_axis(&offset, &radius_vec, &to_camera, rand_angle());
    vec_add_ba(&spawn_pos, &moby->position, &offset);
    spin = rand_below(16);
    if (rand_below(2)) {
        spin = -spin;
    }
    frames = (charge_orb_gather_smoke_frames * 5 + 2) / 6;
    vec_set_length_0033EF90(&velocity, &offset, -(charge_orb_smoke_radius / (f32)frames * 1.2f));
    particle = particle_spawn_smoke(&spawn_pos, 0.5f, 1.0f, 0.99f, charge_orb_gather_smoke_size * 210000.0f, spin, &velocity, charge_orb_gather_smoke_color, 0);
    if (particle != 0) {
        particle->frames = frames;
        smoke_vars = (u8 *)particle + 0x20;
        smoke_vars->unk_04 = 3;
        smoke_vars->unk_0A = 0x7F;
        smoke_vars->frames = particle->frames;
    }
    if (rand_below(3) == 0) {
        vec_set_length_0033EF90(&to_camera, &to_camera, -0.5f);
        vec_add_ab(&spawn_pos, &moby->position, &to_camera);
        particle = particle_spawn_smoke(&spawn_pos, 0.1f, 1.0f, 0.8f, charge_orb_still_smoke_size * 210000.0f, spin, zero_vector_0033EF90, (charge_orb_still_smoke_color & 0xFFFFFF) | (charge_orb_still_smoke_alpha << 24), 0);
        if (particle != 0) {
            particle->frames = 50;
            particle->unk_03 = 0x44;
            still_vars = (u8 *)particle + 0x20;
            still_vars->unk_04 = 3;
            still_vars->unk_0A = charge_orb_still_smoke_alpha;
            still_vars->life = particle->frames;
        }
    }
}
/* localdecomp:end func_L01_0033EF90 */
