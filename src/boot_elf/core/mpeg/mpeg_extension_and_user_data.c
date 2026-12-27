#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_extension_and_user_data.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mpeg_extension_and_user_data();
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot_00133C58(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
int mpeg_get_bits_001345A8(void *s, int n);

/* localdecomp:start func_001349F8 */
/* libmpeg: walk the extension and user data start codes (0x1B5 / 0x1B2); 2.9-ee-991111 */

extern void mpeg_byte_align_boot_001349F8(MpegExtensionState *);
extern void mpeg_skip_start_code_boot_001349F8(MpegExtensionState *);
extern void mpeg_skip_header_bits_boot_001349F8(MpegExtensionState *, s32);
extern s32 mpeg_peek_bits_boot_001349F8(MpegExtensionState *, s32);
extern u32 mpeg_get_bits_001349F8(MpegExtensionState *, s32);
extern u8 mpeg_extension_handlers_boot[];

/* Moves to the next start code: byte aligns, then skips bytes until the next 24 bits are 1,
   unless decoding is aborted. */
static __inline__ void next_1349F8(MpegExtensionState *dec) {
    mpeg_byte_align_boot_001349F8(dec);
    while (mpeg_peek_bits_boot_001349F8(dec, 0x18) != 1) {
        if (dec->unk_878 != 0) {
            break;
        }
        mpeg_skip_header_bits_boot_001349F8(dec, 8);
    }
}

/* Consumes the extension and user data sections that follow a header, passing each extension to
   the handler chosen by its 4-bit identifier and ignoring user data. */
void mpeg_extension_and_user_data(MpegExtensionState *dec) {
    MpegExtensionHandlers handlers = *(MpegExtensionHandlers *)mpeg_extension_handlers_boot;
    s32 code;

    next_1349F8(dec);
    while ((code = mpeg_peek_bits_boot_001349F8(dec, 0x20)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            u32 extension_id;
            mpeg_skip_start_code_boot_001349F8(dec);
            extension_id = mpeg_get_bits_001349F8(dec, 4);
            extension_id = extension_id > 10 ? 0 : extension_id;
            handlers.f[extension_id](dec);
            next_1349F8(dec);
        } else {
            mpeg_skip_start_code_boot_001349F8(dec);
            next_1349F8(dec);
        }
    }
}
/* localdecomp:end func_001349F8 */
