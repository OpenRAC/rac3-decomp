#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;
extern s32 D_001D4CEC_sda_005A3978;
extern int D_001D4CEC_sda_005A3978;
extern int D_L39_00240578;

/* localdecomp:start func_L39_005A3978 */
__asm__(".extern D_001D4CEC_sda_005A3978, 4");
__asm__(".extern D_001D7950_sda, 4");
__asm__(".extern D_001D7964_sda, 4");
extern s32 D_001D7950_sda;
extern void (*D_001D7964_sda)(void);

/* Picks the next memory-card state number (0x18, 4, 0x15 or 0x12) from the card record's mode and
 * phase fields when its state is 2, then runs and clears a pending callback. */
void save_card_state_search_again_wait_us(void) {
    struct MpMemcardBlock *p = (struct MpMemcardBlock *)&mp_memcard_block_us;
    void (*cb)(void);
    s16 phase;
    s32 w;
    u16 h;

    if (p->state == 2 && p->request < 0) {
        if (p->error != 0) {
            D_L39_00240578 = 0x18;
            D_001D4CEC_sda_005A3978 = D_001D4CEC_sda_005A3978 | 0x40;
        } else if (p->type != 2) {
            D_L39_00240578 = 4;
        } else {
            phase = p->file_status;
            if (phase == -2) {
                if (p->free_clusters + p->reclaimable < 600) {
                    D_L39_00240578 = 0x15;
                } else {
                    D_L39_00240578 = 0x18;
                    D_001D4CEC_sda_005A3978 = card_dialog_flags_mp_us | 0x40;
                }
            } else if (phase >= -1) {
                if (phase == -1) {
                    w = card_dialog_flags_mp_us;
                    if (w & 0x1000) {
                        h = D_001D7950_sda;
                        D_001D7950_sda = -1;
                        p->file_status = h;
                        card_dialog_flags_mp_us = w & ~0x1000;
                    }
                }
                D_L39_00240578 = 0x12;
            }
        }
        cb = D_001D7964_sda;
        if (cb != 0) {
            cb();
            D_001D7964_sda = 0;
        }
    }
}
/* localdecomp:end func_L39_005A3978 */
