#include "common.h"

/* localdecomp:start func_L39_006A8E38 */
__asm__(".extern D_L39_00241640, 16");
__asm__(".extern D_L39_0024D760, 16");

typedef struct {
    char pad[0x48];
    void *accounts;
} ResultsAccountsData;

extern u8 *D_L39_00241640;
extern ResultsAccountsData *D_L39_0024D760;
extern void *func_L39_006D9328(void *, void *);

/* mp_results_account_stats: (unused, slot) Look up the account for a results slot. Return its
 * stats at +0x48 or zero on failure. */
s32 func_L39_006A8E38(s32 unused, s32 slot)
{
    void *accountId;
    s32 player;

    accountId = *(void **)((u8 *)D_L39_00241640 + (slot << 2) + 0x150);
    player = func_L39_006D9328(D_L39_0024D760->accounts, accountId);
    if (player) {
        return player + 0x48;
    }
    return 0;
}
/* localdecomp:end func_L39_006A8E38 */

LINKER_REMNANT("asm/levels", func_L39_006A8E80);

/* localdecomp:start func_L39_006A8E90 */
extern u8 D_L39_004AD9C0[];
extern u8 D_001DD250_sda;
extern u8 D_001DD251_sda;
extern u16 *D_001DD254_sda;

extern s32 D_001DD24C_sda;
extern s32 func_0038E1C8();

/* mp_keyboard_init_encoding: Read the byte order marker and point past it to the 16-bit
 * character table. */
void func_L39_006A8E90(void)
{
    /* FF FE and FE FF select opposite byte orders. */
    if (D_L39_004AD9C0[0] == 0xFF) {
        D_L39_004AD9C0[1] = 0xFE;
        D_001DD250_sda = 1;
        D_001DD251_sda = 0;
    } else if (D_L39_004AD9C0[1] == 0xFF) {
        D_L39_004AD9C0[0] = 0xFE;
        D_001DD250_sda = 1;
        D_001DD251_sda = 1;
    }
    D_001DD254_sda = (u16 *)&D_L39_004AD9C0[2];
    D_001DD24C_sda = func_0038E1C8();
}
/* localdecomp:end func_L39_006A8E90 */

/* localdecomp:start func_L39_006A8F08 */
extern u16 D_L39_004B0688[][5];

/* mp_keyboard_copy_layout: (layout, pages) Copy the active pages for all 52 keys into the
 * working layout. */
void func_L39_006A8F08(u16 (*layout)[5], s32 pages)
{
    s32 key, page;
    for (key = 0; key < 52; key++) {
        for (page = 0; page < pages; page++) {
            D_L39_004B0688[key][page] = layout[key][page];
        }
    }
}
/* localdecomp:end func_L39_006A8F08 */

/* localdecomp:start func_L39_006A8F60 */
extern u8 D_001DD250_sda;
extern u8 D_001DD251_sda;
extern u16 *D_001DD254_sda;

/* mp_keyboard_read_code: (index) Return a character in native byte order or zero if the
 * character table is disabled. */
s16 func_L39_006A8F60(s32 index)
{
    s32 code = 0;
    s16 raw;

    if (D_001DD250_sda != 0) {
        raw = D_001DD254_sda[index];
        code = raw;
        /* An FE FF marker stores the high byte first. */
        if (D_001DD251_sda != 0) {
            code = ((raw & 0xFF) << 8) | ((raw >> 8) & 0xFF);
        }
    }
    return code;
}
/* localdecomp:end func_L39_006A8F60 */

/* localdecomp:start func_L39_006A8FB0 */
extern s32 D_001DD24C_sda;
extern u8 D_001DD250_sda;
extern s32 D_001DD258_sda;
extern s32 D_001DD25C_sda;
extern s32 D_001DD260_sda;
extern s16 func_L39_006A8F60(s32 a0);

/* mp_keyboard_glyph: (character) Map a character to the keyboard glyph index. Fall back to
 * space when the extended lookup fails. */
s32 func_L39_006A8FB0(s16 character)
{
    s32 glyph;
    s32 i;
    s32 asciiIndex;
    s32 asciiCount;
    s32 ordinal;
    s32 code;

    if (D_001DD250_sda == 0) {
        return (u8)character;
    }
    glyph = -1;
    asciiCount = D_001DD24C_sda < D_001DD260_sda ? D_001DD24C_sda : D_001DD260_sda;
    ordinal = D_001DD258_sda;
    for (asciiIndex = 0; glyph < 0 && asciiIndex < asciiCount; asciiIndex++) {
        if (asciiIndex == character - 0x20) {
            glyph = character;
        }
    }
    for (i = asciiCount; glyph < 0 && i < D_001DD24C_sda; i++) {
        code = func_L39_006A8F60(i);
        if (code >= 0x80) {
            switch ((u8)ordinal) {
            case 0:
            case 0x25:
            case 0x5C:
                ordinal++;
            }
            if (code == character) {
                glyph = ordinal + D_001DD25C_sda;
            }
            ordinal++;
        }
    }
    return glyph >= 0 ? glyph : 0x20;
}
/* localdecomp:end func_L39_006A8FB0 */

/* localdecomp:start func_L39_006A90F0 */
extern u16 D_L39_004B0688[][5];

/* mp_keyboard_has_character: (character) Return 1 if a key on the layout contains the
 * character, otherwise 0. */
u8 func_L39_006A90F0(s32 character)
{
    s32 page;
    s32 key;
    s32 missing = 1;

    for (page = 0; missing && page < 5; page++) {
        for (key = 0; missing && key < 52; key++) {
            if (character == (s16)D_L39_004B0688[key][page]) {
                missing = 0;
            }
        }
    }
    return missing ^ 1;
}
/* localdecomp:end func_L39_006A90F0 */
