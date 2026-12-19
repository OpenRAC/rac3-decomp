#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012A170 */
typedef struct {
    void *pkt;
    s32 rpc_id;
    s32 sema;
    u8 pad[0x8];
    s32 buff;
    s32 gp;
    void *end_func;
    void *end_param;
    s32 server;
} Cd_122810;
extern s32 func_00127108(s32);

s32 func_0012A170(void *cd, s32 fno, s32 mode, void *send, s32 ssize, void *recv, s32 rsize,
                  void *end_func, void *end_param, s32 noretry) {
    s32 i;
    s32 delay;
    s32 res;

    delay = 1;
    i = 0;
    do {
        res = func_00129E18((Cd_122810 *)cd, fno, mode, send, ssize, recv, rsize, end_func, end_param) < 0;
        if (!res) {
            break;
        }
        if (noretry) {
            break;
        }
        func_00127108(delay * 1000);
        if (delay < 0x7F) {
            delay *= 2;
        }
        i++;
    } while (i < 0x65);
    return res;
}
/* localdecomp:end func_0012A170 */
