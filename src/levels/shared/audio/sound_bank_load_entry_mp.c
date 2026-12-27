#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_audio_records.h"
#include "structs/audio_types.h"

/* localdecomp:start func_L39_005C1310 */
extern char mp_sound_state[];
extern int mp_disc_directory[];
extern void store_result_callback(int, long);
extern void sound_load_bank_async(void *, int, void (*)(int, long), unsigned long);

/* from rac2-decomp's func_002B6788 */
void sound_bank_load_first_mp(void) {
    struct MpSoundStateRecord *b = mp_sound_state;
    struct MpDiscDirectoryRecord *d = mp_disc_directory;
    b->cookie = 0xFFFFFFFFu;
    sound_load_bank_async((void *)(d->unk_79B8 + d->unk_79A4), 0, store_result_callback,
                  (unsigned long)(unsigned int)(&b->cookie));
}
/* localdecomp:end func_L39_005C1310 */

/* localdecomp:start func_L39_005C1368 */
typedef struct {
    /* 0x00 */ char pad[0x90];
    /* 0x90 */ unsigned int status[1];
} BankStatuses;
typedef struct {
    char pad[0x79a4];
    int base;
    char gap[0x40];
    StreamStartFromTableSoundEntry entries[1];
} BankLoadTable;
typedef struct {
    /* 0x00 */ char pad[0x94];
    /* 0x94 */ unsigned int status[1];
} BankCallbackStatuses;

/* from rac2-decomp's func_002B6828 */
void sound_bank_load_entry_mp(int index)
{
    struct MpDiscDirectoryRecord *d = mp_disc_directory;
    int offset = ((BankLoadTable *)d)->entries[index].offset;
    BankStatuses *b;
    if (offset) {
        unsigned int out;
        b = (BankStatuses *)mp_sound_state;
        b->status[index + 1] = -1;
        out = (unsigned int)((unsigned long)(unsigned int)((BankCallbackStatuses *)b)->status
                             + index * 4);
        sound_load_bank_async((void *)(offset + d->unk_79A4), 0, store_result_callback,
                      (unsigned long)(unsigned int)out);
    } else {
        ((BankStatuses *)mp_sound_state)->status[index + 1] = 0;
    }
}
/* localdecomp:end func_L39_005C1368 */
