#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x5628 - 0x4958];
    u8 fX[1];
} CameraHelpDiscToc;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
} CameraHelpEntry;
typedef struct {
    s32 id;
    s32 pad[3];
} Ent_497BC8;
typedef struct { s32 a; s32 b; s32 c; s32 d; } ModelViewerEntry;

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
    image_loader_configure(image_loader_get(0), (s32)camera_help_image_buffer_a, (s32)camera_help_image_buffer_b, disc_toc->f4954, (s32)disc_toc->fX);
}
/* localdecomp:end func_L01_0049A2F0 */
