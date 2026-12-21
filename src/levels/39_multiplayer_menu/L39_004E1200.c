#include "common.h"

/* localdecomp:start func_L39_004E1200 */
extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);
extern void func_L39_004E1268(void *);
extern void func_L39_004BEF28(void *);
extern char D_L39_00477278[];

/* evp_pkey_free: Drop a reference to key. On final release destroy the algorithm data and free
 * the wrapper. */
void func_L39_004E1200(void *key) {
    if (key == 0) {
        return;
    }
    if (func_L39_004BECF0((u8 *)key + 8, -1, 0xA, D_L39_00477278, 0xF2) > 0) {
        return;
    }
    func_L39_004E1268(key);
    func_L39_004BEF28(key);
}
/* localdecomp:end func_L39_004E1200 */

/* localdecomp:start func_L39_004E1268 */
extern void func_L39_004EA410(s32);
extern void func_L39_004DDA88(s32);
extern void func_L39_004DD250(s32);

typedef struct EvpPkeyFreeDataView_004E1268 {
    s32 type;
    s32 original_type;
    s32 references;
    s32 data;
} EvpPkeyFreeDataView_004E1268;

/* evp_pkey_free_data: Dispatch the destructor for the RSA, DSA or DH data in wrapper. */
void func_L39_004E1268(void *wrapper) {
    EvpPkeyFreeDataView_004E1268 *key = wrapper;
    switch (key->type) {
    case 6:
    case 0x13:
        func_L39_004EA410(key->data);
        break;
    case 0x42:
    case 0x46:
    case 0x71:
    case 0x74:
        func_L39_004DDA88(key->data);
        break;
    case 0x1C:
        func_L39_004DD250(key->data);
        break;
    }
}
/* localdecomp:end func_L39_004E1268 */
