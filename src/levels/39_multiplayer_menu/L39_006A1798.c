#include "common.h"

typedef struct { char pad[0x70]; char *f70; } T;

/* localdecomp:start func_L39_006A1798 */
typedef struct FindGameWidget FindGameWidget;
typedef struct {
    u8 pad0[0x1C];
    s32 (*setState)(FindGameWidget *, s32, s32);
    u8 pad20[0x40 - 0x20];
    s32 (*setFont)(FindGameWidget *, s32);
    s32 (*setTextOffset)(FindGameWidget *, s32, f32, f32);
    u8 pad48[0x4C - 0x48];
    s32 (*setFlags)(FindGameWidget *, s32, s32);
    u8 pad50[0x54 - 0x50];
    s32 (*setFit)(FindGameWidget *, s32);
    u8 pad58[0x5C - 0x58];
    s32 (*setWidth)(FindGameWidget *, f32);
    u8 pad60[0x6C - 0x60];
    s32 (*setChoices)(FindGameWidget *, s32, void *);
    u8 pad70[0x84 - 0x70];
    s32 (*setListMode)(FindGameWidget *, s32);
    s32 (*setSelection)(FindGameWidget *, s32);
    u8 pad8C[0x90 - 0x8C];
    s32 (*setRowHeight)(FindGameWidget *, f32);
    s32 (*setScale)(FindGameWidget *, f32);
    u8 pad98[0xE4 - 0x98];
    s32 (*setListWidth)(FindGameWidget *, f32);
} FindGameWidgetMethods;
struct FindGameWidget {
    u8 pad[0x60];
    FindGameWidgetMethods *methods;
    u8 pad64[0xB4 - 0x64];
    s32 textId;
};
typedef struct {
    u8 pad0[0x80];
    u8 hasCapacity;
    u8 pad81[0x88 - 0x81];
    s32 capacity;
    u8 pad8C[0x104 - 0x8C];
    u8 hasRules;
    u8 pad105[0x10C - 0x105];
    s32 ruleSet;
    u8 pad110[0x134 - 0x110];
    u8 hasMap;
    u8 pad135[0x13C - 0x135];
    s32 map;
    u8 hasMode;
    u8 pad141[0x148 - 0x141];
    s32 mode;
} FindGameHasCapacityData;
typedef struct {
    u8 pad0[0x110];
    FindGameWidget *items[13];
    u8 pad144[0x2A8 - 0x144];
    u8 initialized;
    u8 pad2A9[3];
    s32 location;
    s32 cityId;
    u8 pad2B4[4];
    u8 refresh;
    u8 firstPass;
    u8 secondPass;
    u8 pad2BB[0x10C4 - 0x2BB];
    u8 defaultFilters[0x1298 - 0x10C4];
    u8 cityFilters[0x146C - 0x1298];
    u8 clanFilters[0x1640 - 0x146C];
    FindGameHasCapacityData *filters;
} FindGameScreen;

extern void func_L39_0067F100(s32);
extern void func_L39_0068A9B8(s32);
extern s32 func_00381FF0(s32);
extern void func_L39_00689BD8(void *, s32);
extern void func_L39_00689D28(void *, s32);
extern void func_L39_00689DB8(void *, s32);
extern void func_L39_00689B80(void *);
extern void func_L39_0068A6D0(void *, s32, f32, f32, f32, f32, u32);
extern void func_L39_0068A4A8(void *, s32, s32, u32, f32, f32, f32, f32);
extern void func_L39_0068A7B8(void *, s32, u32, f32, f32, f32, f32);
extern void func_L39_006A2038(void *);
extern void func_L39_0068AAB8(void *);
extern void func_L39_0068B2F8(void *, s32, s32);
extern void func_L39_006CC8F0(void *, s32, s32, s32);
extern void func_L39_005958A0(void *, void *, s32);
extern s32 func_00120884(char *);
extern s32 func_L01_00518010(s32, s32);
extern s32 func_003E8898(s32, f32, f32);
extern void *func_L39_006A29D0(s32, s32);
extern s32 func_L39_006CC930(void *);
extern void func_L39_006CC918(void *, s32);
__asm__(".extern D_001E1A68_sda, 8");
extern u8 D_001E1A68_sda[] __attribute__((section(".sdata")));
typedef struct { u8 pad[0xB7]; u8 language; } FindGameLanguageData;
extern FindGameLanguageData D_001A5810;
__asm__(".extern D_L39_0024D760, 16");
extern T *D_L39_0024D760;

/* mp_find_game_open: (screen) Screen 15 (Find Game). Restore the active filters, disable the
 * waiting row and schedule the first list request. */
void func_L39_006A1798(FindGameScreen *screen) {
    void *labels[2];
    void *waitingText;
    FindGameWidget *skillItem;
    FindGameHasCapacityData *filters;
    s32 ruleIndex;
    s32 mapIndex;
    s32 capacityIndex;
    s32 modeIndex;
    s32 i;

    func_L39_0067F100(0x300000);
    func_L39_0068A9B8(0);
    func_L39_00689BD8(screen, func_00381FF0(0xF65));
    func_L39_00689D28(screen, func_00381FF0(0x124));
    func_L39_00689DB8(screen, func_00381FF0(0xCD5));
    func_L39_00689B80(screen);
    func_L39_0068A6D0(screen, 0, 0.3f, 0.458f, 0.42f, 0.63f, 0x332299DE);
    func_L39_0068A4A8(screen, 0, 5, 0x332299DE, 0.3f, 0.2546667f, 0.10166669f, 0.39f);
    func_L39_0068A6D0(screen, 1, 0.3f, 0.82f, 0.42f, 0.075f, 0x332299DE);
    func_L39_0068A6D0(screen, 2, 0.715f, 0.5f, 0.39f, 0.712f, 0x332299DE);
    func_L39_0068A4A8(screen, 3, 0xB, 0x332299DE, 0.715f, 0.26f, 0.05f, 0.36f);
    func_L39_0068A7B8(screen, 0, 0x331465B7, 0.715f, 0.21f, 0.63f, 0.36f);
    screen->items[7]->methods->setState(screen->items[7], 1, 0);
    screen->items[9]->methods->setState(screen->items[9], 1, 0);
    screen->items[10]->methods->setState(screen->items[10], 1, 0);
    screen->items[11]->methods->setState(screen->items[11], 1, 0);
    screen->items[12]->methods->setState(screen->items[12], 1, 0);
    func_L39_006A2038(screen);
    func_L39_0068AAB8(screen);
    func_L39_0068B2F8(screen, 6, 0);
    screen->initialized = 0;
    func_L39_006CC8F0(screen->defaultFilters, 0xC, 2, 0);
    func_L39_006CC8F0(screen->defaultFilters, 0xD, 2, screen->location);
    func_L39_006CC8F0(screen->defaultFilters, 3, 0, 8);
    func_L39_006CC8F0(screen->cityFilters, 0xC, 2, 0);
    func_L39_006CC8F0(screen->cityFilters, 0xD, 2, screen->location);
    func_L39_006CC8F0(screen->cityFilters, 3, 0, 8);
    func_L39_006CC8F0(screen->clanFilters, 0xC, 2, 1);
    func_L39_006CC8F0(screen->clanFilters, 0xD, 2, screen->location);
    func_L39_006CC8F0(screen->clanFilters, 3, 0, 8);
    screen->initialized = 1;
    labels[0] = (void *)func_00381FF0(0x1008);
    waitingText = (void *)func_00381FF0(0x1008);
    func_L39_005958A0(D_001E1A68_sda, waitingText, func_00120884((char *)func_00381FF0(0x1008)));
    labels[0] = D_001E1A68_sda;
    screen->items[8]->methods->setChoices(screen->items[8], 1, labels);
    screen->items[8]->methods->setListWidth(screen->items[8], 0.35f);
    screen->items[8]->methods->setScale(screen->items[8], 0.8f);
    screen->items[8]->methods->setRowHeight(screen->items[8], 0.05f);
    screen->items[8]->methods->setState(screen->items[8], 2, 0);
    screen->items[3]->methods->setFit(screen->items[3], 1);
    screen->items[3]->methods->setWidth(screen->items[3], 0.39f);
    skillItem = screen->items[3];
    func_L01_00518010(skillItem->textId, 1);
    func_003E8898(skillItem->textId, 0.24f, 0.0f);
    for (i = 0; i < 9; i++) {
        screen->items[i]->methods->setFlags(screen->items[i], 0x40, 1);
    }
    D_L39_0024D760->f70[0x10] = 0;
    filters = screen->filters;
    ruleIndex = 0;
    if (filters == (FindGameHasCapacityData *)screen->defaultFilters || filters == (FindGameHasCapacityData *)screen->cityFilters) {
        func_L39_006CC8F0(filters, 0xC, 2, 0);
        filters = screen->filters;
    }
    if (filters->hasRules) {
        ruleIndex = filters->ruleSet;
    }
    screen->items[0]->methods->setSelection(screen->items[0], ruleIndex);
    screen->cityId = 0;
    labels[1] = func_L39_006A29D0((s32)screen, 0);
    screen->items[5]->methods->setChoices(screen->items[5], 1, &labels[1]);
    filters = screen->filters;
    capacityIndex = 0;
    if (filters->hasCapacity) {
        capacityIndex = filters->capacity - 1;
    }
    screen->items[4]->methods->setSelection(screen->items[4], capacityIndex);
    filters = screen->filters;
    modeIndex = 0;
    if (filters->hasMode) {
        modeIndex = filters->mode + 1;
    }
    screen->items[2]->methods->setSelection(screen->items[2], modeIndex);
    mapIndex = 0;
    filters = screen->filters;
    if (filters->hasMap) {
        mapIndex = filters->map;
    }
    screen->items[0]->methods->setFont(screen->items[0], 1);
    screen->items[5]->methods->setFont(screen->items[5], 1);
    screen->items[4]->methods->setFont(screen->items[4], 1);
    screen->items[1]->methods->setFont(screen->items[1], 1);
    screen->items[2]->methods->setFont(screen->items[2], 1);
    screen->items[3]->methods->setFont(screen->items[3], 1);
    /* This language byte is also read directly as D_001A58C7. */
    switch (D_001A5810.language) {
    case 2:
        screen->items[0]->methods->setTextOffset(screen->items[0], 1, 0.24f, 0.0f);
        screen->items[1]->methods->setTextOffset(screen->items[1], 1, 0.26f, 0.0f);
        break;
    case 4:
        screen->items[0]->methods->setTextOffset(screen->items[0], 1, 0.24f, 0.0f);
        screen->items[1]->methods->setTextOffset(screen->items[1], 1, 0.31f, 0.0f);
        break;
    case 3:
    case 5:
        screen->items[0]->methods->setTextOffset(screen->items[0], 1, 0.23f, 0.0f);
        screen->items[1]->methods->setTextOffset(screen->items[1], 1, 0.29f, 0.0f);
        break;
    default:
        screen->items[0]->methods->setTextOffset(screen->items[0], 1, 0.25f, 0.0f);
        screen->items[1]->methods->setTextOffset(screen->items[1], 1, 0.34f, 0.0f);
        break;
    }
    screen->items[1]->methods->setSelection(screen->items[1], mapIndex);
    func_L39_006CC930(screen->filters);
    screen->items[8]->methods->setListMode(screen->items[8], 1);
    screen->items[8]->methods->setChoices(screen->items[8], 1, labels);
    screen->items[8]->methods->setState(screen->items[8], 2, 0);
    func_L39_006CC918(screen->filters, 0xD);
    func_L39_006CC918(screen->filters, 0xE);
    func_L39_006CC930(screen->filters);
    screen->firstPass = 0;
    screen->refresh = 1;
    screen->secondPass = 0;
}
/* localdecomp:end func_L39_006A1798 */
