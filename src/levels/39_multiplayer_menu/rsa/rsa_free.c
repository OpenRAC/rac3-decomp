#include "common.h"

/* localdecomp:start func_L39_004EA410 */
typedef struct RsaFreeView_004EA410 {
    char _p0[0x4];
    void *attrs;
    char _p8[0x4];
    void *ctx;
    char references[0x8];
    void *extra;
} RsaFreeView_004EA410;
extern char D_L39_00477538[];
extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);
extern void func_L39_004BEF28(void *);
extern void func_L39_004E2D68(void *);
extern void func_L39_004E47F8(void *);

/* rsa_free: Drop a reference to rsa and release its method context, attributes and extra data on
 * final release. */
void func_L39_004EA410(RsaFreeView_004EA410 *rsa) {
    if (rsa == 0) {
        return;
    }
    if (func_L39_004BECF0(rsa->references, -1, 9, D_L39_00477538, 0xDB) > 0) {
        return;
    }
    if (rsa->ctx != 0) {
        func_L39_004E2D68(rsa->ctx);
    }
    if (rsa->attrs != 0) {
        func_L39_004E47F8(rsa->attrs);
    }
    if (rsa->extra != 0) {
        func_L39_004BEF28(rsa->extra);
    }
    func_L39_004BEF28(rsa);
}
/* localdecomp:end func_L39_004EA410 */

/* localdecomp:start func_L39_004EA4A8 */
extern void *(*D_L39_0046D3AC[])(void);
extern void *func_L39_005059C0(void *);

/* rsa_new: Return a new RSA wrapper using the registered method factory or null on failure. */
void *func_L39_004EA4A8(void) {
    return func_L39_005059C0(D_L39_0046D3AC[0]());
}
/* localdecomp:end func_L39_004EA4A8 */

LINKER_REMNANT("asm/levels", func_L39_004EA4D8);

/* localdecomp:start func_L39_004EA4E0 */
typedef struct {
    char _p0[0xC];
    s32 data;
    s32 length;
} KeyAttribute_004EA4E0;
typedef struct {
    char _p0[4];
    void *attrs;
} RsaKey_004EA4E0;
extern s32 func_L39_004E4AE8(void *container, u32 category, u32 key, s32 *cursor, KeyAttribute_004EA4E0 **output, u32 flags);

/* rsa_get_param: Read parameter id from rsa. Fill optional data and length outputs or clear them
 * if absent. Return zero in either case. */
s32 func_L39_004EA4E0(RsaKey_004EA4E0 *rsa, u32 id, s32 *data, s32 *length) {
    KeyAttribute_004EA4E0 *record;

    func_L39_004E4AE8(rsa->attrs, 0x10, id, 0, &record, 0);
    if (record != 0) {
        if (data != 0) {
            *data = record->data;
        }
        if (length != 0) {
            *length = record->length;
        }
        return 0;
    }
    if (data != 0) {
        *data = 0;
    }
    if (length != 0) {
        *length = 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004EA4E0 */
