#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

/* localdecomp:start func_L40_00430AA0 */
extern void guber_event_read(u8 *, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern struct MpHero *hero_local_get_us(s32);
extern void message_show(s32, s32, s32);
extern s32 *D_L40_002412A0;
extern struct MpNetworkState mp_network_state_us;
typedef struct {
    /* 0x00 */ u8 pad[0x58];
    /* 0x58 */ f32 values[8];
} Stats105;
extern Stats105 siege_match_state_us;


__asm__(".extern D_L40_003573E0, 16");

static __inline__ f32 maximum105(f32 a, f32 b) {
    return a > b ? a : b;
}

/* Handles a network packet for a moby by its type: adds eight received bytes to a stats table, sets
 * state 2 and clears the moby's value, or lowers the value by a received amount and shows a message
 * to matching players. */
void base_core_net_event_us(struct Moby *self, BaseCoreNetEventEvent *packet) {
    struct BaseCoreNetEventVars *vars = self->pvar;
    u8 bytes[8];
    f32 amount;
    s32 i;
    s32 now;
    struct MpHero *player;
    switch (*(u32 *)packet & 15) {
    case 0:
        guber_event_read(packet, bytes, 8);
        { s32 j;
          for (j = 0; j < 8; j++) {
            siege_match_state_us.values[j] += bytes[j];
          }
        }
        if (self->state != 2) moby_set_state(self, 2, -1);
        vars->clamped = 0;
        vars->unk_80 = 1;
        break;
    case 1:
        guber_event_read(packet, &amount, 4);
        guber_event_read(packet, bytes, 8);
        { s32 j;
          for (j = 0; j < 8; j++) {
            siege_match_state_us.values[j] += bytes[j];
          }
        }
        if (!vars->unk_80 && vars->unk_84 < packet->unk_04) {
#ifdef VERSION_KR
            vars->clamped = maximum105(0.0f, vars->clamped - amount);
#else
            vars->clamped = maximum105(vars->clamped - amount, 0.0f);
#endif
        }
        now = mp_network_state_us.time;
        if (now - vars->now <= 10000) break;
        vars->now = now;
        for (i = 0; i < *D_L40_002412A0; i++) {
            player = hero_local_get_us(i);
            if (player && player->team == vars->unk_88) {
                message_show(0x1739, -1, player->local_player);
            }
        }
        break;
    }
}
/* localdecomp:end func_L40_00430AA0 */
