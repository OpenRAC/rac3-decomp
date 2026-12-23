#include "common.h"

typedef struct Obj_00559980 {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} Obj_00559980;

/* declared by functions of L39_00557E48.c, which this file was cut from */
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CE68();
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_005591C8 */
#include "vu0.h"

typedef struct { u8 p0[0xF8]; f32 fF8; } H_005591C8;
typedef struct { u8 p0[0x2524]; H_005591C8 *h; } G_005591C8;
typedef struct { u8 p0[0x8]; G_005591C8 *g; } B_005591C8;
typedef struct { u8 p0[0x330]; vu0_v4 v330; u8 p340[0x10]; vu0_v4 v350; } A_005591C8;
typedef struct { u8 p0[0x68]; void *vars; } M_005591C8;

extern f32 D_L39_0024B374;
__asm__(".extern D_L39_0024B374, 4");
extern f32 *D_L39_0024B2F4;
__asm__(".extern D_L39_0024B2F4, 4");
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);

/* Sets a 0x109F bot's home point (+0x350): its anchor point (+0x330) moved backwards along the
   hero's facing by the first entry of the current squad distance table. */
void func_L39_005591C8(M_005591C8 *bot, M_005591C8 *controller)
{
    B_005591C8 *squad = controller->vars;
    A_005591C8 *bot_vars = bot->vars;
    vu0_v4 offset;

    offset.x = func_0038D098(squad->g->h->fF8) * D_L39_0024B374;
    offset.y = func_0038D0B0(squad->g->h->fF8) * D_L39_0024B374;
    offset.z = 0.0f;
    offset.x = -offset.x;
    offset.y = -offset.y;
    func_0038CF68(&offset, &offset, *D_L39_0024B2F4);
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

extern f32 *D_L39_0024B2F4;
__asm__(".extern D_L39_0024B2F4, 4");
extern u8 D_L39_0024B2C8[];
extern u8 D_L39_0024B2E0[];
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);

/* Sets a 0x109D bot's aim point (+0x3A0) behind the hero, or behind his vehicle when it is of
   kind 2, using the current squad distance table, and picks that table by whether the facing
   agrees with hero +0x140. While the squad is anchored and the bot is within 15 of the anchor,
   it does nothing unless the hero is in such a vehicle. */
void func_L39_00559268(S_00559268_M *bot, S_00559268_M *controller)
{
    S_00559268_S *squad = controller->p68;
    S_00559268_O *bot_vars = bot->p68;
    S_00559268_T *vehicle;
    vu0_v4 offset;
    f32 anchor_distance;

    anchor_distance = func_0038CF38(squad->v80, &bot_vars->v3A0);
    if (squad->mode == 1 && anchor_distance < 15.0f) {
        S_00559268_T *anchored_vehicle = squad->e->t2528;
        if (anchored_vehicle == 0 || anchored_vehicle->kind != 2) {
            return;
        }
    }
    vehicle = squad->e->t2528;
    if (vehicle == 0 || vehicle->kind != 2) {
        offset.x = func_0038D098(squad->e->a2524->angle) * *D_L39_0024B2F4;
        offset.y = func_0038D0B0(squad->e->a2524->angle) * *D_L39_0024B2F4;
        offset.z = 0.0f;
    } else {
        offset.x = func_0038D098(vehicle->a2D0->angle) * *D_L39_0024B2F4;
        offset.y = func_0038D0B0(squad->e->t2528->a2D0->angle) * *D_L39_0024B2F4;
        offset.z = 0.0f;
    }
    if (func_0038CE68(&offset, squad->e->v140) >= 0.0f) {
        squad->f144 = D_L39_0024B2C8;
    } else {
        squad->f144 = D_L39_0024B2E0;
    }
    offset.x = -offset.x;
    offset.y = -offset.y;
    func_0038CF68(&offset, &offset, *D_L39_0024B2F4);
    vec_add_ab(&bot_vars->v3A0, &offset, &bot_vars->v340);
}
/* localdecomp:end func_L39_00559268 */

/* localdecomp:start func_L39_005593F8 */
typedef struct { u8 p0[0x10]; f32 f10; f32 f14; } T_005593F8;
typedef struct { u8 p0[0x2524]; T_005593F8 *t; } G_005593F8;
typedef struct { u8 p0[8]; G_005593F8 *g; u8 p1[0x68]; f32 f74; u8 p2[8]; f32 f80; f32 f84; } V_005593F8;
typedef struct { u8 p0[0x68]; V_005593F8 *v; } M_005593F8;
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_L39_005594C8(M_005593F8 *);
/* defined later in this file with its own (anonymous) struct pointer type: declared without a prototype */
extern void func_L39_005596F0();
__asm__(".extern D_L39_0024B2F8, 4");
__asm__(".extern D_L39_0024B36C, 4");
__asm__(".extern D_L39_0024B370, 4");
extern f32 D_L39_0024B2F8;
extern f32 D_L39_0024B36C;
extern f32 D_L39_0024B370;

/* Called while the hero is moving: runs the two squad ordering steps, chooses the formation
   radius (scaled down when the angle between the hero's movement and the squad heading exceeds
   the threshold) and records the hero moby's position. */
void func_L39_005593F8(M_005593F8 *controller) {
    V_005593F8 *squad = controller->v;
    f32 move_angle;
    f32 turn_amount;

    move_angle = func_0038D160(squad->g->t->f10 - squad->f80, squad->g->t->f14 - squad->f84);
    turn_amount = func_0038DBA0(move_angle, squad->f74) * 180.0f / 3.14159274f;
    func_L39_005594C8(controller);
    func_L39_005596F0(controller);
    if (turn_amount > 1.0471976f) {
        D_L39_0024B2F8 = D_L39_0024B370 * D_L39_0024B36C;
    } else {
        D_L39_0024B2F8 = D_L39_0024B370;
    }
    *(u128_t *)&squad->f80 = *(u128_t *)((u8 *)squad->g->t + 0x10);
}
/* localdecomp:end func_L39_005593F8 */

/* localdecomp:start func_L39_005594C8 */
#include "vu0.h"
typedef struct { u8 p0[0xAA]; s16 id; } O_005594C8;
typedef struct { s32 n; u8 p0[0xC]; O_005594C8 *list[26]; s32 w78; u8 p1[0x14]; vu0_v4 q90; vu0_v4 qA0; } V_005594C8;
typedef struct { u8 p0[0x68]; V_005594C8 *v; } M_005594C8;
extern void func_0038CF68(void *, void *, f32);
extern void func_L39_00557FD0(void *, void *, void *, s32);
/* For a squad of two or more bots that are all class 0x109F, orders the member list by how far
   each lies along the line between the first two goal points. */
void func_L39_005594C8(M_005593F8 *controller_arg) {
    M_005594C8 *controller = (M_005594C8 *)controller_arg;
    V_005594C8 *squad = controller->v;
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
    func_0038CF68(&direction, &direction, 1.0f);
    func_L39_00557FD0(&direction, &squad->qA0, squad->list, 2);
}
/* localdecomp:end func_L39_005594C8 */

/* localdecomp:start func_L39_00559588 */
#include "vu0.h"
typedef struct { s32 w0; u8 p0[0x74]; s32 w78; u8 p1[0xC4]; s32 w140; } V_558C78;
typedef struct { u8 p0[0x68]; V_558C78 *v; } M_558C78;
typedef struct { u8 p0[0x264]; s32 w264; } S_00559588;
typedef struct { u8 p0[0x68]; S_00559588 *sub; u8 p1[0x3E]; s16 id; } O_00559588;
typedef struct { s32 n; u8 p0[0xC]; O_00559588 *list[28]; vu0_v4 pts[1]; } V_00559588;
extern void func_0038CF68(void *, void *, f32);
extern void func_L39_00557FD0(void *, void *, void *, s32);
extern void func_L39_00557EF0(void *, s32);
/* For a squad made only of 0x109D bots, orders the members after the first along the line from
   the last goal point to the first one, then makes the first member the squad leader (pvars
   +0x264 = 1337) if it is not already. */
void func_L39_00559588(M_558C78 *controller) {
    V_00559588 *squad = (V_00559588 *)controller->v;
    s32 count = squad->n;
    s32 i;
    vu0_v4 direction;
    vu0_v4 tmp;
    S_00559588 *member_vars;

    for (i = 0; i < count; i++) {
        if (squad->list[i]->id != 0x109D) return;
    }
    vec_sub_ab(&tmp, &squad->pts[1], &squad->pts[squad->n]);
    direction = tmp;
    func_0038CF68(&direction, &direction, 1.0f);
    func_L39_00557FD0(&direction, &squad->pts[squad->n], &squad->list[1], squad->n - 1);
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
    func_L39_00557EF0(squad->list[0], 1);
}
/* localdecomp:end func_L39_00559588 */
