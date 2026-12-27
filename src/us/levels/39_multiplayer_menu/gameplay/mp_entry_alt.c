#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_0067A3C8 */
__asm__(".extern D_001E1970_sda, 4");
extern MpEntryAltView D_001E1970_sda[] __attribute__((section(".sdata")));
extern s32 D_001E197C_sda;
extern char mp_entry_alt_argv_first_us[];
extern char mp_entry_alt_argv_third_us[];
extern struct MpEntryAltArgvSecondTemplate mp_entry_alt_argv_second_template_us[];
extern char mp_entry_alt_program_name_us[];
extern void mp_encode_launch_settings_us(char *);
extern void mp_startup_us(char *, s32, MpEntryAltView *);

/* On first use fills a three-string block, then copies a small record and a string (`mp_encode_launch_settings_us`)
 * into a buffer and passes it with a name to `mp_startup_us` with mode 3. */
void mp_entry_alt_us(void) {
    AsciiToCharsetInplaceBView buf;
    MpEntryAltView blk;

    if (D_001E197C_sda == 0) {
        blk.a = mp_entry_alt_argv_first_us;
        blk.c = mp_entry_alt_argv_third_us;
        blk.b = (char *)&buf;
        D_001E197C_sda = 1;
        D_001E1970_sda[0] = blk;
    }
    buf.w = mp_entry_alt_argv_second_template_us[0].w;
    buf.h = mp_entry_alt_argv_second_template_us[0].unk_04;
    mp_encode_launch_settings_us((char *)&buf + 5);
    mp_startup_us(mp_entry_alt_program_name_us, 3, D_001E1970_sda);
}
/* localdecomp:end func_L39_0067A3C8 */
