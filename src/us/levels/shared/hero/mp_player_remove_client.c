#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00666E48 (src/levels/shared/L39_00665C18.c) */
/* localdecomp:start func_L39_00664570 */
typedef struct Ply_00666E48 {
    u8 pad0[0x1A14];
    u8 b1A14;
    u8 pad1A15[0x2524 - 0x1A15];
    void *p2524;
    u8 pad2528[0x2558 - 0x2528];
    void *p2558;
} Ply_00666E48;
typedef struct Slf_00666E48 {
    s32 w0;
    u8 pad4[0x1B0 - 4];
    u8 a1B0[1];
} Slf_00666E48;
typedef struct MpRemovedHeroView {
    u8 pad0[0x7D5];
    u8 b7D5[8];
} MpRemovedHeroView;

extern Ply_00666E48 *mp_player_objects_us[8] __attribute__((section(".sdata")));
extern MpRemovedHeroView mp_network_state_us;
extern s32 func_00197638(void);
extern void mp_status_message_add(void *);
extern void hero_remove_items_mp(void *);
extern void autoaim_table_remove(void *);
extern void func_003BD360(void *);
extern void vehicle_release_player_us(void *, s32);
extern void unit_adopt_orphans_us(void);
extern void guber_type7_client_left_us(s32, s32);

/* Finds the player slot (of 8) whose +0x2558 points at this object and tears it down: frees its
 * linked moby, clears the slot and calls the cleanup and refresh functions with the object's id. */
void mp_player_remove_client(Slf_00666E48 *self) {
    s32 i;
    Ply_00666E48 *p;
    Ply_00666E48 *q;

    for (i = 0; i < 8; i++) {
        p = mp_player_objects_us[i];
        if (p != 0 && p->p2558 != 0 && p->p2558 == self && (p->b1A14 == 0 || func_00197638() == 0)) {
            q = mp_player_objects_us[i];
            if (mp_network_state_us.b7D5[i] != 2) {
                mp_network_state_us.b7D5[i] = 2;
                mp_status_message_add(self->a1B0);
            }
            hero_remove_items_mp(q);
            autoaim_table_remove(q->p2524);
            func_003BD360(q->p2524);
            q->p2524 = 0;
            q->p2558 = 0;
            mp_player_objects_us[i] = 0;
            vehicle_release_player_us(q, self->w0);
            unit_adopt_orphans_us();
            guber_type7_client_left_us(i, self->w0);
            return;
        }
    }
}
/* localdecomp:end func_L39_00664570 */
