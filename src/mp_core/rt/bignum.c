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
    u8 permutation[256];
} Rc4State;

typedef struct Sha1Block {
    u8 bytes[64];
} Sha1Block;

typedef struct Sha1State {
    u8 buffer[64];
    u32 digest[5];
    s32 mode;
    u32 countLo;
    u32 countHi;
} Sha1State;

extern Sha1State D_1A29A8;
extern void rt_sha1_select_order(s32 *);
extern void func_001BAB70(Sha1State *, u32, s32);
extern void func_001B8C20(Sha1State *);
extern void func_001BABA0(void *, const void *, u32);
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
void rt_montgomery_power(u32 *, const u32 *, const u32 *, const u32 *);
void rt_transform_block(const void *, const void *, const void *, void *);
u32 rt_transform_blocks(const void *, const void *, const u8 *, u8 *, u32);

LINKER_REMNANT("asm/mp_core/remnants", func_0015BB50);
/* localdecomp:start rt_integer_truncate */
/* rt_integer_truncate: Retain only the bits of words below bit and clear higher words. */
void rt_integer_truncate(u32 *words, u32 bit)
{
    u32 i = bit >> 5;
    u32 *boundary = words + i;
    *boundary &= (1 << bit) - 1;
    for (i++; i < 32; i++) {
        words[i] = 0;
    }
}
/* localdecomp:end rt_integer_truncate */
/* localdecomp:start rt_montgomery_power */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 7 diffs: order and branch kind only: in both assert calls the two
 * string lui come out the other way round, the two || tests on the product's top bit use bnel
 * where retail has bnez (func_0015B8F0 is in another file), and exp + n * 4 is added the other
 * way round.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (7 diffs) */
extern char rt_integer_diagnostic_source[];
extern char rt_modulus_diagnostic[];
extern void assert_failed(char *, s32, char *);
extern void rt_integer_init(u32 *, u32);
extern s32 rt_integer_even(const u32 *);
extern s32 rt_integer_zero(const u32 *);
extern s32 rt_integer_test_bit(u32 *, u32);
extern void rt_integer_set_bit(u32 *, u32);
extern void rt_integer_add_word(u32 *, u32);
extern void rt_modular_power(u32 *, const u32 *, const u32 *, const u32 *);
extern void rt_integer_truncate(u32 *, u32);
extern s32 func_0015C144(const u32 *, const u32 *);
extern void func_0015C1C4(u32 *, u32);
extern void func_0015C2FC(u32 *, u32);
extern void func_0015C448(u32 *, const u32 *);
extern void func_0015C4CC(u32 *, const u32 *, u32);
extern void func_0015C568(u32 *, const u32 *);
extern void func_0015C5EC(u32 *, const u32 *, u32);
extern void func_0015CAB4(u32 *, const u32 *, const u32 *);

/* rt_montgomery_power: Write base raised to exp modulo mod to out. The wrapper extends each
 * 64-byte input to 32 words. Process exp from the low bit using Montgomery products for odd
 * moduli. Copy a zero modulus to out and use func_0015BA00 for an even nonzero modulus. */
void rt_montgomery_power(u32 *out, const u32 *base, const u32 *exp, const u32 *mod) {
    u32 product[32];
    u32 power[32];
    u32 inverse[32];
    u32 result[32];
    u32 modulusBits;
    u32 mask;
    u32 expBits;
    u32 i;
    u32 wordOffset;

    modulusBits = func_0015C0C4(mod);
    expBits = func_0015C0C4(exp);
    if (rt_integer_zero(mod)) {
        assert_failed(rt_integer_diagnostic_source, 0x3E4, rt_modulus_diagnostic);
        func_0011D380(out, mod, sizeof(product));
        return;
    }
    if (rt_integer_even(mod)) {
        assert_failed(rt_integer_diagnostic_source, 0x3EE, rt_modulus_diagnostic);
        rt_modular_power(out, base, exp, mod);
        return;
    }
    wordOffset = 0;
    rt_integer_init(inverse, 0);
    rt_integer_init(result, 1);
    i = 0;
    while (i + wordOffset < modulusBits) {
        if (rt_integer_test_bit(result, wordOffset)) {
            if (wordOffset != 0) {
                i += wordOffset;
                func_0015C1C4(result, wordOffset);
                wordOffset = 0;
            }
            rt_integer_set_bit(inverse, i);
            func_0015C4CC(result, mod, modulusBits - i);
        } else {
            wordOffset++;
        }
    }
    func_0011D380(power, base, sizeof(power));
    func_0015C2FC(power, modulusBits);
    wordOffset = 0;
    mask = 1;
    func_0015C688(power, (u32)mod);
    rt_integer_init(result, 1);
    func_0015C2FC(result, modulusBits);
    func_0015C688(result, (u32)mod);
    for (i = 0; i < expBits; i++) {
        if (i != 0) {
            func_0015CAB4(product, power, power);
            func_0011D380(power, product, sizeof(product));
            rt_integer_truncate(power, modulusBits);
            func_0015CAB4(power, power, inverse);
            rt_integer_truncate(power, modulusBits);
            func_0015CAB4(power, power, mod);
            if (rt_integer_test_bit(power, modulusBits - 1) || rt_integer_test_bit(product, modulusBits - 1)) {
                func_0015C1C4(power, modulusBits);
                func_0015C1C4(product, modulusBits);
                func_0015C4CC(power, product, modulusBits);
                rt_integer_add_word(power, 1);
            } else {
                func_0015C1C4(power, modulusBits);
                func_0015C1C4(product, modulusBits);
                func_0015C4CC(power, product, modulusBits);
            }
            if (func_0015C144(power, mod)) {
                func_0015C5EC(power, mod, modulusBits);
            }
            mask <<= 1;
            if (mask == 0) {
                mask = 1;
                wordOffset++;
            }
        }
        if (mask & exp[wordOffset]) {
            func_0015CAB4(product, result, power);
            func_0011D380(result, product, sizeof(product));
            rt_integer_truncate(result, modulusBits);
            func_0015CAB4(result, result, inverse);
            rt_integer_truncate(result, modulusBits);
            func_0015CAB4(result, result, mod);
            if (rt_integer_test_bit(result, modulusBits - 1) || rt_integer_test_bit(product, modulusBits - 1)) {
                func_0015C1C4(result, modulusBits);
                func_0015C1C4(product, modulusBits);
                func_0015C4CC(result, product, modulusBits);
                rt_integer_add_word(result, 1);
            } else {
                func_0015C1C4(result, modulusBits);
                func_0015C1C4(product, modulusBits);
                func_0015C4CC(result, product, modulusBits);
            }
            if (func_0015C144(result, mod)) {
                func_0015C5EC(result, mod, modulusBits);
            }
        }
    }
    func_0011D380(product, result, sizeof(product));
    rt_integer_truncate(result, modulusBits);
    func_0015CAB4(result, result, inverse);
    rt_integer_truncate(result, modulusBits);
    func_0015CAB4(result, result, mod);
    func_0015C448(result, product);
    func_0015C1C4(result, modulusBits);
    if (func_0015C144(result, mod)) {
        func_0015C568(result, mod);
    }
    func_0011D380(out, result, sizeof(result));
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl rt_montgomery_power\n"
    ".ent rt_montgomery_power\n"
    "rt_montgomery_power:\n"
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
    "	jal rt_integer_zero\n"
    "	sw $2, 0x20C($sp)\n"
    "	beqz $2, .L0015BC58\n"
    "	lui $4, %hi(rt_integer_diagnostic_source)\n"
    "	lui $6, %hi(rt_modulus_diagnostic)\n"
    "	addiu $6, $6, %lo(rt_modulus_diagnostic)\n"
    "	addiu $4, $4, %lo(rt_integer_diagnostic_source)\n"
    "	jal assert_failed\n"
    "	addiu $5, $0, 0x3E4\n"
    "	daddu $5, $19, $0\n"
    "	lw $4, 0x200($sp)\n"
    "	jal func_0011D380\n"
    "	addiu $6, $0, 0x80\n"
    "	b .L0015C098\n"
    "	ld $16, 0x210($sp)\n"
    ".L0015BC58:\n"
    "	jal rt_integer_even\n"
    "	daddu $4, $19, $0\n"
    "	beqz $2, .L0015BC98\n"
    "	lui $6, %hi(rt_modulus_diagnostic)\n"
    "	lui $4, %hi(rt_integer_diagnostic_source)\n"
    "	addiu $4, $4, %lo(rt_integer_diagnostic_source)\n"
    "	addiu $6, $6, %lo(rt_modulus_diagnostic)\n"
    "	jal assert_failed\n"
    "	addiu $5, $0, 0x3EE\n"
    "	daddu $5, $17, $0\n"
    "	lw $4, 0x200($sp)\n"
    "	daddu $7, $19, $0\n"
    "	jal rt_modular_power\n"
    "	lw $6, 0x204($sp)\n"
    "	b .L0015C098\n"
    "	ld $16, 0x210($sp)\n"
    ".L0015BC98:\n"
    "	addiu $2, $sp, 0x100\n"
    "	daddu $5, $0, $0\n"
    "	daddu $4, $2, $0\n"
    "	jal rt_integer_init\n"
    "	daddu $fp, $0, $0\n"
    "	addiu $5, $0, 0x1\n"
    "	addiu $18, $sp, 0x180\n"
    "	daddu $23, $0, $0\n"
    "	jal rt_integer_init\n"
    "	daddu $4, $18, $0\n"
    "	beqz $16, .L0015BD34\n"
    "	addiu $22, $sp, 0x80\n"
    "	daddu $5, $fp, $0\n"
    "	nop\n"
    ".L0015BCD0:\n"
    "	jal rt_integer_test_bit\n"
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
    "	jal rt_integer_set_bit\n"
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
    "	jal rt_integer_init\n"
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
    "	jal rt_integer_truncate\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $20, $0\n"
    "	addiu $2, $sp, 0x100\n"
    "	daddu $5, $20, $0\n"
    "	jal func_0015CAB4\n"
    "	daddu $6, $2, $0\n"
    "	daddu $4, $20, $0\n"
    "	jal rt_integer_truncate\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $20, $0\n"
    "	daddu $5, $20, $0\n"
    "	jal func_0015CAB4\n"
    "	daddu $6, $19, $0\n"
    "	daddu $4, $20, $0\n"
    "	jal rt_integer_test_bit\n"
    "	daddu $5, $17, $0\n"
    "	bnez $2, .L0015BE34\n"
    "	daddu $4, $22, $0\n"
    "	daddu $5, $17, $0\n"
    "	jal rt_integer_test_bit\n"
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
    "	jal rt_integer_add_word\n"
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
    "	jal rt_integer_truncate\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $21, $0\n"
    "	addiu $3, $sp, 0x100\n"
    "	daddu $5, $21, $0\n"
    "	jal func_0015CAB4\n"
    "	daddu $6, $3, $0\n"
    "	daddu $4, $21, $0\n"
    "	jal rt_integer_truncate\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $21, $0\n"
    "	daddu $5, $21, $0\n"
    "	jal func_0015CAB4\n"
    "	daddu $6, $19, $0\n"
    "	daddu $4, $21, $0\n"
    "	jal rt_integer_test_bit\n"
    "	daddu $5, $17, $0\n"
    "	bnez $2, .L0015BF74\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $17, $0\n"
    "	jal rt_integer_test_bit\n"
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
    "	jal rt_integer_add_word\n"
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
    "	jal rt_integer_truncate\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $18, $0\n"
    "	addiu $2, $sp, 0x100\n"
    "	daddu $5, $18, $0\n"
    "	jal func_0015CAB4\n"
    "	daddu $6, $2, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal rt_integer_truncate\n"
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
    ".end rt_montgomery_power\n"
);
#endif
/* localdecomp:end rt_montgomery_power */
/* Saves the caller-saved $3 and $8-$10 with sq, and counts leading zeros with PLZCW. */
/* rt_integer_bit_length: Return the significant bit count used as the exponent or modulus width
 * by the caller. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C0C4);
/* Saves the caller-saved $3, $8 and $9 with sq, and leaves both b delay slots empty. */
/* rt_integer_compare_modulus: Compare a result with the modulus and return the condition for a
 * final subtraction. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C144);
/* Saves the argument registers $4-$9 with sq; its or-moves swap $4 and $5 with no temporary. */
/* rt_integer_shift_right: Shift the working integer right by the supplied bit count during
 * reduction. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C1C4);
/* Saves the argument registers $4-$9 with sq and moves registers with or. */
/* rt_integer_shift_left: Shift the input left by the supplied width for conversion to
 * Montgomery form. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C2FC);
/* Saves the argument registers $4-$6 with sq, moves with or and keeps the carry in a 64-bit sum. */
/* rt_integer_add: Add the second word array into the first. The block wrapper keeps the low 64
 * bytes. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C448);
/* The same hand-written carry loop as 0015C448, with a word count clamped to 32. */
/* rt_integer_add_bits: Accumulate the second integer into the first using the supplied bit
 * width. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C4CC);
/* Saves the argument registers $4-$6 with sq, moves with or and keeps the borrow in a 64-bit sum. */
/* rt_integer_subtract: Subtract the modulus in place in the final normalization step. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C568);
/* The same hand-written borrow loop as 0015C568, with a word count clamped to 32. */
/* rt_integer_subtract_bits: Subtract the modulus at the specified bit width in the product
 * loop. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C5EC);
/* Moves with or, copies 128-bit words with lq/sq and leaves its jal delay slots empty. */
/* rt_integer_reduce: Reduce the working integer in place using the second argument as modulus. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C688);
/* Saves the argument registers $4-$6 with sq and moves registers with or. */
/* rt_integer_multiply: Write the product of two input arrays into the first argument. */
ASM_FUNC("asm/mp_core/handwritten", func_0015CAB4);
/* Saves the argument registers $4-$7 with sq and moves registers with or. */
/* rt_integer_modular_product: Write the product of two inputs modulo the fourth argument to the
 * output array. */
ASM_FUNC("asm/mp_core/handwritten", func_0015CC7C);
/* localdecomp:start rt_cipher_init */
/* rt_cipher_init: Initialize ctx with a reversed byte permutation and a 64-byte key. Reset the
 * stream indices and count. */
void rt_cipher_init(Rc4State *ctx, const u8 *key)
{
    u8 *permutation = ctx->permutation;
    u8 i = 0;
    u8 j;
    u8 swap;
    u32 keyIndex;

    do {
        permutation[i] = ~i;
        i++;
    } while (i != 0);
    j = 0;
    keyIndex = 0;
    do {
        j = j + key[keyIndex] + permutation[i];
        keyIndex = (keyIndex + 1) & 0x3F;
        swap = permutation[i];
        permutation[i] = permutation[j];
        permutation[j] = swap;
        i += 3;
    } while (i != 0);
    ctx->x = 0;
    ctx->y = 0;
    ctx->count = 0;
}
/* localdecomp:end rt_cipher_init */
/* localdecomp:start rt_cipher_init_packet */
/* rt_cipher_init_packet: Initialize ctx from the packet seed followed by the 64-byte key and
 * reset the stream position. */
void rt_cipher_init_packet(Rc4State *ctx, const u8 *key, u32 seed)
{
    u8 *permutation = ctx->permutation;
    u8 i = 0;
    u8 j;
    u8 swap;
    u32 keyIndex;

    do {
        permutation[i] = ~i;
        i++;
    } while (i != 0);
    j = 0;
    keyIndex = 0;
    do {
        j = j + ((u8 *)&seed)[keyIndex] + permutation[i];
        keyIndex = (keyIndex + 1) & 3;
        swap = permutation[i];
        permutation[i] = permutation[j];
        permutation[j] = swap;
        i += 5;
    } while (i != 0);
    j = 0;
    keyIndex = 0;
    do {
        j = j + key[keyIndex] + permutation[i];
        keyIndex = (keyIndex + 1) & 0x3F;
        swap = permutation[i];
        permutation[i] = permutation[j];
        permutation[j] = swap;
        i += 3;
    } while (i != 0);
    ctx->x = 0;
    ctx->y = 0;
    ctx->count = 0;
}
/* localdecomp:end rt_cipher_init_packet */
/* localdecomp:start rt_cipher_encode */
/* rt_cipher_encode: Encode len bytes of data in place with ctx, updating the permutation
 * indices and byte count. */
void rt_cipher_encode(Rc4State *ctx, u8 *data, u32 len)
{
    u8 x = ctx->x;
    u8 y = ctx->y;
    u8 *permutation = ctx->permutation;
    u8 mix;
    u8 plainByte;
    u32 n;

    for (n = 0; n < len; n++) {
        x += 5;
        y += permutation[x];
        mix = permutation[x];
        permutation[x] = permutation[y];
        permutation[y] = mix;
        plainByte = data[n];
        mix = permutation[(u8)(permutation[x] + permutation[y])];
        y += permutation[plainByte];
        data[n] = plainByte ^ mix;
    }
    ctx->x = x;
    ctx->y = y;
    ctx->count += len;
}
/* localdecomp:end rt_cipher_encode */
/* localdecomp:start rt_cipher_decode */
/* rt_cipher_decode: Decode len bytes of data in place and advance ctx using the recovered
 * bytes. */
void rt_cipher_decode(Rc4State *ctx, u8 *data, u32 len)
{
    u8 x = ctx->x;
    u8 y = ctx->y;
    u8 *permutation = ctx->permutation;
    u8 mix;
    u8 encodedByte;
    u32 n;

    for (n = 0; n < len; n++) {
        x += 5;
        y += permutation[x];
        mix = permutation[x];
        permutation[x] = permutation[y];
        permutation[y] = mix;
        encodedByte = data[n];
        mix = permutation[(u8)(permutation[x] + permutation[y])];
        data[n] = encodedByte ^ mix;
        y += permutation[data[n]];
    }
    ctx->x = x;
    ctx->y = y;
    ctx->count += len;
}
/* localdecomp:end rt_cipher_decode */
LINKER_REMNANT("asm/mp_core/remnants", func_0015D120);
/* localdecomp:start rt_transform_block */
/* rt_transform_block: Extend mod, exp and the 64-byte block at src to the integer workspace.
 * Write the low 64 result bytes to dst. */
void rt_transform_block(const void *mod, const void *exp, const void *src, void *dst)
{
    u32 exponent[32];
    u32 modulus[32];
    u32 input[32];
    u32 result[32];

    func_0011D380(exponent, exp, 64);
    func_0011D534(&exponent[16], 0, 64);
    func_0011D380(modulus, mod, 64);
    func_0011D534(&modulus[16], 0, 64);
    func_0011D380(input, src, 64);
    func_0011D534(&input[16], 0, 64);
    rt_montgomery_power(result, input, exponent, modulus);
    func_0011D380(dst, result, 64);
}
/* localdecomp:end rt_transform_block */
/* localdecomp:start rt_public_transform */
/* rt_public_transform: Transform complete blocks of size bytes from src to dst with mod and the
 * fixed public exponent 17. */
void rt_public_transform(const void *mod, const void *src, void *dst, u32 size)
{
    u32 exponent[16];

    func_0011D534(exponent, 0, 64);
    exponent[0] = 17;
    rt_transform_blocks(mod, exponent, src, dst, size);
}
/* localdecomp:end rt_public_transform */
/* localdecomp:start rt_transform_blocks */
/* rt_transform_blocks: Apply mod and exp to each complete 64-byte block from src to dst within
 * size. Return bytes processed. */
u32 rt_transform_blocks(const void *mod, const void *exp, const u8 *src, u8 *dst, u32 size)
{
    u32 done = 0;

    while (size >= 64) {
        rt_transform_block(mod, exp, src, dst);
        src += 64;
        dst += 64;
        size -= 64;
        done += 64;
    }
    return done;
}
/* localdecomp:end rt_transform_blocks */
TEXT_FILL(1);
/* localdecomp:start rt_sha1_init */
/* rt_sha1_init: Initialize ctx from the SHA-1 state template and select its byte order mode. */
void rt_sha1_init(Sha1State *ctx)
{
    *ctx = D_1A29A8;
    rt_sha1_select_order(&ctx->mode);
}
/* localdecomp:end rt_sha1_init */
/* localdecomp:start rt_sha1_update */
/* rt_sha1_update: Add len bytes of data to ctx, count bits and process complete 64-byte blocks. */
void rt_sha1_update(Sha1State *ctx, const u8 *data, u32 len)
{
    u32 lowCount;
    u32 bufferOffset;

    lowCount = ctx->countLo;
    ctx->countLo = lowCount + (len << 3);
    if (ctx->countLo < lowCount) {
        ctx->countHi++;
    }
    ctx->countHi += len >> 29;
    bufferOffset = (lowCount >> 3) & 0x3F;
    if (bufferOffset != 0) {
        u8 *tail = ctx->buffer + bufferOffset;
        bufferOffset = 64 - bufferOffset;
        if (len < bufferOffset) {
            func_0011D380(tail, data, len);
            return;
        }
        func_0011D380(tail, data, bufferOffset);
        data += bufferOffset;
        len -= bufferOffset;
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
/* localdecomp:end rt_sha1_update */
/* localdecomp:start rt_sha1_final */
/* rt_sha1_final: Finish ctx with padding and the bit count. Write outLen bytes to out, zero
 * filling beyond the 20-byte digest. */
void rt_sha1_final(Sha1State *ctx, u8 *out, u32 outLen)
{
    s32 remaining;
    u8 *padding;

    remaining = ctx->countLo;
    remaining = (remaining >> 3) & 0x3F;
    padding = ctx->buffer + remaining;
    remaining = 63 - remaining;
    *padding++ = 0x80;
    if (remaining < 8) {
        func_0011D534(padding, 0, remaining);
        func_001BAB70(ctx, 64, ctx->mode);
        func_001B8C20(ctx);
        func_0011D534(ctx->buffer, 0, 56);
    } else {
        func_0011D534(padding, 0, remaining - 8);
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
/* localdecomp:end rt_sha1_final */
