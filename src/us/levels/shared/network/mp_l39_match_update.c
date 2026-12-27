#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0061A4F8 */
__asm__(".extern D_L39_00242B80, 16");
__asm__(".extern D_L39_002417C0, 16");
__asm__(".extern D_L39_002412A0, 16");
extern MpFrameNetState mp_network_state_us;
extern u8 D_001DA700_sda_0061A4F8;
extern u8 *mp_player_objects_us[] __attribute__((section(".sdata")));
extern struct { u8 p[0x178]; s32 f178; } *mp_match_settings_ptr_us;
extern s32 *mp_local_player_count_us;
extern MpL39MatchUpdateView mp_local_heroes_us[];
extern s32 split_screen_alternate_mp_us;
extern void mp_player_tracker_spawn(void);
extern void weapon_menu_draw_popup(void);
extern void autoaim_table_clear_empty_loop(void);
extern void checksum_queue_step_mp(void);
extern void guber_events_run_due_us(void);
extern void vehicle_update_all_us(void);
extern void shot_events_update_us(void);
extern void guber_owned_update_all(void);
extern void guber_update_all(void);
extern void mp_match_update_us(void);
extern void mp_hud_update_us(void);
extern void mp_status_message_add(void *);
extern s32 hero_local_index(u8 *);
extern void hero_remote_apply_events_mp(u8 *);
extern void unit_update_all_us(void);

/* Runs one frame of the multiplayer match unless it is held (probably paused): waits for all
   expected players before starting, updates every local hero through its class vtable, then the
   other multiplayer systems (gubers among them), announces newly joined players and handles
   players who are no longer present. */
void mp_l39_match_update_us(void) {
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    long skip;
    MpL39MatchUpdateView *e;
    u8 **q;
    u8 **ids;

    skip = 0;
    if (mp_network_state_us.unk_170 == 0) { s32 t = mp_network_state_us.unk_04 == 0; skip = t; }
    if (skip & 0xFF) return;
    ids = mp_player_objects_us;
    if (D_001DA700_sda_0061A4F8 == 0) {
        n = 0;
        for (j = 0; j < 8; j++) {
            if (ids[j] != 0) n++;
        }
        if (n == mp_match_settings_ptr_us->f178) {
            mp_player_tracker_spawn();
            D_001DA700_sda_0061A4F8 = 1;
        }
    }
    if (mp_network_state_us.unk_169 != 0) {
        weapon_menu_draw_popup();
        mp_network_state_us.unk_169 = 0;
    }
    autoaim_table_clear_empty_loop();
    checksum_queue_step_mp();
    guber_events_run_due_us();
    vehicle_update_all_us();
    for (i = 0; i < *mp_local_player_count_us; i++) {
        e = mp_local_heroes_us + i;
        e->unk_14->fC(e);
    }
    shot_events_update_us();
    guber_owned_update_all();
    guber_update_all();
    mp_match_update_us();
    if (split_screen_alternate_mp_us != 0) mp_hud_update_us();
    for (k = 0, q = ids; k < 8; q++, k++) {
        if (mp_network_state_us.unk_7D5[k] == 1) {
            mp_network_state_us.unk_7D5[k] = 2;
            mp_status_message_add(mp_network_state_us.unk_7DD[k]);
        }
        if (*q != 0) {
            if (hero_local_index(*q) < 0) hero_remote_apply_events_mp(*q);
        }
    }
    if (D_001DA700_sda_0061A4F8 != 0) unit_update_all_us();
}
/* localdecomp:end func_L39_0061A4F8 */
