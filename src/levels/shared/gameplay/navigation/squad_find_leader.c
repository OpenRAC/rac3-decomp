#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct SquadOffsetVars {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} SquadOffsetVars;

/* declared by functions of L39_00557E48.c, which this file was cut from */
extern f32 vec_distance(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_add(f32, f32);

/* localdecomp:start func_L39_005589F0 */
typedef struct { u8 pad[612]; s32 w612; } LeaderCandidateVars;
typedef struct { u8 pad0[104]; LeaderCandidateVars *sub; u8 pad1[62]; s16 h170; } LeaderCandidateMoby;
typedef struct { s32 n; s32 pad[3]; LeaderCandidateMoby *list[1]; } LeaderSearchVars;
typedef struct { u8 pad[104]; LeaderSearchVars *tbl; } LeaderSearchControllerMoby;
/* Looks up the squad leader among the members listed in the controller's pvars: returns the
   first member of the given class whose pvar word +0x264 is 1337 (the leader mark), else 0. Only
   class 0x109D can match. */
LeaderCandidateMoby *squad_find_leader(LeaderSearchControllerMoby *controller, s32 class_id) {
    LeaderSearchVars *squad = controller->tbl;
    s32 i;
    for (i = 0; i < squad->n; i++) {
        LeaderCandidateMoby *member = squad->list[i];
        if (member->h170 == class_id && class_id == 4253 && member->sub->w612 == 1337) return member;
    }
    return 0;
}
/* localdecomp:end func_L39_005589F0 */

/* localdecomp:start func_L39_00558A58 */
typedef struct { u8 p0[0xC]; f32 r; f32 x; f32 y; u8 p1[8]; u8 b20; u8 p2[0x89]; s16 id; } AvoidanceMoby;
typedef struct { s32 n; u8 p0[0xC]; AvoidanceMoby *list[1]; } AvoidanceObstacleList;
typedef struct { u8 p0[0x10]; f32 x; f32 y; } AvoidanceHeroMoby;
typedef struct { u8 p0[0x2524]; AvoidanceHeroMoby *t; } AvoidanceHero;
extern f32 squad_bot_hero_avoid_distance;
__asm__(".extern D_L39_0024B2A0, 4");
extern f32 angle_sub(f32, f32);
extern f32 heading_circle_turn_angle(void *, void *, s32, f32, f32);
extern s32 heading_hits_circle(void *, void *, f32, f32);
extern f32 moby_dodge_heading(void *, void *, f32);
/* Obstacle avoidance for a squad bot: returns a turn to add to its heading, or 0. It first
   steers around the hero when the bot is close to him and he is roughly ahead, then around the
   first listed obstacle in the way; removed mobys are dropped from the list. */
f32 squad_bot_avoidance_turn(AvoidanceMoby *bot, AvoidanceObstacleList *obstacles, AvoidanceHero *ratchet, f32 heading) {
    s32 i;
    f32 away_angle;
    f32 angle_diff;
    f32 left;
    f32 right;
    f32 turn;
    f32 left_diff;
    f32 right_diff;

    if (ratchet != 0) {
        away_angle = fast_atan2(ratchet->t->x - bot->x, ratchet->t->y - bot->y);
        angle_diff = angle_between(away_angle, heading);
        if (vec_distance(&bot->x, &ratchet->t->x) < squad_bot_hero_avoid_distance && angle_diff < 1.5707964f) {
            left = angle_add(away_angle, 1.5707964f);
            right = angle_sub(away_angle, 1.5707964f);
            left_diff = angle_between(heading, left);
            right_diff = angle_between(heading, right);
            away_angle = right;
            if (left_diff < right_diff) away_angle = left;
            return angle_sub(away_angle, heading);
        }
    }
    for (i = 0; i < obstacles->n; i++) {
        if (obstacles->list[i] == 0) continue;
        if (obstacles->list[i]->b20 >= 0xFE) {
            obstacles->list[i] = 0;
            continue;
        }
        fast_atan2(obstacles->list[i]->x - bot->x, obstacles->list[i]->y - bot->y);
        if (obstacles->list[i]->id == 0x107C) {
            turn = moby_dodge_heading(bot, obstacles->list[i], heading);
            if (turn != 0.0f) return turn;
        }
        if (heading_hits_circle(&bot->x, &obstacles->list[i]->x, obstacles->list[i]->r * 0.0009765625f, heading)) {
            return heading_circle_turn_angle(&bot->x, &obstacles->list[i]->x, 0, obstacles->list[i]->r * 0.0009765625f, heading);
        }
    }
    return 0.0f;
}
/* localdecomp:end func_L39_00558A58 */

/* localdecomp:start func_L39_00558CA0 */
typedef struct { s32 n; u8 p0[0xC]; void *list[8]; } GatheredObstacleList;
extern f32 squad_obstacle_search_radius;
__asm__(".extern D_L39_0024B308, 4");
extern void *coll_query_moby_list[];
extern s32 ball_damage(void *, s32, void *, s32, f32);
/* Rebuilds a squad bot's obstacle list: up to 8 of the mobys found within a ball around it that
   pass the obstacle filter for this squad. */
void squad_bot_gather_obstacles(u8 *bot, GatheredObstacleList *obstacles, void *controller) {
    s32 found;
    s32 i;
    found = ball_damage(bot + 0x10, 0, bot, 0, squad_obstacle_search_radius);
    obstacles->n = 0;
    for (i = 0; i < found; i++) {
        if (squad_can_add_member(controller, (s32)bot, coll_query_moby_list[i])) {
            obstacles->list[obstacles->n] = coll_query_moby_list[i];
            if (++obstacles->n >= 8) break;
        }
    }
}
/* localdecomp:end func_L39_00558CA0 */

/* localdecomp:start func_L39_00558D80 */
extern f32 vec3_dot();

/* Returns 1 when the dot product of the two vectors the caller passes is negative, else -1. The
   arguments go straight through to the dot product. */
s32 vec_opposed_sign(void) {
    if (vec3_dot() < 0.0f) {
        return 1;
    }
    return -1;
}
/* localdecomp:end func_L39_00558D80 */
