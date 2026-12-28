#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_save_records.h"
#include "structs/globals_save.h"

extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 D_001D4CEC_sda_005A3BF0;
extern int D_001D4CEC_sda_005A3BF0;

/* localdecomp:start func_L39_005A3BF0 */
__asm__(".extern D_001D7968_sda, 4");
__asm__(".extern D_001D7954_sda, 4");
extern s32 D_001D7968_sda;
extern void (*D_001D7954_sda)(void);
extern void save_card_clear_answers_us(void);
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 unk_30;
} SaveCardStateStartSaveBase;


/* When the state at `mp_memcard_block_us` is 2 and its field at 0x164 is negative, either runs the pending
 * callback, clears flag 0x4000 and sets mode 0x19, or sets mode 0x21 when the selected entry is
 * valid. */
void save_card_state_start_save_us(void) {
    struct MpMemcardBlock *base = (struct MpMemcardBlock *)&mp_memcard_block_us;
    void (*fp)(void);
    s32 idx;
    s32 e;
    s32 v;
    u16 h;

    if (base->state == 2) {
        if (base->request < 0) {
            idx = D_001D7968_sda;
            e = ((SaveCardStateStartSaveBase *)((u8 *)base + idx * 0x1C))->unk_30;
            if (e == -1 || (D_001D4CEC_sda_005A3BF0 & 0x6000) != 0) {
                save_card_clear_answers_us();
                fp = D_001D7954_sda;
                v = card_dialog_flags_mp_us & ~0x4000;
                D_001D4CEC_sda_005A3BF0 = v;
                if (fp != 0) {
                    fp();
                    D_001D7954_sda = 0;
                }
                h = D_001D7968_sda;
                D_L39_00240578 = 0x19;
                *(u16 *)&base->file_status = h;
            } else {
                D_L39_00240578 = ASIA_OR(0x1F, 0x21);
            }
        }
    }
}
/* localdecomp:end func_L39_005A3BF0 */
