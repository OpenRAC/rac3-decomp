#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 D_L39_00240578;
extern int D_L39_00240578;
extern s32 D_001D7968_sda;

/* localdecomp:start func_L39_005A3CB0 */
__asm__(".extern D_001D795C_sda, 4");
__asm__(".extern D_001D7968_sda, 4");
extern void (*D_001D795C_sda)(void);


/*
 * When the struct's mode is 2 and +0x164 is negative, runs and clears a stored callback, copies a
 * global into its field, clears +0x148 and sets a global to 0x17.
 */
void save_card_state_start_load_us(void) {
    struct MpMemcardBlock *p = (struct MpMemcardBlock *)&mp_memcard_block_us;
    void (*fp)(void);

    if (p->state == 2 && p->request < 0) {
        fp = D_001D795C_sda;
        if (fp != 0) {
            fp();
            D_001D795C_sda = 0;
        }
        *(u16 *)&p->file_status = D_001D7968_sda;
        p->card_index = 0;
        D_L39_00240578 = 0x17;
    }
}
/* localdecomp:end func_L39_005A3CB0 */
