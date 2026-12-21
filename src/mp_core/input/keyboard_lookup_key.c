#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u32 keyboard_translate_key();
extern void keyboard_sort_map(void *, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start keyboard_lookup_key */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 56 diffs:
 * the non-alt arm: retail loads 1 and clears it with movz when shift is 0, then reloads
 * the entry for the caps bit; this C turns `shift ? 1 : 0` into sltu and reuses the halfword. The
 * constants 1/2/3 sit in other registers. KeyMods_00191DB8 is defined with func_00191DB8 below.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (56 diffs) */
typedef struct {
    u16 caps : 1;
    u16 num : 1;
    u16 pad : 6;
    u16 key : 8;
    u16 characters[4];
} LookupEntry;

/* keyboard_lookup_key: Search the sorted table of entryCount keys. Apply mods to select a
 * character for key. Return the raw key with flag bits if translation fails. */
u32 keyboard_lookup_key(u8 key, KeyModifiers mods, void *table, s32 entryCount) {
    LookupEntry *entries = table;
    s32 lo = 0;
    s32 hi = entryCount - 1;
    u32 rawFlags = 0x80000000;

    while (lo <= hi) {
        s32 mid = (lo + hi) / 2;
        if (key < entries[mid].key) {
            hi = mid - 1;
        } else if (key > entries[mid].key) {
            lo = mid + 1;
        } else {

            if (entries[mid].num) {
                rawFlags |= 0x40000000;
                if (!mods.num) {
                    break;
                }
            }
            /* Reuse the upper bound for the plain, Shift, Alt or Alt-Shift column. */
            hi = 3;
            if (mods.alt) {
                if (!mods.shift) {
                    hi = 2;
                }
            } else {
                hi = 1;
                if (!mods.shift) {
                    hi = 0;
                }
                if (mods.caps) {
                    hi ^= entries[mid].caps;
                }
            }
            switch (hi) {
            case 0:
                return entries[mid].characters[0];
            case 1:
                return entries[mid].characters[1];
            case 2:
                return entries[mid].characters[2];
            case 3:
                return entries[mid].characters[3];
            default:
                return entries[mid].characters[0];
            }
        }
    }
    return key | rawFlags;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl keyboard_lookup_key\n"
    ".ent keyboard_lookup_key\n"
    "keyboard_lookup_key:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x10\n"
    "	addiu $7, $7, -0x1\n"
    "	sd $16, 0x0($sp)\n"
    "	andi $11, $4, 0xFF\n"
    "	sd $17, 0x8($sp)\n"
    "	lui $13, (0x80000000 >> 16)\n"
    "	bltz $7, .L00191BCC\n"
    "	daddu $12, $0, $0\n"
    "	srl $4, $5, 3\n"
    "	srl $2, $5, 1\n"
    "	srl $3, $5, 2\n"
    "	andi $15, $4, 0x1\n"
    "	andi $14, $3, 0x1\n"
    "	andi $24, $2, 0x1\n"
    "	andi $4, $5, 0x1\n"
    "	addiu $5, $0, 0x1\n"
    "	lui $25, (0x40000000 >> 16)\n"
    "	addiu $16, $0, 0x2\n"
    "	addiu $17, $0, 0x3\n"
    "	addu $2, $12, $7\n"
    ".L00191AC8:\n"
    "	srl $3, $2, 31\n"
    "	addu $2, $2, $3\n"
    "	sra $9, $2, 1\n"
    "	sll $10, $9, 2\n"
    "	addu $2, $10, $9\n"
    "	sll $2, $2, 1\n"
    "	addu $2, $2, $6\n"
    "	lbu $3, 0x1($2)\n"
    "	sltu $8, $3, $11\n"
    "	sltu $3, $11, $3\n"
    "	beqz $3, .L00191B00\n"
    "	nop\n"
    "	b .L00191BC0\n"
    "	addiu $7, $9, -0x1\n"
    ".L00191B00:\n"
    "	bnez $8, .L00191BC0\n"
    "	addiu $12, $9, 0x1\n"
    "	lhu $2, 0x0($2)\n"
    "	andi $2, $2, 0x2\n"
    "	beql $2, $0, .L00191B24\n"
    "	daddu $7, $17, $0\n"
    "	beqz $14, .L00191BCC\n"
    "	or $13, $13, $25\n"
    "	daddu $7, $17, $0\n"
    ".L00191B24:\n"
    "	bnez $15, .L00191B50\n"
    "	movz $7, $16, $4\n"
    "	daddu $7, $5, $0\n"
    "	beqz $24, .L00191B50\n"
    "	movz $7, $0, $4\n"
    "	addu $2, $10, $9\n"
    "	sll $2, $2, 1\n"
    "	addu $2, $2, $6\n"
    "	lhu $3, 0x0($2)\n"
    "	andi $3, $3, 0x1\n"
    "	xor $7, $7, $3\n"
    ".L00191B50:\n"
    "	beq $7, $5, .L00191B80\n"
    "	addu $3, $10, $9\n"
    "	slti $2, $7, 0x2\n"
    "	bnez $2, .L00191BB0\n"
    "	sll $3, $3, 1\n"
    "	beq $7, $16, .L00191B90\n"
    "	addu $3, $10, $9\n"
    "	beq $7, $17, .L00191BA0\n"
    "	sll $3, $3, 1\n"
    "	b .L00191BB0\n"
    "	nop\n"
    "	nop\n"
    ".L00191B80:\n"
    "	sll $3, $3, 1\n"
    "	addu $3, $3, $6\n"
    "	b .L00191BD0\n"
    "	lhu $2, 0x4($3)\n"
    ".L00191B90:\n"
    "	sll $3, $3, 1\n"
    "	addu $3, $3, $6\n"
    "	b .L00191BD0\n"
    "	lhu $2, 0x6($3)\n"
    ".L00191BA0:\n"
    "	addu $3, $3, $6\n"
    "	b .L00191BD0\n"
    "	lhu $2, 0x8($3)\n"
    "	nop\n"
    ".L00191BB0:\n"
    "	addu $3, $3, $6\n"
    "	b .L00191BD0\n"
    "	lhu $2, 0x2($3)\n"
    "	nop\n"
    ".L00191BC0:\n"
    "	slt $2, $7, $12\n"
    "	beqz $2, .L00191AC8\n"
    "	addu $2, $12, $7\n"
    ".L00191BCC:\n"
    "	or $2, $11, $13\n"
    ".L00191BD0:\n"
    "	ld $16, 0x0($sp)\n"
    "	ld $17, 0x8($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x10\n"
    ".set at\n"
    ".set reorder\n"
    ".end keyboard_lookup_key\n"
);
#endif
/* localdecomp:end keyboard_lookup_key */
/* localdecomp:start keyboard_sort_map */
typedef struct {
    u16 caps : 1;
    u16 num : 1;
    u16 pad : 6;
    u16 key : 8;
    u16 characters[4];
} SortEntry;

/* swap_00191BE0: Exchange the two keyboard mapping entries left and right using scratch for
 * temporary storage. */
static __inline__ void swap_00191BE0(SortEntry *left, SortEntry *right,
                                    SortEntry *scratch) {
    *scratch = *left;
    *left = *right;
    *right = *scratch;
}

/* keyboard_sort_map: Sort table by key code between inclusive indices lo and hi for binary
 * search. Use the middle entry as the partition pivot. */
void keyboard_sort_map(void *table, s32 lo, s32 hi) {
    SortEntry *entries = table;
    SortEntry first;
    SortEntry swapSpace;
    s32 scan;
    s32 pivotIndex;

    if (lo >= hi) {
        return;
    }
    first = entries[lo];
    entries[lo] = entries[(lo + hi) / 2];
    entries[(lo + hi) / 2] = first;
    pivotIndex = lo;
    for (scan = lo + 1; scan <= hi; scan++) {
        if (entries[scan].key < entries[lo].key) {
            swap_00191BE0(&entries[++pivotIndex], &entries[scan], &swapSpace);
        }
    }
    swap_00191BE0(&entries[lo], &entries[pivotIndex], &swapSpace);
    keyboard_sort_map(entries, lo, pivotIndex - 1);
    keyboard_sort_map(entries, pivotIndex + 1, hi);
}
/* localdecomp:end keyboard_sort_map */
/* localdecomp:start keyboard_translate_key */
typedef struct {
    u32 shift : 1;
    u32 caps : 1;
    u32 num : 1;
    u32 alt : 1;
} KeyModifiers;

typedef struct {
    u8 pad0[4];
    u8 key;
    u8 pad5[3];
    u16 leds;
    u16 modifiers;
    u16 action;
} TranslationEvent;

extern u32 keyboard_lookup_key(u8 key, KeyModifiers mods, void *tbl, s32 n);

/* keyboard_translate_key: Apply event modifiers and LEDs to the entryCount mappings in table.
 * Return the character or flagged raw code and mark repeat events. */
u32 keyboard_translate_key(TranslationEvent *event, void *table, s32 entryCount) {
    KeyModifiers mods;
    u8 key;
    u32 flags = 0;
    u32 character;

    mods.shift = (event->modifiers & 0x22) != 0;
    mods.caps = (event->leds >> 1) & 1;
    mods.alt = (event->modifiers >> 6) & 1;
    mods.num = event->leds & 1;
    key = event->key;
    if (event->action == 3) {
        flags = 0x20000000;
    }
    /* Left Alt passes through the raw key. Right Alt selects a map column. */
    if (event->modifiers & 4) {
        return key | flags | 0x80000000;
    }
    character = keyboard_lookup_key(key, mods, table, entryCount);
    if (character == 0) {
        character = key;
        flags |= 0x80000000;
    }
    return character | flags;
}
/* localdecomp:end keyboard_translate_key */
