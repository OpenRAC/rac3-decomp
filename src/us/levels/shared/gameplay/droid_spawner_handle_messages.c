#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_00421300 (src/levels/shared/L40_00420998.c) */
/* localdecomp:start func_L40_00420A60 */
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

extern MpNetworkFrameView mp_network_state_us;
extern u8 D_L40_001FE1A0[];
typedef struct { f32 x, y, z, w; } V_00421300;
__asm__(".extern D_L40_00242AB0, 16");
extern V_00421300 ranger_debris_pieces_us __attribute__((section(".sdata")));
extern void func_L01_0044ED60(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern s32 moby_play_sound_mp(s32, s32, u8 *);
extern void sound_stop_mp(s32);
extern void moby_guber_destroy_us(u8 *);
extern s32 target_registry_remove(s32);
extern void moby_sounds_stop_mp(void *, s32);
extern DroidSpawnerMsg *net_msg_recv_free(DroidSpawnerMsg *, DroidSpawnerMsg **);

/* Processes the moby's pending script event list: type 1 sets state 2 or copies a value, type 2
 * breaks it (crate debris, sound, releases its slot and sets state 0x25) and later types handle
 * other events. */
void droid_spawner_handle_messages(s32 a0, u8 *self) {
    u8 *mv = *(u8 **)(self + 0x90);
    DroidSpawnerMsg *p = *(DroidSpawnerMsg **)(mv + 0x38);
    u8 *v = *(u8 **)(self + 0x68);
    s32 *q;
    s32 idx;
    u8 *slot;

    while (p != 0) {
        q = &p->type;
        if (q[2] > mp_network_state_us.w128) {
            p = p->next;
            continue;
        }
        switch (p->type) {
        case 1:
            switch (q[3]) {
            case 0:
                moby_set_state(self, 2, -1);
                *(DroidSpawnerMsgPoint *)(v + 0x2D0) = *(DroidSpawnerMsgPoint *)p->data;
                break;
            case 1:
                *(s32 *)(v + 0x450) = p->data[0];
                p = net_msg_recv_free(p, (DroidSpawnerMsg **)(mv + 0x38));
                continue;
            default:
                continue;
            }
            break;
        case 2:
            func_L01_0044ED60(self, 15, &ranger_debris_pieces_us, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_play_sound_mp(2, 0, self);
            idx = *(s32 *)(v + 0x2AC);
            if (idx != -1) {
                slot = D_L40_001FE1A0 + (idx << 7);
                if (*(u8 **)(slot + 0xDC) == self && slot[0xD0]) {
                    sound_stop_mp(idx);
                }
            }
            *(s32 *)(v + 0x2AC) = -1;
            moby_guber_destroy_us(self);
            target_registry_remove(a0);
            *(s32 *)(self + 0x98) = 0;
            *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            moby_set_state(self, 0x25, -1);
            return;
        default:
            p = net_msg_recv_free(p, (DroidSpawnerMsg **)(mv + 0x38));
            continue;
        }
        p = net_msg_recv_free(p, (DroidSpawnerMsg **)(mv + 0x38));
    }
}
/* localdecomp:end func_L40_00420A60 */
