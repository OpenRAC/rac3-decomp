#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F5C40 */
extern u8 buffer_wipe_and_free_callback[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ void *unk_08;
} InstallFreeMethodBData;


/*
 * Stores the address `buffer_wipe_and_free_callback` at +8 of p and returns 0 (installs a method
 * pointer).
 */
s32 install_free_method_b(InstallFreeMethodBData *p) {
    p->unk_08 = buffer_wipe_and_free_callback;
    return 0;
}
/* localdecomp:end func_L39_004F5C40 */
