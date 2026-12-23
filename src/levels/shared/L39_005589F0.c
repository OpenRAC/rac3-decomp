#include "common.h"

typedef struct Obj_00559980 {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} Obj_00559980;

/* declared by functions of L39_00557E48.c, which this file was cut from */
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038DAB8(f32, f32);

/* localdecomp:start func_L39_005589F0 */
typedef struct { u8 pad[612]; s32 w612; } Sub_00557F78;
typedef struct { u8 pad0[104]; Sub_00557F78 *sub; u8 pad1[62]; s16 h170; } Obj_00557F78;
typedef struct { s32 n; s32 pad[3]; Obj_00557F78 *list[1]; } Tbl_00557F78;
typedef struct { u8 pad[104]; Tbl_00557F78 *tbl; } Moby_00557F78;
/* Looks up the squad leader among the members listed in the controller's pvars: returns the
   first member of the given class whose pvar word +0x264 is 1337 (the leader mark), else 0. Only
   class 0x109D can match. */
Obj_00557F78 *func_L39_005589F0(Moby_00557F78 *controller, s32 class_id) {
    Tbl_00557F78 *squad = controller->tbl;
    s32 i;
    for (i = 0; i < squad->n; i++) {
        Obj_00557F78 *member = squad->list[i];
        if (member->h170 == class_id && class_id == 4253 && member->sub->w612 == 1337) return member;
    }
    return 0;
}
/* localdecomp:end func_L39_005589F0 */

/* localdecomp:start func_L39_00558A58 */
typedef struct { u8 p0[0xC]; f32 r; f32 x; f32 y; u8 p1[8]; u8 b20; u8 p2[0x89]; s16 id; } E_00558A58;
typedef struct { s32 n; u8 p0[0xC]; E_00558A58 *list[1]; } L_00558A58;
typedef struct { u8 p0[0x10]; f32 x; f32 y; } P_00558A58;
typedef struct { u8 p0[0x2524]; P_00558A58 *t; } T_00558A58;
extern f32 D_L39_0024B2A0;
__asm__(".extern D_L39_0024B2A0, 4");
extern f32 func_0038DB00(f32, f32);
extern f32 func_L39_00558508(void *, void *, s32, f32, f32);
extern s32 func_L39_005585B0(void *, void *, f32, f32);
extern f32 func_L39_005587D0(void *, void *, f32);
/* Obstacle avoidance for a squad bot: returns a turn to add to its heading, or 0. It first
   steers around the hero when the bot is close to him and he is roughly ahead, then around the
   first listed obstacle in the way; removed mobys are dropped from the list. */
f32 func_L39_00558A58(E_00558A58 *bot, L_00558A58 *obstacles, T_00558A58 *hero, f32 heading) {
    s32 i;
    f32 away_angle;
    f32 angle_diff;
    f32 left;
    f32 right;
    f32 turn;
    f32 left_diff;
    f32 right_diff;

    if (hero != 0) {
        away_angle = func_0038D160(hero->t->x - bot->x, hero->t->y - bot->y);
        angle_diff = func_0038DBA0(away_angle, heading);
        if (func_0038CF00(&bot->x, &hero->t->x) < D_L39_0024B2A0 && angle_diff < 1.5707964f) {
            left = func_0038DAB8(away_angle, 1.5707964f);
            right = func_0038DB00(away_angle, 1.5707964f);
            left_diff = func_0038DBA0(heading, left);
            right_diff = func_0038DBA0(heading, right);
            away_angle = right;
            if (left_diff < right_diff) away_angle = left;
            return func_0038DB00(away_angle, heading);
        }
    }
    for (i = 0; i < obstacles->n; i++) {
        if (obstacles->list[i] == 0) continue;
        if (obstacles->list[i]->b20 >= 0xFE) {
            obstacles->list[i] = 0;
            continue;
        }
        func_0038D160(obstacles->list[i]->x - bot->x, obstacles->list[i]->y - bot->y);
        if (obstacles->list[i]->id == 0x107C) {
            turn = func_L39_005587D0(bot, obstacles->list[i], heading);
            if (turn != 0.0f) return turn;
        }
        if (func_L39_005585B0(&bot->x, &obstacles->list[i]->x, obstacles->list[i]->r * 0.0009765625f, heading)) {
            return func_L39_00558508(&bot->x, &obstacles->list[i]->x, 0, obstacles->list[i]->r * 0.0009765625f, heading);
        }
    }
    return 0.0f;
}
/* localdecomp:end func_L39_00558A58 */

/* localdecomp:start func_L39_00558CA0 */
typedef struct { s32 n; u8 p0[0xC]; void *list[8]; } Out_00558CA0;
extern f32 D_L39_0024B308;
__asm__(".extern D_L39_0024B308, 4");
extern void *D_L39_002637C0[];
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
/* Rebuilds a squad bot's obstacle list: up to 8 of the mobys found within a ball around it that
   pass the obstacle filter for this squad. */
void func_L39_00558CA0(u8 *bot, Out_00558CA0 *obstacles, void *controller) {
    s32 found;
    s32 i;
    found = func_003D4D00(bot + 0x10, 0, bot, 0, D_L39_0024B308);
    obstacles->n = 0;
    for (i = 0; i < found; i++) {
        if (func_L39_00558438(controller, (s32)bot, D_L39_002637C0[i])) {
            obstacles->list[obstacles->n] = D_L39_002637C0[i];
            if (++obstacles->n >= 8) break;
        }
    }
}
/* localdecomp:end func_L39_00558CA0 */

/* localdecomp:start func_L39_00558D80 */
extern f32 func_0038CE68();

/* Returns 1 when the dot product of the two vectors the caller passes is negative, else -1. The
   arguments go straight through to the dot product. */
s32 func_L39_00558D80(void) {
    if (func_0038CE68() < 0.0f) {
        return 1;
    }
    return -1;
}
/* localdecomp:end func_L39_00558D80 */
