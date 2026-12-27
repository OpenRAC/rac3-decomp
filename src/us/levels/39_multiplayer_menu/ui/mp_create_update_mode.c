#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct CreateWidgetMethods CreateWidgetMethods;
typedef struct CreateWidget CreateWidget;
typedef struct CreateScreen CreateScreen;

struct CreateWidgetMethods {
    u8 pad0[0x78];
    s32 (*mode)(void *);
    u8 pad7C[0x10];
    s32 (*count)(void *);
};
struct CreateWidget {
    u8 pad0[0x60];
    CreateWidgetMethods *vtable;
};
struct CreateScreen {
    u8 pad0[0x118];
    CreateWidget *object;
    u8 pad11C[0x2A8 - 0x11C];
    s32 current_mode;
    s32 count;
    u8 pad2B0[0x2B8 - 0x2B0];
    s32 flag;
    u8 pad2BC[0x2C4 - 0x2BC];
    s32 active;
    u8 pad2C8[0x2E8 - 0x2C8];
    u8 menu;
};

/* localdecomp:start func_L39_00699878 */
extern void net_set_mode_defaults_us(s32);

/* Reads a count from its object's vtable (adding 1 unless the mode result is 3), then sets the
 * menu, flag and active fields from that count and the current mode and calls `net_set_mode_defaults_us` with
 * the count. */
void mp_create_update_mode_us(CreateScreen *self) {
    CreateWidget *object;
    s32 value;
    s32 count;
    object = self->object;
    self->count = object->vtable->count(object);
    object = self->object;
    value = object->vtable->mode(object);
    if (value - 1 != 2) {
        self->count++;
    }
    count = self->count;
    if (count == 2) {
        self->menu = 0;
        value = self->current_mode == 3;
    } else {
        value = 1;
        self->menu = value;
    }
    do {
        self->flag = value;
    } while (0);
    if (self->count == 1) {
        self->active = 0;
    } else {
        self->active = 1;
    }
    net_set_mode_defaults_us(self->count);
}
/* localdecomp:end func_L39_00699878 */
