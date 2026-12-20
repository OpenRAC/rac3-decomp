#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u32 func_00191DB8();
extern void func_00191BE0(void *, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00191A78 */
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
    u16 v[4];
} KeyEntry_00191A78;

u32 func_00191A78(u8 key, KeyMods_00191DB8 mods, void *table, s32 n) {
    KeyEntry_00191A78 *tbl = table;
    s32 lo = 0;
    s32 hi = n - 1;
    u32 res = 0x80000000;

    while (lo <= hi) {
        s32 mid = (lo + hi) / 2;
        if (key < tbl[mid].key) {
            hi = mid - 1;
        } else if (key > tbl[mid].key) {
            lo = mid + 1;
        } else {

            if (tbl[mid].num) {
                res |= 0x40000000;
                if (!mods.num) {
                    break;
                }
            }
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
                    hi ^= tbl[mid].caps;
                }
            }
            switch (hi) {
            case 0:
                return tbl[mid].v[0];
            case 1:
                return tbl[mid].v[1];
            case 2:
                return tbl[mid].v[2];
            case 3:
                return tbl[mid].v[3];
            default:
                return tbl[mid].v[0];
            }
        }
    }
    return key | res;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00191A78\n"
    ".ent func_00191A78\n"
    "func_00191A78:\n"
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
    ".end func_00191A78\n"
);
#endif
/* localdecomp:end func_00191A78 */
/* localdecomp:start func_00191BE0 */
typedef struct {
    u16 caps : 1;
    u16 num : 1;
    u16 pad : 6;
    u16 key : 8;
    u16 v[4];
} KeyEntry_00191BE0;

static __inline__ void swap_00191BE0(KeyEntry_00191BE0 *x, KeyEntry_00191BE0 *y,
                                    KeyEntry_00191BE0 *temp) {
    *temp = *x;
    *x = *y;
    *y = *temp;
}

/* Partition by key, then sort the parts on each side of the pivot. */
void func_00191BE0(void *table, s32 lo, s32 hi) {
    KeyEntry_00191BE0 *a = table;
    KeyEntry_00191BE0 first;
    KeyEntry_00191BE0 temp;
    s32 i;
    s32 last;

    if (lo >= hi) {
        return;
    }
    first = a[lo];
    a[lo] = a[(lo + hi) / 2];
    a[(lo + hi) / 2] = first;
    last = lo;
    for (i = lo + 1; i <= hi; i++) {
        if (a[i].key < a[lo].key) {
            swap_00191BE0(&a[++last], &a[i], &temp);
        }
    }
    swap_00191BE0(&a[lo], &a[last], &temp);
    func_00191BE0(a, lo, last - 1);
    func_00191BE0(a, last + 1, hi);
}
/* localdecomp:end func_00191BE0 */
/* localdecomp:start func_00191DB8 */
typedef struct {
    u32 shift : 1;
    u32 caps : 1;
    u32 num : 1;
    u32 alt : 1;
} KeyMods_00191DB8;

typedef struct {
    u8 pad0[4];
    u8 key;
    u8 pad5[3];
    u16 led;
    u16 mod;
    u16 type;
} KeyEvent_00191DB8;

extern u32 func_00191A78(u8 key, KeyMods_00191DB8 mods, void *tbl, s32 n);

u32 func_00191DB8(KeyEvent_00191DB8 *ev, void *tbl, s32 n) {
    KeyMods_00191DB8 mods;
    u8 key;
    u32 flag = 0;
    u32 c;

    mods.shift = (ev->mod & 0x22) != 0;
    mods.caps = (ev->led >> 1) & 1;
    mods.alt = (ev->mod >> 6) & 1;
    mods.num = ev->led & 1;
    key = ev->key;
    if (ev->type == 3) {
        flag = 0x20000000;
    }
    if (ev->mod & 4) {
        return key | flag | 0x80000000;
    }
    c = func_00191A78(key, mods, tbl, n);
    if (c == 0) {
        c = key;
        flag |= 0x80000000;
    }
    return c | flag;
}
/* localdecomp:end func_00191DB8 */
