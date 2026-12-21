#include "common.h"

/* localdecomp:start func_L39_004DEA00 */
extern void *func_L39_00505058(void *);
extern void *func_L39_004E0B10(void *);
extern void *func_L39_004E0BC8(void *);
extern s32 func_L39_004E0490(void *, s32, void *);
/* evp_add_cipher: Register cipher under its short and long names. Return zero on failure or the
 * final registration result. */
s32 func_L39_004DEA00(void *cipher)
{
    void *nid = func_L39_00505058(cipher);
    if (func_L39_004E0490(func_L39_004E0B10(nid), 2, cipher) == 0) {
        return 0;
    }
    return func_L39_004E0490(func_L39_004E0BC8(nid), 2, cipher);
}
/* localdecomp:end func_L39_004DEA00 */

/* localdecomp:start func_L39_004DEA68 */
extern void *func_L01_00516000(void *);
extern void *func_L01_004CC750(void *);
extern void *func_L39_004E0B10(void *);
extern void *func_L39_004E0BC8(void *);
extern s32 func_L39_004E0490(void *, s32, void *);

/* evp_add_digest: Register both names of digest and any distinct key type aliases. Return zero
 * on failure or the final registration result. */
s32 func_L39_004DEA68(void *digest) {
    void *nid;
    void *short_name;
    void *alias_nid;
    s32 status;

    nid = func_L01_00516000(digest);
    short_name = func_L39_004E0B10(nid);
    if (func_L39_004E0490(short_name, 1, digest) == 0) {
        return 0;
    }
    status = func_L39_004E0490(func_L39_004E0BC8(nid), 1, digest);
    if (status == 0) {
        return 0;
    }
    alias_nid = func_L01_004CC750(digest);
    if (nid != alias_nid && alias_nid != 0) {
        if (func_L39_004E0490(func_L39_004E0B10(alias_nid), 0x8001, short_name) == 0) {
            return 0;
        }
        status = func_L39_004E0490(func_L39_004E0BC8(alias_nid), 0x8001, short_name);
    }
    return status;
}
/* localdecomp:end func_L39_004DEA68 */
