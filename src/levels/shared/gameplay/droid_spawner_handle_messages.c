#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00421300 */
typedef struct DroidSpawnerMsg {
    u8 p0[8];
    s32 type;
    s32 wC;
    s32 time;
    s32 w14;
    s32 data[3];
    u8 p24[0x84 - 0x24];
    struct DroidSpawnerMsg *next;
} DroidSpawnerMsg;
typedef struct { s32 w[3]; } DroidSpawnerMsgPoint;
typedef struct { u8 pad[0x128]; s32 w128; } MpNetworkFrameView;

extern MpNetworkFrameView mp_network_state;
extern u8 mp_sound_state[];
typedef struct { f32 x, y, z, w; } V_00421300;
__asm__(".extern D_L40_00242930, 16");
extern V_00421300 ranger_debris_pieces __attribute__((section(".sdata")));
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern s32 moby_play_sound_mp(s32, s32, u8 *);
extern void sound_stop_mp(s32);
extern void moby_guber_destroy(u8 *);
extern s32 target_registry_remove(s32);
extern void moby_sounds_stop_mp(void *, s32);
extern DroidSpawnerMsg *net_msg_recv_free(DroidSpawnerMsg *, DroidSpawnerMsg **);

/* droid_spawner_handle_messages: Handles the messages queued on a Shock Droid spawner's guber (list at +0x38) that are due: type 1 with argument 0 goes to state 2 and stores the target position (pVar +0x2D0),
 * argument 1 stores the path point (+0x450); type 2 destroys the spawner (debris, sounds, moby_guber_destroy, target_registry_remove, state 0x25).
 * @param a0 the spawner's guber UID.
 * @param self the spawner moby.
 */
void droid_spawner_handle_messages(s32 uid, u8 *self) {
    u8 *guber = *(u8 **)(self + 0x90);
    DroidSpawnerMsg *msg = *(DroidSpawnerMsg **)(guber + 0x38);
    u8 *pvar = *(u8 **)(self + 0x68);
    s32 *hdr;
    s32 idx;
    u8 *slot;

    while (msg != 0) {
        hdr = &msg->type;
        if (hdr[2] > mp_network_state.w128) {
            msg = msg->next;
            continue;
        }
        switch (msg->type) {
        case 1:
            switch (hdr[3]) {
            case 0:
                moby_set_state(self, 2, -1);
                *(DroidSpawnerMsgPoint *)(pvar + 0x2D0) = *(DroidSpawnerMsgPoint *)msg->data;
                break;
            case 1:
                *(s32 *)(pvar + 0x450) = msg->data[0];
                msg = net_msg_recv_free(msg, (DroidSpawnerMsg **)(guber + 0x38));
                continue;
            default:
                continue;
            }
            break;
        case 2:
            func_L01_00451FE0(self, 15, &ranger_debris_pieces, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_play_sound_mp(2, 0, self);
            idx = *(s32 *)(pvar + 0x2AC);
            if (idx != -1) {
                slot = mp_sound_state + (idx << 7);
                if (*(u8 **)(slot + 0xDC) == self && slot[0xD0]) {
                    sound_stop_mp(idx);
                }
            }
            *(s32 *)(pvar + 0x2AC) = -1;
            moby_guber_destroy(self);
            target_registry_remove(uid);
            *(s32 *)(self + 0x98) = 0;
            *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            moby_set_state(self, 0x25, -1);
            return;
        default:
            msg = net_msg_recv_free(msg, (DroidSpawnerMsg **)(guber + 0x38));
            continue;
        }
        msg = net_msg_recv_free(msg, (DroidSpawnerMsg **)(guber + 0x38));
    }
}
/* localdecomp:end func_L40_00421300 */
