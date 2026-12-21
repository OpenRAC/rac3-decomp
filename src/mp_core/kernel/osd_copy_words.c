#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void osd_init_compatibility(void);
/* --- end of declarations from other files --- */

/* osd_set_entry: Register a console settings entry by number and address. */
ASM_FUNC("asm/mp_core/handwritten", func_0012D028);
/* osd_copy_support: Copy console settings support code from source to destination for the
 * specified byte count. */
ASM_FUNC("asm/mp_core/handwritten", func_0012D038);

/* localdecomp:start osd_copy_words */
/* osd_copy_words: Copy the whole words of the console settings block from source to
 * destination. Return zero. */
s32 osd_copy_words(s32 *destination, s32 *source, u32 bytes) {
    u32 index = 0;
    bytes >>= 2;
    if (bytes != 0) {
        do {
            s32 word = source[0];
            index++;
            source++;
            destination[0] = word;
            destination++;
        } while (index < bytes);
    }
    return 0;
}
/* localdecomp:end osd_copy_words */

/* osd_resolve_entry: Return the console settings handler address for the requested entry. */
ASM_FUNC("asm/mp_core/handwritten", func_0012D080);

/* localdecomp:start osd_needs_compatibility */
extern void func_00126310(s32 *);
extern void func_00126300(s32 *);
/* osd_needs_compatibility: Temporarily set bit 13 in the console settings and restore the
 * original word. Return one if the three bit field reads back as zero. */
s32 osd_needs_compatibility(void) {
    s32 original;
    u32 probe;
    func_00126310(&original);
    probe = (original & 0xFFFF1FFF) | 0x2000;
    func_00126300(&probe);
    func_00126310(&probe);
    func_00126300(&original);
    return ((probe >> 13) & 7) == 0;
}
/* localdecomp:end osd_needs_compatibility */

/* localdecomp:start osd_init_compatibility */
typedef struct { u32 number; u32 handler; } SettingsEntry_124CB8;
extern SettingsEntry_124CB8 mp_osd_entries[3];
extern u8 mp_osd_support_block[];
extern void func_0012D028(u32, u32);
extern void func_0012D038(u32, void *, s32);
extern u32 func_0012D080(u32);
extern void func_001264E0(s32);
/* osd_init_compatibility: Install the console settings support block only when the field
 * probe fails to stick. Flush the caches before registering its handlers. */
void osd_init_compatibility(void) {
    u32 index;
    SettingsEntry_124CB8 *entry;
    if (osd_needs_compatibility() == 0) {
        return;
    }
    func_0012D028(mp_osd_entries[0].number, mp_osd_entries[0].handler);
    func_0012D038(0x80074000, mp_osd_support_block, 0x7A8);
    func_001264E0(0);
    func_001264E0(2);
    func_0012D028(mp_osd_entries[1].number, mp_osd_entries[1].handler);
    for (index = 2, entry = &mp_osd_entries[2]; index < 3; index++, entry++) {
        func_0012D028(entry->number, func_0012D080(entry->number));
    }
}
/* localdecomp:end osd_init_compatibility */
TEXT_FILL(1);
