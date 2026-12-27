#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006A92E8 */
extern u8 mp_local_create_methods_us[];
extern u8 D_L39_00248BE8[];
extern void *mp_menu_init(void *);
extern s32 text_get_us(s32);
extern void net_reset_game_options_us(void);
extern void mp_menu_item_init(u8 *, void *, f32, f32, f32, f32);
extern void mp_menu_build_items(void *, void *);

typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, w, h;
} LocalCreateItem;

typedef struct {
    LocalCreateItem h;
    s32 count;
    s32 *values;
    s32 unk_50, unk_54, unk_58, unk_5C, unk_60;
    u8 pad64[0x70 - 0x64];
} LocalCreateNumber;

typedef struct {
    LocalCreateItem h;
    u8 text_mode;
    u8 pad49[3];
    s32 image_index;
} LocalCreateLabel;

typedef struct {
    LocalCreateItem h;
    s32 page_id;
    s32 item_count;
    void *items[0x60];
} D_006ABC38;

typedef struct {
    u8 pad0[0x60];
    void *vt60;
    u8 pad64[0x2A4 - 0x64];
    char *text_ptr;
    s32 mode;
    s32 unk_2AC;
    s32 unk_2B0, unk_2B4, unk_2B8, unk_2BC, unk_2C0, unk_2C4, unk_2C8, unk_2CC;
    u8 flags[8];
    s32 time_limit;
    s32 kill_limit;
    s32 capture_limit;
    u8 nodes;
    u8 pad2E5[3];
    char text[1];
} LocalCreateScreen;

/* Prepare the base item description. */
static __inline__ void lab_006ABC38(LocalCreateItem *t, void *text, f32 x, f32 y, f32 w, f32 h) {
    t->type = 0;
    mp_menu_item_init((u8 *)t, text, x, y, w, h);
}

/* Prepare the choice list description. */
static __inline__ void S_init_006ABC38(LocalCreateNumber *t, void *text, f32 x, f32 y, f32 w, f32 h, s32 count, s32 *values) {
    lab_006ABC38(&t->h, text, x, y, w, h);
    t->h.type = 3;
    t->count = count;
    t->values = values;
    t->unk_50 = 0;
}

/* Prepare the number selector description. */
static __inline__ void N_init_006ABC38(LocalCreateNumber *t, void *text, f32 x, f32 y, f32 w, f32 h, s32 value, s32 a, s32 b, s32 c, s32 d, s32 e) {
    lab_006ABC38(&t->h, text, x, y, w, h);
    t->h.type = 6;
    t->count = value;
    t->values = 0;
    t->unk_50 = a;
    t->unk_54 = b;
    t->unk_58 = c;
    t->unk_60 = e;
    t->unk_5C = d;
}

/* Prepare the label description. */
static __inline__ void A_init_006ABC38(LocalCreateLabel *t, void *text, f32 x, f32 y, f32 w, f32 h) {
    lab_006ABC38(&t->h, text, x, y, w, h);
    t->h.type = 1;
}

/* Prepare the image panel description. */
static __inline__ void B_init_006ABC38(LocalCreateLabel *t, void *text, f32 x, f32 y, f32 w, f32 h, s32 n) {
    lab_006ABC38(&t->h, text, x, y, w, h);
    t->h.type = 4;
    t->image_index = n;
    t->text_mode = 0;
}

/* Prepare the page description. */
static __inline__ void D_init_006ABC38(D_006ABC38 *t) {
    lab_006ABC38(&t->h, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    t->page_id = 0x2E;
    t->item_count = 0;
    t->h.x = 0;
    t->h.y = 0;
    t->h.w = 1.0f;
    t->h.h = 1.0f;
}

/* Screen 21 (local Create Game). Build the map, game mode and time selectors with two previews
   and links to the option overlays. Return the initialized screen. */
void *mp_local_create_init_us(LocalCreateScreen *self) {
    mp_menu_init(self);
    self->vt60 = mp_local_create_methods_us;
    self->text_ptr = self->text;
    {
        s32 a[10] = { text_get_us(0xBB1), text_get_us(0xBB2), text_get_us(0xDA), text_get_us(0xBB4), text_get_us(0xD8), text_get_us(0xD4), text_get_us(0x18C4), text_get_us(0x18C5), text_get_us(0x18C6), text_get_us(0x18C7) };
        s32 b[3] = { text_get_us(0x1024), text_get_us(0x10E2), text_get_us(0x1026) };
        LocalCreateNumber i0, i1, i2;
        LocalCreateLabel i3, i4, i5, i6;
        D_006ABC38 d;
        s32 i;
        u8 *p;

        net_reset_game_options_us();
        self->nodes = 1;
        self->kill_limit = 0x14;
        self->capture_limit = 3;
        self->mode = 0;
        self->time_limit = 0;
        self->unk_2B0 = 0;
        self->unk_2B4 = 1;
        self->unk_2B8 = 1;
        self->unk_2BC = 0;
        self->unk_2C0 = 1;
        self->unk_2C4 = 0;
        self->unk_2C8 = 0;
        self->unk_2CC = 0;
        i = 7;
        p = &self->flags[7];
        for (; i >= 0; i--) {
            *p-- = 1;
        }
        S_init_006ABC38(&i0, (void *)text_get_us(0xFE9), 0.10800001f, 0.17267853f, 0.37f, 0.05f, 10, a);
        S_init_006ABC38(&i1, (void *)text_get_us(0xFBB), 0.10800001f, 0.273392856f, 0.37f, 0.05f, 3, b);
        N_init_006ABC38(&i2, (void *)text_get_us(0x10E7), 0.10800001f, 0.374107122f, 0.37f, 0.05f, self->time_limit, 0x23, 5, 0x102C, 0x116B, 0x116B);
        A_init_006ABC38(&i3, (void *)text_get_us(0x116D), 0.293f, 0.474821419f, 0.37f, 0.05f);
        A_init_006ABC38(&i4, (void *)text_get_us(0x10E3), 0.293f, 0.575535715f, 0.37f, 0.05f);
        B_init_006ABC38(&i5, D_L39_00248BE8, 0.708f, 0.266f, 0.385f, 0.235f, 7);
        B_init_006ABC38(&i6, D_L39_00248BE8, 0.708f, 0.631f, 0.385f, 0.440999985f, 0x11);
        D_init_006ABC38(&d);
        d.item_count = 7;
        d.items[0] = &i0;
        d.items[1] = &i1;
        d.items[2] = &i2;
        d.items[3] = &i3;
        d.items[4] = &i4;
        d.items[5] = &i5;
        d.items[6] = &i6;
        mp_menu_build_items(self, &d);
    }
    return self;
}
/* localdecomp:end func_L39_006A92E8 */
