#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005ABFE8 */
/* from rac2-decomp's func_002A0300 */
__asm__(".extern D_L39_0024BF58, 16");
extern void packet_set_gs_register(s32, unsigned long);
extern void mp_flush_cache(s32);
extern void moby_restore_scratch_table(void);
extern void moby_save_scratch_table(void);
extern s32 func_L39_005B25C8(void *, void *, s32, s32);
extern char *D_L39_0024BF58;
extern s32 D_L39_0024BF58_gp_005ABFE8 __attribute__((section(".sdata")));

/* Appends an object's draw packets to the render packet list: sets the pixel test register, lets
   func_L39_005B25C8 write at the list pointer, then moves the pointer back one quadword. */
void tex_upload_object_textures(void *object, s32 mode)
{
    packet_set_gs_register(0x47, 0x5360B);
    mp_flush_cache(0);
    moby_restore_scratch_table();
    D_L39_0024BF58_gp_005ABFE8 = func_L39_005B25C8(object, D_L39_0024BF58, mode, 0);
    moby_save_scratch_table();
    D_L39_0024BF58 -= 0x10;
}
/* localdecomp:end func_L39_005ABFE8 */
