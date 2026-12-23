#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003F4080 (src/levels/shared/L40_003F2E88.c) */
typedef struct GuberMessage {
    u8 p0[8];
    s32 type;
    s32 wC;
    s32 time;
    s32 w14;
    s32 data[4];
    u8 p28[0x84 - 0x28];
    struct GuberMessage *next;
} GuberMessage;
typedef struct { s32 w[4]; } B_003F4080;
typedef struct { u8 pad[0x128]; s32 w128; } MpNetworkState;
typedef struct { f32 x, y, z, w; } V_003F4080;
typedef struct { u8 p0[0xD0]; u8 on; u8 pD1[0xDC - 0xD1]; u8 *owner; } MpSoundSlot;
typedef struct { u8 b[0x80]; } R_1FE020;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern u8 *func_L40_0053BEB0(s32, void *, s32, s32);

/* localdecomp:start func_L40_003F3BC0 */
extern MpNetworkState mp_network_state_us;

extern R_1FE020 D_L40_001FE1A0[];
__asm__(".extern D_L40_00242AB0, 16");
extern V_003F4080 ranger_debris_pieces_us __attribute__((section(".sdata")));
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(u8 *, s32, s32, s32);
extern u32 moby_guber_kind(u8 *);
extern s32 moby_guber_take_ownership(u8 *, s32);
extern s32 moby_guber_give_away(u8 *, s32, s32);
extern u8*func_L40_0053BEB0(s32, void*, s32, s32);
extern u8 *hero_local_get(s32);
extern void sound_stop_mp(s32);
extern void moby_guber_destroy_us(u8 *);
extern void moby_sounds_stop_mp(void *, s32);
extern GuberMessage *net_msg_recv_free(GuberMessage *, GuberMessage **);
extern void func_L39_005B69C0(u8 *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0044ED60(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);

void shock_droid_net_messages(s32 a0, u8 *self) {
    u8 *mv = *(u8 **)(self + 0x90);
    GuberMessage *p = *(GuberMessage **)(mv + 0x38);
    u8 *v = *(u8 **)(self + 0x68);
    s32 *q;
    s32 i;
    u8 *e;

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
                moby_set_state(self, 7, -1);
                if (self[0x43] != 2) {
                    func_003BE4F0(self, 2, 0, 6);
                }
                *(B_003F4080 *)(v + 0x220) = *(B_003F4080 *)p->data;
                p = net_msg_recv_free(p, (GuberMessage **)(mv + 0x38));
                continue;
            case 2:
                *(f32 *)(v + 0x230) = 0.8f;
                *(f32 *)(v + 0x238) = 0.5f;
                if (self[0x43] != 2) {
                    func_003BE4F0(self, 2, 0, 3);
                }
                moby_set_state(self, 3, -1);
                if (moby_guber_kind(self) == 0) {
                    *(s32 *)(v + 0x2A4) = 1;
                }
                p = net_msg_recv_free(p, (GuberMessage **)(mv + 0x38));
                continue;
            case 3:
                moby_set_state(self, 4, -1);
                if (self[0x43] != 3) {
                    func_003BE4F0(self, 3, 0, 3);
                }
                if (moby_guber_kind(self) == 0) {
                    *(s32 *)(v + 0x2A4) = 10;
                }
                p = net_msg_recv_free(p, (GuberMessage **)(mv + 0x38));
                continue;
            case 1:
                moby_set_state(self, 2, -1);
                *(f32 *)(v + 0x230) = 0.8f;
                *(f32 *)(v + 0x238) = 0.1f;
                if (self[0x43] != 2) {
                    func_003BE4F0(self, 2, 0, 6);
                }
                *(s32 *)(v + 0x2E0) = p->data[0];
                if (moby_guber_kind(self) == 0) {
                    *(s32 *)(v + 0x2A4) = 4;
                    *(s32 *)(v + 0x2C0) = *(s32 *)(v + 0x2E0);
                }
                p = net_msg_recv_free(p, (GuberMessage **)(mv + 0x38));
                if (*(s32 *)(v + 0x2E0) != -1) {
                    for (i = 0; i < 4; i++) {
                        e = hero_local_get(i);
                        if (*(s32 *)e == *(s32 *)(v + 0x2E0)) {
                            moby_guber_take_ownership(self, q[2]);
                        }
                    }
                    if (i == 8) {
                        moby_guber_give_away(self, **(s32 **)(e + 0x2558), q[2]);
                    }
                }
                continue;
            default:
                p = net_msg_recv_free(p, (GuberMessage **)(mv + 0x38));
                continue;
            }
            break;
        case 2: {
            s32 idx = *(s32 *)(v + 0x2CC);
            if (idx != -1) {
                if (((MpSoundSlot *)&D_L40_001FE1A0[idx])->owner == self && ((MpSoundSlot *)&D_L40_001FE1A0[idx])->on) {
                    sound_stop_mp(idx);
                }
            }
            *(s32 *)(v + 0x2CC) = -1;
            func_L39_005B69C0(self, v + 0x2B0, self + 0x10, 5, 2, 4, 2.0f, 0.0f, 2.0f, 1.0f, 9.0f, 1.0f, 0.0f, -1, 0, 1, -1, 0, 0x1010001);
            func_L01_0044ED60(self, 15, &ranger_debris_pieces_us, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_guber_destroy_us(self);
            moby_set_state(self, 0x25, -1);
            *(s32 *)(self + 0x98) = 0;
            *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            return;
        }
        default:
            break;
        }
        p = net_msg_recv_free(p, (GuberMessage **)(mv + 0x38));
    }
    if (*(s32 *)(v + 0x2E0) != 0) {
        func_L40_0053BEB0(*(s32 *)(v + 0x2E0), v + 0x2D0, -1, 0);
    }
}
/* localdecomp:end func_L40_003F3BC0 */
