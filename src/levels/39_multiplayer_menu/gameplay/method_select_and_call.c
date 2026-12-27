#include "common.h"
#include "names/levels/level_39.h"
#include "structs/crypto_types.h"


/* localdecomp:start func_L39_004FCD58 */
typedef struct ModulusContext ModulusContext;
typedef struct {
    u8 pad0[0x18];
    void (*unk_18)(ModulusContext *, s32, s32, s32, s32);
} ModulusMethodTable;
struct ModulusContext {
    /* 0x00 */ ModulusMethodTable *unk_00;
};
typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ ModulusMethodTable *(*unk_0C)(void);
} ModulusMethodProvider;
extern ModulusMethodProvider *crypto_get_globals(void);
extern s32 BN_num_bits(s32);
extern ModulusMethodTable *(*range_table_lookup(s32, s32))(void);

/*
 * Calls method +0x18 of an object (obj, a1, a2, a3, a4). When a2 is 1, the object already has a
 * method table and a3 bit 0 is clear, it first replaces the method table: it looks up an
 * implementation by the bit length of a1 (`range_table_lookup` with 2) and falls back to the
 * default one. Parameters: obj the object, a1 a big number, a2, a3, a4 pass-through arguments.
 */
void method_select_and_call(ModulusContext *obj, s32 bn, s32 op, s32 flags, s32 arg) {
    ModulusMethodTable *(*default_ctor)(void) = crypto_get_globals()->unk_0C;
    ModulusMethodTable *(*chosen_ctor)(void);

    if (op == 1 && obj->unk_00 != 0 && !(flags & 1)) {
        chosen_ctor = range_table_lookup(BN_num_bits(bn), 2);
        if (chosen_ctor != 0) {
            obj->unk_00 = chosen_ctor();
        } else {
            obj->unk_00 = default_ctor();
        }
    }
    obj->unk_00->unk_18(obj, bn, op, flags, arg);
}
/* localdecomp:end func_L39_004FCD58 */
