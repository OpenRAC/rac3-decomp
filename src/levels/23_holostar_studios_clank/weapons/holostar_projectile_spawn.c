#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "names/variants/levels/23_holostar_studios_clank/weapons/holostar_projectile_spawn.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/holostar_studios_clank_records.h"
#include "structs/moby.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ vu0_v4 pos;
    /* 0x40 */ u8 pad40[0x40];
} HolostarProjectileSpawnAreaCuboid;
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ vu0_v4 pos;
} HolostarShotVars;

#include "vu0.h"
#include "structs/hero.h"

extern f32 blade_enemy_max_speeds[6] __attribute__((section(".sdata"))); __asm__(".extern D_L23_001DE1F0, 4");
extern f32 blade_enemy_accelerations[6] __attribute__((section(".sdata"))); __asm__(".extern D_L23_001DE208, 4");
extern f32 blade_enemy_knockback_distance; __asm__(".extern D_L23_001DE220, 4");
extern f32 blade_enemy_knockback_step; __asm__(".extern D_L23_001DE224, 4");
extern f32 blade_enemy_standoff_distance; __asm__(".extern D_L23_001DE228, 4");
extern f32 D_L23_001DE22C; __asm__(".extern D_L23_001DE22C, 4");
extern f32 blade_enemy_hit_radius; __asm__(".extern D_L23_001DE234, 4");
extern f32 blade_enemy_hit_damage; __asm__(".extern D_L23_001DE238, 4");
extern f32 D_L23_001DE23C; __asm__(".extern D_L23_001DE23C, 4");
extern f32 blade_enemy_hit_damage_bonus; __asm__(".extern D_L23_001DE240, 4");
extern f32 blade_enemy_radius; __asm__(".extern D_L23_001DE248, 4");
extern f32 blade_enemy_leap_start_frame; __asm__(".extern D_L23_001DE254, 4");
extern f32 blade_enemy_leap_peak_frame; __asm__(".extern D_L23_001DE258, 4");
extern f32 blade_enemy_leap_end_frame; __asm__(".extern D_L23_001DE25C, 4");
extern f32 blade_enemy_dodge_distance; __asm__(".extern D_L23_001DE264, 4");
extern f32 blade_enemy_dodge_height; __asm__(".extern D_L23_001DE268, 4");
extern f32 blade_enemy_respawn_min_distance; __asm__(".extern D_L23_001DE26C, 4");
extern f32 blade_enemy_respawn_max_distance; __asm__(".extern D_L23_001DE270, 4");
extern s32 blade_enemy_respawn_skip_node; __asm__(".extern D_L23_001DE278, 4");
extern struct Moby *holostar_boss_moby;
extern s32 hero_moby[];

extern struct Hero hero;
extern struct AreaTable *area_table; __asm__(".extern D_L23_001DED4C, 16");
extern HolostarProjectileSpawnAreaCuboid *cuboid_array_holostar; __asm__(".extern D_L23_001DF240, 16");
extern u8 camera_transform_holostar[];
extern s32 moby_state_entered(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 dist2_xy(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick(void *);
extern s32 anim_frame_reached(void *, f32);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 moby_anim_frame_number(void *);
extern void moby_remove(void *);
extern void moby_point_position(void *, s32, void *);
extern void walker_move_by(void *, void *);
extern void particle_spawn_three_phase(void *, void *, void *, u32, u32, s32, s32, s32, s32);
extern void blade_enemy_tick(struct Moby *);


/* decls from earlier in L23_003AD800.c */
#include "vu0.h"
extern f32 blade_enemy_radius;
__asm__(".extern D_L23_001DE248, 4");
extern f32 blade_enemy_knockback_distance;
__asm__(".extern D_L23_001DE220, 4");
extern vu0_v4 coll_hit_point_holostar;
#include "structs/hero.h"
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern f32 vec_length(void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void moby_colour_pulse_update(void *, void *);
__asm__(".extern D_L23_001DE244, 4");
__asm__(".extern D_L23_001DE248, 4");
extern f32 blade_enemy_strong_health_scale;
#include "vu0.h"
__asm__(".extern D_L23_001DE250, 4");
__asm__(".extern D_L23_001DE274, 4");
extern f32 blade_enemy_blade_length;
extern s32 blade_enemy_trail_points;
extern void moby_joint_matrix(void *, s32, void *);
extern void draw_callback2_add(void *, void *);
void blade_enemy_blades_draw(void *);
#include "vu0.h"
__asm__(".extern D_L23_001DE238, 4");
extern f32 blade_enemy_hit_damage;
extern struct CollResult coll_hit_result;
__asm__(".extern D_L23_001E8780, 16");
extern s32 explosion_spawn(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 blade_enemy_knockback_step;
__asm__(".extern D_L23_001DE224, 4");
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_debris_throw(void *, s32, u8 *, s32, s32, f32, f32, f32, f32, u8, f32, f32, s32, s32, f32);
#include "common.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
extern struct AreaTable *area_table;
__asm__(".extern D_L23_001DED4C, 16");
extern HolostarProjectileSpawnAreaCuboid *cuboid_array_holostar;
__asm__(".extern D_L23_001DF240, 16");
extern f32 blade_enemy_waypoint_radius;
__asm__(".extern D_L23_001DE24C, 4");
__asm__(".extern D_L23_001DE288, 4");
__asm__(".extern D_L23_001DE288, 4");
__asm__(".extern D_L23_001DE28C, 4");
__asm__(".extern D_L23_001DE290, 4");
__asm__(".extern D_L23_001DE294, 4");
__asm__(".extern D_L23_001DE274, 4");
extern s32 blade_enemy_beam_texture;
extern f32 blade_enemy_beam_inner_width;
extern f32 blade_enemy_beam_outer_width;
extern s32 blade_enemy_trail_texture;
extern void fx_beam(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, f32);

/* localdecomp:start func_L23_003B08E0 */
f32 vec_distance_squared(void *, void *);
void moby_ground_probe(void *);

/*
 * Per-frame housekeeping for a moby: while its byte is set and it is within 32 units of the point
 * at `camera_transform_holostar` (probably the camera), probes the ground and sets byte +0x6F to
 * 30. Also ticks the timer at pvars+0x214 and counts the moby's age.
 */
void blade_enemy_tick(struct Moby *moby) {
    u8 *pvars;
    u16 age;

    pvars = moby->pvar;
    if (((moby->in_view) != 0) && (vec_distance_squared(camera_transform_holostar, &moby->position) < 1024.0f)) {
        moby_ground_probe(moby);
        moby->shadow_range = 0x1E;
    }
    timer_tick(pvars + 0x214);
    age = moby->state_time;
    if (age <= 0xFFFEU) {
        moby->state_time = (u16) (age + 1);
    }
}
/* localdecomp:end func_L23_003B08E0 */

/* localdecomp:start func_L23_003B0978 */
extern struct Moby *moby_spawn(s32, s32);
extern s32 frame_counter;
__asm__(".extern D_L23_001DEC40, 16");

/* Spawns a projectile (class 0x1BC8) at pos with the given velocity, set to expire 150 frames
   from now. A nonzero last argument makes it home in on the hero. Returns the new moby, or 0 if
   none could be spawned. */
struct Moby *holostar_projectile_spawn(s32 owner, vu0_q *pos, vu0_q *velocity, s32 target_moby, s32 unused_arg, s32 homing) {
    struct Moby *moby = moby_spawn(0x1BC8, 0x80);
    struct HolostarProjectileVars *pvars;

    if (moby != 0) {
        moby->state = 0;
        moby->update_dist = 0xFF;
        pvars = moby->pvar;
        *(vu0_q *)&moby->position = *pos;
        *(vu0_q *)&pvars->velocity = *velocity;
        pvars->target_moby = target_moby;
        pvars->owner = owner;
        pvars->unk_08 = frame_counter + 150;
        pvars->homing = homing;
    }
    return moby;
}
/* localdecomp:end func_L23_003B0978 */

/* localdecomp:start func_L23_003B0A20 */
#include "vu0.h"
#include "structs/hero.h"
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 ball_damage(void *, f32, s32, void *, void *);
void holostar_projectile_draw(struct Moby *o);


/* Updates the projectile: a homing one bends its velocity towards the hero, more strongly the
   older it is. Explodes on hitting something or the hero; otherwise moves, removes itself once
   its expiry frame has passed, or queues its draw callback. */
void holostar_projectile_update(struct Moby *moby)
{
    HolostarShotVars *pvars = moby->pvar;
    vu0_v4 to_hero;
    vu0_v4 next_pos;
    HolostarShotDamage hit;
    f32 turn_amount;
    vu0_v4 *pos;

    if (pvars->unk_0C != 0) {
        vec_sub_ba(&to_hero, &hero.pickup_point, &moby->position);
        vec_set_length(&to_hero, &to_hero, vec_length(&pvars->pos));
        turn_amount = (f32)moby->state_time / 50.333332f;
        next_pos = pvars->pos;
        math_lerp_vec4(&pvars->pos, &next_pos, &to_hero, 0.5f < turn_amount ? 0.5f : turn_amount);
    }
    pos = &moby->position;
    to_hero = *pos;
    vec_add_ab(&next_pos, &to_hero, &pvars->pos);
    damage_info_fill_unpushed(&hit, moby, 0x10003, pvars->unk_0C != 0 ? 10.0f : 5.0f);
    hit.unk_18 = 3;
    hit.unk_19 = 3;
    hit.oclass = moby->oclass;
    hit.unk_20 = 0;
    if (coll_line(&to_hero, &next_pos, 0, pvars->unk_04, &hit) != 0 ||
        ball_damage(&next_pos, 0.2f, 0, pvars->unk_04, &hit) != 0) {
        explosion_spawn(pos, pvars->unk_0C != 0 ? 1.0f : 0.2f, 1, 2, 0x14, 2, 0x14, 0x14, (s16)(pvars->unk_0C * 8), 0.0f, 0.0f, 2.0f,
                          (s16)pvars->unk_0C, (s16)pvars->unk_0C, (s16)pvars->unk_0C, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
        return;
    }
    *(vu0_q *)pos = *(vu0_q *)&next_pos;
    moby->state_time++;
    if (pvars->unk_08 < frame_counter)
        moby_remove(moby);
    else
        draw_callback2_add(holostar_projectile_draw, moby);
}
/* localdecomp:end func_L23_003B0A20 */

/* localdecomp:start func_L23_003B0CE0 */
extern s32 frame_counter_3B0CE0;
__asm__(".extern D_L23_001DEC40_3B0CE0, 4");
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/* Draw callback for the projectile: a beam trailing back along its velocity and a glow at its
   position. Homing shots have a longer trail and alternate between two particle effects. */
void holostar_projectile_draw(struct Moby *moby)
{
    vu0_v4 head;
    vu0_v4 tail;
    vu0_v4 *head_ptr = &head;
    vu0_v4 *tail_ptr = &tail;
    vu0_v4 a;
    vu0_v4 b;
    struct HolostarProjectileVars *pvars;
    vu0_v4 *velocity;
    f32 trail_scale;

    *head_ptr = *(vu0_v4 *)&moby->position;
    pvars = moby->pvar;
    velocity = &pvars->velocity;
    trail_scale = 0.1f;
    if (pvars->homing != 0)
        trail_scale = 0.5f;
    vec_set_length(tail_ptr, velocity, trail_scale);
    vec_sub_ab(tail_ptr, head_ptr, tail_ptr);
    fx_beam(head_ptr, tail_ptr, 0x16, 0, 0.05f, 1.0f, 0x60606080, 0x60606080, 0x60606080, 0x60606080, 0.0f);
    fx_billboard(tail_ptr, 6, 0x80002080, 1, 0.2f, 0.0f, 0.0f);
    if (pvars->homing != 0) {
        if (frame_counter_3B0CE0 & 1) {
            vec_scale(&a, velocity, 0.5f);
            particle_spawn_three_phase(tail_ptr, &a, &a, 0xFF008080, 0xFF404080, 4, 4, 4, -1);
        } else {
            qzero(&b);
            qzero(&a);
            a.w = 0.4f;
            b.z = 0.01f;
            b.w = 0.8f;
            particle_spawn_three_phase(tail_ptr, &a, &b, 0x60406060, 0x60808080, 4, 0x11, 0x11, -1);
        }
    }
}
/* localdecomp:end func_L23_003B0CE0 */

/* localdecomp:start func_L23_003B0EC0 */
extern s32 frame_counter_3B0EC0;
__asm__(".extern D_L23_001DEC40_3B0EC0, 4");
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *scenery_matrices_holostar;
__asm__(".extern D_L23_001E001C, 16");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0014, 16");
extern u8 *scenery_instances_holostar_3B12C8;
__asm__(".extern D_L23_001E0014_3B12C8, 4");
extern s16 scenery_class_ids_holostar[];
extern f32 breakable_scenery_spray_height;
__asm__(".extern D_L23_001DE2A0, 4");
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ f32 unk_38;
} HolostarProjectileSpawnMatrixView;

void breakable_scenery_glow_draw(struct Moby *arg0);

/* Updates the hit-taking moby that stands in for a destructible scenery instance (class 0x1CCC).
   In state 1 it loses health from damage, and breaks when health runs out or (checked every 8
   frames) the instance is no longer at its height. In state 2 it throws debris, sets flag 4 on
   the instance (probably hiding it) and removes itself. */
void breakable_scenery_update(struct Moby *moby)
{
    struct BreakableSceneryVars *pvars = moby->pvar;
    struct MobyHit *hit;
    u16 *entry;
    u16 *entry2;
    HolostarProjectileSpawnMatrixView *matrix;
    u8 *instance;
    f32 angle_from_hero;
    vu0_v4 dir;
    f32 z;
    vu0_v4 b;
    vu0_v4 a;

    if (moby->state == 1) {
        hit = damage_queue_get(moby, -1, 0);
        if (hit != 0) {
            pvars->unk_08 -= hit->damage;
            if (pvars->unk_08 <= 0.0f)
                moby_set_state(moby, 2, -1);
        }
        if ((frame_counter & 7) == (((s32)moby >> 8) & 7)) {
            entry = scenery_groups_holostar[pvars->group];
            while (entry != 0 && ((s16)entry[-1] >= 0 || entry == scenery_groups_holostar[pvars->group])) {
                matrix = scenery_matrices_holostar + ((*entry & 0x7FFF) << 6);
                if (matrix == 0)
                    break;
                if (scenery_class_ids_holostar[(scenery_instances_holostar_3B12C8 + ((*entry & 0x7FFF) << 5))[0x1D]] == 0x1CCC &&
                    __builtin_fabsf(matrix->unk_38 - moby->position.z) > 0.01f)
                    moby_set_state(moby, 2, -1);
                entry++;
            }
        }
        draw_callback2_add(breakable_scenery_glow_draw, moby);
    }
    if (moby->state == 2) {
        angle_from_hero = fast_atan2(moby->position.x - hero.pos.x, moby->position.y - hero.pos.y);
        dir.x = fast_cos(angle_from_hero) * 0.3f;
        dir.y = fast_sin(angle_from_hero) * 0.3f;
        dir.z = 0.0f;
        dir.w = 1.0f;
        z = dir.z;
    moby_debris_throw(moby, 0xFF, (u8 *)&dir, 3, 3, z, 5.0f, z, 1.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
        entry2 = scenery_groups_holostar[pvars->group];
        while (entry2 != 0 && ((s16)entry2[-1] >= 0 || entry2 == scenery_groups_holostar[pvars->group])) {
            instance = scenery_instances_holostar + ((*entry2 & 0x7FFF) << 5);
            if (instance == 0)
                break;
            if (scenery_class_ids_holostar[instance[0x1D]] == 0x1CCC) {
                instance[0x1E] |= 4;
                break;
            }
            entry2++;
        }
        qzero(&a);
        qzero(&b);
        a.z = breakable_scenery_spray_height;
        moby_particle_spray(moby, &a, 5.0f, &b, 0x28, 0, 0, 0.40000004f, 2.0f, 10.0f, 1.0f);
        moby_play_sound(0, 0, moby);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L23_003B0EC0 */

/* localdecomp:start func_L23_003B1230 */
__asm__(".extern D_L23_001D6764, 16");
__asm__(".extern D_L23_001E0014, 16");

/* Returns 1 if the placement group holds a scenery instance of class 0x1CCC, else 0. */
s32 group_has_class_1ccc(s32 group)
{
    u16 *entry = scenery_groups_holostar[group];
    u8 *instance;

    while (entry != 0 && ((s16)entry[-1] >= 0 || entry == scenery_groups_holostar[group])) {
        instance = scenery_instances_holostar + ((*entry & 0x7FFF) << 5);
        if (instance == 0)
            break;
        if (scenery_class_ids_holostar[instance[0x1D]] == 0x1CCC)
            return 1;
        entry++;
    }
    return 0;
}
/* localdecomp:end func_L23_003B1230 */

/* localdecomp:start func_L23_003B12C8 */
__asm__(".extern D_L23_001E001C, 16");
__asm__(".extern D_L23_001E0014_3B12C8, 4");
extern f32 breakable_scenery_health;
__asm__(".extern D_L23_001DE2A8, 4");
extern s32 moby_get_colour_packed(s32);
extern void moby_set_colour_packed(void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} HolostarProjectileSpawnMatrix;


/* Spawns the hit-taking moby (class 0x1BD4) for the class 0x1CCC scenery instance in the
   placement group: copies the instance's position and size, gives it full health and takes its
   color from the hero moby. */
void breakable_scenery_spawn(s32 group)
{
    struct Moby *moby = (struct Moby *)moby_spawn(0x1BD4, 0x80);
    struct BreakableSceneryVars *pvars;
    u16 *entry;
    u8 *matrix;
    f32 size;

    if (moby == 0)
        return;
    pvars = *(u8 **)&moby->pvar;
    pvars->unk_08 = breakable_scenery_health;
    pvars->group = group;
    moby->state = 1;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0xFF;
    moby_set_colour_packed(moby, moby_get_colour_packed(hero_moby[0]));
    moby->mode_flags |= 0x41;
    entry = scenery_groups_holostar[pvars->group];
    while (entry != 0 && ((s16)entry[-1] >= 0 || entry == scenery_groups_holostar[pvars->group])) {
        matrix = scenery_matrices_holostar + ((*entry & 0x7FFF) << 6);
        if (matrix == 0)
            break;
        if (scenery_class_ids_holostar[(scenery_instances_holostar_3B12C8 + ((*entry & 0x7FFF) << 5))[0x1D]] == 0x1CCC) {
            *(vu0_q *)&moby->position = ((HolostarProjectileSpawnMatrix *)matrix)->unk_30;
            size = vec_length(matrix + 0x20);
            *(f32 *)pvars->unk_04 = size;
            moby->scale *= size;
            return;
        }
        entry++;
    }
}
/* localdecomp:end func_L23_003B12C8 */

/* localdecomp:start func_L23_003B1418 */
#include "vu0.h"
extern void fx_billboard(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);
__asm__(".extern D_L23_001DE2B0, 8");
__asm__(".extern D_L23_001DE2C0, 4");
__asm__(".extern D_L23_001DE2C4, 4");
__asm__(".extern D_L23_001DE2C8, 4");
extern f32 breakable_scenery_glow_offset[2];
extern s32 breakable_scenery_glow_texture;
extern u32 breakable_scenery_glow_color;
extern f32 breakable_scenery_glow_size;

/* Draw callback: draws a glow sprite above the moby, offset by the vector at `breakable_scenery_glow_offset`
   scaled by the moby's size. */
void breakable_scenery_glow_draw(struct Moby *moby) {
    vu0_v4 glow_pos;
    struct BreakableSceneryGlowVars *pvars;

    pvars = moby->pvar;
    if (pvars != 0) {
        vec_scale(&glow_pos, breakable_scenery_glow_offset, pvars->scale);
        vec_add_ba(&glow_pos, &glow_pos, &moby->position);
        fx_billboard(&glow_pos, breakable_scenery_glow_texture, breakable_scenery_glow_color, 1, breakable_scenery_glow_size, 0.3f, 0.0f);
    }
}
/* localdecomp:end func_L23_003B1418 */

/* localdecomp:start func_L23_003B1490 */
extern f32 holostar_boss_shot_speed; __asm__(".extern D_L23_001DE344, 4");
extern f32 holostar_boss_aim_lead; __asm__(".extern D_L23_001DE354, 4");
extern f32 holostar_boss_aim_lead_late; __asm__(".extern D_L23_001DE358, 4");
extern s32 holostar_boss_forced_attack; __asm__(".extern D_L23_001DE2D4, 4");
extern s32 holostar_boss_shot_count; __asm__(".extern D_L23_001DE35C, 4");
extern s32 holostar_boss_shot_count_late; __asm__(".extern D_L23_001DE360, 4");
extern s32 holostar_boss_shot_count_mode3; __asm__(".extern D_L23_001DE364, 4");
extern s32 holostar_boss_shot_count_mode3_late; __asm__(".extern D_L23_001DE368, 4");
extern f32 D_L23_001DE3A0; __asm__(".extern D_L23_001DE3A0, 4");
extern f32 holostar_boss_radius; __asm__(".extern D_L23_001DE328, 4");
extern f32 holostar_boss_knockback_step; __asm__(".extern D_L23_001DE33C, 4");
extern f32 holostar_boss_retreat_damage; __asm__(".extern D_L23_001DE340, 4");
extern f32 holostar_boss_shot_scale; __asm__(".extern D_L23_001DE348, 4");
extern s32 holostar_boss_shot_hit_flags; __asm__(".extern D_L23_001DE34C, 4");
extern f32 holostar_boss_shot_damage; __asm__(".extern D_L23_001DE350, 4");
extern f32 holostar_boss_melee_radius; __asm__(".extern D_L23_001DE36C, 4");
extern s32 holostar_boss_melee_hit_flags; __asm__(".extern D_L23_001DE370, 4");
extern f32 holostar_boss_melee_damage; __asm__(".extern D_L23_001DE374, 4");
extern f32 holostar_boss_melee_lunge_speed; __asm__(".extern D_L23_001DE378, 4");
extern f32 holostar_boss_beam_length; __asm__(".extern D_L23_001DE37C, 4");
extern f32 holostar_boss_beam_end_radius; __asm__(".extern D_L23_001DE380, 4");
extern s32 holostar_boss_beam_hit_flags; __asm__(".extern D_L23_001DE384, 4");
extern f32 holostar_boss_beam_damage; __asm__(".extern D_L23_001DE388, 4");
extern s32 holostar_boss_beam_cooldown; __asm__(".extern D_L23_001DE38C, 4");
extern s32 holostar_boss_beam_frames; __asm__(".extern D_L23_001DE390, 4");
extern f32 holostar_boss_beam_particle_speed; __asm__(".extern D_L23_001DE394, 4");
extern f32 holostar_boss_beam_particle_spread; __asm__(".extern D_L23_001DE398, 4");
extern s32 holostar_boss_beam_particle_count; __asm__(".extern D_L23_001DE39C, 4");
extern u8 *D_001A73E8[];
extern f32 vec_length_xy(void *);
extern void rand_direction(void *, f32, f32);
extern void *particle_spawn_phased_spin_holostar(vu0_v4 *, vu0_v4 *, f32, s32, s32, s32);
extern void *glow_l23_shot_spawn(s32 arg0, vu0_q *pos, vu0_q *arg2, f32 scale, s32 arg3, f32 arg5);
extern void hidden_marker_6431_update(u8 *obj);
extern void holostar_boss_tick(struct Moby *arg0);
extern void holostar_boss_upkeep(struct Moby *self);
extern void holostar_boss_move(void *m, vu0_v4 *target, f32 speed, s32 mode);
extern void holostar_boss_pick_point_off_hero(vu0_v4 *out, u8 *self, s32 idx, vu0_v4 from, f32 r1, f32 r2);
extern f32 vec_distance_xy(void *, void *);
extern f32 lerp(f32, f32, f32);
extern f32 rand_range_signed(f32, f32);

/*
 * Main update of a multi-stage enemy, probably the level's boss: reacts to the hero, then runs its
 * state machine (moby state) covering approach, circling, attack choice, the individual attacks,
 * knockback and death.
 */
void holostar_boss_update(struct Moby *moby) {
    HolostarBossUpdateVars *pvars;
    vu0_v4 work[6];

    pvars = moby->pvar;
    holostar_boss_upkeep(moby);
    switch (moby->behavior) {
    case 1:
        break;
    case 2:
        if (pvars->mode != 3) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (pvars->unk_30C == 3) {
            if (pvars->mode == 3) {
                f32 d;
                vu0_v4 *p = &pvars->target_info.position;
                *p = *(vu0_v4 *)&hero.pos;
                moby_point_position(moby, (pvars->shots_left & 1) ^ 1, &work[0]);
                d = vec_distance_xy(&work[0], p);
                pvars->unk_344 = -fast_atan2(d, pvars->target_info.position.z - work[0].z);
            } else {
                f32 t = vec_distance_xy(&hero.pos, &moby->position) / holostar_boss_shot_speed;
                t *= pvars->late_phase ? holostar_boss_aim_lead_late : holostar_boss_aim_lead;
                vec_scale(&work[0], &hero.vel, t);
                vec_add_ba(&pvars->target_info.position, &work[0], &hero.pickup_point);
            }
        }
        break;
    }
    switch (moby->state) {
    case 1: {
        f32 a;
        u8 b;
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            pvars->unk_31C = 0;
            pvars->aim_yaw = moby->rotation.z;
            pvars->target = moby->position;
            pvars->mode = 0;
        } else if (pvars->unk_31C == 8) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            pvars->mode = 0;
        } else if ((b = moby->cur_seq) == 1 && anim_frame_reached(moby, 100.0f) != 0) {
            pvars->target.x = fast_cos(fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y)) * 10.0f;
            pvars->target.y = fast_sin(fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y)) * 10.0f;
            pvars->target.z = 0.0f;
            vec_add_ab(&pvars->target, &pvars->target, &moby->position);
            pvars->aim_yaw = fast_atan2(hero.pos.x - pvars->target.x, hero.pos.y - pvars->target.y);
            pvars->mode = b;
            if (moby->cur_seq != 13) {
                moby_anim_blend(moby, 13, 0, 17);
            }
        } else if (pvars->unk_31C == 0xFA) {
            pvars->target = moby->position;
            pvars->aim_yaw = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
            pvars->mode = 0;
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        } else if (moby->cur_seq == 2 && anim_frame_reached(moby, 78.0f) != 0) {
            pvars->mode = 0;
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        holostar_boss_move(moby, &pvars->target, pvars->aim_yaw, pvars->mode);
        break;
    }
    case 2: {
        f32 d1, d2, a, b, c, s;
        HolostarProjectileSpawnAreaCuboid *n;
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, 5);
        }
        d1 = dist2_xy(&pvars->target, &hero.pos);
        d2 = dist2_xy(&moby->position, &hero.pos);
        if (d1 < 6400.0f) {
            vec_sub_ab(&work[0], &hero.pos, &cuboid_array_holostar[pvars->cuboid_index].pos);
            a = fast_atan2(work[0].x, work[0].y);
            vec_sub_ab(&work[1], &moby->position, &cuboid_array_holostar[pvars->cuboid_index].pos);
            b = fast_atan2(work[1].x, work[1].y);
            if (angle_between(b, a) < 0.0f) {
                c = angle_sub(a, 2.0943952f);
            } else {
                c = angle_add(a, 2.0943952f);
            }
            pvars->target.x = fast_cos(c) * (100.0f - vec_length(&work[0]));
            pvars->target.y = fast_sin(c) * (100.0f - vec_length(&work[0]));
            pvars->target.z = 0.0f;
            vec_add_ba(&pvars->target, &pvars->target, &cuboid_array_holostar[pvars->cuboid_index].pos);
        }
        if (d2 < 900.0f) {
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 25);
            }
            pvars->aim_yaw = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
        } else if (pvars->walker.goal_distance > pvars->walker.stop_distance) {
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 25);
            }
            pvars->aim_yaw = fast_atan2(pvars->target.x - moby->position.x, pvars->target.y - moby->position.y);
        } else {
            if (moby->cur_seq != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
            pvars->aim_yaw = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
        }
        holostar_boss_move(moby, &pvars->target, pvars->aim_yaw, 3);
        break;
    }
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
            pvars->mode = 0;
            pvars->unk_328 = 0.0f;
            pvars->shots_left = 0;
            pvars->unk_30C = 0;
            pvars->damage_taken = 0;
            pvars->unk_334 = 0;
        }
        if (anim_frame_reached(moby, 8.0f) != 0) {
            pvars->mode = 3;
            pvars->unk_324 = D_L23_001DE3A0;
        }
        if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2)) {
            if (moby->cur_seq != 4) {
                moby_anim_blend(moby, 4, 0, 5);
            }
            if (moby->prev_state == 6) {
                moby_set_state(moby, 6, -1);
            } else if (moby->prev_state == 5) {
                moby_set_state(moby, 5, -1);
            } else {
                switch (moby->behavior) {
                case 1: moby_set_state(moby, 1, -1); break;
                case 2: moby_set_state(moby, 2, -1); break;
                case 3: moby_set_state(moby, 7, -1); break;
                default: moby_set_state(moby, 1, 1); break;
                }
            }
        }
        holostar_boss_move(moby, &moby->position, moby->rotation.z, pvars->mode);
        break;
    case 4: {
        f32 a;
        if (moby->state_time >= 0x97 || moby_state_entered(moby) != 0) {
            work[0] = moby->position;
            holostar_boss_pick_point_off_hero(&pvars->target, moby, pvars->path_index, work[0], 30.0f, 50.0f);
            moby->state_time = 0;
            pvars->damage_taken = 0;
            pvars->unk_334 = 0;
        }
        a = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
        pvars->aim_yaw = a;
        if (moby->cur_seq != 26) {
            if (dist2_xy(&moby->position, &pvars->target) < pvars->walker.stop_distance * pvars->walker.stop_distance) {
                if (moby->cur_seq != 26) {
                    moby_anim_blend(moby, 26, 0, 5);
                }
            } else {
                pvars->mode = 3;
                if (1.5707964f < fabs_asm(angle_between(fast_atan2(pvars->target.x - moby->position.x, pvars->target.y - moby->position.y), pvars->aim_yaw))) {
                    if (moby->cur_seq != 6) {
                        moby_anim_blend(moby, 6, 0, 8);
                    }
                } else if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 8);
                }
            }
            holostar_boss_move(moby, &pvars->target, pvars->aim_yaw, 3);
        } else if (moby->prev_seq == moby->cur_seq) {
            f32 f = moby_anim_frame_number(moby);
            if (f <= 5.0f) {
                pvars->unk_328 = lerp(0.0f, pvars->unk_39C, 1.0f - (f / 5.0f) * (f / 5.0f));
                work[0] = moby->position;
                work[0].z = pvars->unk_370.z + pvars->unk_328;
                vec_sub_ba(&work[0], &work[0], &moby->position);
                walker_move_by(moby, &work[0]);
            } else {
                holostar_boss_move(moby, &moby->position, moby->rotation.z, 0);
            }
            if (anim_frame_reached(moby, 5.0f) != 0) {
                struct CameraTransformHolostar *q = camera_transform_holostar;
                q->unk_20 = 0.3f;
                q->unk_28 = 0x21;
                q->unk_2C = 0;
            }
            if (moby->anim_flags & 2) {
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 5);
                }
                switch (moby->behavior) {
                case 1: moby_set_state(moby, 1, -1); break;
                case 2: moby_set_state(moby, 2, -1); break;
                case 3: moby_set_state(moby, 7, -1); break;
                default: moby_set_state(moby, 1, 1); break;
                }
            }
        } else {
            holostar_boss_move(moby, &pvars->target, a, 3);
        }
        break;
    }
    case 5:
        pvars->target = *(vu0_v4 *)&hero.pos;
        pvars->aim_yaw = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
        if (pvars->mode == 3) {
            if (1.5707964f < fabs_asm(angle_between(fast_atan2(pvars->target.x - moby->position.x, pvars->target.y - moby->position.y), pvars->aim_yaw))) {
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
            } else if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
        } else if (pvars->target_info.valid == 0 && moby->state_time >= 0x33) {
            moby_set_state(moby, 3, -1);
        } else {
            pvars->mode = 2;
            if (moby->cur_seq != 20) {
                moby_anim_blend(moby, 20, 0, 8);
            }
        }
        holostar_boss_move(moby, &pvars->target, pvars->aim_yaw, pvars->mode);
        if (dist2_xy(&moby->position, &hero.pos) <= pvars->unk_32C * pvars->unk_32C) {
            moby_set_state(moby, 7, -1);
        }
        break;
    case 6:
        if (pvars->mode != 3) {
            moby_set_state(moby, 3, -1);
            break;
        }
        if (moby_state_entered(moby) != 0) {
            f32 r, c;
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            pvars->target.x = fast_cos(angle_add(rand_range_signed(0.0f, 1.0471976f), fast_atan2(moby->position.x - hero.pos.x, moby->position.y - hero.pos.y))) * pvars->unk_32C;
            pvars->target.y = fast_sin(angle_add(rand_range_signed(0.0f, 1.0471976f), fast_atan2(moby->position.x - hero.pos.x, moby->position.y - hero.pos.y))) * pvars->unk_32C;
            pvars->target.z = 0.0f;
            vec_add_ab(&pvars->target, &pvars->target, &hero.pos);
            pvars->aim_yaw = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
        }
        holostar_boss_move(moby, &pvars->target, pvars->aim_yaw, 3);
        if (dist2_xy(&moby->position, &pvars->target) <= pvars->walker.stop_distance * pvars->walker.stop_distance || moby->state_time >= 0xFB) {
            moby_set_state(moby, 7, -1);
        }
        break;
    case 7: {
        f32 d;
        if (pvars->shots_left == 0 && moby_state_entered(moby) != 0) {
            if (pvars->mode == 3) {
                if (pvars->unk_334 != 0) {
                    if (moby->cur_seq != 8) moby_anim_blend(moby, 8, 0, 5);
                } else {
                    if (moby->cur_seq != 4) moby_anim_blend(moby, 4, 0, 5);
                }
            } else if (pvars->unk_334 != 0) {
                if (moby->cur_seq != 15) moby_anim_blend(moby, 15, 0, 5);
            } else {
                if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 5);
            }
        }
        holostar_boss_move(moby, &moby->position, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y), pvars->mode == 3 ? 3 : 0);
        d = dist2_xy(&moby->position, &hero.pos);
        if (pvars->unk_30C == 3 && d < 196.0f) {
            pvars->shots_left = 0;
        }
        if (100.0f < d) {
            pvars->counter = 0;
        }
        if (pvars->unk_30C == 1 && pvars->counter >= 3) {
            pvars->shots_left = 0;
            pvars->unk_32C = 30.0f;
            moby_set_state(moby, 6, -1);
            break;
        }
        if (pvars->shots_left <= 0) {
            if (holostar_boss_forced_attack < 0) {
                if (pvars->mode == 3) {
                    if (pvars->unk_30C == 0) {
                        pvars->shots_left = pvars->late_phase ? holostar_boss_shot_count_mode3_late : holostar_boss_shot_count_mode3;
                        pvars->unk_30C = 3;
                    } else {
                        moby_set_state(moby, 4, -1);
                        pvars->unk_30C = 0;
                    }
                    break;
                } else if (d < 100.0f && pvars->unk_30C != 1) {
                    pvars->shots_left = pvars->late_phase ? rand_int(2, 4) : 2;
                    pvars->unk_30C = 1;
                } else if (196.0f <= d && pvars->unk_30C != 3) {
                    pvars->shots_left = pvars->late_phase ? holostar_boss_shot_count_late : holostar_boss_shot_count;
                    pvars->unk_30C = 3;
                } else if (pvars->beam_frames > 0) {
                    pvars->shots_left = 2;
                    pvars->unk_30C = 1;
                } else if (pvars->late_phase != 0) {
                    pvars->shots_left = 1;
                    pvars->unk_30C = 2;
                } else {
                    pvars->shots_left = 2;
                    pvars->unk_30C = 1;
            }
            } else {
                pvars->unk_30C = holostar_boss_forced_attack;
            }
        }
        if (pvars->unk_30C == 3) {
            if (d < 196.0f) {
                pvars->unk_32C = 30.0f;
                if (pvars->unk_334 != 0) {
                    moby_set_state(moby, 9, -1);
                } else {
                    moby_set_state(moby, 6, -1);
                }
            } else if (2500.0f < d) {
                pvars->unk_32C = 30.0f;
                if (pvars->unk_334 != 0) {
                    moby_set_state(moby, 9, -1);
                } else {
                    moby_set_state(moby, 5, -1);
                }
            } else if (pvars->unk_334 == 0) {
                moby_set_state(moby, 8, -1);
            } else {
                moby_set_state(moby, 10, -1);
            }
        } else if (pvars->unk_30C == 2) {
            if (pvars->unk_334 != 0) {
                moby_set_state(moby, 9, -1);
            } else if (d < 100.0f) {
                pvars->unk_32C = 16.0f;
                moby_set_state(moby, 6, -1);
            } else if (324.0f < d) {
                pvars->unk_32C = 16.0f;
                moby_set_state(moby, 5, -1);
            } else if (pvars->mode == 3) {
                moby_set_state(moby, 4, -1);
            } else {
                moby_set_state(moby, 12, -1);
            }
        } else if (pvars->unk_30C == 1) {
            if (pvars->unk_334 != 0) {
                moby_set_state(moby, 9, -1);
            } else if (100.0f < d) {
                pvars->unk_32C = 9.0f;
                moby_set_state(moby, 5, -1);
            } else if (pvars->mode == 3) {
                moby_set_state(moby, 4, -1);
            } else {
                moby_set_state(moby, 11, -1);
            }
        }
        break;
    }
    case 8:
        if (moby_state_entered(moby) != 0) {
            if (pvars->mode == 3) {
                if (moby->cur_seq != 7) moby_anim_blend(moby, 7, 0, 5);
            } else {
                if (moby->cur_seq != 14) moby_anim_blend(moby, 14, 0, 5);
            }
        }
        if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2)) {
            if (pvars->mode == 3) {
                if (moby->cur_seq != 8) moby_anim_blend(moby, 8, 0, 5);
            } else {
                if (moby->cur_seq != 15) moby_anim_blend(moby, 15, 0, 5);
            }
            pvars->unk_334 = 1;
            moby_set_state(moby, 7, -1);
        }
        holostar_boss_move(moby, &moby->position, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y), pvars->mode == 3 ? 3 : 0);
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            if (pvars->mode == 3) {
                if (moby->cur_seq != 11) moby_anim_blend(moby, 11, 0, 5);
            } else {
                if (moby->cur_seq != 18) moby_anim_blend(moby, 18, 0, 5);
            }
        }
        if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2)) {
            if (pvars->mode == 3) {
                if (moby->cur_seq != 4) moby_anim_blend(moby, 4, 0, 5);
            } else {
                if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 5);
            }
            pvars->unk_334 = 0;
            moby_set_state(moby, 7, -1);
        }
        holostar_boss_move(moby, &moby->position, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y), pvars->mode == 3 ? 3 : 0);
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            if (pvars->mode == 3) {
                if (pvars->shots_left & 1) {
                    if (moby->cur_seq != 10) moby_anim_blend(moby, 10, 0, 5);
                } else {
                    if (moby->cur_seq != 9) moby_anim_blend(moby, 9, 0, 5);
                }
            } else if (pvars->shots_left & 1) {
                if (moby->cur_seq != 17) moby_anim_blend(moby, 17, 0, 5);
            } else {
                if (moby->cur_seq != 16) moby_anim_blend(moby, 16, 0, 5);
            }
            moby->anim_speed = pvars->late_phase ? 2.0f : 1.5f;
        }
        {
            f32 f = moby_anim_frame_number(moby);
            if (f < 47.0f || 52.0f < f) {
                holostar_boss_move(moby, &moby->position, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y), pvars->mode == 3 ? 3 : 0);
            } else {
                holostar_boss_move(moby, &moby->position, moby->rotation.z, pvars->mode == 3 ? 3 : 0);
            }
        }
        if (anim_frame_reached(moby, 47.0f) != 0) {
            moby_joint_matrix(moby, (pvars->shots_left & 1) ^ 1, &work[2]);
            work[0] = work[5];
            if (pvars->mode == 3) {
                f32 l;
                vec_sub_ba(&work[1], &pvars->target_info.position, &work[0]);
                l = vec_length_xy(&work[1]);
                work[1].x = fast_cos(moby->rotation.z) * l;
                work[1].y = fast_sin(moby->rotation.z) * l;
                vec_set_length(&work[1], &work[1], holostar_boss_shot_speed);
            } else {
                work[1].x = fast_cos(moby->rotation.z) * holostar_boss_shot_speed;
                work[1].y = fast_sin(moby->rotation.z) * holostar_boss_shot_speed;
                work[1].z = 0.0f;
            }
            glow_l23_shot_spawn((s32)moby, (vu0_q *)&work[0], (vu0_q *)&work[1], holostar_boss_shot_scale, holostar_boss_shot_hit_flags, holostar_boss_shot_damage);
            pvars->damage_taken = 0.0f;
        }
        if (anim_frame_reached(moby, 64.0f) != 0) {
            pvars->shots_left = pvars->shots_left - 1;
            moby_set_state(moby, 7, -1);
        }
        break;
    case 11: {
        f32 f;
        struct Hero *ratchet;
        if (moby_state_entered(moby) != 0) {
            if (pvars->shots_left & 1) {
                if (moby->cur_seq != 21) moby_anim_blend(moby, 21, 0, 5);
            } else {
                if (moby->cur_seq != 22) moby_anim_blend(moby, 22, 0, 5);
            }
            moby->anim_speed = pvars->late_phase ? 2.0f : 1.5f;
        }
        f = moby_anim_frame_number(moby);
        if (23.0f <= f && f <= 26.0f) {
            if (pvars->shots_left & 1) {
                ball_damage_pushed_at_joint(moby, 4, holostar_boss_melee_radius, holostar_boss_melee_hit_flags, holostar_boss_melee_damage, 1.0f, 0, 1, 0);
            } else {
                ball_damage_pushed_at_joint(moby, 3, holostar_boss_melee_radius, holostar_boss_melee_hit_flags, holostar_boss_melee_damage, 1.0f, 0, 1, 0);
            }
        }
        ratchet = &hero;
        if (ratchet->attacker == moby) {
            pvars->counter++;
            ratchet->attacker = 0;
            if (pvars->counter >= 3) {
                pvars->shots_left = 1;
            }
        }
        if (23.0f <= f && f <= 25.0f) {
            pvars->walker.velocity.x = fast_cos(moby->rotation.z) * (holostar_boss_melee_lunge_speed * (f - 23.0f) * 0.5f);
            pvars->walker.velocity.y = fast_sin(moby->rotation.z) * (holostar_boss_melee_lunge_speed * (f - 23.0f) * 0.5f);
            pvars->walker.velocity.z = 0.0f;
        }
        if (anim_frame_reached(moby, 43.0f) != 0) {
            moby->anim_speed = 1.0f;
            pvars->shots_left = pvars->shots_left - 1;
            moby_set_state(moby, 7, -1);
            pvars->damage_taken = 0.0f;
        }
        if (pvars->late_phase != 0) {
            holostar_boss_move(moby, &moby->position, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y), 0);
        } else {
            holostar_boss_move(moby, &moby->position, moby->rotation.z, 0);
        }
        break;
    }
    case 12: {
        s32 i, j;
        struct Hero *ratchet;
        if (moby_state_entered(moby) != 0) {
            moby->class_byte = 1;
            if (moby->cur_seq != 23) moby_anim_blend(moby, 23, 0, 5);
            D_001A73E8[0] = 0;
            pvars->unk_348 = 0;
        }
        if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2) && moby->class_byte == 1) {
            pvars->beam_frames = holostar_boss_beam_frames;
            moby->class_byte = 2;
            if (moby->cur_seq != 24) moby_anim_blend(moby, 24, 0, 0);
        }
        if (moby->class_byte == 2) {
            f32 k = 15.0f;
            moby_joint_matrix(moby, 2, &work[0]);
            ratchet = &hero;
            for (i = 0; i < 4; i++) {
                f32 t = (f32)(holostar_boss_beam_frames - pvars->beam_frames) / 50.0f;
                f32 r = (f32)((frame_counter + i * 4) % 16);
                f32 s, g;
                s = (1.0f < t ? r : t * r) / k;
                vec_scale(&work[4], &work[0], holostar_boss_beam_length - holostar_boss_beam_end_radius);
                work[4].z = 0.0f;
                vec_add_ab(&work[4], &work[4], &work[3]);
                work[5] = work[3];
                math_lerp_vec4(&work[4], &work[5], &work[4], s);
                g = lerp(1.0f, holostar_boss_beam_end_radius, s);
                if (pvars->unk_348 == 0 &&
                    ball_damage_pushed((u8 *)moby, (u8 *)&work[4], holostar_boss_beam_hit_flags, 5, 1, 0, g, holostar_boss_beam_damage, 0.0f) != 0 &&
                    ratchet->attacker == moby) {
                    pvars->unk_348 = 1;
                    pvars->beam_frames -= 50;
                }
            }
            for (j = 0; j < holostar_boss_beam_particle_count; j++) {
                f32 t, a, rad;
                work[4] = work[3];
                t = (f32)(holostar_boss_beam_frames - pvars->beam_frames) / 17.0f;
                a = rand_range(0.0f, 1.0f < t ? 1.0f : t);
                rad = holostar_boss_beam_particle_spread;
                rand_direction(&work[5], 0.0f, rad);
                work[5].x += work[0].x;
                work[5].y += work[0].y;
                vec_set_length(&work[5], &work[5], holostar_boss_beam_particle_speed);
                particle_spawn_phased_spin_holostar(&work[4], &work[5], (a * 0.5f + 0.5f) * 4.0f, (s32)(a * 42.0f), rand_int(17, 25), rand_int(17, 25));
            }
            if (pvars->beam_frames <= 0) {
                moby->class_byte = 3;
                if (moby->cur_seq != 25) moby_anim_blend(moby, 25, 0, 5);
            }
        }
        if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2) && moby->class_byte == 3) {
            if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 5);
            pvars->shots_left = pvars->shots_left - 1;
            pvars->beam_frames = holostar_boss_beam_cooldown;
            moby_set_state(moby, 7, -1);
            pvars->damage_taken = 0.0f;
        }
        holostar_boss_move(moby, &moby->position, moby->rotation.z, 0);
        break;
    }
    case 13: {
        f32 f, c;
        if (moby_state_entered(moby) != 0) {
            if (pvars->mode == 3) {
                if (moby->cur_seq != 12) moby_anim_blend(moby, 12, 0, 3);
            } else {
                if (moby->cur_seq != 19) moby_anim_blend(moby, 19, 0, 3);
                moby->anim_speed = 2.0f;
            }
            pvars->damage_taken += pvars->last_health - pvars->damage.health;
            pvars->last_health = pvars->damage.health;
            pvars->unk_30C = -1;
            pvars->shots_left = 0;
            if (moby->prev_state == 12) {
                pvars->beam_frames = holostar_boss_beam_cooldown;
            }
        }
        c = pvars->unk_380 < holostar_boss_knockback_step ? pvars->unk_380 : holostar_boss_knockback_step;
        pvars->unk_380 -= c;
        work[0].x = fast_cos(pvars->angle) * c;
        work[0].y = fast_sin(pvars->angle) * c;
        work[0].z = 0.0f;
        walker_move_by(moby, &work[0]);
        work[1].x = fast_cos(pvars->angle) * holostar_boss_radius;
        work[1].y = fast_sin(pvars->angle) * holostar_boss_radius;
        work[1].z = 0.0f;
        vec_add_ba(&work[1], &work[1], &moby->position);
        work[1].z += holostar_boss_radius;
        ball_damage_pushed((u8 *)moby, (u8 *)&work[1], holostar_boss_melee_hit_flags, 0, 1, 0, holostar_boss_radius, 100.0f, 1.0f);
        pvars->unk_33C = frame_counter + 2;
        if ((moby->cur_seq == 19 && anim_frame_reached(moby, 18.0f) != 0) || (moby->anim_flags & 2)) {
            moby->anim_speed = 1.0f;
            switch (moby->behavior) {
            case 1: moby_set_state(moby, 1, -1); break;
            case 2: moby_set_state(moby, 2, -1); break;
            case 3:
                if (pvars->mode == 3) {
                    moby_set_state(moby, 7, -1);
                } else if (pvars->damage_taken >= holostar_boss_retreat_damage) {
                    pvars->unk_32C = 30.0f;
                    moby_set_state(moby, 6, -1);
                } else {
                    moby_set_state(moby, moby->prev_state, -1);
                }
                break;
            }
        }
        holostar_boss_move(moby, &moby->position, moby->rotation.z, pvars->mode == 3 ? 3 : 0);
        break;
    }
    case 14:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 27) moby_anim_blend(moby, 27, 0, 8);
        } else if (anim_frame_reached(moby, 84.0f) != 0) {
            moby->anim_speed = 0.0f;
            hidden_marker_6431_update((u8 *)moby);
        }
        break;
    }
    holostar_boss_tick(moby);
}
/* localdecomp:end func_L23_003B1490 */

/* localdecomp:start func_L23_003B34F8 */
#include "vu0.h"
#include "structs/hero.h"
__asm__(".extern D_L23_001DEC40, 16");
extern struct Moby *coll_hit_moby[];
__asm__(".extern D_L23_001E87A0, 16");
extern f32 holostar_boss_knockback_distance;
__asm__(".extern D_L23_001DE338, 4");
extern f32 holostar_boss_radius;
__asm__(".extern D_L23_001DE328, 4");
extern f32 holostar_boss_sight_height;
__asm__(".extern D_L23_001DE32C, 4");
extern s32 holostar_boss_debug_draw;
__asm__(".extern D_L23_001DE2D8, 4");
extern void moby_hit_flash_start_front(void *a, void *b);
extern void moby_colour_pulse_update(void *a, void *b);
extern void enemy_roster_add(void *, s32);
extern void moby_look_at_update(int, void *, int, int, int);
void holostar_boss_init(struct Moby *self);
void holostar_boss_advance_stage(struct Moby *self);
void holostar_boss_debug_lines_draw(void *self);


/*
 * Per-frame upkeep of the boss: initializes it in state 0, takes damage (with a short immunity
 * between hits), starts knockback after enough damage and death at zero health, notes whether the
 * hero is in line of sight, and advances the fight stage. MATCH with --no-context --as ps2as.
 */
void holostar_boss_upkeep(struct Moby *moby)
{
    struct HolostarBossL23Vars *pvars = moby->pvar;
    struct MobyHit *hit;
    s32 immune_frames;
    f32 damage_since_mark;
    f32 knockback_length;
    vu0_v4 dir;
    vu0_v4 a;
    vu0_v4 b;

    if (moby->state == 0)
        holostar_boss_init(moby);
    hit = damage_queue_get(moby, -1, 0);
    if (hit != 0) {
        if (frame_counter >= pvars->unk_33C && hit->damage > 2.0f) {
            immune_frames = (s32)hit->damage >> 1;
            if (immune_frames > 20)
                immune_frames = 20;
            pvars->unk_33C = frame_counter + immune_frames;
            pvars->damage.health -= hit->damage;
            pvars->pulse.to[0] = 0xFF;
            moby_hit_flash_start_front(moby, &pvars->pulse);
            damage_since_mark = pvars->unk_338 - pvars->damage.health;
            if (pvars->unk_398 != 0 ? damage_since_mark >= 50.0f : damage_since_mark >= 35.0f) {
                if (moby->state != 3) {
                    if (moby->state != 4) {
                    if (hit->damage >= 35.0f && hit->attacker != 0) {
                        vec_sub_ba(&dir, &moby->position, ((u8 *)hit->attacker) + 0x10);
                        dir.z = 0.0f;
                        vec_set_length(&dir, &dir, holostar_boss_knockback_distance + holostar_boss_radius);
                        a = *(vu0_v4 *)&moby->position;
                        a.z += 1.0f;
                        vec_add_ab(&b, &a, &dir);
                        if (coll_line(&a, &b, 0, moby, 0) != 0) {
                            vec_sub_ba(&dir, &coll_hit_point_holostar, &moby->position);
                            dir.z = 0.0f;
                            knockback_length = vec_length(&dir);
                            if (knockback_length > holostar_boss_radius)
                                vec_scale(&dir, &dir, (knockback_length - holostar_boss_radius) / knockback_length);
                            else
                                qzero(&dir);
                        } else {
                            vec_scale(&dir, &dir, holostar_boss_knockback_distance / (holostar_boss_knockback_distance + holostar_boss_radius));
                        }
                        pvars->length = vec_length(&dir);
                        pvars->angle = fast_atan2(dir.x, dir.y);
                    }
                    moby_set_state(moby, 0xD, -1);
                    }
                }
            }
        }
        moby->hit = 0xFF;
    }
    moby_colour_pulse_update(moby, &pvars->pulse);
    enemy_roster_add(moby, 3);
    if (moby->state != 0xE && pvars->damage.health < 0.0f) {
        if (pvars->unk_300 == 3) {
            pvars->damage.health = 1.0f;
            moby_set_state(moby, 4, 3);
        } else {
            moby_set_state(moby, 0xE, 4);
        }
    }
    pvars->target_info.target = hero.body_moby;
    dir = *(vu0_v4 *)&moby->position;
    a = *(vu0_v4 *)&hero.pickup_point;
    dir.z += holostar_boss_sight_height;
    if (coll_line(&dir, &a, 0, moby, 0) == 0 || coll_hit_moby[0] == hero.body_moby)
        pvars->target_info.valid = 1;
    else
        pvars->target_info.valid = 0;
    holostar_boss_advance_stage(moby);
    if (moby->behavior == 3) {
        *(vu0_v4 *)&pvars->look = *(vu0_v4 *)&hero.pos;
        pvars->look.z += 5.0f;
        moby_look_at_update((int)moby, &pvars->look, 5, 6, 1);
    } else {
        moby_look_at_update((int)moby, &pvars->look, 5, 6, 0);
    }
    if (holostar_boss_debug_draw != 0)
        draw_callback2_add(holostar_boss_debug_lines_draw, moby);
}
/* localdecomp:end func_L23_003B34F8 */

/* localdecomp:start func_L23_003B3908 */
f32 vec_distance_squared(void *, void *);
void moby_ground_probe(void *);

/* Per-frame counters for the boss: probes the ground while it is within 96 units of the point at
   `camera_transform_holostar` (probably the camera), counts its age and pvars+0x31C, and ticks the timer at
   pvars+0x330. */
void holostar_boss_tick(struct Moby *moby) {
    struct HolostarBossTickVars *pvars;

    pvars = moby->pvar;
    if (((moby->in_view) != 0) && (vec_distance_squared(camera_transform_holostar, &moby->position) < 9216.0f)) {
        moby_ground_probe(moby);
        moby->shadow_range = 0x5A;
    }
    moby->state_time = (u16) ((moby->state_time) + 1);
    pvars->unk_31C = (s32) ((pvars->unk_31C) + 1);
    timer_tick(pvars->unk_330);
}
/* localdecomp:end func_L23_003B3908 */

/* localdecomp:start func_L23_003B3998 */
/* MATCH */
extern u16 holostar_boss_health;
__asm__(".extern D_L23_001DE330, 4");
__asm__(".extern D_L23_001DE328, 4");
extern s32 holostar_fight_phase2_entries;


/* Initializes the boss: health (reduced by 10% per step of `holostar_fight_phase2_entries`, down to a quarter),
   movement and animation settings and its saved positions, then sets state 1. */
void holostar_boss_init(struct Moby *moby)
{
    struct HolostarBossVars *pvars = moby->pvar;
    f32 health_factor;
    f32 clamped_factor;

    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0)
        pvars->damage.max_health = holostar_boss_health;
    if (holostar_fight_phase2_entries > 0) {
        health_factor = 1.0f - holostar_fight_phase2_entries * 0.1f;
        if (health_factor > 0.25f)
            clamped_factor = health_factor;
        else
            clamped_factor = 0.25f;
        pvars->damage.max_health = pvars->damage.max_health * clamped_factor;
    }
    pvars->damage.health = pvars->damage.max_health;
    pvars->damage.hit_sound = 1;
    pvars->unk_2DC = 0;
    pvars->walker.radius = holostar_boss_radius;
    pvars->damage.aim_height = 3.5f;
    pvars->unk_2E0 = 0x21;
    pvars->unk_2E4 = 0x43;
    pvars->unk_2B8 = 1.0f;
    pvars->unk_300 = 0;
    pvars->unk_2A4 = 0.87266463f;
    pvars->walker.clearance = holostar_boss_radius;
    pvars->unk_304 = 0;
    pvars->walker.max_slope = 1.3962634f;
    pvars->walker.flags = 1;
    pvars->walker.step_up = 1.0f;
    pvars->walker.step_down = 1.0f;
    pvars->rotation_z = moby->rotation.z;
    pvars->unk_30C = 0;
    pvars->unk_318 = 0;
    pvars->unk_31C = 0;
    pvars->unk_324 = 0;
    pvars->unk_328 = 0;
    pvars->unk_32C = 0;
    pvars->unk_330 = 0;
    pvars->unk_334 = 0;
    pvars->unk_314 = -1;
    pvars->unk_33C = 0;
    pvars->max_health = pvars->damage.max_health;
    pvars->unk_340 = 0;
    pvars->unk_344 = 0;
    pvars->unk_348 = 0;
    pvars->unk_34C = 0;
    *(vu0_v4 *)&pvars->start_position = *(vu0_v4 *)&moby->position;
    *(vu0_v4 *)&pvars->unk_360 = *(vu0_v4 *)&moby->position;
    *(vu0_v4 *)&pvars->pos = *(vu0_v4 *)&moby->position;
    pvars->pos.z = raycast_down_height_front(&pvars->pos, 0, 0, 0.5f);
    pvars->unk_390 = -1;
    pvars->unk_380 = 0;
    pvars->unk_384 = 0;
    pvars->unk_388 = 0;
    pvars->unk_38C = 0;
    pvars->unk_398 = 0;
    moby->draw_dist = 0xF0;
    moby->update_dist = 0xF0;
    moby->bangles = 0xFF;
    holostar_boss_moby = moby;
    moby_set_state(moby, 1, 0);
}
/* localdecomp:end func_L23_003B3998 */
