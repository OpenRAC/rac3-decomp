#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/vector.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/globals_network.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L40_00420A60 */

extern struct MpNetworkState mp_network_state_us;
extern u8 D_L40_001FE1A0[];
__asm__(".extern D_L40_00242AB0, 16");
extern Vec4f ranger_debris_pieces_us __attribute__((section(".sdata")));
extern void crate_debris_spawn_us(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern s32 moby_play_sound_mp(s32, s32, struct Moby *);
extern void sound_stop_mp(s32);
extern void moby_guber_destroy_us(struct Moby *);
extern s32 target_registry_remove(s32);
extern void moby_sounds_stop_mp(void *, s32);
extern DroidSpawnerMsg *net_msg_recv_free(DroidSpawnerMsg *, DroidSpawnerMsg **);

/* Processes the moby's pending script event list: type 1 sets state 2 or copies a value, type 2
 * breaks it (crate debris, sound, releases its slot and sets state 0x25) and later types handle
 * other events. */
void droid_spawner_handle_messages_us(s32 a0, struct Moby *self) {
    struct GuberRecord *mv = self->guber;
    DroidSpawnerMsg *p = mv->msg;
    struct DroidSpawnerVars *v = self->pvar;
    s32 *q;
    s32 idx;
    struct SoundSlot *slot;

    while (p != 0) {
        q = &p->type;
        if (q[2] > mp_network_state_us.time) {
            p = p->next;
            continue;
        }
        switch (p->type) {
        case 1:
            switch (q[3]) {
            case 0:
                moby_set_state(self, 2, -1);
                *(DroidSpawnerMsgPoint *)&v->unk_2D0 = *(DroidSpawnerMsgPoint *)p->data;
                break;
            case 1:
                v->unk_450 = p->data[0];
                p = net_msg_recv_free(p, (DroidSpawnerMsg **)&mv->msg);
                continue;
            default:
                continue;
            }
            break;
        case 2:
            crate_debris_spawn_us(self, 15, &ranger_debris_pieces_us, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_play_sound_mp(2, 0, self);
            idx = v->unk_2AC;
            if (idx != -1) {
                slot = D_L40_001FE1A0 + (idx << 7);
                if (slot->owner == self && slot->state) {
                    sound_stop_mp(idx);
                }
            }
            v->unk_2AC = -1;
            moby_guber_destroy_us(self);
            target_registry_remove(a0);
            self->collision = 0;
            self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            moby_set_state(self, 0x25, -1);
            return;
        default:
            p = net_msg_recv_free(p, (DroidSpawnerMsg **)&mv->msg);
            continue;
        }
        p = net_msg_recv_free(p, (DroidSpawnerMsg **)&mv->msg);
    }
}
/* localdecomp:end func_L40_00420A60 */
