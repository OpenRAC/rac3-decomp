#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0015C688(u32 *, u32);
extern u32 func_0015C0C4(const u32 *);
extern void func_0015CC7C(u32 *, const u32 *, const u32 *, const u32 *);
/* --- end of declarations from other files --- */

typedef struct Rc4State {
    u32 count;
    u32 x;
    u32 y;
    u8 s[256];
} Rc4State;

typedef struct Sha1Block {
    u8 b[64];
} Sha1Block;

typedef struct Sha1State {
    u8 buffer[64];
    u32 digest[5];
    s32 mode;
    u32 countLo;
    u32 countHi;
} Sha1State;

extern Sha1State D_1A29A8;
extern void func_0015D680(s32 *);
extern void func_001BAB70(Sha1State *, u32, s32);
extern void func_001B8C20(Sha1State *);
extern void func_001BABA0(void *, const void *, u32);
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
void func_0015BBC8(u32 *, const u32 *, const u32 *, const u32 *);
void func_0015D128(const void *, const void *, const void *, void *);
u32 func_0015D278(const void *, const void *, const u8 *, u8 *, u32);

LINKER_REMNANT("asm/mp_core/remnants", func_0015BB50);
/* localdecomp:start func_0015BB60 */
void func_0015BB60(u32 *a, u32 bit)
{
    u32 i = bit >> 5;
    u32 *p = a + i;
    *p &= (1 << bit) - 1;
    for (i++; i < 32; i++) {
        a[i] = 0;
    }
}
/* localdecomp:end func_0015BB60 */
/* localdecomp:start func_0015BBC8 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 7 diffs: order and branch kind only: in both assert calls the two
 * string lui come out the other way round, the two || tests on the product's top bit use bnel
 * where retail has bnez (func_0015B8F0 is in another file), and exp + n * 4 is added the other
 * way round.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (7 diffs) */
extern char D_001B8AF0[];
extern char D_001B8B20[];
extern void func_00118E98(char *, s32, char *);
extern void func_0015B860(u32 *, u32);
extern s32 func_0015B8A0(const u32 *);
extern s32 func_0015B8B0(const u32 *);
extern s32 func_0015B8F0(u32 *, u32);
extern void func_0015B918(u32 *, u32);
extern void func_0015B940(u32 *, u32);
extern void func_0015BA00(u32 *, const u32 *, const u32 *, const u32 *);
extern void func_0015BB60(u32 *, u32);
extern s32 func_0015C144(const u32 *, const u32 *);
extern void func_0015C1C4(u32 *, u32);
extern void func_0015C2FC(u32 *, u32);
extern void func_0015C448(u32 *, const u32 *);
extern void func_0015C4CC(u32 *, const u32 *, u32);
extern void func_0015C568(u32 *, const u32 *);
extern void func_0015C5EC(u32 *, const u32 *, u32);
extern void func_0015CAB4(u32 *, const u32 *, const u32 *);

/* out = base ^ exp mod m on 1024-bit numbers with Montgomery products, from the low bit of exp.
   A zero modulus is copied to out; an even one falls back to func_0015BA00. */
void func_0015BBC8(u32 *out, const u32 *base, const u32 *exp, const u32 *mod) {
    u32 t[32];
    u32 x[32];
    u32 inv[32];
    u32 r[32];
    u32 bits;
    u32 mask;
    u32 expBits;
    u32 i;
    u32 n;

    bits = func_0015C0C4(mod);
    expBits = func_0015C0C4(exp);
    if (func_0015B8B0(mod)) {
        func_00118E98(D_001B8AF0, 0x3E4, D_001B8B20);
        func_0011D380(out, mod, sizeof(t));
        return;
    }
    if (func_0015B8A0(mod)) {
        func_00118E98(D_001B8AF0, 0x3EE, D_001B8B20);
        func_0015BA00(out, base, exp, mod);
        return;
    }
    n = 0;
    func_0015B860(inv, 0);
    func_0015B860(r, 1);
    i = 0;
    while (i + n < bits) {
        if (func_0015B8F0(r, n)) {
            if (n != 0) {
                i += n;
                func_0015C1C4(r, n);
                n = 0;
            }
            func_0015B918(inv, i);
            func_0015C4CC(r, mod, bits - i);
        } else {
            n++;
        }
    }
    func_0011D380(x, base, sizeof(x));
    func_0015C2FC(x, bits);
    n = 0;
    mask = 1;
    func_0015C688(x, (u32)mod);
    func_0015B860(r, 1);
    func_0015C2FC(r, bits);
    func_0015C688(r, (u32)mod);
    for (i = 0; i < expBits; i++) {
        if (i != 0) {
            func_0015CAB4(t, x, x);
            func_0011D380(x, t, sizeof(t));
            func_0015BB60(x, bits);
            func_0015CAB4(x, x, inv);
            func_0015BB60(x, bits);
            func_0015CAB4(x, x, mod);
            if (func_0015B8F0(x, bits - 1) || func_0015B8F0(t, bits - 1)) {
                func_0015C1C4(x, bits);
                func_0015C1C4(t, bits);
                func_0015C4CC(x, t, bits);
                func_0015B940(x, 1);
            } else {
                func_0015C1C4(x, bits);
                func_0015C1C4(t, bits);
                func_0015C4CC(x, t, bits);
            }
            if (func_0015C144(x, mod)) {
                func_0015C5EC(x, mod, bits);
            }
            mask <<= 1;
            if (mask == 0) {
                mask = 1;
                n++;
            }
        }
        if (mask & exp[n]) {
            func_0015CAB4(t, r, x);
            func_0011D380(r, t, sizeof(t));
            func_0015BB60(r, bits);
            func_0015CAB4(r, r, inv);
            func_0015BB60(r, bits);
            func_0015CAB4(r, r, mod);
            if (func_0015B8F0(r, bits - 1) || func_0015B8F0(t, bits - 1)) {
                func_0015C1C4(r, bits);
                func_0015C1C4(t, bits);
                func_0015C4CC(r, t, bits);
                func_0015B940(r, 1);
            } else {
                func_0015C1C4(r, bits);
                func_0015C1C4(t, bits);
                func_0015C4CC(r, t, bits);
            }
            if (func_0015C144(r, mod)) {
                func_0015C5EC(r, mod, bits);
            }
        }
    }
    func_0011D380(t, r, sizeof(t));
    func_0015BB60(r, bits);
    func_0015CAB4(r, r, inv);
    func_0015BB60(r, bits);
    func_0015CAB4(r, r, mod);
    func_0015C448(r, t);
    func_0015C1C4(r, bits);
    if (func_0015C144(r, mod)) {
        func_0015C568(r, mod);
    }
    func_0011D380(out, r, sizeof(r));
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_0015BBC8\n"
    ".ent func_0015BBC8\n"
    "func_0015BBC8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x260\n"
    "	sd $19, 0x228($sp)\n"
    "	daddu $19, $7, $0\n"
    "	sw $4, 0x200($sp)\n"
    "	daddu $4, $19, $0\n"
    "	sd $16, 0x210($sp)\n"
    "	sd $17, 0x218($sp)\n"
    "	daddu $17, $5, $0\n"
    "	sd $18, 0x220($sp)\n"
    "	sd $20, 0x230($sp)\n"
    "	sd $21, 0x238($sp)\n"
    "	sd $22, 0x240($sp)\n"
    "	sd $23, 0x248($sp)\n"
    "	sd $fp, 0x250($sp)\n"
    "	sd $31, 0x258($sp)\n"
    "	jal func_0015C0C4\n"
    "	sw $6, 0x204($sp)\n"
    "	lw $4, 0x204($sp)\n"
    "	jal func_0015C0C4\n"
    "	daddu $16, $2, $0\n"
    "	daddu $4, $19, $0\n"
    "	jal func_0015B8B0\n"
    "	sw $2, 0x20C($sp)\n"
    "	beqz $2, .L0015BC58\n"
    "	lui $4, %hi(D_001B8AF0)\n"
    "	lui $6, %hi(D_001B8B20)\n"
    "	addiu $6, $6, %lo(D_001B8B20)\n"
    "	addiu $4, $4, %lo(D_001B8AF0)\n"
    "	jal func_00118E98\n"
    "	addiu $5, $0, 0x3E4\n"
    "	daddu $5, $19, $0\n"
    "	lw $4, 0x200($sp)\n"
    "	jal func_0011D380\n"
    "	addiu $6, $0, 0x80\n"
    "	b .L0015C098\n"
    "	ld $16, 0x210($sp)\n"
    ".L0015BC58:\n"
    "	jal func_0015B8A0\n"
    "	daddu $4, $19, $0\n"
    "	beqz $2, .L0015BC98\n"
    "	lui $6, %hi(D_001B8B20)\n"
    "	lui $4, %hi(D_001B8AF0)\n"
    "	addiu $4, $4, %lo(D_001B8AF0)\n"
    "	addiu $6, $6, %lo(D_001B8B20)\n"
    "	jal func_00118E98\n"
    "	addiu $5, $0, 0x3EE\n"
    "	daddu $5, $17, $0\n"
    "	lw $4, 0x200($sp)\n"
    "	daddu $7, $19, $0\n"
    "	jal func_0015BA00\n"
    "	lw $6, 0x204($sp)\n"
    "	b .L0015C098\n"
    "	ld $16, 0x210($sp)\n"
    ".L0015BC98:\n"
    "	addiu $2, $sp, 0x100\n"
    "	daddu $5, $0, $0\n"
    "	daddu $4, $2, $0\n"
    "	jal func_0015B860\n"
    "	daddu $fp, $0, $0\n"
    "	addiu $5, $0, 0x1\n"
    "	addiu $18, $sp, 0x180\n"
    "	daddu $23, $0, $0\n"
    "	jal func_0015B860\n"
    "	daddu $4, $18, $0\n"
    "	beqz $16, .L0015BD34\n"
    "	addiu $22, $sp, 0x80\n"
    "	daddu $5, $fp, $0\n"
    "	nop\n"
    ".L0015BCD0:\n"
    "	jal func_0015B8F0\n"
    "	daddu $4, $18, $0\n"
    "	beql $2, $0, .L0015BD20\n"
    "	addiu $fp, $fp, 0x1\n"
    "	beqz $fp, .L0015BCF8\n"
    "	daddu $5, $fp, $0\n"
    "	daddu $4, $18, $0\n"
    "	addu $23, $23, $fp\n"
    "	jal func_0015C1C4\n"
    "	daddu $fp, $0, $0\n"
    ".L0015BCF8:\n"
    "	addiu $3, $sp, 0x100\n"
    "	daddu $5, $23, $0\n"
    "	jal func_0015B918\n"
    "	daddu $4, $3, $0\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $19, $0\n"
    "	jal func_0015C4CC\n"
    "	subu $6, $16, $23\n"
    "	b .L0015BD24\n"
    "	addu $2, $23, $fp\n"
    ".L0015BD20:\n"
    "	addu $2, $23, $fp\n"
    ".L0015BD24:\n"
    "	sltu $2, $2, $16\n"
    "	bnez $2, .L0015BCD0\n"
    "	daddu $5, $fp, $0\n"
    "	addiu $22, $sp, 0x80\n"
    ".L0015BD34:\n"
    "	addiu $6, $0, 0x80\n"
    "	daddu $5, $17, $0\n"
    "	jal func_0011D380\n"
    "	daddu $4, $22, $0\n"
    "	daddu $4, $22, $0\n"
    "	daddu $5, $16, $0\n"
    "	jal func_0015C2FC\n"
    "	daddu $fp, $0, $0\n"
    "	daddu $4, $22, $0\n"
    "	addiu $2, $0, 0x1\n"
    "	daddu $5, $19, $0\n"
    "	jal func_0015C688\n"
    "	sw $2, 0x208($sp)\n"
    "	daddu $4, $18, $0\n"
    "	jal func_0015B860\n"
    "	addiu $5, $0, 0x1\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $16, $0\n"
    "	jal func_0015C2FC\n"
    "	daddu $23, $0, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal func_0015C688\n"
    "	daddu $5, $19, $0\n"
    "	lw $3, 0x20C($sp)\n"
    "	beqz $3, .L0015C008\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $20, $22, $0\n"
    "	daddu $21, $18, $0\n"
    "	nop\n"
    ".L0015BDA8:\n"
    "	beqz $23, .L0015BED0\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $6, $20, $0\n"
    "	daddu $5, $20, $0\n"
    "	jal func_0015CAB4\n"
    "	addiu $17, $16, -0x1\n"
    "	daddu $4, $20, $0\n"
    "	daddu $5, $sp, $0\n"
    "	jal func_0011D380\n"
    "	addiu $6, $0, 0x80\n"
    "	daddu $4, $20, $0\n"
    "	jal func_0015BB60\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $20, $0\n"
    "	addiu $2, $sp, 0x100\n"
    "	daddu $5, $20, $0\n"
    "	jal func_0015CAB4\n"
    "	daddu $6, $2, $0\n"
    "	daddu $4, $20, $0\n"
    "	jal func_0015BB60\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $20, $0\n"
    "	daddu $5, $20, $0\n"
    "	jal func_0015CAB4\n"
    "	daddu $6, $19, $0\n"
    "	daddu $4, $20, $0\n"
    "	jal func_0015B8F0\n"
    "	daddu $5, $17, $0\n"
    "	bnez $2, .L0015BE34\n"
    "	daddu $4, $22, $0\n"
    "	daddu $5, $17, $0\n"
    "	jal func_0015B8F0\n"
    "	daddu $4, $sp, $0\n"
    "	beqz $2, .L0015BE70\n"
    "	daddu $4, $22, $0\n"
    ".L0015BE34:\n"
    "	jal func_0015C1C4\n"
    "	daddu $5, $16, $0\n"
    "	daddu $5, $16, $0\n"
    "	jal func_0015C1C4\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $4, $22, $0\n"
    "	daddu $5, $sp, $0\n"
    "	jal func_0015C4CC\n"
    "	daddu $6, $16, $0\n"
    "	daddu $4, $22, $0\n"
    "	jal func_0015B940\n"
    "	addiu $5, $0, 0x1\n"
    "	b .L0015BE98\n"
    "	daddu $4, $22, $0\n"
    "	nop\n"
    ".L0015BE70:\n"
    "	jal func_0015C1C4\n"
    "	daddu $5, $16, $0\n"
    "	daddu $5, $16, $0\n"
    "	jal func_0015C1C4\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $4, $22, $0\n"
    "	daddu $5, $sp, $0\n"
    "	jal func_0015C4CC\n"
    "	daddu $6, $16, $0\n"
    "	daddu $4, $22, $0\n"
    ".L0015BE98:\n"
    "	jal func_0015C144\n"
    "	daddu $5, $19, $0\n"
    "	beqz $2, .L0015BEB4\n"
    "	daddu $4, $22, $0\n"
    "	daddu $5, $19, $0\n"
    "	jal func_0015C5EC\n"
    "	daddu $6, $16, $0\n"
    ".L0015BEB4:\n"
    "	lw $3, 0x208($sp)\n"
    "	sll $3, $3, 1\n"
    "	bnez $3, .L0015BED0\n"
    "	sw $3, 0x208($sp)\n"
    "	addiu $2, $0, 0x1\n"
    "	addiu $fp, $fp, 0x1\n"
    "	sw $2, 0x208($sp)\n"
    ".L0015BED0:\n"
    "	lw $3, 0x204($sp)\n"
    "	sll $2, $fp, 2\n"
    "	addu $2, $3, $2\n"
    "	lw $3, 0x0($2)\n"
    "	lw $2, 0x208($sp)\n"
    "	and $3, $2, $3\n"
    "	beqz $3, .L0015BFF4\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $6, $22, $0\n"
    "	daddu $5, $21, $0\n"
    "	jal func_0015CAB4\n"
    "	addiu $17, $16, -0x1\n"
    "	daddu $4, $21, $0\n"
    "	daddu $5, $sp, $0\n"
    "	jal func_0011D380\n"
    "	addiu $6, $0, 0x80\n"
    "	daddu $4, $21, $0\n"
    "	jal func_0015BB60\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $21, $0\n"
    "	addiu $3, $sp, 0x100\n"
    "	daddu $5, $21, $0\n"
    "	jal func_0015CAB4\n"
    "	daddu $6, $3, $0\n"
    "	daddu $4, $21, $0\n"
    "	jal func_0015BB60\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $21, $0\n"
    "	daddu $5, $21, $0\n"
    "	jal func_0015CAB4\n"
    "	daddu $6, $19, $0\n"
    "	daddu $4, $21, $0\n"
    "	jal func_0015B8F0\n"
    "	daddu $5, $17, $0\n"
    "	bnez $2, .L0015BF74\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $17, $0\n"
    "	jal func_0015B8F0\n"
    "	daddu $4, $sp, $0\n"
    "	beqz $2, .L0015BFB0\n"
    "	daddu $4, $18, $0\n"
    ".L0015BF74:\n"
    "	jal func_0015C1C4\n"
    "	daddu $5, $16, $0\n"
    "	daddu $5, $16, $0\n"
    "	jal func_0015C1C4\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $sp, $0\n"
    "	jal func_0015C4CC\n"
    "	daddu $6, $16, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal func_0015B940\n"
    "	addiu $5, $0, 0x1\n"
    "	b .L0015BFD8\n"
    "	daddu $4, $18, $0\n"
    "	nop\n"
    ".L0015BFB0:\n"
    "	jal func_0015C1C4\n"
    "	daddu $5, $16, $0\n"
    "	daddu $5, $16, $0\n"
    "	jal func_0015C1C4\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $sp, $0\n"
    "	jal func_0015C4CC\n"
    "	daddu $6, $16, $0\n"
    "	daddu $4, $18, $0\n"
    ".L0015BFD8:\n"
    "	jal func_0015C144\n"
    "	daddu $5, $19, $0\n"
    "	beqz $2, .L0015BFF4\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $19, $0\n"
    "	jal func_0015C5EC\n"
    "	daddu $6, $16, $0\n"
    ".L0015BFF4:\n"
    "	lw $3, 0x20C($sp)\n"
    "	addiu $23, $23, 0x1\n"
    "	sltu $2, $23, $3\n"
    "	bnez $2, .L0015BDA8\n"
    "	daddu $4, $sp, $0\n"
    ".L0015C008:\n"
    "	addiu $6, $0, 0x80\n"
    "	jal func_0011D380\n"
    "	daddu $5, $18, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal func_0015BB60\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $18, $0\n"
    "	addiu $2, $sp, 0x100\n"
    "	daddu $5, $18, $0\n"
    "	jal func_0015CAB4\n"
    "	daddu $6, $2, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal func_0015BB60\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $18, $0\n"
    "	daddu $6, $19, $0\n"
    "	jal func_0015CAB4\n"
    "	daddu $5, $18, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal func_0015C448\n"
    "	daddu $5, $sp, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal func_0015C1C4\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal func_0015C144\n"
    "	daddu $5, $19, $0\n"
    "	beqz $2, .L0015C084\n"
    "	daddu $5, $19, $0\n"
    "	jal func_0015C568\n"
    "	daddu $4, $18, $0\n"
    ".L0015C084:\n"
    "	lw $4, 0x200($sp)\n"
    "	daddu $5, $18, $0\n"
    "	jal func_0011D380\n"
    "	addiu $6, $0, 0x80\n"
    "	ld $16, 0x210($sp)\n"
    ".L0015C098:\n"
    "	ld $17, 0x218($sp)\n"
    "	ld $18, 0x220($sp)\n"
    "	ld $19, 0x228($sp)\n"
    "	ld $20, 0x230($sp)\n"
    "	ld $21, 0x238($sp)\n"
    "	ld $22, 0x240($sp)\n"
    "	ld $23, 0x248($sp)\n"
    "	ld $fp, 0x250($sp)\n"
    "	ld $31, 0x258($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x260\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_0015BBC8\n"
);
#endif
/* localdecomp:end func_0015BBC8 */
/* Saves the caller-saved $3 and $8-$10 with sq, and counts leading zeros with PLZCW. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C0C4);
/* Saves the caller-saved $3, $8 and $9 with sq, and leaves both b delay slots empty. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C144);
/* Saves the argument registers $4-$9 with sq; its or-moves swap $4 and $5 with no temporary. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C1C4);
/* Saves the argument registers $4-$9 with sq and moves registers with or. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C2FC);
/* Saves the argument registers $4-$6 with sq, moves with or and keeps the carry in a 64-bit sum. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C448);
/* The same hand-written carry loop as 0015C448, with a word count clamped to 32. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C4CC);
/* Saves the argument registers $4-$6 with sq, moves with or and keeps the borrow in a 64-bit sum. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C568);
/* The same hand-written borrow loop as 0015C568, with a word count clamped to 32. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C5EC);
/* Moves with or, copies 128-bit words with lq/sq and leaves its jal delay slots empty. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C688);
/* Saves the argument registers $4-$6 with sq and moves registers with or. */
ASM_FUNC("asm/mp_core/handwritten", func_0015CAB4);
/* Saves the argument registers $4-$7 with sq and moves registers with or. */
ASM_FUNC("asm/mp_core/handwritten", func_0015CC7C);
/* localdecomp:start func_0015CE58 */
void func_0015CE58(Rc4State *ctx, const u8 *key)
{
    u8 *s = ctx->s;
    u8 i = 0;
    u8 j;
    u8 t;
    u32 k;

    do {
        s[i] = ~i;
        i++;
    } while (i != 0);
    j = 0;
    k = 0;
    do {
        j = j + key[k] + s[i];
        k = (k + 1) & 0x3F;
        t = s[i];
        s[i] = s[j];
        s[j] = t;
        i += 3;
    } while (i != 0);
    ctx->x = 0;
    ctx->y = 0;
    ctx->count = 0;
}
/* localdecomp:end func_0015CE58 */
/* localdecomp:start func_0015CEE8 */
void func_0015CEE8(Rc4State *ctx, const u8 *key, u32 seed)
{
    u8 *s = ctx->s;
    u8 i = 0;
    u8 j;
    u8 t;
    u32 k;

    do {
        s[i] = ~i;
        i++;
    } while (i != 0);
    j = 0;
    k = 0;
    do {
        j = j + ((u8 *)&seed)[k] + s[i];
        k = (k + 1) & 3;
        t = s[i];
        s[i] = s[j];
        s[j] = t;
        i += 5;
    } while (i != 0);
    j = 0;
    k = 0;
    do {
        j = j + key[k] + s[i];
        k = (k + 1) & 0x3F;
        t = s[i];
        s[i] = s[j];
        s[j] = t;
        i += 3;
    } while (i != 0);
    ctx->x = 0;
    ctx->y = 0;
    ctx->count = 0;
}
/* localdecomp:end func_0015CEE8 */
/* localdecomp:start func_0015CFD0 */
void func_0015CFD0(Rc4State *ctx, u8 *data, u32 len)
{
    u8 x = ctx->x;
    u8 y = ctx->y;
    u8 *s = ctx->s;
    u8 t;
    u8 c;
    u32 n;

    for (n = 0; n < len; n++) {
        x += 5;
        y += s[x];
        t = s[x];
        s[x] = s[y];
        s[y] = t;
        c = data[n];
        t = s[(u8)(s[x] + s[y])];
        y += s[c];
        data[n] = c ^ t;
    }
    ctx->x = x;
    ctx->y = y;
    ctx->count += len;
}
/* localdecomp:end func_0015CFD0 */
/* localdecomp:start func_0015D078 */
void func_0015D078(Rc4State *ctx, u8 *data, u32 len)
{
    u8 x = ctx->x;
    u8 y = ctx->y;
    u8 *s = ctx->s;
    u8 t;
    u8 c;
    u32 n;

    for (n = 0; n < len; n++) {
        x += 5;
        y += s[x];
        t = s[x];
        s[x] = s[y];
        s[y] = t;
        c = data[n];
        t = s[(u8)(s[x] + s[y])];
        data[n] = c ^ t;
        y += s[data[n]];
    }
    ctx->x = x;
    ctx->y = y;
    ctx->count += len;
}
/* localdecomp:end func_0015D078 */
LINKER_REMNANT("asm/mp_core/remnants", func_0015D120);
/* localdecomp:start func_0015D128 */
void func_0015D128(const void *mod, const void *exp, const void *src, void *dst)
{
    u32 e[32];
    u32 m[32];
    u32 x[32];
    u32 r[32];

    func_0011D380(e, exp, 64);
    func_0011D534(&e[16], 0, 64);
    func_0011D380(m, mod, 64);
    func_0011D534(&m[16], 0, 64);
    func_0011D380(x, src, 64);
    func_0011D534(&x[16], 0, 64);
    func_0015BBC8(r, x, e, m);
    func_0011D380(dst, r, 64);
}
/* localdecomp:end func_0015D128 */
/* localdecomp:start func_0015D200 */
void func_0015D200(const void *mod, const void *src, void *dst, u32 size)
{
    u32 e[16];

    func_0011D534(e, 0, 64);
    e[0] = 17;
    func_0015D278(mod, e, src, dst, size);
}
/* localdecomp:end func_0015D200 */
/* localdecomp:start func_0015D278 */
u32 func_0015D278(const void *mod, const void *exp, const u8 *src, u8 *dst, u32 size)
{
    u32 done = 0;

    while (size >= 64) {
        func_0015D128(mod, exp, src, dst);
        src += 64;
        dst += 64;
        size -= 64;
        done += 64;
    }
    return done;
}
/* localdecomp:end func_0015D278 */
TEXT_FILL(1);
/* localdecomp:start func_0015D310 */
void func_0015D310(Sha1State *ctx)
{
    *ctx = D_1A29A8;
    func_0015D680(&ctx->mode);
}
/* localdecomp:end func_0015D310 */
/* localdecomp:start func_0015D3D8 */
void func_0015D3D8(Sha1State *ctx, const u8 *data, u32 len)
{
    u32 lo;
    u32 idx;

    lo = ctx->countLo;
    ctx->countLo = lo + (len << 3);
    if (ctx->countLo < lo) {
        ctx->countHi++;
    }
    ctx->countHi += len >> 29;
    idx = (lo >> 3) & 0x3F;
    if (idx != 0) {
        u8 *p = ctx->buffer + idx;
        idx = 64 - idx;
        if (len < idx) {
            func_0011D380(p, data, len);
            return;
        }
        func_0011D380(p, data, idx);
        data += idx;
        len -= idx;
        func_001BAB70(ctx, 64, ctx->mode);
        func_001B8C20(ctx);
    }
    while (len >= 64) {
        *(Sha1Block *)ctx->buffer = *(Sha1Block *)data;
        data += 64;
        len -= 64;
        func_001BAB70(ctx, 64, ctx->mode);
        func_001B8C20(ctx);
    }
    func_0011D380(ctx->buffer, data, len);
}
/* localdecomp:end func_0015D3D8 */
/* localdecomp:start func_0015D570 */
void func_0015D570(Sha1State *ctx, u8 *out, u32 outLen)
{
    s32 idx;
    u8 *p;

    idx = ctx->countLo;
    idx = (idx >> 3) & 0x3F;
    p = ctx->buffer + idx;
    idx = 63 - idx;
    *p++ = 0x80;
    if (idx < 8) {
        func_0011D534(p, 0, idx);
        func_001BAB70(ctx, 64, ctx->mode);
        func_001B8C20(ctx);
        func_0011D534(ctx->buffer, 0, 56);
    } else {
        func_0011D534(p, 0, idx - 8);
    }
    ((u32 *)ctx->buffer)[14] = ctx->countHi;
    ((u32 *)ctx->buffer)[15] = ctx->countLo;
    func_001BAB70(ctx, 56, ctx->mode);
    func_001B8C20(ctx);
    if (outLen > 20) {
        func_0011D534(out + 20, 0, outLen - 20);
        outLen = 20;
    }
    func_001BABA0(out, ctx->digest, outLen);
    *(u32 *)ctx->buffer = 0;
}
/* localdecomp:end func_0015D570 */
