#include "common.h"

/* localdecomp:start func_L39_004DD250 */
typedef struct DhFreeView_004DD250 {
    char _p0[0x4];
    void *params;
    char _p8[0x4];
    void *ctx;
    char references[1];
} DhFreeView_004DD250;
extern char D_L39_00476270[];
extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);
extern void func_L39_004BEF28(void *);
extern void func_L39_004E2D68(void *);
extern void func_L39_004E47F8(void *);

/* dh_free: Drop one DH reference and release the context, parameter store and object on the last
 * reference. */
void func_L39_004DD250(DhFreeView_004DD250 *dh) {
    if (dh == 0) {
        return;
    }
    if (func_L39_004BECF0(dh->references, -1, 0x17, D_L39_00476270, 0x70) > 0) {
        return;
    }
    if (dh->ctx != 0) {
        func_L39_004E2D68(dh->ctx);
    }
    if (dh->params != 0) {
        func_L39_004E47F8(dh->params);
    }
    func_L39_004BEF28(dh);
}
/* localdecomp:end func_L39_004DD250 */

/* localdecomp:start func_L39_004DD2D8 */
typedef struct DhParameter_004DD2D8 {
    s32 group;
    s32 id;
    s32 kind;
    u8 *data;
    s32 len;
} DhParameter_004DD2D8;
typedef struct DhKey_004DD2D8 {
    s32 reserved;
    void *store;
} DhKey_004DD2D8;
extern s32 func_L39_004E4AE8(void *container, u32 category, u32 key, s32 *cursor, DhParameter_004DD2D8 **output, u32 flags);

/* dh_size: Return the byte width of the DH modulus excluding a leading sign byte, or zero if
 * unavailable. */
u32 func_L39_004DD2D8(void *dh) {
    DhParameter_004DD2D8 *modulus;
    s32 length = 0;

    if (func_L39_004E4AE8(((DhKey_004DD2D8 *)dh)->store, 0x12, 1, 0, &modulus, 0) == 0) {
        length = modulus->len;
        if (length > 0 && modulus->data[0] == 0) {
            length--;
        }
    }
    return length;
}
/* localdecomp:end func_L39_004DD2D8 */
