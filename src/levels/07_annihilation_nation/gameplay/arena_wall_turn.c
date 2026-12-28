#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/arena_wall_turn.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/enemy.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


/* declared by functions of L07_00332098.c, which this file was cut from */
extern s32 arena_item_count(void);
extern s32 arena_special_item_out(struct Moby *);
extern u16 *annihilation_group_members[];
extern void arena_call_moby_callback(s32 a, struct Moby *e);
extern u8 *arena_obstacle_block(struct Moby *);
extern u8 item_weapon_rows[];
extern struct AnnihilationItemTable annihilation_item_table[];
extern struct ItemAmmo item_ammo[];

/* localdecomp:start func_L07_00332F90 */


extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);

/* Adjusts a turn angle near the arena wall: if the point is more than 24.8 units from the
   controller, turns further by up to a quarter circle, in proportion to the excess over 10
   units, away from the side the moby is on. Returns the new turn. */
f32 arena_wall_turn(struct Moby *controller, struct Moby *moby, u8 *point, f32 turn) {
    struct Moby *centre = controller;
    struct Moby *mover = moby;
    Vec2f *goal = (Vec2f *)point;
    f32 distance = vec_distance_xy(&controller->position, point);
    f32 strength;
    f32 moby_bearing;
    f32 point_bearing;
    f32 side;

    if (24.8f < distance) {
        strength = (distance - 24.8f) / 10.0f;
        if (1.0f < strength)
            strength = 1.0f;
        else if (strength < 0.0f)
            strength = 0.0f;

        moby_bearing = fast_atan2(mover->position.x - centre->position.x, mover->position.y - centre->position.y);
        point_bearing = fast_atan2(goal->x - centre->position.x, goal->y - centre->position.y);
        side = angle_sub(point_bearing, moby_bearing);
        return angle_add(turn, strength * (0.0f < side ? 1.5707964f : -1.5707964f));
    }
    return turn;
}
/* localdecomp:end func_L07_00332F90 */

/* localdecomp:start func_L07_003330E8 */
extern f32 arena_moby_collision_radius(struct Moby *);
extern f32 angle_between(f32, f32);

/* Returns the turn from the target heading that takes a moby past an obstacle: whichever of the
   two tangents to the obstacle's collision circle is closer to the wanted heading. */
f32 arena_obstacle_turn(struct Moby *moby, struct Moby *obstacle, f32 target_heading, f32 wanted_heading) {
    f32 radius = arena_moby_collision_radius(obstacle);
    f32 distance = vec_distance_xy(&moby->position, &obstacle->position) - radius;
    f32 dy, dx, bearing, half_width, heading_left, heading_right, left_error, right_error, chosen;

    if (distance < 0.0f)
        distance = 0.0f;
    dx = obstacle->position.x - moby->position.x;
    dy = obstacle->position.y - moby->position.y;
    bearing = fast_atan2(dx, dy);
    half_width = fast_atan2(distance, radius);
    heading_right = angle_sub(bearing, half_width);
    heading_left = angle_add(bearing, half_width);
    right_error = angle_between(wanted_heading, heading_right);
    left_error = angle_between(wanted_heading, heading_left);
    do {
    } while (0);
    chosen = heading_right;
    if (!(right_error < left_error))
        chosen = heading_left;
    return angle_sub(chosen, target_heading);
}
/* localdecomp:end func_L07_003330E8 */

/* localdecomp:start func_L07_00333200 */
extern u8 *annihilation_line_hit_moby[];
extern void arena_obstacles_collision_on(u8 *);
extern s32 func_003FBBB0(u8 *, u8 *, s32, struct Moby *, s32);
extern f32 dist2_xy(u8 *, u8 *);
extern void arena_obstacles_collision_off(u8 *);
extern s32 arena_is_obstacle(struct Moby *);

/* Returns whether a moby may go straight to a point: no obstacle blocks the line and the point
   is within 24.8 units of the controller. */
s32 arena_path_is_clear(u8 *controller, struct Moby *moby, u8 *point) {
    s32 clear;

    arena_obstacles_collision_on(controller);
    clear = 1;
    if (func_003FBBB0(&moby->position, point, 9, moby, 0) != 0) {
        if (annihilation_line_hit_moby[0] != 0 && arena_is_obstacle(annihilation_line_hit_moby[0]) != 0)
            clear = 0;
    }
    arena_obstacles_collision_off(controller);
    if (615.04f < dist2_xy(controller + 0x10, point))
        clear = 0;
    return clear;
}
/* localdecomp:end func_L07_00333200 */

/* localdecomp:start func_L07_003332B8 */
extern void moby_remove(void *);
/* Removes the moby if it is one of classes 0xABE (cone wave), 0x19F3, 0x1A9F or 0x1C81. Used as
   the fallback when cleaning up after a challenge. */
void arena_leftover_remove(struct Moby *moby) {
    switch (moby->oclass) {
    case 0xABE:
    case 0x19F3:
    case 0x1A9F:
    case 0x1C81:
        moby_remove(moby);
    }
}
/* localdecomp:end func_L07_003332B8 */

/* localdecomp:start func_L07_00333310 */
extern s32 annihilation_frame_counter[1];
extern s32 arena_target_is_gone(struct Moby *);
extern s32 arena_controller_target_zone(struct Moby *);
extern void enemy_find_target(void *, f32, f32, f32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);

/* Looks for a new target for an arena enemy when it has none, its target is gone, force is set,
   or on frames picked by the mask in its group block. */
void arena_enemy_retarget(struct Moby *moby, struct TargetInfo *target_info, struct ArenaEnemyRecord *block, s32 team, u8 force) {
    s32 search = 0;
    s32 frame;

    if (target_info->valid != 1 ||
        arena_target_is_gone(target_info->target) != 0 || force != 0) {
        search = 1;
    }
    frame = annihilation_frame_counter[0];
    if (((((s32)moby >> 8) ^ frame) & block->unk_1F) == 0) {
        search = 1;
    }
    if (search) {
        enemy_find_target(moby, 0.0f, 0.0f, 1.0f,
                           arena_controller_target_zone(block->controller), 0, 1, 0, 0, team,
                           0, 0, 0);
    }
}
/* localdecomp:end func_L07_00333310 */

/* localdecomp:start func_L07_003333F8 */
/* Adds damage dealt to an enemy, given its health before and after, to the controller's totals,
   and counts a kill when the health after is zero or less. */
void arena_record_damage(struct Moby *controller, f32 health_before, f32 health_after) {
    f32 damage;
    struct ArenaVars *pvars;

    if (!(health_before <= health_after)) {
        pvars = controller->pvar;
        damage = health_before - health_after;
        pvars->damage_since_line = (f32) ((pvars->damage_since_line) + damage);
        pvars->recent_damage = (f32) ((pvars->recent_damage) + damage);
        if (health_after <= 0.0f) {
            pvars->kills_since_line = (s32) ((pvars->kills_since_line) + 1);
            pvars->recent_kills = (f32) ((pvars->recent_kills) + 1.0f);
        }
    }
}
/* localdecomp:end func_L07_003333F8 */

/* localdecomp:start func_L07_00333460 */
extern u8 arena_challenge_table[];

/* Returns a challenge's objective record for a round. A challenge with one record for all rounds
   ignores the round; with per-round records, round -1 returns 0. */
s32 arena_objective_get(s32 challenge, s32 round) {
    struct ArenaObjectiveGetEntry *entry;

    entry = (challenge * 0x10) + arena_challenge_table;
    if ((entry->unk_0C) != 0) {
        if (round == -1) {
            return 0;
        }
        return (entry->unk_08) + (round * 0xC);
    }
    return (entry->unk_08);
}
/* localdecomp:end func_L07_00333460 */

/* localdecomp:start func_L07_003334A8 */
extern s32 annihilation_last_group_id_003334A8;
extern u8 *annihilation_moby_base_003334A8;
extern ArenaWeaponClassList arena_forced_weapon_classes;
__asm__(".extern D_L07_001DD108, 16");
__asm__(".extern D_L07_001DF458_003334A8, 4");
__asm__(".extern D_L07_001DF41C_003334A8, 16");
/* Returns 1 once a forced weapon has been useless for a while: out of ammo for more than a
   delay, and for some weapons only after what they placed or spawned is gone. The delay and the
   classes checked depend on the item and its level. */
s32 arena_weapon_exhausted(struct Moby *controller, s32 item) {
    extern s32 count_nonzero_entries(void);
    extern s32 arena_any_moby_of_classes(s32 *);
    struct ArenaVars *pvars=controller->pvar;
    s32 check;
    s32 delay;
    ArenaWeaponClassList classes;
    if (((ArenaItemLevelView *)annihilation_item_table)[item_weapon_rows[item]].unk_84==0 && item!=0x87) return 0;
    if (((s32 *)item_ammo)[item]>0) {
        pvars->timer=0;
        return 0;
    }
    check=0;
    classes=arena_forced_weapon_classes;
    delay=100;
    switch(item) {
    case 0x7F: {
        s32 level=((ArenaItemLevelView *)annihilation_item_table)[item_weapon_rows[0x7F]].level;
        delay=150;
        if(level>=3) {
            classes.ids[0]=0x307;
            check=2;
            if(level>=4) classes.ids[1]=0x1CB8;
        } else check=1;
        break;
    }
    case 0x47: check=1; delay=137; break;
    case 0x87: {
        u16 *member;
        struct Moby *moby;
        if(controller->state!=6 || count_nonzero_entries()) {
            pvars->timer=0;
            return 0;
        }
        
        for(member=annihilation_group_members[pvars->unk_34]; (pvars->unk_34&255)!=255 && pvars->unk_34<=annihilation_last_group_id_003334A8 && member && ((s16)member[-1]>=0 || member==annihilation_group_members[pvars->unk_34]); member++) {
            moby=annihilation_moby_base_003334A8+((*member&0x7FFF)<<8);
            if(!moby) break;
            if(moby->state!=1) {
                pvars->timer=0;
                return 0;
            }
        }
        check=2;
        if(((ArenaItemLevelView *)annihilation_item_table)[item_weapon_rows[0x87]].level>=4) classes.ids[0]=0x1893;
        else classes.ids[0]=0x1872;
        break;
    }
    case 0x4F: check=2; classes.ids[0]=0x1867; break;
    case 0x5F: check=2; classes.ids[0]=0x186B; break;
    case 0x8F: return 0;
    }
    /* 0 fails at once, 1 after the delay, 2 after the delay once no moby of the listed classes
       is left. */
    switch(check) {
    case 0: return 1;
    case 2: if(arena_any_moby_of_classes(classes.ids)) return 0;
    case 1:
        if(++pvars->timer>delay) return 1;
        break;
    }
    return 0;
}
/* localdecomp:end func_L07_003334A8 */

/* localdecomp:start func_L07_003337A8 */
extern u8 *annihilation_first_moby_003337A8 __asm__("D_L07_001DF428");
__asm__(".extern D_L07_001DF428, 16");

/* Returns 1 if a moby above height 700 and not being removed has one of up to four class numbers
   (-1 ends the list). */
s32 arena_any_moby_of_classes(s32 *classes) {
    struct Moby *moby;
    s32 i;

    for (moby = annihilation_first_moby_003337A8; moby != 0; moby = moby->next) {
        if (moby->position.y > 700.0f && moby != 0 && moby->state != 0xFE && moby->state != 0xFD) {
            s32 oclass = moby->oclass;

            for (i = 0; i < 4 && classes[i] != -1; i++) {
                if (classes[i] == oclass) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L07_003337A8 */

/* localdecomp:start func_L07_00333858 */
/* Returns a moby's collision radius: the radius in its collision data times its scale, divided
   by 1024. */
f32 arena_moby_collision_radius(struct Moby *moby) {
    return (((struct ArenaMobyCollisionRadiusCollision *)moby->collision)->unk_2C) * (moby->scale) * 0.0009765625f;
}
/* localdecomp:end func_L07_00333858 */

/* localdecomp:start func_L07_00333878 */
/* Returns 1 for the obstacle classes 0x1C91, 0x1CC4 and 0x1D4C. */
s32 arena_is_obstacle(struct Moby *moby) {
    switch (moby->oclass) {
    case 0x1C91:
    case 0x1CC4:
    case 0x1D4C:
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_00333878 */

/* localdecomp:start func_L07_003338C0 */
extern struct ArenaChallengeTable arena_challenge_table_003338C0[];
/* Returns 1 if the record of the given challenge and round has a boss. */
s32 arena_round_has_boss(s32 challenge, s32 round) {
    u8 *bosses = arena_challenge_table_003338C0[challenge].rows + round * 12 + 9;
    s32 i;
    for (i = 0; i < 3; i++) {
        if (bosses[i] != 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_003338C0 */

/* localdecomp:start func_L07_00333918 */
/* Returns the enemy group block inside an arena enemy's pvars, at an offset that depends on its
   class, or 0 for other classes. */
u8 *enemy_group_block(struct Moby *moby) {
    switch (moby->oclass) {
    case 0x1769:
        return (u8 *)moby->pvar + 0x240;
    case 0x195E:
        return (u8 *)moby->pvar + 0x270;
    case 0x19BD:
        return (u8 *)moby->pvar + 0x240;
    case 0x19BE:
        return (u8 *)moby->pvar + 0x240;
    case 0x19D2:
        return (u8 *)moby->pvar + 0x240;
    case 0x1A18:
        return (u8 *)moby->pvar + 0x190;
    case 0x1A1C:
        return (u8 *)moby->pvar + 0x190;
    case 0x1A1F:
        return (u8 *)moby->pvar + 0x190;
    case 0x1D88:
        return (u8 *)moby->pvar + 0x240;
    case 0x1D89:
        return (u8 *)moby->pvar + 0x240;
    case 0x1D8A:
        return (u8 *)moby->pvar + 0x240;
    case 0x1D8B:
        return (u8 *)moby->pvar + 0x240;
    case 0x1D8C:
        return (u8 *)moby->pvar + 0x270;
    }
    return 0;
}
/* localdecomp:end func_L07_00333918 */

/* localdecomp:start func_L07_00333A18 */
/* Returns 1 if the moby's class is one of the arena enemy classes that have a group block. */
s32 arena_is_group_enemy(struct Moby *moby) {
    s16 oclass;

    oclass = moby->oclass;
    switch (oclass) {
    case 0x19D2:
    case 0x195E:
    case 0x1769:
    case 0x19BD ... 0x19BE:
    case 0x1A18:
    case 0x1A1C:
    case 0x1A1F:
    case 0x1D88 ... 0x1D8C:
        return 1;
    default:
        return 0;
    }
}
/* localdecomp:end func_L07_00333A18 */

/* localdecomp:start func_L07_00333AB8 */
/* Returns 1 if a target is gone: a group enemy in moby state 1, or any other moby that is null
   or being removed. */
s32 arena_target_is_gone(struct Moby *target) {
    s32 gone;
    if (arena_is_group_enemy(target) != 0) {
        return target->state == 1;
    }
    gone = 0;
    if (target == 0 || target->state == 0xFE || target->state == 0xFD) {
        gone = 1;
    }
    return gone;
}
/* localdecomp:end func_L07_00333AB8 */

/* localdecomp:start func_L07_00333B20 */
/* Returns the pvars block of an obstacle moby, or 0 for other classes. */
u8 *arena_obstacle_block(struct Moby *moby) {
    switch (moby->oclass) {
    case 0x1C91:
    case 0x1CC4:
    case 0x1D4C:
        return moby->pvar;
    }
    return 0;
}
/* localdecomp:end func_L07_00333B20 */

/* localdecomp:start func_L07_00333B68 */
/* Returns the pvars block of an enemy spawner (classes 0x19E7 and 0x1CF6), or 0. */
s32 arena_spawner_block(struct Moby *moby) {
    s16 oclass;

    oclass = moby->oclass;
    if ((oclass == 0x19E7) || (oclass == 0x1CF6)) {
        return ((s32)moby->pvar);
    }
    return 0;
}
/* localdecomp:end func_L07_00333B68 */

/* localdecomp:start func_L07_00333B90 */
extern u8 *annihilation_first_moby;

/* Counts the live class 0xCDB mobys above height 750, probably the items handed out by the item
   machines. */
s32 arena_item_count(void) {
    struct Moby *moby = annihilation_first_moby;
    s32 count = 0;

    while (moby != 0) {
        if (moby->oclass == 0xCDB && moby->state < 0xFE && moby->position.y > 750.0f) {
            count++;
        }
        moby = moby->next;
    }
    return count;
}
/* localdecomp:end func_L07_00333B90 */

/* localdecomp:start func_L07_00333BF8 */
extern u8 *annihilation_moby_base_00333BF8;
extern s32 two_part_target_stage(u8 *p);

/* Returns 1 if any of the eight item machines has status 1, its alternative item being the one
   out. */
s32 arena_special_item_out(struct Moby *controller) {
    s32 *machine = (s32 *)(((u8 *)controller->pvar) + 0x50);
    s32 i;

    for (i = 0; i < 8; i++) {
        if (two_part_target_stage(annihilation_moby_base_00333BF8 + (*machine << 8)) == 1) {
            return 1;
        }
        machine++;
    }
    return 0;
}
/* localdecomp:end func_L07_00333BF8 */

/* localdecomp:start func_L07_00333C70 */
extern s32 arena_tracked_mobys[2];
extern u8 arena_tracked_moby_buffers[];
extern void fill_words(void *, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} ArenaWallTurnPvars;


/* If the next of two slots at `arena_tracked_mobys` is free, stores the moby there and clears its
   0x270-byte buffer; then advances the count in pvars. */
void arena_track_moby(struct Moby *controller, s32 moby) {
    struct ArenaVars *pvars = controller->pvar;
    s32 slot = pvars->unk_A9[0];

    if (arena_tracked_mobys[slot] == 0) {
        arena_tracked_mobys[slot] = moby;
        fill_words(&arena_tracked_moby_buffers[slot * 0x270], 0, 0x270);
    }
    pvars->unk_A9[0] = pvars->unk_A9[0] + 1;
}
/* localdecomp:end func_L07_00333C70 */

/* localdecomp:start func_L07_00333CE0 */
/* from rac4-decomp's func_005011A8, renamed, constants adapted */
s32 arena_enemy_group_id(struct Moby *controller, s32 index) {
    u8 *pvars = controller->pvar;
    return ((ArenaWallTurnPvars *)(pvars + (index << 2)))->unk_1C;
}
/* localdecomp:end func_L07_00333CE0 */

/* localdecomp:start func_L07_00333CF8 */
typedef struct {
    /* 0x00 */ u8 pad[0x38];
    /* 0x38 */ s32 a[1];
} ArenaLoneEnemyVars;
extern u8 *annihilation_moby_base_00333CF8;
/* Returns the moby of lone enemy arg1. */
u8 *arena_lone_enemy_moby(struct Moby *controller, s32 index) {
    ArenaLoneEnemyVars *pvars = controller->pvar;
    return annihilation_moby_base_00333CF8 + (pvars->a[index] << 8);
}
/* localdecomp:end func_L07_00333CF8 */

/* localdecomp:start func_L07_00333D20 */
/* Returns the controller's word at pvars+0x78, which enemies pass to their target search, or -1
   while it is in state 8. */
s32 arena_controller_target_zone(struct Moby *controller) {
    struct ArenaControllerTargetZoneVars *pvars = controller->pvar;
    if (*(&controller->state) == 8) {
        return -1;
    }
    return pvars->unk_78;
}
/* localdecomp:end func_L07_00333D20 */

/* localdecomp:start func_L07_00333D40 */
/* Calls the callback with the moby, if both are non-null. */
void arena_call_moby_callback(s32 callback, struct Moby *moby) {
    if (callback != 0 && moby != 0) {
        ((void (*)(u8 *))callback)(moby);
    }
}
/* localdecomp:end func_L07_00333D40 */

/* localdecomp:start func_L07_00333D70 */
/* Picks an index in [start, start + count) by weight: returns the first whose running total of p
   exceeds limit, or -1. */
s32 arena_pick_weighted(u8 *weights, s32 roll, s32 count, s32 start) {
    s32 total = 0;
    s32 i;

    for (i = 0; i < count; i++) {
        total += weights[start + i];
        if (roll < total)
            return start + i;
    }
    return -1;
}
/* localdecomp:end func_L07_00333D70 */

/* localdecomp:start func_L07_00333DB8 */
extern s32 annihilation_last_group_id_00333DB8;
extern u8 *annihilation_moby_base_00333DB8;
extern f32 annihilation_camera[];
extern u8 *enemy_group_block(struct Moby *);
extern struct TargetInfo *moby_target_info(struct Moby *);
extern f32 angle_to_positive(f32);
/* Sets the angle an enemy should take around its target, in its group block. It limits how far
   it may circle each way so it stays inside the arena wall and spaced from group members of its
   class with the same target and token state; it prefers the camera's yaw when that is in reach,
   else the middle of the gap. Returns the two limits (2 pi when unlimited). */
void arena_group_spread_angle(struct ArenaGroupSpreadAngleController *controller, struct Moby *moby, f32 wall_margin, f32 *out_left, f32 *out_right) {
    struct ArenaGroupSpreadRecord *block = enemy_group_block(moby);
    f32 left = 100.0f;
    struct TargetInfo *target_info = moby_target_info(moby);
    f32 right = 100.0f;
    f32 bearing, distance, x, y;
    u16 *q;
    struct Moby *other;
    struct ArenaGroupSpreadAngleController *other_block;
    struct TargetInfo *other_target_info;
    if (target_info->target != 0) {
        f32 angle = fast_atan2(moby->position.x - target_info->position.x, moby->position.y - target_info->position.y);
        block->angle = angle;
        bearing = angle_to_positive(angle);
        if (wall_margin > 0.0f) {
            distance = 24.8f - vec_distance_xy(&controller->angle, target_info);
            if (distance < wall_margin) {
                f32 d, ang;
                struct ArenaGroupSpreadAngleController *p = target_info->target;
                ang = fast_atan2(controller->angle - p->angle, controller->unk_14 - p->unk_14);
                distance = distance / wall_margin * BY_VERSION(1.5707964f, 1.5707964f, 1.57079625f) + DEG_TO_RAD(90.0f);
                d = angle_sub(block->angle, angle_add(ang, distance));
                if (d < 0.0f) right = angle_to_positive(-d);
                else right = 0.0f;
                d = angle_sub(block->angle, angle_sub(ang, distance));
                if (d > 0.0f) left = angle_to_positive(d);
                else left = 0.0f;
            }
        }
        if (moby->group != 0xFF) {
            for (q = annihilation_group_members[moby->group];
                 moby->group != 0xFF && moby->group <= annihilation_last_group_id_00333DB8 && q != 0 &&
                 ((s16)q[-1] >= 0 || q == annihilation_group_members[moby->group]); q++) {
                other = annihilation_moby_base_00333DB8 + ((*q & 0x7FFF) << 8);
                if (other == 0) break;
                if (other == moby || other->oclass != moby->oclass) continue;
                other_block = enemy_group_block(other);
                other_target_info = moby_target_info(other);
                if (block->unk_1C == other_block->unk_1C && target_info->target == other_target_info->target) {
                    f32 d = bearing - angle_to_positive(other_block->angle);
                    x = angle_to_positive(d);
                    y = angle_to_positive(-d);
                    if (x < left) left = x;
                    if (y < right) right = y;
                }
            }
        }
        if (left > 10.0f) {
            if (out_left) *out_left = 6.2831855f;
            if (out_right) *out_right = 6.2831855f;
            block->angle2 = block->angle;
        } else {
            if (out_left) *out_left = left;
            if (out_right) *out_right = right;
            if (angle_to_positive(bearing - angle_to_positive(annihilation_camera[6])) < left) block->angle2 = annihilation_camera[6];
            else block->angle2 = angle_add(block->angle, (right - left) * 0.5f);
        }
    }
}
/* localdecomp:end func_L07_00333DB8 */
