#include "common.h"
#include "version.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/audio/reload_sound_bank.h"

typedef struct SoundBankHandles {
    u8 pad0[0x90];
    u32 handles[4];
} SoundBankHandles;
typedef struct SoundBankSectorTable {
    u8 pad0[0x79A4 + DISC_TOC_SHIFT];
    s32 base;
    u8 pad1[0x40];
    s32 entries[1][2];
} SoundBankSectorTable;

/* localdecomp:start func_L01_0045E798 */
extern SoundBankHandles sound_slots_base;
extern SoundBankSectorTable disc_toc;
extern void snd_queue_command_06(s32);
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern void snd_queue_command_08(void);
extern s32 func_13B918(s32, s32);

/* Unloads the three sound banks in slots 1 to 3, then loads the bank listed for index, if there
   is one, into its slot, waiting for the loader each time. */
void reload_sound_bank(int bank_index)
{
    int slot;
    int sector;
    for (slot = 0; slot < 3; slot++) {
        SoundBankHandles *banks = &sound_slots_base;
        u32 *bank = &banks->handles[slot + 1];
        if (*bank != 0) {
            snd_queue_command_06(*bank);
            *bank = 0;
        }
    }
    func_13CA28();
    while (snd_Pump() != 0) { }
    snd_queue_command_08();
    while (snd_Pump() != 0) { }
    sector = disc_toc.entries[bank_index][0];
    if (sector != 0) {
        sector += disc_toc.base;
        sound_slots_base.handles[bank_index + 1] = 0xFFFFFFFF;
        sound_slots_base.handles[bank_index + 1] = func_13B918(sector, 0);
    }
    snd_queue_command_08();
}
/* localdecomp:end func_L01_0045E798 */
