#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"


/* localdecomp:start func_L31_0034A0F8 */
typedef struct {
    u8 pad0[0x14];
    f32 unk_14;
} VidcomicThrowerShot;

typedef struct {
    u8 pad0[0x50];
    u8 info[0x10];
    u8 move[0x14];
    s32 timer;
    s32 path[2];
    VidcomicThrowerShot *ent;
    u8 pad84[0x4];
    s32 period;
    s32 offset;
    u8 pad90[0x8];
    s32 turn;
    s32 done;
    u8 padA0[0x68];
    f32 unk_108;
    u8 pad10C[0x7C];
    f32 unk_188;
} VidcomicThrowerVars;


extern f32 hero_position[];
extern f32 hero_position_y[];
extern f32 vidcomic_thrower_turn_accel;
__asm__(".extern D_L31_001DD118, 4");
extern f32 vidcomic_thrower_turn_decel;
__asm__(".extern D_L31_001DD11C, 4");
extern f32 vidcomic_thrower_facing_tolerance;
__asm__(".extern D_L31_001DD124, 4");
extern f32 vidcomic_thrower_turn_speed_max;
__asm__(".extern D_L31_001DD128, 4");
extern f32 vidcomic_thrower_hurt_anim_speed;
__asm__(".extern D_L31_001DD12C, 4");
extern f32 vidcomic_thrower_hurt_braking;
__asm__(".extern D_L31_001DD144, 4");
extern f32 vidcomic_thrower_death_braking;
__asm__(".extern D_L31_001DD15C, 4");
extern f32 vidcomic_thrower_release_frame;
__asm__(".extern D_L31_001DD168, 4");
extern f32 vidcomic_thrower_gravity;
__asm__(".extern D_L31_001DD16C, 4");
extern f32 vidcomic_thrower_view_radius;
__asm__(".extern D_L31_001DD174, 4");
extern f32 vidcomic_thrower_fall_speed_max;
__asm__(".extern D_L31_001DD198, 4");

extern void vidcomic_thrower_init();
extern void vidcomic_thrower_set_state(void *, s32);
extern void vidcomic_thrower_upkeep(void *);
extern void vidcomic_thrower_spawn_projectile(void *);
extern void moby_spawn_death_copy(void *, s32);
extern void vidcomic_move_with_gravity(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern s32 vidcomic_is_facing_hero(void *, f32, f32, f32);
extern s32 vidcomic_periodic_timer(s32, s32, s32, s32 *);
extern s32 vidcomic_respawn_or_remove(u8 *, u8 *);
extern void vidcomic_turn_to_hero(f32, f32, f32, f32, f32, f32);
extern f32 moby_target_size(u8 *);
extern int vidcomic_point_in_view(void *, float);
extern s32 moby_state_entered(void *);
extern s32 anim_frame_reached(void *, f32);
extern void moby_set_triggered(u8 *, s32);
extern s32 moby_is_triggered(void *);
extern void moby_play_sound(s32, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern f32 angle_sub(f32, f32);

/* State machine of a throwing vid-comic enemy: waits, turns to face the hero, throws a
   projectile on a timer, flinches when hit and dies, after which it is removed or reset. While
   turning it also aims two joint layers at the hero. */
void vidcomic_thrower_update(struct Moby *moby) {
    VidcomicThrowerVars *vars = moby->pvar;
    f32 aim;

    if (moby->state == 0) {
        vidcomic_thrower_init(moby);
        vidcomic_thrower_set_state(moby, 3);
    }
    vidcomic_thrower_upkeep(moby);
    switch (moby->state) {
    case 0x42:
        if (moby_state_entered(moby)) {
            if (vidcomic_point_in_view((u8 *)&moby->position, vidcomic_thrower_view_radius)) {
                moby_play_sound(1, 0, moby);
                moby_spawn_death_copy(moby, -1);
            }
            vidcomic_respawn_or_remove((u8 *)moby, vars->info);
        }
        break;
    case 1:
        if (moby_state_entered(moby)) {
            moby->collision = 0;
            vidcomic_move_with_gravity(moby, (u8 *)&moby->position, vars->move, vidcomic_thrower_gravity, moby_target_size((u8 *)moby), 0.0f, 0.0f, vidcomic_thrower_fall_speed_max, 0.0f, vidcomic_thrower_death_braking, 0);
        }
        vidcomic_move_with_gravity(moby, (u8 *)&moby->position, vars->move, vidcomic_thrower_gravity, moby_target_size((u8 *)moby), 0.0f, 0.0f, vidcomic_thrower_fall_speed_max, 0.0f, vidcomic_thrower_death_braking, 0);
        if (moby->anim_flags & 2) {
            vidcomic_thrower_set_state(moby, 0x42);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            vidcomic_thrower_spawn_projectile(moby);
        }
        if (anim_frame_reached(moby, vidcomic_thrower_release_frame) && vars->ent != 0) {
            moby_set_triggered((u8 *)vars->ent, 1);
            vars->ent->unk_14 = hero_position_y[0];
            vars->ent = 0;
        }
        vidcomic_move_with_gravity(moby, (u8 *)&moby->position, vars->move, vidcomic_thrower_gravity, moby_target_size((u8 *)moby), 0.0f, 0.0f, vidcomic_thrower_fall_speed_max, 1.0f, 0.0f, 0);
        if (vars->ent != 0 && !moby_is_triggered(vars->ent)) {
            moby_point_position(moby, 1, (u8 *)vars->ent + 0x10);
        }
        if (moby->anim_flags & 2) {
            vidcomic_thrower_set_state(moby, 3);
        }
        break;
    case 3:
        moby_state_entered(moby);
        if (!vidcomic_is_facing_hero(moby, -3.1415927f, 0.0f, vidcomic_thrower_facing_tolerance) && vars->done != 0) {
            vidcomic_thrower_set_state(moby, 5);
        } else if (vidcomic_periodic_timer(vars->period, vars->offset, 5, vars->path) && vidcomic_point_in_view((u8 *)&moby->position, vidcomic_thrower_view_radius) &&
                   vidcomic_is_facing_hero(moby, -3.1415927f, 0.0f, vidcomic_thrower_facing_tolerance)) {
            vidcomic_thrower_set_state(moby, 2);
        }
        vidcomic_move_with_gravity(moby, (u8 *)&moby->position, vars->move, vidcomic_thrower_gravity, moby_target_size((u8 *)moby), 0.0f, 0.0f, vidcomic_thrower_fall_speed_max, 1.0f, 0.0f, 0);
        break;
    case 4:
        if (moby_state_entered(moby)) {
            vars->timer = 12;
            vidcomic_move_with_gravity(moby, (u8 *)&moby->position, vars->move, vidcomic_thrower_gravity, moby_target_size((u8 *)moby), 0.0f, 0.0f, vidcomic_thrower_fall_speed_max, 0.0f, vidcomic_thrower_hurt_braking, 0);
        }
        vidcomic_move_with_gravity(moby, (u8 *)&moby->position, vars->move, vidcomic_thrower_gravity, moby_target_size((u8 *)moby), 0.0f, 0.0f, vidcomic_thrower_fall_speed_max, 0.0f, vidcomic_thrower_hurt_braking, 0);
        moby->anim_speed = vidcomic_thrower_hurt_anim_speed;
        if (moby->anim_flags & 2) {
            vidcomic_thrower_set_state(moby, 3);
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            vars->turn = 0;
        }
        if (((s32 (*)(void *, s32 *, f32, f32, f32, f32, f32, f32))vidcomic_turn_to_hero)(moby, &vars->turn, -3.1415927f, 0.0f, vidcomic_thrower_turn_speed_max, vidcomic_thrower_turn_accel, vidcomic_thrower_turn_decel, vidcomic_thrower_facing_tolerance)) {
            vidcomic_thrower_set_state(moby, 3);
        }
        vidcomic_move_with_gravity(moby, (u8 *)&moby->position, vars->move, vidcomic_thrower_gravity, moby_target_size((u8 *)moby), 0.0f, 0.0f, vidcomic_thrower_fall_speed_max, 1.0f, 0.0f, 0);
        aim = angle_sub(hero_position[0] < moby->position.x ? 3.1415927f : 0.0f, moby->rotation.z);
        if (aim > DEG_TO_RAD(120.0f)) {
            aim = DEG_TO_RAD(120.0f);
        } else if (aim < -DEG_TO_RAD(120.0f)) {
            aim = -DEG_TO_RAD(120.0f);
        }
        vars->unk_108 = aim * 0.5f;
        vars->unk_188 = aim * 0.4f;
        break;
    }
}
/* localdecomp:end func_L31_0034A0F8 */

/* localdecomp:start func_L31_0034A638 */
#include "vu0.h"

extern s32 vidcomic_thrower_shot_color_a0;
__asm__(".extern D_L31_001DD17C, 4");
extern s32 vidcomic_thrower_shot_color_a1;
__asm__(".extern D_L31_001DD180, 4");
extern s32 vidcomic_thrower_shot_color_b0;
__asm__(".extern D_L31_001DD184, 4");
extern s32 vidcomic_thrower_shot_color_b1;
__asm__(".extern D_L31_001DD188, 4");
extern f32 vidcomic_thrower_shot_scale;
__asm__(".extern D_L31_001DD18C, 4");
__asm__(".extern D_L31_001DD16C, 4");
extern s32 vidcomic_l31_shot_spawn(void *m, void *a, void *b, void *c, s32 i4, s32 i5, s32 i6, s32 i7, s32 i8, f32 x, f32 y, f32 z);

/* Creates the thrown projectile in the enemy's hand: aims it along x by the way the enemy faces,
   with its throw speeds, and stores the handle at vars +0x80. */
void vidcomic_thrower_spawn_projectile(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct VidcomicThrowerSpawnProjectileVars *vars = moby->pvar;
    f32 hand_pos[4];
    f32 velocity[4];
    f32 gravity[4];
    f32 diff_left;
    f32 diff_right;
    f32 speed_x;
    s32 projectile;

    moby_point_position(moby_ptr, 1, hand_pos);
    qzero(velocity);
    hand_pos[1] = moby->position.y;
    velocity[2] = vars->unk_94;
    diff_left = fabs_asm(angle_sub(-3.1415927f, moby->rotation.z));
    diff_right = fabs_asm(angle_sub(0.0f, moby->rotation.z));
    if (diff_right < diff_left) {
        speed_x = vars->speed_x;
    } else {
        speed_x = -vars->speed_x;
    }
    qzero(gravity);
    velocity[0] = speed_x;
    gravity[2] = vidcomic_thrower_gravity / 3.0f;
    projectile = vidcomic_l31_shot_spawn(moby_ptr, velocity, hand_pos, gravity, vidcomic_thrower_shot_color_a0, vidcomic_thrower_shot_color_a1, vidcomic_thrower_shot_color_b0, vidcomic_thrower_shot_color_b1, 1,
                            (f32)vars->damage, vars->fragment_speed, vidcomic_thrower_shot_scale);
    vars->projectile = projectile;
}
/* localdecomp:end func_L31_0034A638 */
