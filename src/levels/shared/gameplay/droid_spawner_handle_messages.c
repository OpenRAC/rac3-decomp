#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/vector.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/globals_network.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L40_00421300 */

extern struct MpNetworkState mp_network_state;
extern u8 mp_sound_state[];
__asm__(".extern D_L40_00242930, 16");
extern Vec4f ranger_debris_pieces __attribute__((section(".sdata")));
extern void crate_debris_spawn(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern s32 moby_play_sound_mp(s32, s32, struct Moby *);
extern void sound_stop_mp(s32);
extern void moby_guber_destroy(struct Moby *);
extern s32 target_registry_remove(s32);
extern void moby_sounds_stop_mp(void *, s32);
extern DroidSpawnerMsg *net_msg_recv_free(DroidSpawnerMsg *, DroidSpawnerMsg **);

/*
 * Handles the messages queued on a Shock Droid spawner's guber (list) that are due: type 1 with
 * argument 0 goes to state 2 and stores the target position (pVar +0x2D0), argument 1 stores the
 * path point; type 2 destroys the spawner (debris, sounds, moby_guber_destroy,
 * target_registry_remove, state 0x25).
 * @param a0 the spawner's guber UID.
 * @param self the spawner moby.
 */
void droid_spawner_handle_messages(s32 uid, struct Moby *self) {
    struct GuberRecord *guber = self->guber;
    DroidSpawnerMsg *msg = guber->msg;
    struct DroidSpawnerVars *pvar = self->pvar;
    s32 *hdr;
    s32 idx;
    struct SoundSlot *slot;

    while (msg != 0) {
        hdr = &msg->type;
        if (hdr[2] > mp_network_state.time) {
            msg = msg->next;
            continue;
        }
        switch (msg->type) {
        case 1:
            switch (hdr[3]) {
            case 0:
                moby_set_state(self, 2, -1);
                *(DroidSpawnerMsgPoint *)&pvar->unk_2D0 = *(DroidSpawnerMsgPoint *)msg->data;
                break;
            case 1:
                pvar->unk_450 = msg->data[0];
                msg = net_msg_recv_free(msg, (DroidSpawnerMsg **)&guber->msg);
                continue;
            default:
                continue;
            }
            break;
        case 2:
            crate_debris_spawn(self, 15, &ranger_debris_pieces, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_play_sound_mp(2, 0, self);
            idx = pvar->unk_2AC;
            if (idx != -1) {
                slot = mp_sound_state + (idx << 7);
                if (slot->owner == self && slot->state) {
                    sound_stop_mp(idx);
                }
            }
            pvar->unk_2AC = -1;
            moby_guber_destroy(self);
            target_registry_remove(uid);
            self->collision = 0;
            self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            moby_set_state(self, 0x25, -1);
            return;
        default:
            msg = net_msg_recv_free(msg, (DroidSpawnerMsg **)&guber->msg);
            continue;
        }
        msg = net_msg_recv_free(msg, (DroidSpawnerMsg **)&guber->msg);
    }
}
/* localdecomp:end func_L40_00421300 */
