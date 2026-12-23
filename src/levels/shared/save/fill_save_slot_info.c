#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/save/fill_save_slot_info.h"

typedef struct { u8 *f0; s32 f4, f8, fC; } SaveSection;
typedef struct { s32 f0; u8 p4[0x20]; struct { s32 f24; u8 p28[0x9C]; } c[1]; } S_005A8968;
typedef struct { u8 p0[0x14C]; s32 f14C; } SH_005A8968;

/* localdecomp:start func_L39_005A88B0 */
typedef struct {
    int first, second, third, fourth;
    char stamp[8];
    int invalid;
} SaveInfoEntry;
typedef struct {
    char header[0x30];
    SaveInfoEntry entries[4];
} SaveInfoSlot;
extern SaveInfoSlot mp_memcard_block[];
extern void *memcpy(void *, const void *, unsigned int);
int save_checksum_ok(char *a0);

/* from rac2-decomp's func_0029B0B0, renamed, constants adapted */
/* Fills the menu's summary of one save entry (slot, entry) from the save image at src: a damaged
   flag from the section checksum, four values and an 8-byte time stamp. */
void func_L39_005A88B0(char *src, int slot, int entry)
{
    mp_memcard_block[slot].entries[entry].invalid = save_checksum_ok(src) == 0;
    src += 0x10;
    mp_memcard_block[slot].entries[entry].first = *(int *)src;
    src += 0xC;
    mp_memcard_block[slot].entries[entry].second = *(int *)src;
    mp_memcard_block[slot].entries[entry].third = *(unsigned char *)(src + 0x32);
    src += 0x88;
    mp_memcard_block[slot].entries[entry].fourth = *(int *)src;
    memcpy(mp_memcard_block[slot].entries[entry].stamp, src + 0xC, 8);
}
/* localdecomp:end func_L39_005A88B0 */

/* localdecomp:start func_L39_005A8968 */
extern s32 D_001D79B0_sda;
extern S_005A8968 mp_memcard_block_short;
extern s32 save_checksum_ok();
extern s32 savegame_block_size();
extern s32 mp_memcmp();
extern void copy_memory_aligned();
/* Restores a save image into memory: after the checksum test, each chunk (id, size, data) is
   copied to the table entry with the same id, at copy number idx. Returns the number of problems
   (unknown, missing or resized chunks, or a wrong total), or 1 at once when the checksum fails. */
s32 func_L39_005A8968(u8 *cursor, u8 *end, s32 copy_index, SaveSection *table) {
    s32 problems, total, i, copy_size;
    u8 *dest, *chunk_data;
    s32 *slot;
    s32 val;

    if (save_checksum_ok(cursor) == 0) return 1;
    cursor += 8;
    problems = 0;
    total = 8;
    for (i = 0; table[i].f0 != 0; i++) table[i].fC = 0;
    while (cursor < end && *(s32 *)cursor != -1) {
        for (i = 0; table[i].f0 != 0; i++) {
            if (table[i].f8 == *(s32 *)cursor) break;
        }
        if (table[i].f0 != 0) {
            dest = table[i].f0 + copy_index * table[i].f4;
            if (((s32 *)cursor)[1] == table[i].f4) {
                table[i].fC = 1;
                copy_size = table[i].f4;
            } else if (((s32 *)cursor)[1] < table[i].f4) {
                copy_size = ((s32 *)cursor)[1];
                table[i].fC = -1;
            } else {
                table[i].fC = -2;
                copy_size = table[i].f4;
            }
            chunk_data = cursor + 8;
            if (mp_memcmp(dest, chunk_data, copy_size)) D_001D79B0_sda++;
            /* Chunk 0x1770 is compared but never copied back. */
            if (table[i].f8 != 0x1770) {
                copy_memory_aligned(dest, chunk_data, copy_size);
                total += 8 + ((copy_size + 3) & ~3);
            } else {
                total += 8 + ((((s32 *)cursor)[1] + 3) & ~3);
            }
        } else {
            problems++;
        }
        cursor += 8 + ((((s32 *)cursor)[1] + 3) & ~3);
    }
    total += 8;
    if (total != savegame_block_size(table)) problems++;
    cursor += 8;
    for (i = 0; table[i].f0 != 0 && table[i].f8 != *(s32 *)cursor; i++) {
        if (table[i].fC <= 0) problems++;
    }
    slot = &mp_memcard_block_short.c[((SH_005A8968 *)&mp_memcard_block_short)->f14C].f24;
    val = *slot;
    val += problems;
    *slot = val;
    return problems;
}
/* localdecomp:end func_L39_005A8968 */

/* localdecomp:start func_L39_005A8BF8 */
typedef struct { u8 p0[0x148]; s32 f148; u8 p14C[0x10]; s32 f15C; u8 p160[4]; s32 f164; s32 f168; u8 p16C[8]; s32 f174; u8 p178[4]; s32 f17C; } M_005A8BF8;
__asm__(".extern D_001D79B8_sda, 4");
extern s32 D_001D79B8_sda;
__asm__(".extern D_240320, 16");
extern s32 mp_settings_save_clock;
extern u8 mp_card_io_buffer[];
extern void sce_cd_read_clock(void *);
extern void clock_to_local_time(void *);
/* Reads the console clock and, when a save is wanted and allowed, builds the save image and
   posts memory card request 0x22. Returns 1 while that request is the pending one. */
s32 save_card_queue_write_mp(void) {
    sce_cd_read_clock(&mp_settings_save_clock);
    clock_to_local_time(&mp_settings_save_clock);
    if (((M_005A8BF8 *)&mp_memcard_block_short)->f148 == -1) return 0;
    if (((M_005A8BF8 *)&mp_memcard_block_short)->f17C != 0 && ((M_005A8BF8 *)&mp_memcard_block_short)->f15C < 3 && ((M_005A8BF8 *)&mp_memcard_block_short)->f164 < 0) {
        ((M_005A8BF8 *)&mp_memcard_block_short)->f174 = (s32)mp_card_io_buffer;
        save_section_pack(mp_card_io_buffer, 0, &D_001D79B8_sda);
        if (((M_005A8BF8 *)&mp_memcard_block_short)->f164 < 0) {
            ((M_005A8BF8 *)&mp_memcard_block_short)->f164 = 0x22;
            ((M_005A8BF8 *)&mp_memcard_block_short)->f168 = ((M_005A8BF8 *)&mp_memcard_block_short)->f148;
        }
    }
    return ((M_005A8BF8 *)&mp_memcard_block_short)->f164 == 0x22;
}
/* localdecomp:end func_L39_005A8BF8 */

/* localdecomp:start func_L39_005A8CC8 */
extern s32 mp_transition_state[];
__asm__(".extern D_2402A0, 16");
__asm__(".extern D_2402D0, 16");
__asm__(".extern D_2402E0, 16");
extern s32 D_2402A0, D_2402D0, D_2402E0;
/* Resets five words to -1: D_2402A0, D_2402D0, D_2402E0 and elements 6 and 12 of `mp_transition_state`. */
void func_L39_005A8CC8(void) {
    D_2402A0 = -1;
    D_2402D0 = -1;
    D_2402E0 = -1;
    mp_transition_state[12] = -1;
    mp_transition_state[6] = -1;
}
/* localdecomp:end func_L39_005A8CC8 */
