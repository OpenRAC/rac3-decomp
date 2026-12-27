#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
} GuberOwnedPoolsInitObject;


/* localdecomp:start func_L39_0061E0A8 */
/* Always returns 0; probably an empty method of a guber vtable. */
s32 func_L39_0061E0A8(void) {
    return 0;
}
/* localdecomp:end func_L39_0061E0A8 */

/* localdecomp:start func_L39_0061E0B0 */
/* Returns whether the word of the object equals `value`. */
s32 func_L39_0061E0B0(GuberOwnedPoolsInitObject *object, s32 value) {
    return object->unk_18 == value;
}
/* localdecomp:end func_L39_0061E0B0 */

/* localdecomp:start func_L39_0061E0C0 */
extern void guber_owned_pool_init_type0(s32);
extern void guber_owned_pool_init_type1(s32);
extern void guber_owned_pool_init_type2(s32);
extern void guber_owned_pool_init_type3(s32);
extern void guber_owned_pool_init_type4(s32);
extern void guber_owned_pool_init_type5(s32);
extern void guber_owned_pool_init_type6(s32);
extern void guber_owned_pool_init_type7(s32);

/* Initializes the 8 owned-record pools, one per guber type. */
void guber_owned_pools_init(void) {
    guber_owned_pool_init_type0(0);
    guber_owned_pool_init_type1(1);
    guber_owned_pool_init_type2(2);
    guber_owned_pool_init_type3(3);
    guber_owned_pool_init_type4(4);
    guber_owned_pool_init_type5(5);
    guber_owned_pool_init_type6(6);
    guber_owned_pool_init_type7(7);
}
/* localdecomp:end func_L39_0061E0C0 */
