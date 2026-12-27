#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"

/*
 * NTSC-U version of `ball_bot_spawner_net_update` in
 * src/levels/shared/gameplay/ball_bot_spawner_handle_messages.c. Constants changed from PAL to
 * NTSC-U: 8 -> 10.
 */
extern void moby_sounds_stop_mp(void *, s32);
extern void ball_bot_spawner_net_update_us(struct Moby *);
extern void moby_set_state(void *, s32, s32);
extern void moby_guber_destroy_us(void *);
extern void *team_code_table_us[];

/* localdecomp:start func_L40_003D9328 */
typedef struct {
    /* 0x00 */ u8 pad[0x88];
    /* 0x88 */ s32 a[1];
} S_003D9530;
extern void ball_bot_spawner_tick(struct Moby *, struct BallBotSpawnerNetVars *, s32);
extern void net_msg_send_destroy_us(s32);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 enemy_knockback_update(void *, void *);

/* Updates a networked moby: copies a value into its net record, runs `ball_bot_spawner_tick`, and on a
 * flag value 2 cleans up and enters state 0x25; otherwise switches animations by state (2, 1, 3)
 * and returns to state 1 when they finish. */
void ball_bot_spawner_net_update_us(struct Moby *a0) {
    struct BallBotSpawnerNetVars *r;
    struct GuberRecord *m;
    s32 v;

    r = a0->pvar;
    m = a0->guber;
    v = m->guber_uid;
    m->team_code = ((S_003D9530 *)team_code_table_us[0])->a[r->team];
    ball_bot_spawner_tick(a0, r, v);
    if (r->unk_3E == 2) {
        moby_guber_destroy_us(a0);
        net_msg_send_destroy_us(v);
        a0->collision = 0;
        a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(a0, 1);
        moby_set_state(a0, 0x25, -1);
    }
    switch (a0->state) {
    case 2:
        if (moby_state_entered(a0) != 0 && a0->cur_seq != 2) {
            moby_anim_blend_us(a0, 2, 0, 10);
        }
        if (a0->anim_flags & 2) {
            moby_set_state(a0, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(a0) != 0 && a0->cur_seq != 0) {
            moby_anim_blend_us(a0, 0, 0, 10);
        }
        break;
    case 3:
        if (moby_state_entered(a0) != 0 && a0->cur_seq != 3) {
            moby_anim_blend_us(a0, 3, 0, 10);
        }
        if (enemy_knockback_update(a0, &r->reaction) & 2) {
            moby_set_state(a0, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L40_003D9328 */
