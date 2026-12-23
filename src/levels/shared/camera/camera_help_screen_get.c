#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_help_screen_get.h"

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

/* localdecomp:start func_L01_00499C80 */
extern s32 camera_help_screen_get(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 camera_help_screen_ready;
extern s32 camera_help_screen[2];
extern void camera_help_screen_start();
extern void camera_help_screen_stop();
extern void camera_help_screen_update();
extern void camera_help_screen_pre_draw(void);
extern void camera_help_screen_post_draw();
/* Returns the screen record of the list that depends on the camera option (probably controls
   help), setting it up on first use. */
s32 camera_help_screen_get(void) {
    if (camera_help_screen_ready == 0) {
        gui_screen_init(camera_help_screen, (s32)camera_help_screen_start, (s32)camera_help_screen_stop, (s32)camera_help_screen_update, (s32)camera_help_screen_pre_draw, (s32)camera_help_screen_post_draw);
        camera_help_screen_ready = 1;
    }
    return (s32)camera_help_screen;
}
/* localdecomp:end func_L01_00499C80 */
