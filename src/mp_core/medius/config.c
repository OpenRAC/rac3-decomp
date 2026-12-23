#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start medius_copy_server_names */
typedef struct {
    u8 bytes[64];
} MediusNetworkString;

extern MediusNetworkString medius_server_name;
extern MediusNetworkString medius_server_domain;

/* medius_copy_server_names: Copy the two 64-byte network strings to name and domain for DME
 * setup. Return 0. */
s32 medius_copy_server_names(MediusNetworkString *name, MediusNetworkString *domain) {
    *name = medius_server_name;
    *domain = medius_server_domain;
    return 0;
}
/* localdecomp:end medius_copy_server_names */
LINKER_REMNANT("asm/mp_core/remnants", func_00183D00);
