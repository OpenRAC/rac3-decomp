#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_00664570 */
typedef struct Slf_00666E48 {
    s32 selection;
    u8 pad4[0x1B0 - 4];
    u8 unk_1B0[1];
} Slf_00666E48;

extern struct MpHero *mp_player_objects_us[8] __attribute__((section(".sdata")));
extern struct MpNetworkState mp_network_state_us;
extern s32 net_is_keeping_client_us(void);
extern void mp_status_message_add(void *);
extern void hero_remove_items_mp(void *);
extern void autoaim_table_remove(void *);
extern void moby_remove_us(void *);
extern void vehicle_release_player_us(void *, s32);
extern void unit_adopt_orphans_us(void);
extern void guber_type7_client_left_us(s32, s32);

/* Finds the player slot (of 8) whose +0x2558 points at this object and tears it down: frees its
 * linked moby, clears the slot and calls the cleanup and refresh functions with the object's id. */
void mp_player_remove_client_us(Slf_00666E48 *self) {
    s32 i;
    struct MpHero *p;
    struct MpHero *q;

    for (i = 0; i < 8; i++) {
        p = mp_player_objects_us[i];
        if (p != 0 && p->net_data != 0 && (void *)p->net_data == self && (p->is_local == 0 || net_is_keeping_client_us() == 0)) {
            q = mp_player_objects_us[i];
            if (mp_network_state_us.unk_7D5[i] != 2) {
                mp_network_state_us.unk_7D5[i] = 2;
                mp_status_message_add(self->unk_1B0);
            }
            hero_remove_items_mp(q);
            autoaim_table_remove(q->body_moby);
            moby_remove_us(q->body_moby);
            q->body_moby = 0;
            q->net_data = 0;
            mp_player_objects_us[i] = 0;
            vehicle_release_player_us(q, self->selection);
            unit_adopt_orphans_us();
            guber_type7_client_left_us(i, self->selection);
            return;
        }
    }
}
/* localdecomp:end func_L39_00664570 */
