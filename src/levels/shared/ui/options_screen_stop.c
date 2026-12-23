#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/options_screen_stop.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w12;
} CollectionItemText;
typedef struct OptionsImageLoaderVtable { u8 p0[12]; void (*f12)(void *); } OptionsImageLoaderVtable;
typedef struct OptionsImageLoader { u8 p0[4]; OptionsImageLoaderVtable *vt; } OptionsImageLoader;
typedef struct MissionImageLoader MissionImageLoader;
typedef struct {
    void *pad0[3];
    void (*fn)(MissionImageLoader *);
} MissionImageLoaderVtable;
struct MissionImageLoader {
    s32 pad0;
    MissionImageLoaderVtable *vtbl;
};
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F30 - 0x4958];
    u8 f6F30[1];
} MissionDiscTableView;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct {
    s32 w0;
    void (*fn)(u32);
    s32 w8;
} OptionsScreenRow;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;

/* declared by functions of L01_0048B738.c, which this file was cut from */
extern void disc_read_update(s32);

/* localdecomp:start func_L01_00490370 */
extern s32 gui_slot_release(s32);
extern void options_screen_images_free(void);
extern void disc_read_update(s32);

/* Stop callback of the options screen: releases GUI slots 16, 17 and 20, releases the image
   loader's buffers and waits for disc work. */
void options_screen_stop(void) {
    gui_slot_release(16);
    gui_slot_release(17);
    gui_slot_release(20);
    options_screen_images_free();
    disc_read_update(1);
}
/* localdecomp:end func_L01_00490370 */

/* localdecomp:start func_L01_004903B0 */
extern void pause_menu_screen_draw_empty();

/* Pre-draw callback of the options screen; only calls the shared pause-menu one, which is empty. */
void options_screen_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_004903B0 */

/* localdecomp:start func_L01_004903D0 */
extern void pause_menu_screen_post_draw();

/* Post-draw callback of the options screen; only calls the shared pause-menu one. */
void options_screen_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_004903D0 */
