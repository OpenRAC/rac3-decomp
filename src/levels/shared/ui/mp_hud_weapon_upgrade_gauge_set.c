#include "common.h"

/* declared by functions of L39_005DA870.c, which this file was cut from */
extern void func_003E82F8(s32);
extern s32 func_L01_00517190(s32, s32);
extern s32 func_L01_005170B8(s32, s32);

/* localdecomp:start func_L39_005DADF8 */
extern unsigned char D_L39_00243690[8];
extern int D_L39_00243698[2];
extern unsigned char D_L39_00243668[8];
extern int D_L39_00243670[2];
extern int D_L39_00243680[2];
extern char D_L39_002B5780[][24];
extern char D_L39_00243740[];
extern char D_L39_00243748[];
extern int func_00120048(char *, char *, ...);

/* Formats a pair of numbers (probably a count and its maximum, such as ammo) into player
   `player`'s HUD counter string, using a different format when both are 0. */
void func_L39_005DADF8(int value, int max_value, int player)
{
    if (D_L39_00243690[player])
        D_L39_00243698[player] = 0;
    D_L39_00243690[player] = 0;
    if (D_L39_00243668[player]) {
        D_L39_00243670[player] = value;
        D_L39_00243680[player] = max_value;
    }
    if (value == 0 && max_value == 0)
        func_00120048(D_L39_002B5780[player], D_L39_00243740);
    else
        func_00120048(D_L39_002B5780[player], D_L39_00243748, value, max_value);
}
/* localdecomp:end func_L39_005DADF8 */

/* localdecomp:start func_L39_005DAEB8 */
typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} U_005DAEB8;

/* one byte of a value stored encrypted: its key into a scramble table */
typedef struct {
    u8 key;
} Enc_005DAEB8;

typedef struct {
    u8 pad0[0x1A41];
    Enc_005DAEB8 max_flags;
    u8 pad1A42[0x20];
    Enc_005DAEB8 levels[8];
} S_005DAEB8;

extern u8 D_L39_00483A00[];
extern u8 D_L39_0049C340[];
extern s32 func_00381FF0(s32);
extern s32 func_L01_00516FD8(s32, s32);
extern s32 func_L01_005169C8(s32, f32);

/* Decodes a scrambled 16-bit value through the table D_L39_00483A00, using the key byte and its
   address. Returns 0 when the key is 0. */
static __inline__ u16 DecA_005DAEB8(Enc_005DAEB8 *value) {
    U_005DAEB8 buf;
    u8 *key = &value->key;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dest;

    if (*key == 0) {
        return 0;
    }
    n = *key;
    k = ((u32)key - n) & 7;
    m = n + 1;
    dest = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dest++ = D_L39_00483A00[((k + i) & 7) * 209 + m];
    }
    a = buf.w[0] ^ (u32)key;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* The same decoding as DecA_005DAEB8 through the table D_L39_0049C340. */
static __inline__ u16 DecB_005DAEB8(Enc_005DAEB8 *value) {
    U_005DAEB8 buf;
    u8 *key = &value->key;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dest;

    if (*key == 0) {
        return 0;
    }
    n = *key;
    k = ((u32)key - n) & 7;
    m = n + 1;
    dest = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dest++ = D_L39_0049C340[m + ((k + i) & 7) * 129];
    }
    a = buf.w[0] ^ (u32)key;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Updates player `item`'s HUD gauge and label for an item: if the item's bit is set in the flags
   it shows text 0x18B9 and a full gauge, otherwise text 0x18B8 and the item's level out of 3
   (probably a weapon upgrade). Both values are stored scrambled. */
void func_L39_005DAEB8(s32 item, S_005DAEB8 *player_data)
{
    f32 fraction;

    if (((s16)DecA_005DAEB8(&player_data->max_flags) >> item) & 1) {
        func_L01_00516FD8(0x2000A, func_00381FF0(0x18B9));
        func_L01_005169C8(0x20009, 1.0f);
    } else {
        func_L01_00516FD8(0x2000A, func_00381FF0(0x18B8));
        fraction = (s16)DecB_005DAEB8(&player_data->levels[item]) / 3.0f;
        if (fraction > 1.0f)
            fraction = 1.0f;
        if (fraction < 0.0f)
            fraction = 0.0f;
        func_L01_005169C8(0x20009, fraction);
    }
}
/* localdecomp:end func_L39_005DAEB8 */

/* localdecomp:start func_L39_005DB0E0 */
extern int D_L39_00243698[2];
extern u8 D_L39_00243690[8];
extern s32 D_L39_002436A8[2];
/* Flags `player` and stores 1 - `amount`, clamped to 0..1, together with `value`. */
void func_L39_005DB0E0(s32 value, s32 player, f32 amount) {
    f32 *remaining;
    D_L39_00243690[player] = 1;
    remaining = &((f32 *)&D_L39_00243698)[player];
    *remaining = 1.0f - amount;
    if (*remaining > 1.0f) {
        *remaining = 1.0f;
    }
    if (*remaining < 0.0f) {
        *remaining = 0.0f;
    }
    D_L39_002436A8[player] = value;
}
/* localdecomp:end func_L39_005DB0E0 */

/* localdecomp:start func_L39_005DB148 */
extern f32 D_L39_002436C0[2];
extern s32 D_L39_002436D0[2];

/* Stores 1 - `amount`, clamped to 0..1, for `player` and sets its two-frame timer. */
void func_L39_005DB148(s32 player, f32 amount)
{
    f32 *remaining;

    remaining = &D_L39_002436C0[player];
    *remaining = 1.0f - amount;
    if (*remaining > 1.0f) {
        *remaining = 1.0f;
    }
    if (*remaining < 0.0f) {
        *remaining = 0.0f;
    }
    D_L39_002436D0[player] = 2;
}
/* localdecomp:end func_L39_005DB148 */

/* localdecomp:start func_L39_005DB1A8 */
typedef struct {
    u8 pad0[0x12];
    u16 h12;
    u8 pad14[0x6C];
} S_005DB1A8;
extern S_005DB1A8 D_L39_0049C890[];
extern s32 D_001D7FD8_sda[2];
extern void func_003E82F8(s32);
extern s32 func_L01_00516D60(s32, s32);
extern s32 func_L01_00517190(s32, s32);
extern s32 func_L01_005170B8(s32, s32);

/* Shows up to nine of the 16 entries of `slots` that are nonzero as a centered row of icons on
   `player`'s HUD for 100 frames; entries equal to 2 are tinted differently. */
void func_L39_005DB1A8(s32 *slots, s32 player)
{
    s32 icons[9];
    u8 highlighted[9];
    s32 count = 0;
    s32 i;
    s32 item;
    s32 element;
    s32 j;
    s32 start;
    s32 end;
    S_005DB1A8 *items = D_L39_0049C890;

    for (item = 0; item < 16 && count < 9; item++) {
        if (slots[item] != 0) {
            icons[count] = items[item].h12;
            highlighted[count] = slots[item] == 2;
            count++;
        }
    }
    if (count != 0) {
        func_003E82F8(player);
        for (i = 0; i <= 16; i++)
            func_L01_00516D60(0x2001B + i, 0);
        func_L01_00516D60(0x20019, count & 1);
        func_L01_00516D60(0x2001A, (count ^ 1) & 1);
        start = 9 - count;
        end = count + 7;
        element = start;
        for (; element <= end; element += 2) {
            func_L01_00516D60(0x2001B + element, 1);
            j = (element - start) >> 1;
            func_L01_00517190(0x2001B + element, icons[j]);
            if (highlighted[j])
                func_L01_005170B8(0x2001B + element, 0x70D04040);
            else
                func_L01_005170B8(0x2001B + element, 0x706EC8FF);
        }
        D_001D7FD8_sda[player] = 100;
    }
}
/* localdecomp:end func_L39_005DB1A8 */
