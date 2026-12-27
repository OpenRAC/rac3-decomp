#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"

/* localdecomp:start func_L09_00317798 */
s32 gui_slot_release(s32);

/* Frees GUI slot 0x15, which holds the radar's elements. */
void radar_release(void) {
    gui_slot_release(0x15);
}
/* localdecomp:end func_L09_00317798 */

/* localdecomp:start func_L09_003177B8 */
typedef struct RadarClassInterface {
    u8 pad0[0x40];
    s32 (*unk_40)(void *);
    u8 pad44[4];
    s32 (*unk_48)(void *);
} RadarClassInterface;
extern u8 *moby_array;
extern s32 hero_state[];
extern s32 D_L09_001DFDB4[2];
extern s32 D_L09_001DF9DC;
extern u8 gui_manager_tyhrranosis[];
__asm__(".extern D_L09_001E009C, 16");
__asm__(".extern D_L09_001DFDB4, 16");
__asm__(".extern D_L09_001DF9DC, 16");
extern s32 class_vtable_get(s32, s32, s32);
extern void *gui_manager_init();
extern s32 gui_manager_add_callback(void *, void *);
extern void radar_l09_draw(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} RadarReleaseGuiManager;


/* Queues the radar drawing (`radar_l09_draw`) for this frame, if the interface of class 0x1ADD
   allows it for the linked moby and neither the game mode nor the flags it tests block it. */
void radar_queue_draw(struct Moby *moby, struct RadarQueueVars *pvars) {
    u8 *linked_moby = moby_array + (pvars->moby_index << 8);
    RadarClassInterface *iface = class_vtable_get(0x1ADD, 0, 0x68);
    if (iface->unk_48(linked_moby) == 0) return;
    if (iface->unk_40(linked_moby) == 0) return;
    if (hero_state[0] == 0x74) return;
    if (hero_state[0] == 0x65) return;
    if (D_L09_001DFDB4[1] != 0) return;
    if (D_L09_001DF9DC != 0) return;
    {
        RadarReleaseGuiManager *gui_manager = gui_manager_tyhrranosis;
        if (gui_manager->unk_04 == 0) {
            gui_manager = gui_manager_init();
        }
        gui_manager_add_callback(gui_manager, radar_l09_draw);
    }
}
/* localdecomp:end func_L09_003177B8 */
