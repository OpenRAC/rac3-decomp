#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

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
extern s32 gui_element_set_position(s32, f32, f32);

/* localdecomp:start func_L01_00490FC8 */
extern s32 display_is_50hz[];
extern f32 options_screen_list_left_x;
extern f32 options_screen_list_right_x;
extern f32 options_screen_label_column_width;
__asm__(".extern D_L01_001D8D88, 4");
__asm__(".extern D_L01_001D8D8C, 4");
__asm__(".extern D_L01_001D8D90, 4");
extern s32 gui_element_get_position(s32, f32 *, f32 *);
extern s32 gui_element_set_position(s32, f32, f32);

/* Places the two slider knobs along their bars from the settings at +0xC and +0x10 (0 to 1024,
   probably volumes). */
void options_screen_place_sliders(void) {
    f32 knobs[4];
    f32 first_fraction;
    f32 second_fraction;
    f32 bar_start;
    f32 bar_span;
    f32 knob_start;
    f32 first_offset;
    f32 second_offset;
    f32 knob_width;
    f32 first_x;
    f32 second_x;
    f32 zero;

    zero = 0.0f;
    knob_width = 0.008f;
    first_fraction = (f32)display_is_50hz[3] * 0.0009765625f;
    second_fraction = (f32)display_is_50hz[4] * 0.0009765625f;
    knobs[0] = zero;
    knobs[1] = zero;
    knobs[2] = zero;
    knobs[3] = zero;
    gui_element_get_position(0x1e0009, &knobs[0], &knobs[1]);
    gui_element_get_position(0x1e000c, &knobs[2], &knobs[3]);
    bar_start = options_screen_list_left_x + options_screen_label_column_width;
    bar_span = options_screen_list_right_x - bar_start;
    bar_span = bar_span - knob_width;
    knob_start = bar_start + knob_width;
    first_offset = bar_span * first_fraction;
    second_offset = bar_span * second_fraction;
    second_x = knob_start + second_offset;
    knobs[2] = second_x;
    first_x = knob_start + first_offset;
    knobs[0] = first_x;
    gui_element_set_position(0x1e0009, first_x, knobs[1]);
    { f32 x = knobs[2]; f32 y = knobs[3]; gui_element_set_position(0x1e000c, x, y); };
}
/* localdecomp:end func_L01_00490FC8 */
