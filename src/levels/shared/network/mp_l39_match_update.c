#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0061CC70 */
__asm__(".extern D_L39_00242A00, 16");
__asm__(".extern D_L39_00241640, 16");
__asm__(".extern D_L39_00241120, 16");
typedef struct { u8 p0[4]; s32 f4; u8 p8[0x161]; u8 f169; u8 p16A[6]; s32 f170; u8 p174[0x661]; u8 f7D5[8]; u8 f7DD[8][16]; } MpFrameNetState;
typedef struct { u8 p0[0x14]; struct { u8 p0[0xC]; void (*fC)(void *); } *f14; u8 p18[0x4500 - 0x18]; } E_0061CC70;
extern MpFrameNetState mp_network_state;
extern u8 D_001DA700_sda;
extern u8 *mp_player_objects[] __attribute__((section(".sdata")));
extern struct { u8 p[0x178]; s32 f178; } *mp_match_settings_ptr;
extern s32 *mp_local_player_count;
extern E_0061CC70 mp_local_heroes[];
extern s32 split_screen_alternate_mp;
extern void mp_player_tracker_spawn(void);
extern void weapon_menu_draw_popup(void);
extern void func_L39_0061C2A8(void);
extern void checksum_queue_step_mp(void);
extern void guber_events_run_due(void);
extern void vehicle_update_all(void);
extern void shot_events_update(void);
extern void guber_owned_update_all(void);
extern void guber_update_all(void);
extern void mp_match_update(void);
extern void mp_hud_update(void);
extern void mp_status_message_add(void *);
extern s32 hero_local_index(u8 *);
extern void hero_remote_apply_events_mp(u8 *);
extern void unit_update_all(void);

/* Runs one frame of the multiplayer match unless it is held (probably paused): waits for all
   expected players before starting, updates every local hero through its class vtable, then the
   other multiplayer systems (gubers among them), announces newly joined players and handles
   players who are no longer present. */
void mp_l39_match_update(void) {
    s32 i;
    s32 slot;
    s32 player_count;
    s32 index;
    long held;
    E_0061CC70 *ratchet;
    u8 **player_ptr;
    u8 **players;

    held = 0;
    if (mp_network_state.f170 == 0) { s32 t = mp_network_state.f4 == 0; held = t; }
    if (held & 0xFF) return;
    players = mp_player_objects;
    if (D_001DA700_sda == 0) {
        player_count = 0;
        for (slot = 0; slot < 8; slot++) {
            if (players[slot] != 0) player_count++;
        }
        if (player_count == mp_match_settings_ptr->f178) {
            mp_player_tracker_spawn();
            D_001DA700_sda = 1;
        }
    }
    if (mp_network_state.f169 != 0) {
        weapon_menu_draw_popup();
        mp_network_state.f169 = 0;
    }
    func_L39_0061C2A8();
    checksum_queue_step_mp();
    guber_events_run_due();
    vehicle_update_all();
    for (i = 0; i < *mp_local_player_count; i++) {
        ratchet = mp_local_heroes + i;
        ratchet->f14->fC(ratchet);
    }
    shot_events_update();
    guber_owned_update_all();
    guber_update_all();
    mp_match_update();
    if (split_screen_alternate_mp != 0) mp_hud_update();
    for (index = 0, player_ptr = players; index < 8; player_ptr++, index++) {
        if (mp_network_state.f7D5[index] == 1) {
            mp_network_state.f7D5[index] = 2;
            mp_status_message_add(mp_network_state.f7DD[index]);
        }
        if (*player_ptr != 0) {
            if (hero_local_index(*player_ptr) < 0) hero_remote_apply_events_mp(*player_ptr);
        }
    }
    if (D_001DA700_sda != 0) unit_update_all();
}
/* localdecomp:end func_L39_0061CC70 */
