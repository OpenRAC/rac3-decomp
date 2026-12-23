#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0061CC70 (src/levels/shared/L39_0061CC70.c) */
/* localdecomp:start func_L39_0061A4F8 */
__asm__(".extern D_L39_00242B80, 16");
__asm__(".extern D_L39_002417C0, 16");
__asm__(".extern D_L39_002412A0, 16");
typedef struct { u8 p0[4]; s32 f4; u8 p8[0x161]; u8 f169; u8 p16A[6]; s32 f170; u8 p174[0x661]; u8 f7D5[8]; u8 f7DD[8][16]; } MpFrameNetState;
typedef struct { u8 p0[0x14]; struct { u8 p0[0xC]; void (*fC)(void *); } *f14; u8 p18[0x4500 - 0x18]; } E_0061CC70;
extern MpFrameNetState mp_network_state_us;
extern u8 D_001DA700_sda_0061A4F8;
extern u8 *mp_player_objects_us[] __attribute__((section(".sdata")));
extern struct { u8 p[0x178]; s32 f178; } *mp_match_settings_ptr_us;
extern s32 *mp_local_player_count_us;
extern E_0061CC70 mp_local_heroes_us[];
extern s32 split_screen_alternate_mp_us;
extern void mp_player_tracker_spawn(void);
extern void weapon_menu_draw_popup(void);
extern void func_L39_00619B30(void);
extern void checksum_queue_step_mp(void);
extern void guber_events_run_due_us(void);
extern void vehicle_update_all_us(void);
extern void shot_events_update_us(void);
extern void guber_owned_update_all(void);
extern void guber_update_all(void);
extern void mp_match_update_us(void);
extern void func_L39_00671A50(void);
extern void mp_status_message_add(void *);
extern s32 hero_local_index(u8 *);
extern void hero_remote_apply_events_mp(u8 *);
extern void unit_update_all_us(void);

void mp_l39_match_update(void) {
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    long skip;
    E_0061CC70 *e;
    u8 **q;
    u8 **ids;

    skip = 0;
    if (mp_network_state_us.f170 == 0) { s32 t = mp_network_state_us.f4 == 0; skip = t; }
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
    if (mp_network_state_us.f169 != 0) {
        weapon_menu_draw_popup();
        mp_network_state_us.f169 = 0;
    }
    func_L39_00619B30();
    checksum_queue_step_mp();
    guber_events_run_due_us();
    vehicle_update_all_us();
    for (i = 0; i < *mp_local_player_count_us; i++) {
        e = mp_local_heroes_us + i;
        e->f14->fC(e);
    }
    shot_events_update_us();
    guber_owned_update_all();
    guber_update_all();
    mp_match_update_us();
    if (split_screen_alternate_mp_us != 0) func_L39_00671A50();
    for (k = 0, q = ids; k < 8; q++, k++) {
        if (mp_network_state_us.f7D5[k] == 1) {
            mp_network_state_us.f7D5[k] = 2;
            mp_status_message_add(mp_network_state_us.f7DD[k]);
        }
        if (*q != 0) {
            if (hero_local_index(*q) < 0) hero_remote_apply_events_mp(*q);
        }
    }
    if (D_001DA700_sda_0061A4F8 != 0) unit_update_all_us();
}
/* localdecomp:end func_L39_0061A4F8 */
