#include "common.h"

/* localdecomp:start func_L01_00437AF8 */
extern u8 *D_L01_002E99F0[];

/* Returns the 48-byte record `index` of level `level` (below 96) in the table D_L01_002E99F0, or
   0. Probably a mission record. */
u8 *func_L01_00437AF8(u32 level, s32 index) {
    u8 *record = 0;
    if (level < 96) {
        record = D_L01_002E99F0[level] + index * 48;
    }
    return record;
}
/* localdecomp:end func_L01_00437AF8 */

/* localdecomp:start func_L01_00437B38 */
extern u8 *func_L01_00437AF8(u32 a0, s32 a1);

/* Looks up the record named by a byte pair (level plus one, index) through func_L01_00437AF8. */
void func_L01_00437B38(unsigned char *pair)
{
    ((void (*)(int, int))func_L01_00437AF8)(pair[0] - 1, pair[1]);
}
/* localdecomp:end func_L01_00437B38 */

LINKER_REMNANT("asm/levels", func_L01_00437B60);

/* localdecomp:start func_L01_00437B68 */
typedef struct {
    s32 w0;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 pad7;
    s32 w8;
    s32 wC;
    u8 b10;
    u8 pad11[3];
} O_00437B68;

typedef struct {
    s16 h0;
    u8 pad2[6];
    s16 h8;
    u8 padA[0x18 - 0xA];
    u16 flags;
    s16 h1A;
    s16 a1C[8];
    s16 h2C;
    s16 h2E;
} M_00437B68;

typedef struct {
    u8 *p[4];
} L_00437B68;

extern L_00437B68 D_L01_001D7B48;
extern s32 func_0039F4B0(u8 *);

/* Walks up to four lists of (level, index) byte pairs and fills `entries` with an entry for each
   visible record, optionally only those of one level. Returns 1 if it found between 1 and
   `max_count` entries. Probably builds the mission list. */
s32 func_L01_00437B68(O_00437B68 *entries, s32 *out_count, s32 max_count, s32 level_filter) {
    L_00437B68 lists = D_L01_001D7B48;
    s32 i;
    s32 j;
    u8 *pair;
    s32 level_plus_one;
    s32 index;
    M_00437B68 *record;
    s32 excluded;
    s32 h;
    s32 text;
    O_00437B68 *p;

    *out_count = 0;
    for (i = 0; lists.p[i] != 0; i++) {
        for (j = 0; !func_0039F4B0(lists.p[i] + j * 2) && *out_count < max_count; j++) {
            pair = (u8 *)(j * 2 + (s32)lists.p[i]);
            level_plus_one = pair[0];
            index = pair[1];
            record = (M_00437B68 *)(D_L01_002E99F0[level_plus_one - 1] + index * 48);
            if (record->flags & 2) {
                continue;
            }
            if (record->h2C == 0) {
                continue;
            }
            if ((record->flags & 1) && record->h2C == 2) {
                continue;
            }
            excluded = 1;
            if (level_filter != -1) {
                if (level_plus_one == level_filter) excluded = 0;
            } else {
                excluded = 0;
            }
            if (excluded) {
                continue;
            }
            entries[*out_count].b10 = level_plus_one - 1;
            entries[*out_count].w0 = record->h8;
            entries[*out_count].b4 = record->h2C == 2;
            entries[*out_count].b6 = *(u8 *)record;
            p = &entries[*out_count];
            if (p->b4) {
                text = 0x8D4;
            } else {
                text = record->a1C[record->h2E];
            }
            p->w8 = text;
            h = record->h0;
            entries[*out_count].b5 = (u32)h >> 8;
            entries[*out_count].wC = record->h1A;
            (*out_count)++;
        }
    }
    return *out_count > 0 && *out_count <= max_count;
}
/* localdecomp:end func_L01_00437B68 */

LINKER_REMNANT("asm/levels", func_L01_00437DC8);
