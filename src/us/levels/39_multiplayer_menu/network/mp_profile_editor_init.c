#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006B6CC8 (src/levels/39_multiplayer_menu/L39_006B6A80.c): ten children where
 * PAL has eleven (no two-option select before the last text field), the first select is sized from the layout
 * table, and its first two options are the literal button names where PAL looks up text 9 and 0x10C2 */
/* localdecomp:start func_L39_006B4360 */
typedef struct { s32 kind; u8 pad04[0x34]; f32 x, y, w, h; } ProfileEditorItem;
typedef struct {
    ProfileEditorItem b;
    s32 id, count;
    void *children[10];
    u8 pad7C[0x154];
} ProfileEditorPage;
typedef struct {
    ProfileEditorItem b;
    u8 flag48;
    u8 pad49[0xC7];
    s32 val110;
    u8 flag114, flag115, flag116;
    u8 pad117[9];
} ProfileEditorLabel;
typedef struct { ProfileEditorItem b; u8 pad48[8]; } ProfileEditorSmall;
typedef struct { char *a, *b, *c; } ProfileEditorFirstData;
typedef struct {
    ProfileEditorItem b;
    s32 count;
    void *options;
    s32 value;
    u8 pad54[0x1C];
} ProfileEditorChoice;
typedef struct {
    ProfileEditorItem b;
    s32 value, max, current, limit;
    u8 pad58[8];
} ProfileEditorSlider;
typedef struct { ProfileEditorItem b; char text[80]; u8 pad98[8]; } ProfileEditorLabel20;
extern u8 mp_profile_editor_methods_us[];
extern u8 D_L39_002492B0 __attribute__((section(".data")));
extern char D_L39_002492B8[]; /* "SELECT" */
extern char D_L39_002492C0[]; /* "R3" */
extern const f32 mp_profile_editor_field_layout_us[];
extern const f32 mp_preview_skin_class_ids[];
extern void mp_menu_init(void *);
extern void mp_menu_item_init(void *, char *, f32, f32, f32, f32);
extern char *fe_func_00381FF0(s32);
extern void func_00120D28(void *, void *, s32);
extern void mp_menu_build_items(void *, void *);

static __inline__ void base_006B6CC8(ProfileEditorItem *b, char *text, f32 x, f32 y, f32 w, f32 h) {
    b->kind = 0;
    mp_menu_item_init(b, text, x, y, w, h);
}

static __inline__ ProfileEditorLabel *large_006B6CC8(ProfileEditorLabel *p, char *text, f32 x, f32 y, f32 w, f32 h, s32 mode, s32 enabled) {
    base_006B6CC8(&p->b, text, x, y, w, h);
    p->b.kind = 8;
    p->flag48 = 0;
    p->flag114 = mode;
    p->val110 = 15;
    p->flag115 = enabled;
    p->flag116 = 0;
    return p;
}
static __inline__ ProfileEditorSmall *small_006B6CC8(ProfileEditorSmall *p, char *text, f32 x, f32 y, f32 w, f32 h) {
    base_006B6CC8(&p->b, text, x, y, w, h);
    p->b.kind = 1;
    return p;
}
static __inline__ ProfileEditorSmall *small2_006B6CC8(ProfileEditorSmall *p, char *text, f32 x, f32 y, f32 w, f32 h) {
    base_006B6CC8(&p->b, text, x, y, w, h);
    p->b.kind = 2;
    return p;
}
static __inline__ ProfileEditorChoice *select_006B6CC8(ProfileEditorChoice *p, char *text, f32 x, f32 y, f32 w, f32 h, s32 count, void *options) {
    base_006B6CC8(&p->b, text, x, y, w, h);
    p->b.kind = 3;
    p->count = count;
    p->options = options;
    p->value = 0;
    return p;
}
static __inline__ ProfileEditorChoice *select_empty_006B6CC8(ProfileEditorChoice *p, char *text, f32 x, f32 y, f32 w, f32 h) {
    base_006B6CC8(&p->b, text, x, y, w, h);
    p->b.kind = 3;
    p->count = 0;
    p->options = 0;
    p->value = 0;
    return p;
}
static __inline__ ProfileEditorSlider *number_006B6CC8(ProfileEditorSlider *p, char *text, f32 x, f32 y, f32 w, f32 h, s32 maximum, s32 limit) {
    base_006B6CC8(&p->b, text, x, y, w, h);
    p->b.kind = 10;
    p->value = 0;
    p->max = maximum;
    p->current = maximum;
    p->limit = limit;
    return p;
}
static __inline__ ProfileEditorLabel20 *text_006B6CC8(ProfileEditorLabel20 *p, char *label, f32 x, f32 y, f32 w, f32 h, char *value) {
    base_006B6CC8(&p->b, label, x, y, w, h);
    p->b.kind = 7;
    if (value) {
        func_00120D28(p->text, value, 79);
        p->text[79] = 0;
    } else p->text[0] = 0;
    return p;
}

static __inline__ void root_006B6CC8(ProfileEditorPage *p) {
    base_006B6CC8(&p->b, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    p->id = 46;
    p->b.x = 0.0f;
    p->b.y = 0.0f;
    p->b.w = 1.0f;
    p->b.h = 1.0f;
    p->count = 10;
}

void *mp_profile_editor_init_us(u8 *self) {
    ProfileEditorPage root;
    ProfileEditorLabel a;
    ProfileEditorSmall b;
    ProfileEditorSmall c;
    ProfileEditorLabel d;
    f32 y;
    f32 step;
    s32 one = 1;

    mp_menu_init(self);
    *(void **)(self + 0x60) = mp_profile_editor_methods_us;
    *(void **)(self + 0x2A4) = self + 0x2C8;
    root_006B6CC8(&root);
    y = mp_profile_editor_field_layout_us[1];
    root.children[0] = large_006B6CC8(&a, fe_func_00381FF0(0xF5C), mp_profile_editor_field_layout_us[0], y, mp_profile_editor_field_layout_us[2], mp_profile_editor_field_layout_us[3], 0, one);
    step = mp_profile_editor_field_layout_us[5];
    y += step;
    root.children[1] = small_006B6CC8(&b, fe_func_00381FF0(0x18C8), mp_profile_editor_field_layout_us[0], y, mp_profile_editor_field_layout_us[2], mp_profile_editor_field_layout_us[3]);
    y += step;
    root.children[2] = small2_006B6CC8(&c, fe_func_00381FF0(0x10CD), mp_profile_editor_field_layout_us[0], y, mp_profile_editor_field_layout_us[2], mp_profile_editor_field_layout_us[3]);
    y += step;
    root.children[3] = large_006B6CC8(&d, fe_func_00381FF0(0xF5D), mp_profile_editor_field_layout_us[0], y, mp_profile_editor_field_layout_us[2], mp_profile_editor_field_layout_us[3], one, one);
    y += step;
    {
        ProfileEditorFirstData options = { D_L39_002492B8, D_L39_002492C0, fe_func_00381FF0(0x10CC) };
        ProfileEditorChoice e;
        ProfileEditorSlider n;
        ProfileEditorLabel20 t;

        root.children[4] = select_006B6CC8(&e, fe_func_00381FF0(0x10CB), mp_profile_editor_field_layout_us[0], y, mp_profile_editor_field_layout_us[2], mp_profile_editor_field_layout_us[3], 3, &options);
        y += step;
        root.children[9] = number_006B6CC8(&n, (char *)&D_L39_002492B0, mp_profile_editor_field_layout_us[0], y, mp_profile_editor_field_layout_us[2], mp_profile_editor_field_layout_us[3], 1024, 64);
        root.children[7] = text_006B6CC8(&t, fe_func_00381FF0(0x234), mp_profile_editor_field_layout_us[0], y, mp_profile_editor_field_layout_us[2], mp_profile_editor_field_layout_us[3], (char *)&D_L39_002492B0);
        {
        ProfileEditorSmall f;
        ProfileEditorChoice g;
        f32 step = mp_profile_editor_field_layout_us[5];

        y += step;
        root.children[5] = small2_006B6CC8(&f, fe_func_00381FF0(0x10CE), mp_profile_editor_field_layout_us[0], y, mp_profile_editor_field_layout_us[2], mp_profile_editor_field_layout_us[3]);
        y += step;
        root.children[6] = select_empty_006B6CC8(&g, fe_func_00381FF0(0x1632), mp_profile_editor_field_layout_us[0], y, mp_profile_editor_field_layout_us[2], mp_profile_editor_field_layout_us[3]);
        {
            ProfileEditorLabel20 t2;

            root.children[8] = text_006B6CC8(&t2, (char *)&D_L39_002492B0, mp_preview_skin_class_ids[0], mp_preview_skin_class_ids[1], mp_preview_skin_class_ids[2], mp_preview_skin_class_ids[3], (char *)&D_L39_002492B0);
            mp_menu_build_items(self, &root);
        }
        }
    }
    return self;
}
/* localdecomp:end func_L39_006B4360 */
