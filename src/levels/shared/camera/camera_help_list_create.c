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

/* localdecomp:start func_L01_0049A348 */
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; f32 f18; f32 f1C; f32 f20; f32 a24[4]; f32 a34[4]; f32 a44[4]; } CameraHelpListDesc;
extern s32 camera_help_entry_count;
__asm__(".extern D_L01_001D92EC, 4");
extern CameraHelpEntry *camera_help_entries;
__asm__(".extern D_L01_001D92E8, 4");
extern char camera_help_label_format[];
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern s32 *list_widget_get(s32);
extern s32 list_widget_setup();
extern void list_widget_set_highlight(void *, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern s32 list_widget_cell(void *, s32, s32);
extern s32 text_get(s32);
extern s32 libc_sprintf(char *, char *, char *);

/* Sets up the list widget for the camera-dependent help list: one row per table entry, at most
   six visible, with each entry's name. */
void camera_help_list_create(void) {
    CameraHelpListDesc desc;
    s32 row = 0;
    desc.f0 = pause_menu_list_buffer_size();
    desc.f4 = save_screen_text_buffer(0);
    desc.f8 = 0x14;
    desc.fC = camera_help_entry_count;
    desc.f10 = camera_help_entry_count < 7 ? camera_help_entry_count : 6;
    desc.f14 = 1;
    desc.f18 = 1.0f;
    desc.f1C = 0.563596f;
    desc.f20 = 0.054f;
    desc.a24[0] = 0.5f;
    desc.a24[1] = 1.0f;
    desc.a24[2] = 1.0f;
    desc.a24[3] = 1.0f;
    desc.a34[0] = 0.795206f;
    desc.a34[1] = 0.0f;
    desc.a34[2] = 0.0f;
    desc.a34[3] = 0.0f;
    desc.a44[0] = 0.0f;
    desc.a44[1] = 0.0f;
    desc.a44[2] = 0.0f;
    desc.a44[3] = 0.0f;
    list_widget_setup(list_widget_get(0), &desc);
    list_widget_set_highlight(list_widget_get(0), 0.5f, 0.816536f, 0.045f, 0.0425f, 0.35f, 0);
    list_widget_set_rect(list_widget_get(0), 0.500369f, 0.700703f, 0.816536f, 0.312706f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.0265f, 0.00666f, 0.03f);
    for (; row < camera_help_entry_count; row++) {
        libc_sprintf((char *)list_widget_cell(list_widget_get(0), 0, row), camera_help_label_format, (char *)text_get(camera_help_entries[row].x0));
    }
}
/* localdecomp:end func_L01_0049A348 */
