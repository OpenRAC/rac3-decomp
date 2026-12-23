#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_004C1158 */
typedef struct StateTableMoby { u8 p0[0x20]; u8 f20; u8 p21[0x74]; u8 f95; } StateTableMoby;
typedef s32 (*F_004C1158)(StateTableMoby *);
typedef struct { u8 p0[4]; F_004C1158 *f4; u8 p8[4]; F_004C1158 *fC; s32 f10; } MobyStateTable;

/* Runs a table-driven class for one frame: the handler for the AI mode (byte +0x95), then the
   handler for the state (byte +0x20). Handlers return 2 to run again, 3 to restart with the next
   pass, 4 or 5 to stop with result 1 or 0. At most the table's limit of passes run. */
s32 moby_state_table_run(StateTableMoby *moby, MobyStateTable *table) {
    s32 passes = 0;
    s32 result = 0;

    while (passes < table->f10) {
        if (table->f4 != 0 && table->f4[moby->f95] != 0) {
            while (passes < table->f10) {
                result = table->f4[moby->f95](moby);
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
        if (table->fC == 0 || table->fC[moby->f20] == 0) {
            return 1;
        }
        while (passes < table->f10) {
            result = table->fC[moby->f20](moby);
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
