#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_network.h"

extern s32 ranger_debris_pieces_us;
extern void crate_debris_spawn_us(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern void moby_play_sound_mp(s32, s32, void *);

/* localdecomp:start func_L40_003D8DC0 */
typedef struct N_003D8FB0 N_003D8FB0;
extern u8 mp_network_state_us[];
__asm__(".extern D_L40_00242AB0, 16");
extern void moby_set_state(void *, s32, s32);
extern void moby_guber_destroy_us(void *);
extern s32 target_registry_remove(s32 id);
extern struct MsgRecord2 *net_msg_recv_free(struct MsgRecord2 *n, s32 **head);

/* Walks a linked list of triggers on the moby's object and, for one whose type is 1 sets the moby
 * to state 2, and for type 2 spawns debris, plays a sound, clears flags and sets state 0x25 before
 * returning. */
void ball_bot_spawner_handle_messages_us(s32 a0, struct Moby *a1) {
    struct GuberRecord *r;
    struct MsgRecord2 *p;
    struct BallBotSpawnerBody *q;

    r = a1->guber;
    p = r->msg;
    while (p != 0) {
        struct MpNetworkState *g = mp_network_state_us;
        q = &p->state;
        if (g->time < q->unk_08) {
            p = p->msg;
            continue;
        }
        switch (q->state) {
        case 1:
            if (q->unk_0C != 0) {
                continue;
            }
            moby_set_state(a1, 2, -1);
            break;
        case 2:
            crate_debris_spawn_us(a1, 0xF, &ranger_debris_pieces_us, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 7.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
            moby_play_sound_mp(2, 0, a1);
            moby_guber_destroy_us(a1);
            target_registry_remove(a0);
            a1->collision = 0;
            a1->mode_flags = (a1->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(a1, 1);
            moby_set_state(a1, 0x25, -1);
            return;
        }
        p = net_msg_recv_free(p, (s32 **)&r->msg);
    }
}
/* localdecomp:end func_L40_003D8DC0 */
