#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/camera_types.h"
#include "structs/ui_types.h"


/* localdecomp:start func_L01_0049A2F0 */
extern CameraHelpDiscToc disc_toc[];
extern void *camera_help_image_buffer_a;
extern void *camera_help_image_buffer_b;
extern void *buffer_pool_take(s32);
extern void *image_loader_get(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
/* Takes two pooled buffers and configures image loader 0 with them and the image table at
   `disc_toc` +0x5628. */
void camera_help_image_loader_start(void) {
    camera_help_image_buffer_a = buffer_pool_take(0);
    camera_help_image_buffer_b = buffer_pool_take(0);
    image_loader_configure(image_loader_get(0), (s32)camera_help_image_buffer_a, (s32)camera_help_image_buffer_b, disc_toc->unk_4954, (s32)disc_toc->fX);
}
/* localdecomp:end func_L01_0049A2F0 */
