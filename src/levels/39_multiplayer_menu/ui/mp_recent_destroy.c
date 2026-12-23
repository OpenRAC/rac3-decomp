#include "common.h"

/* localdecomp:start func_L39_006B9F58 */
extern u8 D_L39_0047E780[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_recent_destroy: (screen, flags) Restore the Recent Players method table and call the base
 * destructor with the supplied flags. */
void func_L39_006B9F58(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = D_L39_0047E780;
    func_L39_00688400(screen, flags);
}
/* localdecomp:end func_L39_006B9F58 */

/* localdecomp:start func_L39_006B9F80 */
/* vtable slot 0x1C is cast as returning s64 (result unused): that gives retail's $v0/$v1 in the
 * first loop's call. D_001FD638[i - 1].nextAccountId reads this row's id from the preceding view. */
typedef struct RecentWidget {
    u8 pad[0x60];
    void **methods;
} RecentWidget;
typedef struct RecentScreen {
    u8 pad[0x110];
    RecentWidget *items[27];
    u8 pad17C[0x2A8 - 0x17C];
    s32 count;
    s32 currentAccount;
    s32 targetAccount;
} RecentScreen;
typedef struct RecentNameView {
    u8 name[0x20];
    s32 nextAccountId;
    s32 nextAge;
} RecentNameView;
extern RecentNameView D_001FD638[];
extern f32 D_001DDC54_sda;
extern f32 D_001DDC58_sda;
extern f32 D_001DDC5C_sda;
extern f32 D_001DDC60_sda;
extern f32 D_001DDC64_sda;
extern f32 D_001DDC68_sda;
extern f32 D_001DDC6C_sda;
extern f32 D_001DDC70_sda;
extern f32 D_001DDC74_sda;
extern f32 D_001DDC80_sda;
extern f32 D_001DDC84_sda;
extern void func_L39_0067F100(s32);
extern void func_L39_0068A9B8(s32);
extern void func_L39_00689BD8(void *, s32);
extern void func_L39_00689D28(void *, s32);
extern void func_L39_00689DB8(void *, s32);
extern void func_L39_0068A6D0(void *, s32, f32, f32, f32, f32, s32);
extern void func_L39_0068A7B8(void *, s32, f32, f32, f32, f32, s32);
extern void func_L39_0068A4A8(void *, s32, s32, f32, f32, f32, f32, s32);
extern void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_L39_0068AAB8(void *);
extern void func_L39_0068B2F8(void *, s32, s32);
/* mp_recent_open: (screen) Screen 30 (Recent Players). Fill the recent player rows and hide the
 * detail markers until a record is selected. */
void func_L39_006B9F80(RecentScreen *screen) {
    s32 i;
    s32 j;
    func_L39_0067F100(0x3E0000);
    func_L39_0068A9B8(0);
    func_L39_00689BD8(screen, func_00381FF0(0x10ED));
    func_L39_00689D28(screen, func_00381FF0(0x124));
    func_L39_00689DB8(screen, func_00381FF0(0xCD5));
    func_L39_0068A6D0(screen, 0, D_001DDC54_sda, D_001DDC58_sda, D_001DDC5C_sda, D_001DDC60_sda, 0x332299DE);
    func_L39_0068A6D0(screen, 1, D_001DDC64_sda, D_001DDC68_sda, D_001DDC6C_sda, D_001DDC70_sda, 0x332299DE);
    func_L39_0068A7B8(screen, 0, D_001DDC54_sda,
        D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -5.0f / 12.0f,
        (D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * 5.5f / 12.0f) -
            (D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -5.5f / 12.0f),
        D_001DDC5C_sda - D_001DDC74_sda, 0x332299DE);
    func_L39_0068A4A8(screen, 0, 10, D_001DDC64_sda,
        D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -4.5f / 11.0f,
        (D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -4.0f / 11.0f) -
            (D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -5.0f / 11.0f),
        D_001DDC6C_sda - D_001DDC74_sda * 2.0f, 0x332299DE);
    func_L39_00689F00(screen, 0, 3, 3, 2.0f, 2.0f, D_001DDC5C_sda - D_001DDC74_sda, D_001DDC80_sda, D_001DDC84_sda, 1.0f);
    func_L39_0068AAB8(screen);
    screen->count = 0;
    screen->currentAccount = -1;
    screen->targetAccount = -1;
    for (i = 0, j = 1; i < 11; i++, j++) {
        ((void (*)(void *, s32, f32, f32))screen->items[j]->methods[0x44 / 4])(screen->items[j], 1, D_001DDC5C_sda - D_001DDC74_sda * 2.0f, 0.0f);
        ((void (*)(void *, s32))screen->items[j]->methods[0x40 / 4])(screen->items[j], 1);
        ((void (*)(void *, u8 *))screen->items[j]->methods[0x24 / 4])(screen->items[j], D_001FD638[i].name);
        ((s64 (*)(void *, s32, s32))screen->items[j]->methods[0x1C / 4])(screen->items[j], D_001FD638[i - 1].nextAccountId < 0 ? 0 : 3, 0);
        ((void (*)(void *, s32, s32))screen->items[j]->methods[0x48 / 4])(screen->items[j], 1, 3);
        if (D_001FD638[i].nextAccountId >= 0) {
            screen->count++;
        }
    }
    if (screen->count > 0) {
        func_L39_0068B2F8(screen, 1, 0);
    }
    func_L39_0068A4A8(screen, 1, screen->count < 11 ? screen->count : 10, D_001DDC54_sda,
        D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -4.0f / 12.0f,
        (D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -4.5f / 12.0f) -
            (D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -5.5f / 12.0f),
        D_001DDC5C_sda - D_001DDC74_sda, 0x331465B7);
    ((void (*)(void *, s32, s32))screen->items[0]->methods[0x4C / 4])(screen->items[0], 0x40, 1);
    ((void (*)(void *, s32, f32, f32))screen->items[0]->methods[0x44 / 4])(screen->items[0], 1, D_001DDC5C_sda - D_001DDC74_sda * 2.0f, 0.0f);
    ((void (*)(void *, s32))screen->items[0]->methods[0x40 / 4])(screen->items[0], 0);
    ((s64 (*)(void *, s32, s32))screen->items[0]->methods[0x1C / 4])(screen->items[0], 1, 0);
    for (j = 0; j < 11; j++) {
        ((void (*)(void *, s32))screen->items[j + 12]->methods[0x40 / 4])(screen->items[j + 12], 1);
        ((void (*)(void *, s32, s32))screen->items[j + 12]->methods[0x4C / 4])(screen->items[j + 12], 0x40, 1);
        ((s64 (*)(void *, s32, s32))screen->items[j + 12]->methods[0x1C / 4])(screen->items[j + 12], 1, 0);
        ((void (*)(void *))screen->items[j + 12]->methods[0xB4 / 4])(screen->items[j + 12]);
    }
    ((s64 (*)(void *, s32, s32))screen->items[23]->methods[0x1C / 4])(screen->items[23], 0, 0);
    ((s64 (*)(void *, s32, s32))screen->items[24]->methods[0x1C / 4])(screen->items[24], 0, 0);
    ((s64 (*)(void *, s32, s32))screen->items[25]->methods[0x1C / 4])(screen->items[25], 0, 0);
    ((s64 (*)(void *, s32, s32))screen->items[26]->methods[0x1C / 4])(screen->items[26], 0, 0);
}
/* localdecomp:end func_L39_006B9F80 */

/* localdecomp:start func_L39_006BA468 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_006BA468(void *);

extern void func_L39_0067F168();
/* mp_recent_close: (screen) Pop the GUI slot and close the Recent Players widgets. */
void func_L39_006BA468(void *screen) {
    func_L39_0067F168(screen);
    func_L39_0068ADC8(screen);
}
/* localdecomp:end func_L39_006BA468 */

/* localdecomp:start func_L39_006BA498 */
typedef struct RecentWidget5 RecentWidget5;
typedef struct {
    u8 pad[0x30];
    void (*getPosition)(RecentWidget5 *, f32 *, f32 *);
} RecentWidgetMethods;
struct RecentWidget5 {
    u8 pad[0x60];
    RecentWidgetMethods *methods;
};
typedef struct {
    s32 accountId;
    u8 pad[0x24];
} RecentAccountIdData;

typedef struct {
    u8 pad[0x110];
    RecentWidget5 *items[11];
} RecentScreen7;
extern RecentAccountIdData D_001FD630[];
typedef struct {
    u8 pad0[0xD0];
    void *details;
    u8 padD4[0x284 - 0xD4];
    s32 nextScreen;
} RecentMenuStack;
__asm__(".extern D_L39_00247914, 16");
extern RecentMenuStack *D_L39_00247914;
extern f32 D_001DDC54_sda;
extern void func_L39_006BA5C0(void *, s32);
extern void func_L39_006B5288(void *arg0, s32 arg1, s8 arg2);
extern s32 func_L39_0068AEF8(void *, s32);
void func_L39_0068A2D0(void *, s32, s32, s32, f32, f32);

/* mp_recent_input: (screen, event) Refresh the highlighted player and open Player Details on
 * Cross. Return 1 for a handled event, 0 otherwise. */
s32 func_L39_006BA498(u8 *screen, s32 event)
{
    s32 handled;
    s32 focus;
    s32 i;
    s32 arrows;
    f32 position[2];

    func_L39_006BA5C0(screen, event);
    if (event == 7) {
        focus = *(s32 *)(screen + 0x290);
        /* Rows 1 to 11 refer to zero-based recent player records. */
        if ((u32)(focus - 1) < 11) {
            i = focus - 1;
            func_L39_006B5288(D_L39_00247914->details, D_001FD630[i].accountId, 1);
            D_L39_00247914->nextScreen = 0x1B;
            return 1;
        }
    }
    handled = func_L39_0068AEF8(screen, event);
    if (*(s32 *)(screen + 0x2A8) > 0) {
        i = *(s32 *)(screen + 0x290);
        if (i >= 0) {
            RecentWidget5 *item = ((RecentScreen7 *)screen)->items[i];
            item->methods->getPosition(item, &position[0], &position[1]);
            arrows = *(s32 *)(screen + 0x290) >= 2;
            if (*(s32 *)(screen + 0x290) < *(s32 *)(screen + 0x2A8)) {
                arrows |= 2;
            }
            {
                f32 y = position[1];
                func_L39_0068A2D0(screen, arrows, 3, 3, D_001DDC54_sda, y);
            }
        }
    }
    return handled;
}
/* localdecomp:end func_L39_006BA498 */
