#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/enemy.h"

/* localdecomp:start func_L07_0035CA80 */
extern s32 agent_of_doom_deployed_list;

/* Removes the moby from the 8-slot list of deployed robots. */
void agent_of_doom_unregister(s32 moby_addr) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if ((&agent_of_doom_deployed_list)[i] == moby_addr) {
            (&agent_of_doom_deployed_list)[i] = 0;
            return;
        }
    }
}
/* localdecomp:end func_L07_0035CA80 */

/* localdecomp:start func_L07_0035CAB8 */

extern struct AnnihilationItemTable annihilation_item_table[];
extern u8 item_weapon_rows[];
extern s32 agent_of_doom_deployed_count;
extern void agent_of_doom_unregister(s32);
extern void gravity_up(u8 *, u8 *);
extern u8 *dread_blast_spawn(u8 *, u8 *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(struct Moby *);

/* Destroys the robot: it leaves a blast (the upgraded version) or an explosion, is removed from
   the deployed list and count, and its moby is deleted. */
void agent_of_doom_explode(struct Moby *moby) {
    u8 up[16];
    u8 upgraded;

    upgraded = annihilation_item_table[item_weapon_rows[87]].upgraded;
    if (upgraded != 0) {
        gravity_up(&moby->position, up);
        dread_blast_spawn(&moby->position, up);
    } else {
        explosion_spawn(&moby->position, 0, 0x14, 0x14, 0x14, 0x14, 0, 2, 0.4f, 0.0f, 5.0f, 2.0f,
                          1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    }
    agent_of_doom_unregister(moby);
    agent_of_doom_deployed_count--;
    moby_remove(moby);
}
/* localdecomp:end func_L07_0035CAB8 */

/* localdecomp:start func_L07_0035CC10 */
#include "vu0.h"
/* PROVISIONAL, VU0 j-constraint form: the two hitdelta sequences interleave an addiu with the VU0 ops. */
typedef struct {
    /* 0x000 */ u8 unk_00[0x38];
    /* 0x038 */ f32 height;
    /* 0x03C */ u8 p3c[0x180-0x3c];
    /* 0x180 */ vu0_v4 chosen;
    /* 0x190 */ vu0_v4 target;
    /* 0x1A0 */ vu0_v4 spare;
    /* 0x1B0 */ vu0_v4 best;
    /* 0x1C0 */ u8 p1c0[4];
    /* 0x1C4 */ f32 distance;
    /* 0x1C8 */ u8 p1c8[8];
    /* 0x1D0 */ s32 handle;
} ControllerWaypointActorData;
extern struct CollLineResult coll_line_result;
extern struct Hero hero;
extern vu0_v4 annihilation_collision_hit_position;
/* Looks for a way past an obstacle: if the line to the target is blocked, sweeps to both sides
   in 10 degree steps for a clear point at least the given distance away and stores it as the
   chosen waypoint; meanwhile it remembers the hit point farthest from the robot. */
void agent_of_doom_find_way(struct Moby *moby, f32 min_length) {
    extern struct DamageRecord *moby_damage_record(s32);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 vec_length_xy(void *);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 vec_distance_xy(void *, void *);
    ControllerWaypointActorData *vars = moby->pvar;
    vu0_v4 eye, goal, probe, to_goal, to_hit;
    struct DamageRecord *record;
    f32 angle, heading, length, rad, distance, previous;
    vars->chosen = vars->target;
    eye = moby->position;
    goal = vars->target;
    eye.z += vars->height;
    goal.z += vars->height;
    record = moby_damage_record(vars->handle);
    if (vars->handle == (s32)hero.body_moby) {
        goal = hero.body_center;
    } else if (record) {
        goal.z += record->aim_height;
    }
    if (!coll_line(&eye, &goal, 0x10, moby, 0)) return;
    if (coll_line_result.moby && (s32)coll_line_result.moby == vars->handle) return;
    for (angle = 10.0f; angle <= 100.0f; angle += 10.0f) {
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(to_goal) : "m"(goal), "m"(eye) : "vf1", "vf2");
        heading = fast_atan2(to_goal.x, to_goal.y);
        length = vec_length_xy(&to_goal);
        if (length < min_length) length = min_length;
        rad = (angle * DEG_TO_RAD(1.0f));
        probe.x = fast_cos(angle_add(rad, heading)) * length;
        probe.y = fast_sin(angle_add(rad, heading)) * length;
        probe.z = 0.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(probe) : "m"(eye), "m"(probe) : "vf1", "vf2");
        if (probe.x < 0.0f) probe.x = 0.5f;
        if (probe.y < 0.0f) probe.y = 0.5f;
        if (probe.z < 0.0f) probe.z = 0.5f;
        if (!coll_line(&eye, &probe, 0x10, moby, 0)) {
            vars->chosen = probe;
            return;
        }
        if (coll_line_result.moby && (s32)coll_line_result.moby == vars->handle)
            vars->chosen = probe;
        {
            vu0_q hq1, hq2, hqr;
            __asm__("lqc2 %0, %1" : "=j"(hq1) : "m"(moby->position));
            __asm__("lqc2 %0, %1" : "=j"(hq2) : "m"(annihilation_collision_hit_position));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(hqr) : "j"(hq1), "j"(hq2));
            __asm__("sqc2 %1, %0" : "=m"(to_hit) : "j"(hqr));
        }
        distance = vec_length_xy(&to_hit);
        if (vars->distance < distance && angle < 60.0f) {
            previous = vec_distance_xy(&annihilation_collision_hit_position, &vars->target);
            if (previous < vec_distance_xy(&vars->best, &vars->target)) {
                vars->distance = distance;
                vars->best = annihilation_collision_hit_position;
            }
        }
        rad = -(angle * DEG_TO_RAD(1.0f));
        probe.x = fast_cos(angle_add(rad, heading)) * length;
        probe.y = fast_sin(angle_add(rad, heading)) * length;
        probe.z = 0.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(probe) : "m"(eye), "m"(probe) : "vf1", "vf2");
        if (probe.x < 0.0f) probe.x = 0.5f;
        if (probe.y < 0.0f) probe.y = 0.5f;
        if (probe.z < 0.0f) probe.z = 0.5f;
        if (!coll_line(&eye, &probe, 0x10, moby, 0)) {
            vars->chosen = probe;
            return;
        }
        if (coll_line_result.moby && (s32)coll_line_result.moby == vars->handle)
            vars->chosen = probe;
        {
            vu0_q hq1, hq2, hqr;
            __asm__("lqc2 %0, %1" : "=j"(hq1) : "m"(moby->position));
            __asm__("lqc2 %0, %1" : "=j"(hq2) : "m"(annihilation_collision_hit_position));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(hqr) : "j"(hq1), "j"(hq2));
            __asm__("sqc2 %1, %0" : "=m"(to_hit) : "j"(hqr));
        }
        distance = vec_length_xy(&to_hit);
        if (vars->distance < distance && angle < 60.0f) {
            vars->distance = distance;
            vars->best = annihilation_collision_hit_position;
        }
    }
}
/* localdecomp:end func_L07_0035CC10 */

/* localdecomp:start func_L07_0035D080 */
extern s32 annihilation_line_hit_moby[4];
extern s32 coll_line(void *, void *, s32, void *, void *);

/* If nothing but possibly the target is in the way of the goal, makes the goal itself the
   waypoint. */
void agent_of_doom_go_straight(struct Moby *moby) {
    struct AgentOfDoomGoStraightVars *vars = moby->pvar;
    f32 eye[4];
    f32 goal[4];

    *(vu0_q *)eye = *(vu0_q *)&moby->position;
    eye[2] = eye[2] + 0.1f;
    *(vu0_q *)goal = *(vu0_q *)&vars->unk_190;
    eye[2] = eye[2] + vars->unk_38;
    goal[2] = goal[2] + vars->unk_38;
    if (coll_line(eye, goal, 0x10, moby, 0) != 0) {
        if (annihilation_line_hit_moby[0] == 0) {
            return;
        }
        if (annihilation_line_hit_moby[0] != vars->unk_1D0) {
            return;
        }
    }
    vars->unk_180 = vars->unk_190;
    vars->unk_1A0 = vars->unk_190;
}
/* localdecomp:end func_L07_0035D080 */
