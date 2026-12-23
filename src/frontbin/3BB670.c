#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BB530.c's earlier functions */
extern void func_003BB7B0(s32);
extern s32 func_12C908(s32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_13B620(void);

LINKER_REMNANT("asm/remnants", func_003BB670);

/* localdecomp:start func_003BB678 */
/* Always returns 0. */
s32 func_003BB678(void) {
    return 0;
}
/* localdecomp:end func_003BB678 */

/* localdecomp:start func_003BB680 */
typedef struct { s32 f0; s32 f4; } E_3B61A0;
extern E_3B61A0 D_0037FA58[];
extern s32 D_0037FA64[];
extern char D_001D8C40[];
extern char D_001D8C48[];
extern s32 func_00381FF0();
extern void func_11B2E8();
/* Writes the level's display name into buf and returns buf. Most levels get the text 0xE2 in
   front of the name; levels 2, 5, 10 and 23 to 26 get the name alone. */
char *func_003BB680(char *buf, s32 level) {
    s32 has_prefix;
    s32 prefix;
    s32 level_name;
    char *fmt2;
    char *fmt;
    switch (level) {
    case 2:
    case 5:
    case 10:
    case 23:
    case 24:
    case 25:
    case 26:
        has_prefix = 0;
        break;
    default:
        has_prefix = 1;
        break;
    }
    if (has_prefix != 0) {
        fmt = D_001D8C40;
        prefix = func_00381FF0(0xE2);
        level_name = func_00381FF0(level > 0 ? D_0037FA58[level % 60].f4 : D_0037FA64[0]);
        func_11B2E8(buf, fmt, prefix, level_name);
    } else {
        fmt2 = D_001D8C48;
        level_name = func_00381FF0(level > 0 ? D_0037FA58[level % 60].f4 : D_0037FA64[0]);
        func_11B2E8(buf, fmt2, level_name);
    }
    return buf;
}
/* localdecomp:end func_003BB680 */

/* localdecomp:start func_003BB7B0 */
extern u8 D_001D8CB0;
/* Stores value in D_001D8CB0. */
void func_003BB7B0(s32 value) {
    D_001D8CB0 = value;
}
/* localdecomp:end func_003BB7B0 */

/* localdecomp:start func_003BB7B8 */
extern s32 D_001D8CEC;
/* Returns the level a level transition is going to. */
s32 func_003BB7B8(void) {
    return D_001D8CEC;
}
/* localdecomp:end func_003BB7B8 */

/* localdecomp:start func_003BB7C0 */
extern s32 D_001D8CE8;
/* Returns the level a level transition came from. */
s32 func_003BB7C0(void) {
    return D_001D8CE8;
}
/* localdecomp:end func_003BB7C0 */

/* localdecomp:start func_003BB7C8 */
extern void func_13BC30(s32, void *, unsigned long);
extern void func_003A54F0();
extern void func_11F0A0();
/* Loads a sound bank from bank_data and waits, pumping the sound system each frame, until the
   completion callback has written the result to handle. */
void func_003BB7C8(s32 bank_data, s32 *handle) {
    s32 pending;
    *handle = -1;
    func_13BC30(bank_data, func_003A54F0, (u32)handle);
    pending = -1;
    do {
        func_11F0A0(0);
        func_12C908(0);
        ((s32 (*)(void))func_13B620)();
    } while (*handle == pending);
}
/* localdecomp:end func_003BB7C8 */

/* localdecomp:start func_003BB838 */
/* Sound completion callback: stores the result at the address passed as user data. */
void func_003BB838(s32 result, long dest) {
    *(s32 *)dest = result;
}
/* localdecomp:end func_003BB838 */

extern s32 D_001D8CE0_003BB848;
extern s32 D_001DA1F0_003BB848[1];
extern s32 D_001DA218_003BB848[1];
extern s32 D_001DA240_003BB848[1];
extern void func_13CA20();
extern void func_13CA28();
extern void func_13B620_003BB848();
extern void func_13C0B8(s32, s32, s32, s32, s32, s32, void *, long);
/* localdecomp:start func_003BB848 */
/* from the boot_elf twin func_003BBC00 (src/boot_elf/text/3BB948.c) */
extern void func_003BB838(s32, long);
__asm__(".extern D_001DA218_003BB848, 16");
__asm__(".extern D_001DA240_003BB848, 16");
__asm__(".extern D_001DA1F0_003BB848, 16");
/* Plays the first sound of bank number index at full volume and stores its handle. Does nothing
   for an index out of range. */
void func_003BB848(s32 index) {
    s32 bank;
    s32 *handle;
    if (index >= 0 && index < D_001D8CE0_003BB848) {
        bank = D_001DA218_003BB848[index];
        handle = &D_001DA240_003BB848[bank];
        *handle = -1;
        func_13CA20();
        func_13C0B8(D_001DA1F0_003BB848[bank], 0, 1024, 0, 0, 0, func_003BB838, (long)handle);
        func_13CA28();
        func_13B620_003BB848();
    }
}
/* localdecomp:end func_003BB848 */

/* localdecomp:start func_003BB8F0 */
extern int D_001D8CE0_003BB8F0;
extern int D_001DA218[];
extern int D_001DA240[];
extern void func_13C230(int, int, int);

/* Sets the volume (1.0 is full) of the sound playing for bank number index, if there is one. */
void func_003BB8F0(float volume, int index) {
    int handle;
    register int offset __asm__("$3");
    register int *bank_map __asm__("$2");
    register int *handles __asm__("$4");
    register int invalid __asm__("$5");

    if (index >= 0 && index < D_001D8CE0_003BB8F0) {
        offset = index * 4;
        __asm__ volatile("" : "+r"(offset));
        bank_map = D_001DA218;
        offset += (int)bank_map;
        __asm__ volatile("" : "+r"(offset));
        handles = D_001DA240;
        __asm__ volatile("" : "+r"(handles));
        handle = handles[*(int *)offset];
        invalid = -1;
        if (handle != invalid) {
            func_13C230(handle, (int)(volume * 1024.0f), 0);
        }
    }
}
/* localdecomp:end func_003BB8F0 */
