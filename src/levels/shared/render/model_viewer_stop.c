#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/model_viewer_stop.h"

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

/* declared by functions of L01_00499C80.c, which this file was cut from */
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 gui_slot_release(s32);
extern void disc_read_update(s32);
extern void *image_loader_get(s32);
extern void buffer_pool_release(s32);

/* localdecomp:start func_L01_0049B008 */
extern void *image_loader_get(s32);
extern s32 gui_slot_release(s32);
extern s32 level_occlusion_mode;
extern s32 model_viewer_picture_buffer;
extern void disc_read_update(s32 a0);
extern void buffer_pool_release(s32 a0);
/* Stop callback of the model viewer: releases GUI slots 16 and 17 and the image loader, waits
   for the disc and returns the pooled buffer. */
void model_viewer_stop(void) {
    u8 *loader;
    ((s32 (*)(s32 a0))gui_slot_release)(16);
    ((s32 (*)(s32 a0))gui_slot_release)(17);
    level_occlusion_mode = 2;
    loader = ((u8 * (*)(s32 a0))image_loader_get)(0);
    (*(void (**)(u8 *))(*(u8 **)(loader + 4) + 12))(loader);
    disc_read_update(1);
    buffer_pool_release(model_viewer_picture_buffer);
    disc_read_update(1);
}
/* localdecomp:end func_L01_0049B008 */

/* localdecomp:start func_L01_0049B068 */
extern void pause_menu_screen_draw_empty();
 
/* Pre-draw callback of the model viewer; the routine it calls is empty. */
void model_viewer_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_0049B068 */
