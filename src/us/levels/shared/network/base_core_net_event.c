#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L40_00430AA0 */
extern void guber_event_read(u8 *, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern u8 *hero_local_get(s32);
extern void message_show(s32, s32, s32);
extern s32 *D_L40_002412A0;
typedef struct { u8 pad[0x128]; s32 now; } Time105;
extern Time105 mp_network_state_us;
typedef struct { u8 pad[0x58]; f32 values[8]; } Stats105;
extern Stats105 siege_match_state_us;
__asm__(".extern D_L40_003573E0, 16");

static __inline__ f32 maximum105(f32 a, f32 b) {
    return a > b ? a : b;
}

/* Handles a network packet for a moby by its type: adds eight received bytes to a stats table, sets
 * state 2 and clears the moby's value, or lowers the value by a received amount and shows a message
 * to matching players. */
void base_core_net_event(u8 *self, u8 *packet) {
    u8 *vars = *(u8 **)(self + 0x68);
    u8 bytes[8];
    f32 amount;
    s32 i;
    s32 now;
    u8 *player;
    switch (*(u32 *)packet & 15) {
    case 0:
        guber_event_read(packet, bytes, 8);
        { s32 j;
          for (j = 0; j < 8; j++) {
            siege_match_state_us.values[j] += bytes[j];
          }
        }
        if (self[0x20] != 2) moby_set_state(self, 2, -1);
        *(f32 *)(vars + 0x30) = 0;
        *(s32 *)(vars + 0x80) = 1;
        break;
    case 1:
        guber_event_read(packet, &amount, 4);
        guber_event_read(packet, bytes, 8);
        { s32 j;
          for (j = 0; j < 8; j++) {
            siege_match_state_us.values[j] += bytes[j];
          }
        }
        if (!*(s32 *)(vars + 0x80) && *(s32 *)(vars + 0x84) < *(s32 *)(packet + 4)) {
            *(f32 *)(vars + 0x30) = maximum105(*(f32 *)(vars + 0x30) - amount, 0.0f);
        }
        now = mp_network_state_us.now;
        if (now - *(s32 *)(vars + 0x90) <= 10000) break;
        *(s32 *)(vars + 0x90) = now;
        for (i = 0; i < *D_L40_002412A0; i++) {
            player = hero_local_get(i);
            if (player && *(s32 *)(player + 0x2548) == *(s32 *)(vars + 0x88)) {
                message_show(0x1739, -1, player[0x24C9]);
            }
        }
        break;
    }
}
/* localdecomp:end func_L40_00430AA0 */
