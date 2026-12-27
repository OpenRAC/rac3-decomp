#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/model_viewer_stop.h"
#include "structs/ui_types.h"
#include "structs/gui.h"


/* declared by functions of L01_00499C80.c, which this file was cut from */
extern s32 gui_slot_release(s32);
extern void disc_read_update(s32);
extern void *image_loader_get(s32);
extern void buffer_pool_release(s32);

/* localdecomp:start func_L01_0049B008 */
extern s32 level_occlusion_mode;
extern s32 model_viewer_picture_buffer;
extern void disc_read_update(s32 a0);
extern void buffer_pool_release(s32 a0);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u8 *unk_04;
} ModelViewerStopLoader;

/* Stop callback of the model viewer: releases GUI slots 16 and 17 and the image loader, waits
   for the disc and returns the pooled buffer. */
void model_viewer_stop(void) {
    ModelViewerStopLoader *loader;
    ((s32 (*)(s32 a0))gui_slot_release)(16);
    ((s32 (*)(s32 a0))gui_slot_release)(17);
    level_occlusion_mode = 2;
    loader = ((u8 * (*)(s32 a0))image_loader_get)(0);
    (((struct ImageLoaderMethods *) loader->unk_04)->disable)(loader);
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
