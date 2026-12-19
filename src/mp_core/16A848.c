#include "structs/mp_dme_transport.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016A848();
/* --- end of declarations from other files --- */

/* The shutdown entry at 0xC of the address operations. */
typedef struct {
    u8 pad00[0xC];
    void (*shutdown)(void);
} AddressShutdownOps;

extern AddressOps *D_001A1B6C;
extern u32 D_001A2AA8;
extern u32 D_001A2AAC;
extern void *D_001A2AB0;
extern void *D_001A2AB4;
extern u32 D_001A2AB8;
extern s32 D_001A2ABC;
extern ClientApi *D_001A1DE0;
extern DmeLock D_001D7E18;
extern s32 func_0016A6F8(void);
extern void func_0016A738(void);
extern void func_0016C468(s32);
extern s32 func_0016B5C8(void);
extern s32 func_001521C0(void *);
extern s32 func_001529B0(DmeLock *lock);

/* localdecomp:start func_0016A848 */
s32 func_0016A848(void)
{
    u32 index = 0;
    s32 result;

    result = func_0016A6F8();
    if (result != 0) {
        return result;
    }
    if (D_001A2AA8 == 1) {
        for (; index < D_001A2AAC; index++) {
            func_0016C468(index);
        }
        func_0016B5C8();
        ((AddressShutdownOps *)D_001A1B6C)->shutdown();
        if (D_001A2AB0 != 0) {
            func_001521C0(&D_001A2AB0);
        }
        D_001A2AB0 = 0;
        D_001A2AAC = 0;
        if (D_001A2AB4 != 0) {
            func_001521C0(&D_001A2AB4);
            D_001A2AB8 = 0;
        }
        if (D_001A1DE0 != 0) {
            D_001A1DE0->stopSecond(0);
        }
    }
    D_001A2AA8--;
    func_0016A738();
    if (D_001A2AA8 == 0) {
        D_001A2ABC = 0;
        if (func_001529B0(&D_001D7E18) != 0) {
            return 0x1A;
        }
    }
    return 0;
}
/* localdecomp:end func_0016A848 */
