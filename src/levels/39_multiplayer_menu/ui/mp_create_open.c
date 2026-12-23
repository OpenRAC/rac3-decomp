#include "common.h"

/* localdecomp:start func_L39_0069A170 */
typedef struct CreateWidgetMethods {
    u8 pad0[0x24];
    void (*setText)(void *, s32);
    u8 pad28[0x40 - 0x28];
    void (*setFont)(void *, s32);
    void (*setTextOffset)(void *, s32, f32, f32);
    u8 pad48[0x4C - 0x48];
    void (*setFlags)(void *, s32, s32);
    u8 pad50[0x60 - 0x50];
    void (*setChecked)(void *, s32);
    u8 pad64[0xA8 - 0x64];
    void (*setNumber)(void *, s32);
    u8 padAC[0xB8 - 0xAC];
    void (*setEditText)(void *, void *);
} CreateWidgetMethods;
typedef struct CreateWidget {
    u8 pad0[0x60];
    CreateWidgetMethods *methods;
} CreateWidget;
typedef struct CreateEntriesRef {
    s32 entries[16];
} CreateEntriesRef;
typedef struct CreateScreen {
    u8 pad0[0x110];
    CreateWidget *items[14];
    u8 pad148[0x2A8 - 0x148];
    s32 source;
    u8 pad2AC[0x2DC - 0x2AC];
    s32 timeLimit;
    u8 pad2E0[0x304 - 0x2E0];
    u8 gameName[1];
} CreateScreen;
extern CreateEntriesRef D_L39_00248218;
extern u8 D_L39_00248148[];
extern u8 D_001A5D2E[];
extern s32 func_L39_0067F100(s32);
extern void func_L39_0068A9B8(s32);
extern s32 func_00381FF0(s32);
extern void func_L39_00689BD8(void *, s32);
extern void func_L39_00689D28(void *, s32);
extern void func_L39_00689E58(void *, s32, f32, f32, u32);
extern void func_L39_00689DB8(void *, s32);
extern void func_L39_0068A6D0(void *, s32, f32, f32, f32, f32, u32);
extern void func_L39_0068A4A8(void *, s32, s32, f32, f32, f32, f32, u32);
extern void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_L39_0068AAB8(void *);
extern s32 func_L39_0068B2F8(void *, s32, s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern s32 func_003825F8(s32, s32, s32, s32, s32, s32);
extern void func_L39_0069BA50(void *);
extern void func_L39_0069BED8(void *);

/* mp_create_open: (screen) Screen 12 (Create Game). Set up the three panels, initial game name,
 * map preview and rules. */
void func_L39_0069A170(CreateScreen *screen)
{
    CreateEntriesRef passwordTable;
    CreateWidget *item;
    s32 defaultPassword;
    s32 i;

    func_L39_0067F100(0x2D0000);
    func_L39_0068A9B8(0);
    func_L39_00689BD8(screen, func_00381FF0(0xFE5));
    func_L39_00689D28(screen, func_00381FF0(0x124));
    func_L39_00689E58(screen, func_00381FF0(0x132B), 1.0f, 1.0f, 0x706EC8FF);
    func_L39_00689DB8(screen, func_00381FF0(0xCD5));
    func_L39_0068A6D0(screen, 0, 0.293000013f, 0.5f, 0.409999996f, 0.725000024f, 0x332299DE);
    func_L39_0068A6D0(screen, 1, 0.708000004f, 0.266000003f, 0.405000001f, 0.254999995f, 0x332299DE);
    func_L39_0068A6D0(screen, 2, 0.708000004f, 0.630999982f, 0.405000001f, 0.460999995f, 0x332299DE);
    func_L39_0068A4A8(screen, 0, 10, 0.293000013f, 0.19685711f, 0.050357163f, 0.389999986f, 0x332299DE);
    func_L39_0068A4A8(screen, 1, 2, 0.293000013f, 0.700428605f, 0.050357163f, 0.389999986f, 0x332299DE);
    func_L39_00689F00(screen, 0, 3, 3, 1.5f, 1.5f, 0.389999986f, 0.0350000001f, 0.0410000011f, 0.100000001f);
    func_L39_0068AAB8(screen);
    func_L39_0068B2F8(screen, 0, 0);
    item = screen->items[7];
    item->methods->setNumber(item, screen->timeLimit);
    item = screen->items[8];
    item->methods->setChecked(item, 0);
    func_00381FF0(0x1423);
    func_00120048(screen->gameName, D_L39_00248148, 14, D_001A5D2E);
    item = screen->items[0];
    item->methods->setEditText(item, screen->gameName);
    passwordTable = D_L39_00248218;
    defaultPassword = passwordTable.entries[func_003825F8(0, 15, 16, 1, 0, 0)];
    if (screen->source != 4) {
        item = screen->items[9];
        item->methods->setText(item, defaultPassword);
    }
    item = screen->items[9];
    item->methods->setTextOffset(item, 1, 0.358900011f, 0.0f);
    item = screen->items[0];
    item->methods->setTextOffset(item, 1, 1.0f, 0.0f);
    item = screen->items[1];
    item->methods->setTextOffset(item, 1, 0.25f, 0.0f);
    item = screen->items[12];
    item->methods->setFlags(item, 0x8000, 1);
    item = screen->items[13];
    item->methods->setFlags(item, 0x8000, 1);
    for (i = 0; i < 12; i++) {
        item = screen->items[i];
        item->methods->setFont(item, 1);
        item = screen->items[i];
        item->methods->setFlags(item, 0x40, 1);
    }
    func_L39_0069BA50(screen);
    func_L39_0069BED8(screen);
}
/* localdecomp:end func_L39_0069A170 */
