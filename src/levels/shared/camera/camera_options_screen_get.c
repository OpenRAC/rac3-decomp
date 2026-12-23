#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct { u8 b[16]; } PauseOptionsScreenTable;

/* localdecomp:start func_L39_005E94F8 */
extern void camera_options_screen_start(void);
extern void options_screen_stop(void);
extern void camera_options_screen_update(void *);
extern void func_L01_0047ECB0_005E94F8(void);
extern void func_L01_0047ECB8_005E94F8(void);
extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern s32 camera_options_screen_ready_0;
extern s32 camera_options_screen_ready_1;
extern s32 camera_options_screen_ready_2;
extern s32 camera_options_screen_ready_3;
extern s32 camera_options_screen_record_0[2];
extern s32 camera_options_screen_record_1[2];
extern s32 camera_options_screen_record_2[2];
extern s32 camera_options_screen_record_3[2];
extern PauseOptionsScreenTable camera_options_screen_table[];
/* Returns the camera options screen record of one GUI context (0 to 3), constructing all four on
   first use. */
s32 camera_options_screen_get(s32 context) {
    PauseOptionsScreenTable screens;
    if (camera_options_screen_ready_0 == 0) {
        gui_screen_init(camera_options_screen_record_0, (s32)camera_options_screen_start, (s32)options_screen_stop, (s32)camera_options_screen_update, (s32)func_L01_0047ECB0_005E94F8, (s32)func_L01_0047ECB8_005E94F8);
        camera_options_screen_ready_0 = 1;
    }
    if (camera_options_screen_ready_1 == 0) {
        gui_screen_init(camera_options_screen_record_1, (s32)camera_options_screen_start, (s32)options_screen_stop, (s32)camera_options_screen_update, (s32)func_L01_0047ECB0_005E94F8, (s32)func_L01_0047ECB8_005E94F8);
        camera_options_screen_ready_1 = 1;
    }
    if (camera_options_screen_ready_2 == 0) {
        gui_screen_init(camera_options_screen_record_2, (s32)camera_options_screen_start, (s32)options_screen_stop, (s32)camera_options_screen_update, (s32)func_L01_0047ECB0_005E94F8, (s32)func_L01_0047ECB8_005E94F8);
        camera_options_screen_ready_2 = 1;
    }
    if (camera_options_screen_ready_3 == 0) {
        gui_screen_init(camera_options_screen_record_3, (s32)camera_options_screen_start, (s32)options_screen_stop, (s32)camera_options_screen_update, (s32)func_L01_0047ECB0_005E94F8, (s32)func_L01_0047ECB8_005E94F8);
        camera_options_screen_ready_3 = 1;
    }
    screens = camera_options_screen_table[0];
    return *(s32 *)(screens.b + (context << 2));
}
/* localdecomp:end func_L39_005E94F8 */
