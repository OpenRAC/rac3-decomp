#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00161130(s32 *, u32, u32 *, SocketOptions *, s32 *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00161130 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 27 diffs: measured with @ee296 @newas -O2 -G0 on 161130.c's line (retail is
 * ee-gcc 2.96 code; the committed -G8 flags give 204). timeout and the high half of D_001A2A68
 * swap $s3/$s4, the mode 0 block's temporaries and store order differ, and the retry loop's
 * `return 1` fills another delay slot. Retail's instructions, with symbol names. */
#if 0 /* C version (27 diffs) */

typedef struct {
    s64 capacity;
    s32 mode;
    s32 port;
    AddressRecord address;
    s32 value;
    u8 pad24[0x24];
} DiscoveryParams_161130;

typedef struct {
    u8 pad00[0x20];
    u32 flags;
    u8 pad24[0x28];
} DiscoveryInfo_161130;

extern s32 D_001A2A58;
extern u32 D_001A2A68;
extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00152768(void);
extern void func_00160F28(AddressRecord *, u32);
extern s32 func_001490E0(s32, s32, void **, void *);
extern s32 func_00149218(s32, s32, void *, s32);
extern s32 func_00149270(s32, s32, void *, u32);
extern s32 func_00149AB0(void *, void *, void *, s32, void *, s32);

s32 func_00161130(s32 *out, u32 address, u32 *flags, SocketOptions *settings, s32 *cached) {
    s32 timeout;
    DiscoveryParams_161130 params;
    DiscoveryInfo_161130 info;
    void *node;
    s32 one;
    s32 ret;
    s32 i;
    s32 port;
    s32 mode;
    s32 kind;

    *out = 0;
    node = 0;
    if (!D_001A2A58) {
        return 5;
    }
    kind = settings->flags;
    *cached = 0;
    if (kind == 0) {
        if (address == 0) {
            return 2;
        }
        if (*flags == 0) {
            return 2;
        }
    }
    func_0011D534(&params, 0, sizeof(params));
    if (settings->flags == 0) {
        D_001A2A68 = func_00152768();
        params.mode = 1;
        params.value = *flags;
        params.port = D_001A2A68 % 60535 + 5000;
        func_00160F28(&params.address, address);
        timeout = settings->field08 == 1 ? 0 : 10000;
    } else if (settings->flags == 1) {
        if (settings->capacity <= 0) {
            return 2;
        }
        if (*flags == 0) {
            params.port = -1;
        } else {
            params.port = *flags;
        }
        timeout = 10000;
        params.value = 0;
        params.capacity = settings->capacity;
        params.mode = 0;
    } else if (settings->flags == 3) {
        params.port = 1;
        timeout = 10000;
        params.mode = 3;
        params.value = 0;
        func_00160F28(&params.address, address);
    } else if (settings->flags == 2) {
        params.mode = 2;
        params.port = *flags;
        timeout = 0;
        params.value = 0;
        func_00160F28(&params.address, address);
    } else {
        return 3;
    }
    if (func_001490E0((s32)D_001D3CC0, (s32)D_001D3D00, &node, &params)) {
        if (settings->flags) {
            return 1;
        }
        i = 0;
        do {
            D_001A2A68 = func_00152768();
            i++;
            params.port = D_001A2A68 % 60535 + 5000;
            if (!func_001490E0((s32)D_001D3CC0, (s32)D_001D3D00, &node, &params)) {
                goto created;
            }
        } while (i < 5);
        return 1;
    }
created:
    ret = func_00149218((s32)D_001D3CC0, (s32)D_001D3D00, node, timeout);
    if (ret != 0 && (ret != -500 || settings->flags != 2)) {
        func_00149270((s32)D_001D3CC0, (s32)D_001D3D00, node, 500);
        return 1;
    }
    mode = settings->flags;
    if (mode == 0 || mode == 2) {
        one = 1;
        if (func_00149AB0(D_001D3CC0, D_001D3D00, node, 3, &one, 4)) {
            return 1;
        }
        mode = settings->flags;
    }
    if (mode == 1 && *flags == 0) {
        func_0011D534(&info, 0, sizeof(info));
        if (func_00149AB0(D_001D3CC0, D_001D3D00, node, 1, &info, sizeof(info))) {
            return 1;
        }
        mode = settings->flags;
        *flags = info.flags;
    }
    if (mode == 0 && settings->field08 == 1) {
        *cached = 0;
    } else {
        *cached = 1;
    }
    *out = (s32)node;
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00161130\n"
    ".ent func_00161130\n"
    "func_00161130:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x100\n"
    "	lui $2, %hi(D_1A2A58)\n"
    "	sd $16, 0xB0($sp)\n"
    "	daddu $16, $5, $0\n"
    "	sd $18, 0xC0($sp)\n"
    "	daddu $18, $7, $0\n"
    "	sd $23, 0xE8($sp)\n"
    "	daddu $23, $6, $0\n"
    "	sd $fp, 0xF0($sp)\n"
    "	daddu $fp, $8, $0\n"
    "	sd $17, 0xB8($sp)\n"
    "	sd $19, 0xC8($sp)\n"
    "	sd $20, 0xD0($sp)\n"
    "	sd $21, 0xD8($sp)\n"
    "	sd $22, 0xE0($sp)\n"
    "	sd $31, 0xF8($sp)\n"
    "	sw $4, 0xA8($sp)\n"
    "	sw $0, 0x0($4)\n"
    "	sw $0, 0xA0($sp)\n"
    "	lw $3, %lo(D_1A2A58)($2)\n"
    "	beqz $3, .L0016146C\n"
    "	addiu $2, $0, 0x5\n"
    "	lw $2, 0x0($18)\n"
    "	bnez $2, .L001611A8\n"
    "	sw $0, 0x0($fp)\n"
    "	beqz $16, .L0016146C\n"
    "	addiu $2, $0, 0x2\n"
    "	lw $3, 0x0($23)\n"
    "	beql $3, $0, .L00161470\n"
    "	ld $16, 0xB0($sp)\n"
    ".L001611A8:\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0x48\n"
    "	lw $3, 0x0($18)\n"
    "	bnel $3, $0, .L00161220\n"
    "	addiu $6, $0, 0x1\n"
    "	jal func_00152768\n"
    "	lui $20, %hi(D_1A2A68)\n"
    "	ori $3, $0, 0xEC77\n"
    "	divu $0, $2, $3\n"
    "	addiu $4, $20, %lo(D_1A2A68)\n"
    "	daddu $5, $16, $0\n"
    "	sw $2, 0x0($4)\n"
    "	beql $3, $0, .L001611E8\n"
    "	break 0, 7\n"
    ".L001611E8:\n"
    "	lw $2, 0x0($23)\n"
    "	addiu $16, $0, 0x1\n"
    "	addiu $4, $sp, 0x10\n"
    "	sw $16, 0x8($sp)\n"
    "	sw $2, 0x20($sp)\n"
    "	addiu $19, $0, 0x2710\n"
    "	mfhi $6\n"
    "	addiu $6, $6, 0x1388\n"
    "	jal func_00160F28\n"
    "	sw $6, 0xC($sp)\n"
    "	lw $2, 0x8($18)\n"
    "	xor $2, $2, $16\n"
    "	b .L001612B0\n"
    "	movz $19, $0, $2\n"
    ".L00161220:\n"
    "	bne $3, $6, .L00161260\n"
    "	addiu $2, $0, 0x3\n"
    "	lw $3, 0x4($18)\n"
    "	blez $3, .L0016146C\n"
    "	addiu $2, $0, 0x2\n"
    "	lw $2, 0x0($23)\n"
    "	beql $2, $0, .L00161240\n"
    "	addiu $2, $0, -0x1\n"
    ".L00161240:\n"
    "	sw $2, 0xC($sp)\n"
    "	lw $2, 0x4($18)\n"
    "	addiu $19, $0, 0x2710\n"
    "	sw $0, 0x20($sp)\n"
    "	sd $2, 0x0($sp)\n"
    "	b .L001612B0\n"
    "	sw $0, 0x8($sp)\n"
    "	nop\n"
    ".L00161260:\n"
    "	bne $3, $2, .L00161280\n"
    "	addiu $2, $0, 0x2\n"
    "	daddu $5, $16, $0\n"
    "	addiu $4, $sp, 0x10\n"
    "	sw $6, 0xC($sp)\n"
    "	addiu $19, $0, 0x2710\n"
    "	b .L001612A0\n"
    "	sw $3, 0x8($sp)\n"
    ".L00161280:\n"
    "	bne $3, $2, .L0016146C\n"
    "	addiu $2, $0, 0x3\n"
    "	lw $2, 0x0($23)\n"
    "	daddu $5, $16, $0\n"
    "	addiu $4, $sp, 0x10\n"
    "	sw $3, 0x8($sp)\n"
    "	sw $2, 0xC($sp)\n"
    "	daddu $19, $0, $0\n"
    ".L001612A0:\n"
    "	jal func_00160F28\n"
    "	sw $0, 0x20($sp)\n"
    "	b .L001612B4\n"
    "	lui $21, %hi(D_1D3CC0)\n"
    ".L001612B0:\n"
    "	lui $21, %hi(D_1D3CC0)\n"
    ".L001612B4:\n"
    "	lui $22, %hi(D_1D3D00)\n"
    "	addiu $4, $21, %lo(D_1D3CC0)\n"
    "	addiu $5, $22, %lo(D_1D3D00)\n"
    "	addiu $6, $sp, 0xA0\n"
    "	jal func_001490E0\n"
    "	daddu $7, $sp, $0\n"
    "	beqz $2, .L0016134C\n"
    "	addiu $16, $21, %lo(D_1D3CC0)\n"
    "	lw $2, 0x0($18)\n"
    "	bnez $2, .L0016146C\n"
    "	addiu $2, $0, 0x1\n"
    "	daddu $17, $0, $0\n"
    "	lui $20, %hi(D_1A2A68)\n"
    "	ori $16, $0, 0xEC77\n"
    "	nop\n"
    ".L001612F0:\n"
    "	jal func_00152768\n"
    "	nop\n"
    "	addiu $4, $21, %lo(D_1D3CC0)\n"
    "	divu $0, $2, $16\n"
    "	addiu $5, $22, %lo(D_1D3D00)\n"
    "	addiu $6, $sp, 0xA0\n"
    "	daddu $7, $sp, $0\n"
    "	sw $2, %lo(D_1A2A68)($20)\n"
    "	beql $16, $0, .L00161318\n"
    "	break 0, 7\n"
    ".L00161318:\n"
    "	addiu $17, $17, 0x1\n"
    "	mfhi $3\n"
    "	addiu $3, $3, 0x1388\n"
    "	jal func_001490E0\n"
    "	sw $3, 0xC($sp)\n"
    "	beqz $2, .L00161348\n"
    "	slti $3, $17, 0x5\n"
    "	bnez $3, .L001612F0\n"
    "	addiu $2, $0, 0x1\n"
    "	b .L0016146C\n"
    "	nop\n"
    "	nop\n"
    ".L00161348:\n"
    "	addiu $16, $21, %lo(D_1D3CC0)\n"
    ".L0016134C:\n"
    "	addiu $17, $22, %lo(D_1D3D00)\n"
    "	lw $6, 0xA0($sp)\n"
    "	daddu $7, $19, $0\n"
    "	daddu $4, $16, $0\n"
    "	jal func_00149218\n"
    "	daddu $5, $17, $0\n"
    "	daddu $3, $2, $0\n"
    "	beqz $3, .L001613A0\n"
    "	addiu $2, $0, -0x1F4\n"
    "	bne $3, $2, .L00161388\n"
    "	lw $6, 0xA0($sp)\n"
    "	lw $3, 0x0($18)\n"
    "	addiu $2, $0, 0x2\n"
    "	beq $3, $2, .L001613A4\n"
    "	nop\n"
    ".L00161388:\n"
    "	daddu $4, $16, $0\n"
    "	daddu $5, $17, $0\n"
    "	jal func_00149270\n"
    "	addiu $7, $0, 0x1F4\n"
    "	b .L0016146C\n"
    "	addiu $2, $0, 0x1\n"
    ".L001613A0:\n"
    "	lw $3, 0x0($18)\n"
    ".L001613A4:\n"
    "	beqz $3, .L001613B4\n"
    "	addiu $2, $0, 0x2\n"
    "	bne $3, $2, .L001613E4\n"
    "	addiu $2, $0, 0x1\n"
    ".L001613B4:\n"
    "	lw $6, 0xA0($sp)\n"
    "	addiu $2, $0, 0x1\n"
    "	addiu $4, $21, %lo(D_1D3CC0)\n"
    "	addiu $5, $22, %lo(D_1D3D00)\n"
    "	addiu $7, $0, 0x3\n"
    "	addiu $8, $sp, 0xA4\n"
    "	addiu $9, $0, 0x4\n"
    "	jal func_00149AB0\n"
    "	sw $2, 0xA4($sp)\n"
    "	bnez $2, .L0016146C\n"
    "	addiu $2, $0, 0x1\n"
    "	lw $3, 0x0($18)\n"
    ".L001613E4:\n"
    "	bne $3, $2, .L00161438\n"
    "	nop\n"
    "	lw $2, 0x0($23)\n"
    "	bnez $2, .L00161438\n"
    "	addiu $16, $sp, 0x50\n"
    "	daddu $5, $0, $0\n"
    "	daddu $4, $16, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0x4C\n"
    "	addiu $4, $21, %lo(D_1D3CC0)\n"
    "	lw $6, 0xA0($sp)\n"
    "	addiu $5, $22, %lo(D_1D3D00)\n"
    "	daddu $8, $16, $0\n"
    "	addiu $7, $0, 0x1\n"
    "	jal func_00149AB0\n"
    "	addiu $9, $0, 0x4C\n"
    "	bnez $2, .L0016146C\n"
    "	addiu $2, $0, 0x1\n"
    "	lw $2, 0x70($sp)\n"
    "	lw $3, 0x0($18)\n"
    "	sw $2, 0x0($23)\n"
    ".L00161438:\n"
    "	bnez $3, .L00161458\n"
    "	addiu $2, $0, 0x1\n"
    "	lw $3, 0x8($18)\n"
    "	bnel $3, $2, .L0016145C\n"
    "	sw $2, 0x0($fp)\n"
    "	b .L0016145C\n"
    "	sw $0, 0x0($fp)\n"
    "	nop\n"
    ".L00161458:\n"
    "	sw $2, 0x0($fp)\n"
    ".L0016145C:\n"
    "	lw $3, 0xA0($sp)\n"
    "	daddu $2, $0, $0\n"
    "	lw $4, 0xA8($sp)\n"
    "	sw $3, 0x0($4)\n"
    ".L0016146C:\n"
    "	ld $16, 0xB0($sp)\n"
    ".L00161470:\n"
    "	ld $17, 0xB8($sp)\n"
    "	ld $18, 0xC0($sp)\n"
    "	ld $19, 0xC8($sp)\n"
    "	ld $20, 0xD0($sp)\n"
    "	ld $21, 0xD8($sp)\n"
    "	ld $22, 0xE0($sp)\n"
    "	ld $23, 0xE8($sp)\n"
    "	ld $fp, 0xF0($sp)\n"
    "	ld $31, 0xF8($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x100\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00161130\n"
);
#endif
/* localdecomp:end func_00161130 */
