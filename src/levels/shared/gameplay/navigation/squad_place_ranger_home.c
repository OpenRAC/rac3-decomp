#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* declared by functions of L39_00557E48.c, which this file was cut from */
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec3_dot();

/* localdecomp:start func_L39_005591C8 */
#include "vu0.h"

typedef struct {
    /* 0x0000 */ u8 unk_00[0x2524];
    /* 0x2524 */ struct Moby *h;
} RangerHomeHero;
typedef struct {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ RangerHomeHero *g;
} RangerHomeSquadVars;
typedef struct {
    /* 0x000 */ u8 unk_00[0x330];
    /* 0x330 */ vu0_v4 unk_330;
    /* 0x340 */ u8 unk_340[0x10];
    /* 0x350 */ vu0_v4 unk_350;
} RangerHomeBotVars;

extern f32 squad_ranger_home_distance;
__asm__(".extern D_L39_0024B374, 4");
extern f32 *squad_distance_table;
__asm__(".extern D_L39_0024B2F4, 4");
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);

/*
 * Sets a 0x109F bot's home point: its anchor point moved backwards along the hero's facing by the
 * first entry of the current squad distance table.
 */
void squad_place_ranger_home(struct Moby *bot, struct Moby *controller)
{
    RangerHomeSquadVars *squad = controller->pvar;
    RangerHomeBotVars *bot_vars = bot->pvar;
    vu0_v4 offset;

    offset.x = fast_cos(squad->g->h->rotation.z) * squad_ranger_home_distance;
    offset.y = fast_sin(squad->g->h->rotation.z) * squad_ranger_home_distance;
    offset.z = 0.0f;
    offset.x = -offset.x;
    offset.y = -offset.y;
    vec_set_length(&offset, &offset, *squad_distance_table);
    vec_add_ba(&bot_vars->unk_350, &offset, &bot_vars->unk_330);
}
/* localdecomp:end func_L39_005591C8 */

/* localdecomp:start func_L39_00559268 */
#include "vu0.h"

typedef struct S_00559268_A {
    u8 pad0[0xF8];
    f32 angle;
} S_00559268_A;

typedef struct S_00559268_T {
    u8 pad0[0x2D0];
    S_00559268_A *unk_2D0;
    u8 pad2D4[0x2FC - 0x2D4];
    s16 kind;
} S_00559268_T;

typedef struct S_00559268_E {
    u8 pad0[0x140];
    u8 unk_140[0x2524 - 0x140];
    S_00559268_A *unk_2524;
    S_00559268_T *unk_2528;
} S_00559268_E;

typedef struct S_00559268_S {
    u8 pad0[0x8];
    S_00559268_E *e;
    u8 padC[0x70 - 0xC];
    s32 mode;
    u8 pad74[0x80 - 0x74];
    u8 unk_80[0x144 - 0x80];
    void *unk_144;
} S_00559268_S;

typedef struct S_00559268_O {
    u8 pad0[0x340];
    vu0_v4 unk_340;
    u8 pad350[0x3A0 - 0x350];
    vu0_v4 unk_3A0;
} S_00559268_O;

typedef struct S_00559268_M {
    u8 pad0[0x68];
    void *unk_68;
} S_00559268_M;

__asm__(".extern D_L39_0024B2F4, 4");
extern u8 squad_distance_table_aligned[];
extern u8 squad_distance_table_opposed[];
extern f32 vec_distance_xy(void *, void *);

/*
 * Sets a 0x109D bot's aim point behind the hero, or behind his vehicle when it is of kind 2, using
 * the current squad distance table, and picks that table by whether the facing agrees with hero
 * +0x140. While the squad is anchored and the bot is within 15 of the anchor, it does nothing
 * unless the hero is in such a vehicle.
 */
void squad_place_leader_aim(S_00559268_M *bot, S_00559268_M *controller)
{
    S_00559268_S *squad = controller->unk_68;
    S_00559268_O *bot_vars = bot->unk_68;
    S_00559268_T *vehicle;
    vu0_v4 offset;
    f32 anchor_distance;

    anchor_distance = vec_distance_xy(squad->unk_80, &bot_vars->unk_3A0);
    if (squad->mode == 1 && anchor_distance < 15.0f) {
        S_00559268_T *anchored_vehicle = squad->e->unk_2528;
        if (anchored_vehicle == 0 || anchored_vehicle->kind != 2) {
            return;
        }
    }
    vehicle = squad->e->unk_2528;
    if (vehicle == 0 || vehicle->kind != 2) {
        offset.x = fast_cos(squad->e->unk_2524->angle) * *squad_distance_table;
        offset.y = fast_sin(squad->e->unk_2524->angle) * *squad_distance_table;
        offset.z = 0.0f;
    } else {
        offset.x = fast_cos(vehicle->unk_2D0->angle) * *squad_distance_table;
        offset.y = fast_sin(squad->e->unk_2528->unk_2D0->angle) * *squad_distance_table;
        offset.z = 0.0f;
    }
    if (vec3_dot(&offset, squad->e->unk_140) >= 0.0f) {
        squad->unk_144 = squad_distance_table_aligned;
    } else {
        squad->unk_144 = squad_distance_table_opposed;
    }
    offset.x = -offset.x;
    offset.y = -offset.y;
    vec_set_length(&offset, &offset, *squad_distance_table);
    vec_add_ab(&bot_vars->unk_3A0, &offset, &bot_vars->unk_340);
}
/* localdecomp:end func_L39_00559268 */

/* localdecomp:start func_L39_005593F8 */
typedef struct {
    /* 0x0000 */ u8 unk_00[0x2524];
    /* 0x2524 */ struct Moby *t;
} FollowHero;
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ FollowHero *g;
    /* 0x0C */ u8 p1[0x68];
    /* 0x74 */ f32 angle_b;
    /* 0x78 */ u8 p2[8];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
} FollowSquadVars;
extern void squad_order_rangers(struct Moby *);
/* defined later in this file with its own (anonymous) struct pointer type: declared without a prototype */
extern void squad_reorder_when_ready();
__asm__(".extern D_L39_0024B2F8, 4");
__asm__(".extern D_L39_0024B36C, 4");
__asm__(".extern D_L39_0024B370, 4");
extern f32 squad_formation_radius;
extern f32 squad_formation_turn_scale;
extern f32 squad_formation_base_radius;

/* Called while the hero is moving: runs the two squad ordering steps, chooses the formation
   radius (scaled down when the angle between the hero's movement and the squad heading exceeds
   the threshold) and records the hero moby's position. */
void squad_follow_moving_hero(struct Moby *controller) {
    FollowSquadVars *squad = controller->pvar;
    f32 move_angle;
    f32 turn_amount;

    move_angle = fast_atan2(squad->g->t->position.x - squad->unk_80, squad->g->t->position.y - squad->unk_84);
    turn_amount = angle_between(move_angle, squad->angle_b) * 180.0f / 3.14159274f;
    squad_order_rangers(controller);
    squad_reorder_when_ready(controller);
    if (turn_amount > DEG_TO_RAD(60.0f)) {
        squad_formation_radius = squad_formation_base_radius * squad_formation_turn_scale;
    } else {
        squad_formation_radius = squad_formation_base_radius;
    }
    *(vu0_q *)&squad->unk_80 = *(vu0_q *)&squad->g->t->position;
}
/* localdecomp:end func_L39_005593F8 */

/* localdecomp:start func_L39_005594C8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 p0[0xC];
    /* 0x10 */ struct Moby *list[26];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 p1[0x14];
    /* 0x90 */ vu0_v4 unk_90;
    /* 0xA0 */ vu0_v4 origin;
} RangerOrderVars;
extern void mobys_sort_along_direction(void *, void *, void *, s32);
/* For a squad of two or more bots that are all class 0x109F, orders the member list by how far
   each lies along the line between the first two goal points. */
void squad_order_rangers(struct Moby *controller_arg) {
    struct Moby *controller = controller_arg;
    RangerOrderVars *squad = controller->pvar;
    s32 count = squad->count;
    s32 i;
    vu0_v4 direction;
    vu0_v4 tmp;

    if (count < 2) return;
    for (i = 0; i < count; i++) {
        if (squad->list[i]->oclass != 0x109F) return;
    }
    if (squad->unk_78 == 0) return;
    vec_sub_ab(&tmp, &squad->unk_90, &squad->origin);
    direction = tmp;
    direction.z = 0.0f;
    vec_set_length(&direction, &direction, 1.0f);
    mobys_sort_along_direction(&direction, &squad->origin, squad->list, 2);
}
/* localdecomp:end func_L39_005594C8 */

/* localdecomp:start func_L39_00559588 */
#include "vu0.h"
typedef struct {
    /* 0x000 */ u8 unk_00[0x264];
    /* 0x264 */ s32 unk_264;
} PromoteMemberVars;
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 p0[0xC];
    /* 0x10 */ struct Moby *list[28];
    /* 0x80 */ vu0_v4 pts[1];
} PromoteSquadVars;
extern void squad_collect_members(void *, s32);
/* For a squad made only of 0x109D bots, orders the members after the first along the line from
   the last goal point to the first one, then makes the first member the squad leader (pvars
   +0x264 = 1337) if it is not already. */
void squad_order_and_promote_leader(struct Moby *controller) {
    PromoteSquadVars *squad = controller->pvar;
    s32 count = squad->count;
    s32 i;
    vu0_v4 direction;
    vu0_v4 tmp;
    PromoteMemberVars *member_vars;

    for (i = 0; i < count; i++) {
        if (squad->list[i]->oclass != 0x109D) return;
    }
    vec_sub_ab(&tmp, &squad->pts[1], &squad->pts[squad->count]);
    direction = tmp;
    vec_set_length(&direction, &direction, 1.0f);
    mobys_sort_along_direction(&direction, &squad->pts[squad->count], &squad->list[1], squad->count - 1);
    member_vars = squad->list[0]->pvar;
    if (member_vars->unk_264 == 1337) return;
    for (i = 0; i < squad->count; i++) {
        member_vars = squad->list[1]->pvar;
        if (member_vars->unk_264 == 1337) {
            member_vars->unk_264 = 0;
            break;
        }
    }
    member_vars = squad->list[0]->pvar;
    member_vars->unk_264 = 1337;
    squad_collect_members(squad->list[0], 1);
}
/* localdecomp:end func_L39_00559588 */
