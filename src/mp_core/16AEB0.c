#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016AEB0();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0016AEB0 */
/* One of the two channels of an object: two rings and their capacities. */
typedef struct {
    u8 pad00[0x48];
    u32 capacityIn;
    u32 capacityOut;
    DmeRing out;
    DmeRing in;
} Channel_16AEB0;

extern s32 func_0016A6F8(void);
extern void func_0016A738(void);
extern void *func_0016C668(u32);
extern s32 func_00151B00(DmeRing *, u32 *);

s32 func_0016AEB0(u32 id, u32 *usedIn, u32 *usedOut, u32 *loadIn, u32 *loadOut) {
    u32 usedA;
    u32 usedB;
    s32 result = 0;
    s32 status;
    u8 *entry;
    Channel_16AEB0 **channels;
    Channel_16AEB0 *channel;
    u32 i;
    u32 totalIn;
    u32 totalOut;
    u32 sizeIn;
    u32 sizeOut;
    u32 load;

    status = func_0016A6F8();
    if (status != 0) {
        return status;
    }
    entry = func_0016C668(id);
    sizeIn = 0;
    totalIn = 0;
    sizeOut = 0;
    totalOut = 0;
    if (!entry) {
        result = 2;
    } else {
        i = 0;
        channels = (Channel_16AEB0 **)(entry + 0x70);
        for (; i < 2; i++) {
            channel = *channels++;
            if (channel) {
                usedA = 0;
                usedB = 0;
                func_00151B00(&channel->in, &usedA);
                totalIn += usedA;
                sizeIn += channel->capacityIn;
                func_00151B00(&channel->out, &usedB);
                totalOut += usedB;
                sizeOut += channel->capacityOut;
            }
        }
        *usedIn = totalIn;
        *usedOut = totalOut;
        if (sizeIn) {
            load = totalIn * 100 / sizeIn;
            *loadIn = load;
            if (load > 100) {
                *loadIn = 100;
            }
        } else {
            *loadIn = 0;
            result = 1;
        }
        if (sizeOut) {
            load = totalOut * 100 / sizeOut;
            *loadOut = load;
            if (load > 100) {
                *loadOut = 100;
            }
        } else {
            *loadOut = 0;
            result = 1;
        }
    }
    func_0016A738();
    return result;
}
/* localdecomp:end func_0016AEB0 */
