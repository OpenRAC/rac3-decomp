#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/options_screen_get.h"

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
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/* localdecomp:start func_L01_004910C0 */
extern void options_screen_start(void);
extern void options_screen_stop(void);
extern void options_screen_update(void *);
extern void options_screen_pre_draw(void);
extern void options_screen_post_draw(void);
extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern s32 options_screen_ready_0;
extern s32 options_screen_ready_1;
extern s32 options_screen_ready_2;
extern s32 options_screen_ready_3;
extern s32 options_screen_record_0[2];
extern s32 options_screen_record_1[2];
extern s32 options_screen_record_2[2];
extern s32 options_screen_record_3[2];
extern PauseOptionsScreenTable options_screen_table[];
/* Returns the options screen record of a GUI context (0 to 3), constructing all four on first
   use. */
s32 options_screen_get(s32 context) {
    PauseOptionsScreenTable screens;
    if (options_screen_ready_0 == 0) {
        gui_screen_init(options_screen_record_0, (s32)options_screen_start, (s32)options_screen_stop, (s32)options_screen_update, (s32)options_screen_pre_draw, (s32)options_screen_post_draw);
        options_screen_ready_0 = 1;
    }
    if (options_screen_ready_1 == 0) {
        gui_screen_init(options_screen_record_1, (s32)options_screen_start, (s32)options_screen_stop, (s32)options_screen_update, (s32)options_screen_pre_draw, (s32)options_screen_post_draw);
        options_screen_ready_1 = 1;
    }
    if (options_screen_ready_2 == 0) {
        gui_screen_init(options_screen_record_2, (s32)options_screen_start, (s32)options_screen_stop, (s32)options_screen_update, (s32)options_screen_pre_draw, (s32)options_screen_post_draw);
        options_screen_ready_2 = 1;
    }
    if (options_screen_ready_3 == 0) {
        gui_screen_init(options_screen_record_3, (s32)options_screen_start, (s32)options_screen_stop, (s32)options_screen_update, (s32)options_screen_pre_draw, (s32)options_screen_post_draw);
        options_screen_ready_3 = 1;
    }
    screens = options_screen_table[0];
    return *(s32 *)(screens.b + (context << 2));
}
/* localdecomp:end func_L01_004910C0 */
