#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L04_004C1158 */
typedef s32 (*F_004C1158)(struct Moby *);
typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ F_004C1158 *unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ F_004C1158 *unk_0C;
    /* 0x10 */ s32 unk_10;
} MobyStateTable;

/* Runs a table-driven class for one frame: the handler for the AI mode (byte +0x95), then the
   handler for the state (byte +0x20). Handlers return 2 to run again, 3 to restart with the next
   pass, 4 or 5 to stop with result 1 or 0. At most the table's limit of passes run. */
s32 moby_state_table_run(struct Moby *moby, MobyStateTable *table) {
    s32 passes = 0;
    s32 result = 0;

    while (passes < table->unk_10) {
        if (table->unk_04 != 0 && table->unk_04[moby->behavior] != 0) {
            while (passes < table->unk_10) {
                result = table->unk_04[moby->behavior](moby);
                switch (result) {
                case 4:
                    return 1;
                case 5:
                    return 0;
                case 2:
                    passes++;
                    continue;
                }
                break;
            }
            if (result == 3) {
                passes++;
                continue;
            }
        }
        if (table->unk_0C == 0 || table->unk_0C[moby->state] == 0) {
            return 1;
        }
        while (passes < table->unk_10) {
            result = table->unk_0C[moby->state](moby);
            switch (result) {
            case 4:
                return 1;
            case 5:
                return 0;
            case 2:
                passes++;
                continue;
            }
            break;
        }
        if (result != 3) {
            break;
        }
        passes++;
    }
    return 1;
}
/* localdecomp:end func_L04_004C1158 */
