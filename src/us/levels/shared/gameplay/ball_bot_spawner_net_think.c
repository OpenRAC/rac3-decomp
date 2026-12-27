#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/gameplay_types.h"
#include "structs/globals_network.h"

extern s32 net_msg_header_us(s32, void *, s32, void *, void *);
extern struct MsgRecord *net_msg_alloc(void);
extern void ball_bot_spawner_net_think_us(struct Moby *);
extern struct MpNetworkState mp_network_state_us[];

/* localdecomp:start func_L40_003D8F70 */
extern void *team_code_table_us[];
extern s32 target_find(u8 *m, s32 team, s32 a2, f32 range, f32 b, f32 c, void *a3);
extern u8 *guber_find(s32);
extern void moby_point_position_us(void *, s32, void *);
extern s32 ball_bot_net_send_create_us(void *, s32, s32, s32);
extern s32 guber_find_unit(s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D0];
    /* 0x2D0 */ u8 *unk_2D0;
} BallBotSpawnerNetThinkData;


/* Per-frame state machine for a moby using a state at offset 0x1B4 of its data: in state 1 looks
 * for a target with `target_find` and takes the position of point 0 with moby_point_position. */
void ball_bot_spawner_net_think_us(struct Moby *a0) {
    struct BallBotSpawnerRecord *r;
    s32 w;
    s32 id;
    struct BallBotSpawnerNetThinkBot *t;
    struct BallBotSpawnerNetThinkTargetHero *e;
    BallBotSpawnerNetThinkData *x;
    struct MsgRecord *n;
    s32 v;
    f32 buf[4] __attribute__((aligned(16)));

    r = a0->pvar;
    w = *(s32 *)a0->guber;
    switch (r->state) {
    case 0:
        r->state = 1;
        break;
    case 1:
        t = r->unk_1A8;
        id = -1;
        if (t == 0 || t->unk_31 == 0 || ((struct Moby *)t->unk_1C)->oclass != 0x109A) {
            id = -1;
            if (++r->counter2 >= 11) {
                id = target_find(a0, ((BallBotSpawnerNetThinkTeamCodeTable *)team_code_table_us[0])->a[r->unk_1A0], 0,
                                       r->current_target, -1.0f, 10.0f, 0);
                if (id == -1) {
                    return;
                }
                e = guber_find(id);
                if (e != 0 && (e->unk_03 & 0xF) == 0 && (x = e->unk_2528) != 0 &&
                    ((struct Moby *)x->unk_2D0)->oclass == 0x107E) {
                    id = -1;
                }
                if (id == -1) {
                    return;
                }
                r->counter2 = 0;
            }
        }
        if (id != -1) {
            moby_point_position_us(a0, 0, buf);
            v = ball_bot_net_send_create_us(buf, r->unk_1A0, r->unk_1D0, -1);
            r->counter = 0;
            r->state = 2;
            r->uid = v;
            n = net_msg_alloc();
            if (n != 0) {
                n->msg = net_msg_header_us(1, (void *)w, mp_network_state_us->time + 500, 0, n);
            }
        }
        break;
    case 2:
        if (r->unk_1CC < ++r->counter) {
            r->state = 1;
            *(s32 *)&r->unk_1A8 = guber_find_unit(r->uid);
        }
        break;
    }
}
/* localdecomp:end func_L40_003D8F70 */
