#include "common.h"

typedef struct Row_00431150 {
    /* 0x00 */ u8 pad0[0xA];
    /* 0x0A */ s16 text_id;
    /* 0x0C */ s16 mapped_key;
    /* 0x0E */ u8 pad1[0x28 - 0xE];
} Row_00431150;
typedef struct Table_00431150 {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ Row_00431150 *rows;
} Table_00431150;
typedef struct Rec_00431150 {
    /* 0x00 */ u8 pad0[0x7C];
    /* 0x7C */ s32 amount;
    /* 0x80 */ u8 pad1[0xF0 - 0x80];
} Rec_00431150;

/* localdecomp:start func_L01_00431150 */
extern Table_00431150 D_L01_001F3FA0;
extern Rec_00431150 D_L01_002C5600[];
extern u8 D_1425C0[];
extern char D_L01_001D7268[];
extern char D_L01_001D7270[];
extern u8 *func_00381FF0(s32);
extern void func_11B2E8(char *, char *, ...);

/* Writes the label text of map icon `icon` to `out`, filling a `%` escape: `%b` becomes the
   amount from the item's weapon-table row. The text is cut off at the escape if nothing follows
   it. */
void func_L01_00431150(int icon, unsigned char *out)
{
    unsigned char insert[80];
    const unsigned char *text = func_00381FF0(D_L01_001F3FA0.rows[icon].text_id);
    unsigned char *p = insert;
    if (!text)
        return;
    while (*text && *text != '%')
        *out++ = *text++;
    if (!*text) {
        *out = *text;
        return;
    }
    ++text;
    if (*text == 'b') {
        int item = D_L01_001F3FA0.rows[icon].mapped_key;
        Rec_00431150 *row = &D_L01_002C5600[D_1425C0[item]];
        func_11B2E8((char *)insert, D_L01_001D7268, row->amount);
    } else {
        func_11B2E8((char *)insert, D_L01_001D7270);
    }
    ++text;
    while (*p)
        *out++ = *p++;
    while (*text)
        *out++ = *text++;
    *out = 0;
}
/* localdecomp:end func_L01_00431150 */

/* localdecomp:start func_L01_004312D8 */
__asm__(".extern D_001D545C, 16");
extern int D_001D545C;
extern int D_L01_002F14B0[];
extern int D_L01_001EFE20[];

/* from rac2-decomp's func_L00_00309140 */
void func_L01_004312D8(int value, int slot) {
    int level = D_001D545C;
    if (level < 19) {
        slot += D_L01_002F14B0[level];
        D_L01_001EFE20[slot] = value;
    }
}
/* localdecomp:end func_L01_004312D8 */
