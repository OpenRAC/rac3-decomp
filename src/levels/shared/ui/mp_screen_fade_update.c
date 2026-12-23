#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_screen_fade_update.h"

/* localdecomp:start func_L39_0061D0B8 */
typedef struct {
    u8 pad0[0x24C9];
    u8 idx;
    u8 pad24CA[0x4E];
    u8 on;
} MpFadeHeroView;

extern s32 split_screen_view_index[];
extern u8 mp_screen_fade_alpha[8];
extern MpFadeHeroView *hero_local_get(s32);
extern void screen_fill_rgba_mp(s32, s32, s32, s32);

/* Fades a black screen overlay for the local hero: the alpha rises by 2 per frame up to 96 while
   his flag at +0x2518 is set, falls back to 0 otherwise, and the overlay is drawn while it is
   above 0. */
void mp_screen_fade_update(void) {
    MpFadeHeroView *ratchet = hero_local_get(split_screen_view_index[0]);
    if (ratchet->on) {
        if (mp_screen_fade_alpha[ratchet->idx] < 96) {
            mp_screen_fade_alpha[ratchet->idx] += 2;
        }
    } else {
        if (mp_screen_fade_alpha[ratchet->idx] == 0) {
            return;
        }
        mp_screen_fade_alpha[ratchet->idx] -= 2;
    }
    if (mp_screen_fade_alpha[ratchet->idx]) {
        screen_fill_rgba_mp(0, 0, 0, mp_screen_fade_alpha[ratchet->idx]);
    }
}
/* localdecomp:end func_L39_0061D0B8 */

/* localdecomp:start func_L39_0061D150 */
extern s32 guber_host_index[];
extern s32 guber_client_index_b;
extern void guber_owned_pools_init(void);
extern void guber_pool_init_type1(s32 a0);
extern void guber_pool_init_type2(s32 a0);
extern void guber_pool_init_type3(s32 a0);
extern void guber_pool_init_type4(s32 a0);
extern void guber_pool_init_type5(s32 a0);
extern void guber_pool_init_type6(s32 a0);
extern void guber_pool_init_type7(s32 a0);

/* Initializes the guber pools at the start of a match: clears the client and host indices, sets
   up the 8 owned-record pools and then the guber pools of types 1 to 7. */
void guber_pools_init(void) {
    guber_client_index_b = -1;
    guber_host_index[0] = -1;
    guber_owned_pools_init();
    guber_pool_init_type1(1);
    guber_pool_init_type2(2);
    guber_pool_init_type3(3);
    guber_pool_init_type4(4);
    guber_pool_init_type5(5);
    guber_pool_init_type6(6);
    guber_pool_init_type7(7);
}
/* localdecomp:end func_L39_0061D150 */

/* localdecomp:start func_L39_0061D1B0 */
extern s32 guber_client_index[];
extern s32 guber_host_index_b;
extern void guber_claim_unowned(void);
/* Stores this console's client index and the host's (probably), then has the host take ownership
   of the gubers nobody owns. */
void guber_set_client_indices(s32 my_client_index, s32 host_client_index) {
    guber_client_index[0] = my_client_index;
    guber_host_index_b = host_client_index;
    guber_claim_unowned();
}
/* localdecomp:end func_L39_0061D1B0 */
