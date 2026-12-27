#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


/* declared by functions of L01_004BA278.c, which this file was cut from */
extern struct VendorScreen vendor_screen[];

/* localdecomp:start func_L01_004BC0B8 */
extern u8 vendor_message_format[];
extern void libc_sprintf(s32, u8 *, s32);

/* Copies a message into the vendor's scrolling text line and restarts the scroll from the
   beginning. */
void vendor_set_message(s32 message) {
    struct VendorSetMessageRecord *s = (&vendor_screen);
    libc_sprintf(s->unk_3C, vendor_message_format, message);
    s->unk_64 = 0;
}
/* localdecomp:end func_L01_004BC0B8 */
