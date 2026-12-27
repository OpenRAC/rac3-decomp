#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006199A0 */
extern s8 D_001A5A46[];
extern s32 D_001D5A50_sda;
extern s8 D_001DA700_sda;
extern u8 mp_player_attach_callback_us[];
extern u8 mp_player_detach_callback_us[];
extern void net_set_player_attach_us(void *);
extern void net_set_player_detach_us(void *);
extern void net_msg_handlers_register_mp(void);
extern void autoaim_table_clear(void);
extern void guber_pools_init(void);
extern void vehicle_system_init(void);
extern void net_msg_pools_init(void);
extern void guber_event_pool_init(void);
extern void guber_type7_channel_create(void);
extern void mp_morph_list_clear(void);
extern void morph_creature_list_clear(void);
extern void morphed_player_list_clear(void);
extern void morphed_critter_list_clear(void);

/* Runs the startup sequence for this part of the game: sets two globals, registers two callbacks
 * and calls a list of init functions in order. */
void mp_level_init_us(void) {
    D_001A5A46[0] = 0;
    D_001D5A50_sda = 5;
    net_set_player_attach_us(mp_player_attach_callback_us);
    net_set_player_detach_us(mp_player_detach_callback_us);
    net_msg_handlers_register_mp();
    autoaim_table_clear();
    guber_pools_init();
    vehicle_system_init();
    net_msg_pools_init();
    D_001DA700_sda = 0;
    guber_event_pool_init();
    guber_type7_channel_create();
    mp_morph_list_clear();
    morph_creature_list_clear();
    morphed_player_list_clear();
    morphed_critter_list_clear();
}
/* localdecomp:end func_L39_006199A0 */
