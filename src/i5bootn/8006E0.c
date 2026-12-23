#include "common.h"
#include "names/i5bootn.h"
#include "names/variants/i5bootn/8006e0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 800488.c's earlier functions (tools/port_from_us.py) */
typedef struct {
    u32 *dst;
    u32 size;
    u32 pad8;
    u32 entry;
} LauncherPayloadRecord;
extern u8 launcher_unpack_buffer[];
extern u8 launcher_packed_payload[];
extern void func_00800160(void *, void *);
extern void func_008026F0(void);
extern u32 launcher_load_payload(void);

ASM_FUNC("asm/handwritten", func_008006E0);
