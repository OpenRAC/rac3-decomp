#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003D8FB0 (src/levels/shared/L40_003D88A8.c) */
extern s32 ranger_debris_pieces_us;
extern void func_L01_0044ED60(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern void moby_play_sound_mp(s32, s32, void *);

/* localdecomp:start func_L40_003D8DC0 */
typedef struct N_003D8FB0 N_003D8FB0;
extern u8 mp_network_state_us[];
extern s32 ranger_debris_pieces_us;
__asm__(".extern D_L40_00242AB0, 16");
extern void moby_set_state(void *, s32, s32);
extern void func_L01_0044ED60(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern void moby_guber_destroy_us(void *);
extern s32 target_registry_remove(s32 id);
extern void moby_sounds_stop_mp(void *, s32);
extern s32 *net_msg_recv_free(s32 *n, s32 **head);

/* Walks a linked list of triggers on the moby's object and, for one whose type is 1 sets the moby
 * to state 2, and for type 2 spawns debris, plays a sound, clears flags and sets state 0x25 before
 * returning. */
void ball_bot_spawner_handle_messages_us(s32 a0, u8 *a1) {
    u8 *r;
    s32 *p;
    s32 *q;

    r = *(u8 **)(a1 + 0x90);
    p = *(s32 **)(r + 0x38);
    while (p != 0) {
        u8 *g = mp_network_state_us;
        q = p + 2;
        if (*(s32 *)(g + 0x128) < q[2]) {
            p = (s32 *)p[0x21];
            continue;
        }
        switch (q[0]) {
        case 1:
            if (q[3] != 0) {
                continue;
            }
            moby_set_state(a1, 2, -1);
            break;
        case 2:
            func_L01_0044ED60(a1, 0xF, (u8 *)&ranger_debris_pieces_us, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 7.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
            moby_play_sound_mp(2, 0, a1);
            moby_guber_destroy_us(a1);
            target_registry_remove(a0);
            *(s32 *)(a1 + 0x98) = 0;
            *(u16 *)(a1 + 0x34) = (*(u16 *)(a1 + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(a1, 1);
            moby_set_state(a1, 0x25, -1);
            return;
        }
        p = net_msg_recv_free(p, (s32 **)(r + 0x38));
    }
}
/* localdecomp:end func_L40_003D8DC0 */
