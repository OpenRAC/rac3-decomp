#include "common.h"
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
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec3_dot();
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_005591C8 */
#include "vu0.h"

typedef struct { u8 p0[0xF8]; f32 fF8; } RangerHomeHeroMoby;
typedef struct { u8 p0[0x2524]; RangerHomeHeroMoby *h; } RangerHomeHero;
typedef struct { u8 p0[0x8]; RangerHomeHero *g; } RangerHomeSquadVars;
typedef struct { u8 p0[0x330]; vu0_v4 v330; u8 p340[0x10]; vu0_v4 v350; } RangerHomeBotVars;
typedef struct { u8 p0[0x68]; void *vars; } RangerHomeMoby;

extern f32 squad_ranger_home_distance;
__asm__(".extern D_L39_0024B374, 4");
extern f32 *squad_distance_table;
__asm__(".extern D_L39_0024B2F4, 4");
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);

/* Sets a 0x109F bot's home point (+0x350): its anchor point (+0x330) moved backwards along the
   hero's facing by the first entry of the current squad distance table. */
void squad_place_ranger_home(RangerHomeMoby *bot, RangerHomeMoby *controller)
{
    RangerHomeSquadVars *squad = controller->vars;
    RangerHomeBotVars *bot_vars = bot->vars;
    vu0_v4 offset;

    offset.x = fast_cos(squad->g->h->fF8) * squad_ranger_home_distance;
    offset.y = fast_sin(squad->g->h->fF8) * squad_ranger_home_distance;
    offset.z = 0.0f;
    offset.x = -offset.x;
    offset.y = -offset.y;
    vec_set_length(&offset, &offset, *squad_distance_table);
    vec_add_ba(&bot_vars->v350, &offset, &bot_vars->v330);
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
    S_00559268_A *a2D0;
    u8 pad2D4[0x2FC - 0x2D4];
    s16 kind;
} S_00559268_T;

typedef struct S_00559268_E {
    u8 pad0[0x140];
    u8 v140[0x2524 - 0x140];
    S_00559268_A *a2524;
    S_00559268_T *t2528;
} S_00559268_E;

typedef struct S_00559268_S {
    u8 pad0[0x8];
    S_00559268_E *e;
    u8 padC[0x70 - 0xC];
    s32 mode;
    u8 pad74[0x80 - 0x74];
    u8 v80[0x144 - 0x80];
    void *f144;
} S_00559268_S;

typedef struct S_00559268_O {
    u8 pad0[0x340];
    vu0_v4 v340;
    u8 pad350[0x3A0 - 0x350];
    vu0_v4 v3A0;
} S_00559268_O;

typedef struct S_00559268_M {
    u8 pad0[0x68];
    void *p68;
} S_00559268_M;

extern f32 *squad_distance_table;
__asm__(".extern D_L39_0024B2F4, 4");
extern u8 squad_distance_table_aligned[];
extern u8 squad_distance_table_opposed[];
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);

/* Sets a 0x109D bot's aim point (+0x3A0) behind the hero, or behind his vehicle when it is of
   kind 2, using the current squad distance table, and picks that table by whether the facing
   agrees with hero +0x140. While the squad is anchored and the bot is within 15 of the anchor,
   it does nothing unless the hero is in such a vehicle. */
void squad_place_leader_aim(S_00559268_M *bot, S_00559268_M *controller)
{
    S_00559268_S *squad = controller->p68;
    S_00559268_O *bot_vars = bot->p68;
    S_00559268_T *vehicle;
    vu0_v4 offset;
    f32 anchor_distance;

    anchor_distance = vec_distance_xy(squad->v80, &bot_vars->v3A0);
    if (squad->mode == 1 && anchor_distance < 15.0f) {
        S_00559268_T *anchored_vehicle = squad->e->t2528;
        if (anchored_vehicle == 0 || anchored_vehicle->kind != 2) {
            return;
        }
    }
    vehicle = squad->e->t2528;
    if (vehicle == 0 || vehicle->kind != 2) {
        offset.x = fast_cos(squad->e->a2524->angle) * *squad_distance_table;
        offset.y = fast_sin(squad->e->a2524->angle) * *squad_distance_table;
        offset.z = 0.0f;
    } else {
        offset.x = fast_cos(vehicle->a2D0->angle) * *squad_distance_table;
        offset.y = fast_sin(squad->e->t2528->a2D0->angle) * *squad_distance_table;
        offset.z = 0.0f;
    }
    if (vec3_dot(&offset, squad->e->v140) >= 0.0f) {
        squad->f144 = squad_distance_table_aligned;
    } else {
        squad->f144 = squad_distance_table_opposed;
    }
    offset.x = -offset.x;
    offset.y = -offset.y;
    vec_set_length(&offset, &offset, *squad_distance_table);
    vec_add_ab(&bot_vars->v3A0, &offset, &bot_vars->v340);
}
/* localdecomp:end func_L39_00559268 */

/* localdecomp:start func_L39_005593F8 */
typedef struct { u8 p0[0x10]; f32 f10; f32 f14; } FollowHeroMoby;
typedef struct { u8 p0[0x2524]; FollowHeroMoby *t; } FollowHero;
typedef struct { u8 p0[8]; FollowHero *g; u8 p1[0x68]; f32 f74; u8 p2[8]; f32 f80; f32 f84; } FollowSquadVars;
typedef struct { u8 p0[0x68]; FollowSquadVars *v; } FollowControllerMoby;
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void squad_order_rangers(FollowControllerMoby *);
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
void squad_follow_moving_hero(FollowControllerMoby *controller) {
    FollowSquadVars *squad = controller->v;
    f32 move_angle;
    f32 turn_amount;

    move_angle = fast_atan2(squad->g->t->f10 - squad->f80, squad->g->t->f14 - squad->f84);
    turn_amount = angle_between(move_angle, squad->f74) * 180.0f / 3.14159274f;
    squad_order_rangers(controller);
    squad_reorder_when_ready(controller);
    if (turn_amount > 1.0471976f) {
        squad_formation_radius = squad_formation_base_radius * squad_formation_turn_scale;
    } else {
        squad_formation_radius = squad_formation_base_radius;
    }
    *(u128_t *)&squad->f80 = *(u128_t *)((u8 *)squad->g->t + 0x10);
}
/* localdecomp:end func_L39_005593F8 */

/* localdecomp:start func_L39_005594C8 */
#include "vu0.h"
typedef struct { u8 p0[0xAA]; s16 id; } RangerOrderMoby;
typedef struct { s32 n; u8 p0[0xC]; RangerOrderMoby *list[26]; s32 w78; u8 p1[0x14]; vu0_v4 q90; vu0_v4 qA0; } RangerOrderVars;
typedef struct { u8 p0[0x68]; RangerOrderVars *v; } RangerOrderControllerMoby;
extern void vec_set_length(void *, void *, f32);
extern void mobys_sort_along_direction(void *, void *, void *, s32);
/* For a squad of two or more bots that are all class 0x109F, orders the member list by how far
   each lies along the line between the first two goal points. */
void squad_order_rangers(FollowControllerMoby *controller_arg) {
    RangerOrderControllerMoby *controller = (RangerOrderControllerMoby *)controller_arg;
    RangerOrderVars *squad = controller->v;
    s32 count = squad->n;
    s32 i;
    vu0_v4 direction;
    vu0_v4 tmp;

    if (count < 2) return;
    for (i = 0; i < count; i++) {
        if (squad->list[i]->id != 0x109F) return;
    }
    if (squad->w78 == 0) return;
    vec_sub_ab(&tmp, &squad->q90, &squad->qA0);
    direction = tmp;
    direction.z = 0.0f;
    vec_set_length(&direction, &direction, 1.0f);
    mobys_sort_along_direction(&direction, &squad->qA0, squad->list, 2);
}
/* localdecomp:end func_L39_005594C8 */

/* localdecomp:start func_L39_00559588 */
#include "vu0.h"
typedef struct { s32 w0; u8 p0[0x74]; s32 w78; u8 p1[0xC4]; s32 w140; } ReorderSquadVars;
typedef struct { u8 p0[0x68]; ReorderSquadVars *v; } ReorderControllerMoby;
typedef struct { u8 p0[0x264]; s32 w264; } PromoteMemberVars;
typedef struct { u8 p0[0x68]; PromoteMemberVars *sub; u8 p1[0x3E]; s16 id; } PromoteMemberMoby;
typedef struct { s32 n; u8 p0[0xC]; PromoteMemberMoby *list[28]; vu0_v4 pts[1]; } PromoteSquadVars;
extern void vec_set_length(void *, void *, f32);
extern void mobys_sort_along_direction(void *, void *, void *, s32);
extern void squad_collect_members(void *, s32);
/* For a squad made only of 0x109D bots, orders the members after the first along the line from
   the last goal point to the first one, then makes the first member the squad leader (pvars
   +0x264 = 1337) if it is not already. */
void squad_order_and_promote_leader(ReorderControllerMoby *controller) {
    PromoteSquadVars *squad = (PromoteSquadVars *)controller->v;
    s32 count = squad->n;
    s32 i;
    vu0_v4 direction;
    vu0_v4 tmp;
    PromoteMemberVars *member_vars;

    for (i = 0; i < count; i++) {
        if (squad->list[i]->id != 0x109D) return;
    }
    vec_sub_ab(&tmp, &squad->pts[1], &squad->pts[squad->n]);
    direction = tmp;
    vec_set_length(&direction, &direction, 1.0f);
    mobys_sort_along_direction(&direction, &squad->pts[squad->n], &squad->list[1], squad->n - 1);
    member_vars = squad->list[0]->sub;
    if (member_vars->w264 == 1337) return;
    for (i = 0; i < squad->n; i++) {
        member_vars = squad->list[1]->sub;
        if (member_vars->w264 == 1337) {
            member_vars->w264 = 0;
            break;
        }
    }
    member_vars = squad->list[0]->sub;
    member_vars->w264 = 1337;
    squad_collect_members(squad->list[0], 1);
}
/* localdecomp:end func_L39_00559588 */
