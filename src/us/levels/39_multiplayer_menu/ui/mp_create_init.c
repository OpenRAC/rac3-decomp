#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "version.h"

/* localdecomp:start func_L39_00697028 */
/* from `mp_local_create_init` (same file family: same a/b arrays, typed init helpers) */
typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, w, h;
} CreateItem;

typedef struct {
    CreateItem h;
    char str[0xC8];
    s32 max_length;
    u8 unk_114, unk_115, unk_116;
    u8 pad117;
} CreateEditField;

typedef struct {
    CreateItem h;
    s32 count;
    s32 *values;
    s32 selection;
    u8 pad54[0x70 - 0x54];
} CreateChoice;

typedef struct {
    CreateItem h;
    s32 unk_48, unk_4C, unk_50, unk_54, unk_58, unk_5C, unk_60;
    u8 pad64[0x70 - 0x64];
} CreateNumber;

typedef struct {
    CreateItem h;
    u8 text_mode;
    u8 pad49[3];
    s32 rows;
} CreatePanel;

typedef struct {
    CreateItem h;
    s32 page_id;
    s32 item_count;
    void *items[0x60];
} D_00699838;

extern u8 mp_create_methods_us[];
extern char mp_create_empty_text_us[];
extern char D_001DCA08_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DCA08_sda, 8");
extern void *mp_menu_init(void *);
extern void *mp_game_settings_create(void *);
extern s32 text_get_us(s32);
extern void net_reset_game_options_us(void);
extern void mp_strncpy_us(char *, char *, s32);
extern void mp_menu_item_init(u8 *, void *, f32, f32, f32, f32);
extern void mp_menu_build_items(void *, void *);

/* Prepare the base item description. */
static __inline__ void lab_00699838(CreateItem *t, void *text, f32 x, f32 y, f32 w, f32 h) {
    t->type = 0;
    mp_menu_item_init((u8 *)t, text, x, y, w, h);
}

/* Prepare the edit field description. */
static __inline__ void T_init_00699838(CreateEditField *t, void *text, f32 x, f32 y, f32 w, f32 h, char *src, s32 n, u8 c0, u8 c1, u8 c2) {
    lab_00699838(&t->h, text, x, y, w, h);
    t->h.type = 8;
    if (src == 0) {
        t->str[0] = 0;
    } else {
        mp_strncpy_us(t->str, src, 0xC7);
        t->str[0xC7] = 0;
    }
    t->unk_114 = c0;
    t->max_length = n;
    t->unk_115 = c1;
    t->unk_116 = c2;
}

/* Prepare the choice list description. */
static __inline__ void S_init_00699838(CreateChoice *t, void *text, f32 x, f32 y, f32 w, f32 h, s32 count, s32 *values) {
    lab_00699838(&t->h, text, x, y, w, h);
    t->h.type = 3;
    t->count = count;
    t->values = values;
    t->selection = 0;
}

/* Prepare the number selector description. */
static __inline__ void N_init_00699838(CreateNumber *t, void *text, f32 x, f32 y, f32 w, f32 h, s32 v48, s32 v4C, s32 a, s32 b, s32 c, s32 d, s32 e) {
    lab_00699838(&t->h, text, x, y, w, h);
    t->h.type = 6;
    t->unk_48 = v48;
    t->unk_4C = v4C;
    t->unk_50 = a;
    t->unk_54 = b;
    t->unk_58 = c;
    t->unk_60 = e;
    t->unk_5C = d;
}

/* Prepare the check box description. */
static __inline__ void C_init_00699838(CreatePanel *t, void *text, f32 x, f32 y, f32 w, f32 h) {
    lab_00699838(&t->h, text, x, y, w, h);
    t->h.type = 2;
}

/* Prepare the label description. */
static __inline__ void A_init_00699838(CreatePanel *t, void *text, f32 x, f32 y, f32 w, f32 h) {
    lab_00699838(&t->h, text, x, y, w, h);
    t->h.type = 1;
}

/* Prepare the image panel description. */
static __inline__ void B_init_00699838(CreatePanel *t, void *text, f32 x, f32 y, f32 w, f32 h) {
    lab_00699838(&t->h, text, x, y, w, h);
    t->h.type = 4;
    t->text_mode = 0;
}

/* Prepare the page description. */
static __inline__ void D_init_00699838(D_00699838 *t) {
    lab_00699838(&t->h, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    t->page_id = 0x2E;
    t->item_count = 0;
    t->h.x = 0;
    t->h.y = 0;
    t->h.w = 1.0f;
    t->h.h = 1.0f;
}

/* Screen 12 (Create Game). Build the name, map and mode controls, slot limits, password and two
   previews. Return the initialized screen. */
struct MpCreateScreen *mp_create_init_us(struct MpCreateScreen *self) {
    ((void (*)(void *))mp_menu_init)(self);
    self->unk_60 = mp_create_methods_us;
    mp_game_settings_create(self->unk_384);
    self->unk_2A4 = self->unk_62C;
    {
        s32 a[10] = { text_get_us(0xBB1), text_get_us(0xBB2), text_get_us(0xDA), text_get_us(0xBB4), text_get_us(0xD8), text_get_us(0xD4), text_get_us(0x18C4), text_get_us(0x18C5), text_get_us(0x18C6), text_get_us(0x18C7) };
        s32 b[3] = { text_get_us(0x1024), text_get_us(0x10E2), text_get_us(0x1026) };
        CreateEditField i0;
        CreateChoice i1, i2;
        CreateNumber i3, i4, i5, i6, i7;
        CreatePanel i8, i9, i10, i11, i12, i13;
        D_00699838 d;
        s32 i;
        s32 rows12 = 8;
        s32 rows13 = 0x12;
        u8 *p;

        net_reset_game_options_us();
        self->unk_2A8 = 0;
        self->unk_2EC = -1;
        self->unk_2F0 = -1;
        self->unk_2F4 = -1;
        self->unk_2E8 = 1;
        self->unk_2E0 = 20;
        self->unk_2E4 = 3;
        self->unk_2AC = 0;
        self->unk_2B0 = 0;
        self->unk_2DC = 0;
        self->unk_2B4 = 0;
        self->unk_2B8 = 1;
        self->unk_2BC = 1;
        self->unk_2C0 = 0;
        self->unk_2C4 = 1;
        self->unk_2C8 = 0;
        self->unk_2CC = 0;
        self->unk_2D0 = 0;
        i = 7;
        p = &self->unk_2D4[7];
        for (; i >= 0; i--) {
            *p-- = 1;
        }
        T_init_00699838(&i0, (void *)text_get_us(0xFE6), 0.10800001f, 0.17267853f, 0.37f, 0.05f, mp_create_empty_text_us, 16, 0, 1, 0);
        S_init_00699838(&i1, (void *)text_get_us(0xFE9), 0.10800001f, 0.2230357f, 0.37f, 0.05f, 10, a);
        S_init_00699838(&i2, (void *)text_get_us(0xFBB), 0.10800001f, 0.27339286f, 0.37f, 0.05f, 3, b);
        N_init_00699838(&i3, (void *)text_get_us(0x1005), 0.10800001f, BY_VERSION(0.32375f, 0.32375f, 0.32374996f), 0.37f, 0.05f, 8, 2, 8, 1, -1, -1, -1);
        N_init_00699838(&i4, (void *)text_get_us(0x1176), 0.10800001f, 0.37410712f, 0.37f, 0.05f, 0, 0, 7, 1, -1, -1, -1);
        N_init_00699838(&i5, (void *)text_get_us(0x1177), 0.10800001f, 0.4244643f, 0.37f, 0.05f, 0, 0, 7, 1, -1, -1, -1);
        N_init_00699838(&i6, (void *)text_get_us(0xFE7), 0.10800001f, 0.47482142f, 0.37f, 0.05f, 1, 1, 2, 1, -1, -1, -1);
        N_init_00699838(&i7, (void *)text_get_us(0x10E7), 0.10800001f, 0.52517855f, 0.37f, 0.05f, 0, 0, 0x23, 5, 0x102C, 0x116B, 0x116B);
        C_init_00699838(&i8, (void *)text_get_us(0x132A), 0.10800001f, 0.5755357f, 0.37f, 0.05f);
        A_init_00699838(&i9, mp_create_empty_text_us, 0.293f, 0.6258929f, 0.37f, 0.05f);
        A_init_00699838(&i10, (void *)text_get_us(0x116D), 0.293f, (9.4675f / 14.0f), 0.37f, 0.05f);
        A_init_00699838(&i11, (void *)text_get_us(0x10E3), 0.293f, 0.72660714f, 0.37f, 0.05f);
        B_init_00699838(&i12, D_001DCA08_sda, 0.708f, 0.266f, 0.385f, 0.235f);
        i12.rows = rows12;
        B_init_00699838(&i13, D_001DCA08_sda, 0.708f, 0.631f, 0.385f, 0.44099998f);
        i13.rows = rows13;
        D_init_00699838(&d);
        d.item_count = 0xE;
        d.items[0] = &i0;
        d.items[1] = &i1;
        d.items[2] = &i2;
        d.items[3] = &i3;
        d.items[4] = &i4;
        d.items[5] = &i5;
        d.items[6] = &i6;
        d.items[7] = &i7;
        d.items[8] = &i8;
        d.items[9] = &i9;
        d.items[10] = &i10;
        d.items[11] = &i11;
        d.items[12] = &i12;
        d.items[13] = &i13;
        mp_menu_build_items(self, &d);
    }
    return self;
}
/* localdecomp:end func_L39_00697028 */
