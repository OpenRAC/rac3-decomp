#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F4C98 */
extern s32 pool_alloc(void *, void *, s32);
extern s32 entry_list_append(void *, void *, void *);

/* param_size_create: Creates a 4-byte parameter holding a size. The value must be at most 0x400, otherwise 0x201 is returned.
 * Parameters: key, ctx (pool context), size (pointer to the value). Returns 0 or an error code. */
s32 param_size_create(void *key, void *ctx, u32 *size) {
    u32 *value;
    s32 err;

    if (*size > 0x400) {
        return 0x201;
    }
    err = pool_alloc(ctx, &value, 4);
    if (err != 0) {
        return err;
    }
    *value = *size;
    return entry_list_append(ctx, key, value);
}
/* localdecomp:end func_L39_004F4C98 */

LINKER_REMNANT("asm/levels", func_L39_004F4D18);

/* localdecomp:start func_L39_004F4D20 */
typedef struct {
    u32 f0;
    u32 f4;
    s32 f8;
} ParamTriple;
extern s32 pool_alloc(void *, void *, s32);
extern s32 entry_list_append(void *, void *, void *);

/* param_triple_create: Creates a 0x10-byte parameter of three numbers: the first must be at most 0x10, the second at most 0xFF and the third exactly 0x20, otherwise 0x21D is returned.
 * Parameters: key, ctx (pool context), values. Returns 0 or an error code. */
s32 param_triple_create(void *key, void *ctx, ParamTriple *values) {
    ParamTriple *copy;
    s32 err;

    if (values->f0 > 0x10 || values->f4 > 0xFF || values->f8 != 0x20) {
        return 0x21D;
    }
    err = pool_alloc(ctx, &copy, 0x10);
    if (err != 0) {
        return err;
    }
    copy->f0 = values->f0;
    copy->f4 = values->f4;
    copy->f8 = values->f8;
    return entry_list_append(ctx, key, copy);
}
/* localdecomp:end func_L39_004F4D20 */

LINKER_REMNANT("asm/levels", func_L39_004F4DD8);

/* localdecomp:start func_L39_004F4DE0 */
extern s32 pool_alloc(void *, void *, s32);
extern s32 entry_list_append(void *, void *, void *);

/* param_length20_create: Creates an 8-byte parameter from a number that must be exactly 0x14 (20), otherwise 0x21D is returned.
 * Parameters: key, ctx (pool context), value (pointer). Returns 0 or an error code. */
s32 param_length20_create(void *key, void *ctx, s32 *value) {
    s32 *buf;
    s32 length = *value;
    s32 err;
    if (length != 0x14) {
        return 0x21D;
    }
    err = pool_alloc(ctx, &buf, 8);
    if (err != 0) {
        return err;
    }
    *buf = length;
    return entry_list_append(ctx, key, buf);
}
/* localdecomp:end func_L39_004F4DE0 */
