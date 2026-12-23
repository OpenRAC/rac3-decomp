#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_0039E5E0();
typedef struct {
    s32 port;  s32 slot;  s32 type;  s32 free;
    s32 f10;   s32 f14;   s16 f18;   s16 f1A;   s32 f1C;
    s32 f20;   s32 f24;   s32 f28;   s32 f2C;   s32 f30;
    u8 p34[0x18]; s32 f4C; u8 p50[0x18]; s32 f68; u8 p6C[0x18]; s32 f84; u8 p88[0x18];
} MC_397490;
typedef struct {
    MC_397490 c[2];
    s32 f140, f144, f148, f14C, f150, f154, f158, f15C, f160, f164, f168, f16C, f170, f174, f178, f17C, f180, f184, f188;
} S_397490;
extern S_397490 D_142430_0039C410;
extern s32 func_0039E788();
extern void func_0039E8E0();
extern s32 func_0039E998();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0039E5E0 */
extern u8 D_00332388[];
extern u8 D_00332618[];
extern s32 func_0039E6A8();
extern s32 func_0039E7C8();
/* Builds the main save data at out: the sizes of the two section kinds, then the main section
   followed by the 37 per-level sections. */
void func_0039E5E0(u8 *out) {
    s32 i;
    *(s32 *)out = func_0039E6A8(D_00332388);
    *(s32 *)(out + 4) = func_0039E6A8(D_00332618);
    out += 8;
    out += func_0039E7C8(out, 0, D_00332388);
    for (i = 0; i < 0x25; i++) {
        out += func_0039E7C8(out, i, D_00332618);
    }
}
/* localdecomp:end func_0039E5E0 */

/* localdecomp:start func_0039E688 */
extern void func_12DA60(void);
/* Initializes the memory card library. */
void func_0039E688(void) {
    func_12DA60();
}
/* localdecomp:end func_0039E688 */

/* localdecomp:start func_0039E6A8 */
/* Returns the packed size in bytes of a save section described by table (16-byte entries ending
   with a zero first word, data size in the second word), counting entry headers, 4-byte padding
   and the section's header and terminator. */
s32 func_0039E6A8(s32 *table) {
    s32 total = 8;
    if (table[0] != 0) {
        do {
            total += 8;
            total += table[1];
            table += 4;
            total = (total + 3) & ~3;
        } while (table[0] != 0);
    }
    return total + 8;
}
/* localdecomp:end func_0039E6A8 */

/* localdecomp:start func_0039E6E0 */
extern u8 D_00332388[];
/* Returns a 16-bit CRC (polynomial 0x1F45, initial value 0x8320) over length bytes of data, or 0
   if length is larger than the main save section. */
u16 func_0039E6E0(u8 *data, u32 length) {
    u8 *end;
    s32 crc;
    s32 bit;
    if ((u32)func_0039E6A8((s32 *)D_00332388) < length) return 0;
    end = data + length;
    crc = 0xEDB88320;
    for (; data < end; data++) {
        crc ^= *data << 8;
        for (bit = 7; bit >= 0; bit--) {
            if (crc & 0x8000) crc = (crc << 1) ^ 0x1F45;
            else crc = crc << 1;
        }
    }
    return crc;
}
/* localdecomp:end func_0039E6E0 */

/* localdecomp:start func_0039E788 */
s32 func_0039E6E0_0039E788(void *, s32);

/* Returns 1 if a save section's stored checksum is non-zero and matches its data. The section
   starts with the data size and the checksum. */
s32 func_0039E788(s32 *section) {
    s32 valid = 0;
    s32 stored_crc = section[1];
    s32 size = section[0];

    if (stored_crc != 0) {
        valid = func_0039E6E0_0039E788(section + 2, size) == stored_crc;
    }
    return valid;
}
/* localdecomp:end func_0039E788 */

/* localdecomp:start func_0039E7C8 */
extern void func_0038CB78(void *, s32, s32);
extern void func_0038CC88();
extern u16 func_0039E6E0(u8 *p, u32 n);
/* Packs one save section at dst from the entry table, taking element number index of each
   entry's data array, then writes the section's size and checksum. Entries tagged 0x1770 are
   written as zeros. Returns the bytes written. */
s32 func_0039E7C8(u8 *dst, s32 index, s32 *table) {
    s32 size = 0;
    u8 *out = dst + 8;
    s32 *entry;
    s32 t, u, w;
    if (table[0] != 0) {
        entry = table;
        do {
            size += 8;
            w = index * entry[1];
            u = entry[0];
            t = u + w;
            *(s32 *)out = entry[2];
            *(s32 *)(out + 4) = entry[1];
            out += 8;
            if (entry[2] == 0x1770) {
                func_0038CB78(out, 0, entry[1]);
            } else {
                func_0038CC88(out, t, entry[1]);
            }
            out += entry[1];
            size += entry[1];
            entry += 4;
            out = (u8 *)((s32)out + 3 & ~3);
            size = (size + 3) & ~3;
        } while (entry[0] != 0);
    }
    size += 8;
    *(s32 *)(out + 4) = 0;
    *(s32 *)out = -1;
    *(s32 *)(dst + 4) = func_0039E6E0(dst + 8, size);
    *(s32 *)dst = size;
    return size + 8;
}
/* localdecomp:end func_0039E7C8 */

/* localdecomp:start func_0039E8E0 */
typedef struct { u8 b[8]; } V8_399948;
typedef struct { s32 f0, f4, f8, fC; V8_399948 f10; s32 f18; } E_399948;
typedef struct { u8 p0[0x30]; E_399948 e[4]; } R_399948;
extern R_399948 D_00142430_0039E8E0[];
extern s32 func_0039E788();
/* Fills the header of one save on one card from the loaded save data: a few values and an 8-byte
   time stamp, plus a flag set when the checksum fails. */
void func_0039E8E0(u8 *data, s32 port, s32 save) {
    s32 corrupt = func_0039E788(data) == 0;
    data += 0x10;
    D_00142430_0039E8E0[port].e[save].f18 = corrupt;
    D_00142430_0039E8E0[port].e[save].f0 = *(s32 *)data;
    data += 0xC;
    D_00142430_0039E8E0[port].e[save].f4 = *(s32 *)data;
    D_00142430_0039E8E0[port].e[save].f8 = data[0x32];
    data += 0x88;
    D_00142430_0039E8E0[port].e[save].fC = *(s32 *)data;
    *(V8_399948 *)((u8 *)D_00142430_0039E8E0 + 0x40 + save * 0x1C + port * 0xA0) = *(V8_399948 *)(data + 0xC);
}
/* localdecomp:end func_0039E8E0 */

/* func_0039E998: from the US C of func_00399A00 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */


/* localdecomp:start func_0039E998 */
typedef struct { u8 *data; s32 size, tag, status; } E_399A00;
extern s32 D_001D6310;
extern s32 func_0039E788();
extern s32 func_0039E6A8();
extern s32 func_0011A01C();
extern void func_0038CC88();
/* Unpacks a save section back into the data arrays of its entry table, element number index.
   Returns the number of problems found (unknown, short or missing entries, size mismatch) and
   adds it to the current card's load error count; returns 1 if the checksum fails. */
s32 func_0039E998(u8 *section, u8 *end, s32 index, E_399A00 *table) {
    s32 errors, total, i, n;
    u8 *dest, *src;
    s32 *slot;
    s32 val;

    if (func_0039E788(section) == 0) return 1;
    section += 8;
    errors = 0;
    total = 8;
    for (i = 0; table[i].data != 0; i++) table[i].status = 0;
    while (section < end && *(s32 *)section != -1) {
        for (i = 0; table[i].data != 0; i++) {
            if (table[i].tag == *(s32 *)section) break;
        }
        if (table[i].data != 0) {
            dest = table[i].data + index * table[i].size;
            if (((s32 *)section)[1] == table[i].size) {
                table[i].status = 1;
                n = table[i].size;
            } else if (((s32 *)section)[1] < table[i].size) {
                n = ((s32 *)section)[1];
                table[i].status = -1;
            } else {
                table[i].status = -2;
                n = table[i].size;
            }
            src = section + 8;
            if (func_0011A01C(dest, src, n)) D_001D6310++;
            if (table[i].tag != 0x1770) {
                func_0038CC88(dest, src, n);
                total += 8 + ((n + 3) & ~3);
            } else {
                total += 8 + ((((s32 *)section)[1] + 3) & ~3);
            }
        } else {
            errors++;
        }
        section += 8 + ((((s32 *)section)[1] + 3) & ~3);
    }
    total += 8;
    if (total != func_0039E6A8(table)) errors++;
    section += 8;
    for (i = 0; table[i].data != 0 && table[i].tag != *(s32 *)section; i++) {
        if (table[i].status <= 0) errors++;
    }
    slot = &D_142430_0039C410.c[D_142430_0039C410.f14C].f24;
    val = *slot;
    val += errors;
    *slot = val;
    return errors;
}
/* localdecomp:end func_0039E998 */
