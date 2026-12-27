#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_005782F0 */
__asm__(".extern D_001FC48C, 16");
__asm__(".extern D_L39_00240460, 16");
extern struct MpDiscDirectory mp_disc_directory;
extern char level_toc_buffer_mp[];
extern int mp_boot_image_vram[];
extern long mp_boot_image_tex0_l39;
extern int disc_read(char *, int, int);
extern void load_pif_as_psmt8_h(char *, long *, int, int);

/* from rac2-decomp's func_0026FE48 */
void mp_boot_image_load(void)
{
    long local[4];
    char *data = level_toc_buffer_mp;
    disc_read(data, mp_disc_directory.offset + mp_disc_directory.base_64C, mp_disc_directory.count);
    load_pif_as_psmt8_h(data, local, mp_boot_image_vram[0], 0x3FFC00);
    mp_boot_image_tex0_l39 = local[0];
}
/* localdecomp:end func_L39_005782F0 */
