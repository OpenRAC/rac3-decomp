#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00172248(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00172248 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 188 diffs: the shape is retail's (nine saved registers loaded with function
 * addresses ahead of the 51 table stores, sd saves), but the order of the stores and which
 * registers hold which address are not; storing the table in offset order is no closer. Retail's
 * instructions, with symbol names. */
#if 0 /* C version (188 diffs) */
typedef void (*ApiFn_172248)(void);

typedef struct {
    ApiFn_172248 fn[51];
    u8 padCC[0xDC - 0xCC];
    s32 fieldDC;
    s32 fieldE0;
    s32 fieldE4;
    u8 padE8[0xF4 - 0xE8];
    s32 fieldF4;
    u8 padF8[4];
    s32 fieldFC;
    s32 field100;
    s32 field104;
    s32 field108;
    s32 field10C;
} Api_172248;

extern Api_172248 D_001D86A0;
extern Api_172248 *D_001A1B70;

extern void func_0014A490(void);
extern void func_001508D0(void);
extern void func_0016F020(void);
extern void func_0016F050(void);
extern void func_0016F110(void);
extern void func_0016F1E0(void);
extern void func_0016F278(void);
extern void func_0016F378(void);
extern void func_0016F510(void);
extern void func_0016F700(void);
extern void func_0016F770(void);
extern void func_0016FB78(void);
extern void func_0016FD68(void);
extern void func_00170118(void);
extern void func_00170320(void);
extern void func_00170388(void);
extern void func_001704D8(void);
extern void func_00170AE0(void);
extern void func_00170DF8(void);
extern void func_001717F0(void);
extern void func_00171878(void);
extern void func_00171B58(void);
extern void func_00171B78(void);
extern void func_00171D18(void);
extern void func_00171D30(void);
extern void func_00171EE8(void);
extern void func_00172020(void);
extern void func_001720B0(void);

s32 func_00172248(void) {
    extern void func_00172528(void);
    extern void func_001725C0(void);
    extern void func_00172B30(void);
    extern void func_00172B58(void);
    extern void func_00172DC0(void);
    extern void func_00173210(void);
    extern void func_00173558(void);
    extern void func_001737A8(void);
    extern void func_00173898(void);
    extern void func_00173960(void);
    extern void func_00173BF0(void);
    extern void func_00173D28(void);
    extern void func_00173DE0(void);
    extern void func_00173E90(void);
    extern void func_00173ED8(void);
    extern void func_00173FC0(void);
    extern void func_00174198(void);
    extern void func_001741A8(void);
    extern void func_00174408(void);
    extern void func_001745C0(void);
    extern void func_00174610(void);
    extern void func_00174650(void);
    Api_172248 *api = &D_001D86A0;

    api->fn[0] = (ApiFn_172248)func_001717F0;
    api->fn[1] = (ApiFn_172248)func_00170DF8;
    api->fn[2] = (ApiFn_172248)func_001725C0;
    api->fn[3] = (ApiFn_172248)func_00172020;
    api->fn[4] = (ApiFn_172248)func_00170320;
    api->fn[5] = (ApiFn_172248)func_00170118;
    api->fn[6] = (ApiFn_172248)func_0016F050;
    api->fn[7] = (ApiFn_172248)func_00171EE8;
    api->fn[8] = (ApiFn_172248)func_00174650;
    api->fn[9] = (ApiFn_172248)func_001720B0;
    api->fn[10] = (ApiFn_172248)func_0016F020;
    api->fn[11] = (ApiFn_172248)func_0016F770;
    api->fn[12] = (ApiFn_172248)func_0016F1E0;
    api->fn[13] = (ApiFn_172248)func_0016F110;
    api->fn[14] = (ApiFn_172248)func_0016F378;
    api->fn[15] = (ApiFn_172248)func_0016F278;
    api->fn[16] = (ApiFn_172248)func_00173ED8;
    api->fn[17] = (ApiFn_172248)func_00171D18;
    api->fn[18] = (ApiFn_172248)func_0014A490;
    api->fn[20] = (ApiFn_172248)func_00174198;
    api->fn[21] = (ApiFn_172248)func_001741A8;
    api->fn[22] = (ApiFn_172248)func_00174408;
    api->fn[23] = (ApiFn_172248)func_00174610;
    api->fn[24] = (ApiFn_172248)func_001745C0;
    api->fn[25] = (ApiFn_172248)func_0016FD68;
    api->fn[26] = (ApiFn_172248)func_0016FB78;
    api->fn[27] = (ApiFn_172248)func_00170AE0;
    api->fn[28] = (ApiFn_172248)func_00172528;
    api->fn[29] = (ApiFn_172248)func_0016F510;
    api->fn[30] = (ApiFn_172248)func_00170388;
    api->fn[31] = (ApiFn_172248)func_001704D8;
    api->fn[32] = (ApiFn_172248)func_00172B58;
    api->fn[33] = (ApiFn_172248)func_00171B78;
    api->fn[34] = (ApiFn_172248)func_00171878;
    api->fn[35] = (ApiFn_172248)func_00171D30;
    D_001A1B70 = api;
    api->fn[36] = (ApiFn_172248)func_0016F700;
    api->fn[37] = (ApiFn_172248)func_00173FC0;
    api->fieldDC = 0;
    api->fn[38] = (ApiFn_172248)func_00173210;
    api->fieldE0 = 0;
    api->fn[39] = (ApiFn_172248)func_00172DC0;
    api->fieldE4 = 0;
    api->fn[40] = (ApiFn_172248)func_00173BF0;
    api->fieldF4 = 0;
    api->fn[41] = (ApiFn_172248)func_001508D0;
    api->fieldFC = 0;
    api->fn[42] = (ApiFn_172248)func_00172B30;
    api->field100 = 0;
    api->fn[43] = (ApiFn_172248)func_00173558;
    api->field104 = 0;
    api->fn[44] = (ApiFn_172248)func_001737A8;
    api->fn[45] = (ApiFn_172248)func_00173898;
    api->fn[46] = (ApiFn_172248)func_00173960;
    api->fn[47] = (ApiFn_172248)func_00173D28;
    api->fn[48] = (ApiFn_172248)func_00173DE0;
    api->fn[49] = (ApiFn_172248)func_00173E90;
    api->fn[50] = (ApiFn_172248)func_00171B58;
    api->field108 = 0;
    api->field10C = 0;
    return (s32)api;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00172248\n"
    ".ent func_00172248\n"
    "func_00172248:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	lui $2, %hi(D_1D86A0)\n"
    "	lui $3, %hi(func_00170320)\n"
    "	addiu $2, $2, %lo(D_1D86A0)\n"
    "	addiu $sp, $sp, -0x50\n"
    "	addiu $3, $3, %lo(func_00170320)\n"
    "	sd $16, 0x0($sp)\n"
    "	sd $17, 0x8($sp)\n"
    "	lui $17, %hi(func_00173ED8)\n"
    "	sd $18, 0x10($sp)\n"
    "	lui $18, %hi(func_0016F1E0)\n"
    "	sd $19, 0x18($sp)\n"
    "	lui $19, %hi(func_00171D18)\n"
    "	sd $20, 0x20($sp)\n"
    "	lui $20, %hi(func_0014A490)\n"
    "	sd $21, 0x28($sp)\n"
    "	lui $21, %hi(func_00174198)\n"
    "	sd $22, 0x30($sp)\n"
    "	lui $22, %hi(func_001741A8)\n"
    "	sd $23, 0x38($sp)\n"
    "	lui $23, %hi(func_00174408)\n"
    "	sd $fp, 0x40($sp)\n"
    "	lui $fp, %hi(D_1A1B70)\n"
    "	sw $3, 0x10($2)\n"
    "	lui $3, %hi(func_001720B0)\n"
    "	addiu $3, $3, %lo(func_001720B0)\n"
    "	lui $8, %hi(func_001717F0)\n"
    "	sw $3, 0x24($2)\n"
    "	lui $3, %hi(func_0016FD68)\n"
    "	lui $9, %hi(func_00170DF8)\n"
    "	lui $10, %hi(func_001725C0)\n"
    "	lui $11, %hi(func_00172020)\n"
    "	lui $4, %hi(func_00170118)\n"
    "	lui $5, %hi(func_0016F050)\n"
    "	lui $6, %hi(func_00171EE8)\n"
    "	lui $7, %hi(func_00174650)\n"
    "	lui $12, %hi(func_0016F020)\n"
    "	lui $13, %hi(func_0016F770)\n"
    "	lui $14, %hi(func_0016F110)\n"
    "	lui $15, %hi(func_0016F378)\n"
    "	lui $16, %hi(func_0016F278)\n"
    "	lui $24, %hi(func_00174610)\n"
    "	lui $25, %hi(func_001745C0)\n"
    "	addiu $8, $8, %lo(func_001717F0)\n"
    "	addiu $9, $9, %lo(func_00170DF8)\n"
    "	addiu $10, $10, %lo(func_001725C0)\n"
    "	addiu $11, $11, %lo(func_00172020)\n"
    "	addiu $4, $4, %lo(func_00170118)\n"
    "	addiu $5, $5, %lo(func_0016F050)\n"
    "	addiu $6, $6, %lo(func_00171EE8)\n"
    "	addiu $7, $7, %lo(func_00174650)\n"
    "	addiu $12, $12, %lo(func_0016F020)\n"
    "	addiu $13, $13, %lo(func_0016F770)\n"
    "	addiu $14, $14, %lo(func_0016F110)\n"
    "	addiu $15, $15, %lo(func_0016F378)\n"
    "	addiu $16, $16, %lo(func_0016F278)\n"
    "	addiu $17, $17, %lo(func_00173ED8)\n"
    "	addiu $18, $18, %lo(func_0016F1E0)\n"
    "	addiu $19, $19, %lo(func_00171D18)\n"
    "	addiu $20, $20, %lo(func_0014A490)\n"
    "	addiu $21, $21, %lo(func_00174198)\n"
    "	addiu $22, $22, %lo(func_001741A8)\n"
    "	addiu $23, $23, %lo(func_00174408)\n"
    "	addiu $24, $24, %lo(func_00174610)\n"
    "	addiu $25, $25, %lo(func_001745C0)\n"
    "	addiu $3, $3, %lo(func_0016FD68)\n"
    "	sw $16, 0x3C($2)\n"
    "	sw $17, 0x40($2)\n"
    "	sw $18, 0x30($2)\n"
    "	sw $19, 0x44($2)\n"
    "	sw $20, 0x48($2)\n"
    "	sw $21, 0x50($2)\n"
    "	sw $22, 0x54($2)\n"
    "	sw $23, 0x58($2)\n"
    "	sw $8, 0x0($2)\n"
    "	sw $9, 0x4($2)\n"
    "	sw $10, 0x8($2)\n"
    "	sw $11, 0xC($2)\n"
    "	sw $4, 0x14($2)\n"
    "	sw $5, 0x18($2)\n"
    "	sw $6, 0x1C($2)\n"
    "	sw $7, 0x20($2)\n"
    "	sw $12, 0x28($2)\n"
    "	sw $13, 0x2C($2)\n"
    "	sw $14, 0x34($2)\n"
    "	sw $15, 0x38($2)\n"
    "	sw $24, 0x5C($2)\n"
    "	sw $25, 0x60($2)\n"
    "	sw $3, 0x64($2)\n"
    "	lui $3, %hi(func_0016FB78)\n"
    "	addiu $3, $3, %lo(func_0016FB78)\n"
    "	sw $3, 0x68($2)\n"
    "	lui $3, %hi(func_00170AE0)\n"
    "	addiu $3, $3, %lo(func_00170AE0)\n"
    "	sw $3, 0x6C($2)\n"
    "	lui $3, %hi(func_00172528)\n"
    "	addiu $3, $3, %lo(func_00172528)\n"
    "	sw $3, 0x70($2)\n"
    "	lui $3, %hi(func_0016F510)\n"
    "	addiu $3, $3, %lo(func_0016F510)\n"
    "	sw $3, 0x74($2)\n"
    "	lui $3, %hi(func_00170388)\n"
    "	addiu $3, $3, %lo(func_00170388)\n"
    "	sw $3, 0x78($2)\n"
    "	lui $3, %hi(func_001704D8)\n"
    "	addiu $3, $3, %lo(func_001704D8)\n"
    "	sw $3, 0x7C($2)\n"
    "	lui $3, %hi(func_00172B58)\n"
    "	addiu $3, $3, %lo(func_00172B58)\n"
    "	sw $3, 0x80($2)\n"
    "	lui $3, %hi(func_00171B78)\n"
    "	addiu $3, $3, %lo(func_00171B78)\n"
    "	sw $3, 0x84($2)\n"
    "	lui $3, %hi(func_00171878)\n"
    "	addiu $3, $3, %lo(func_00171878)\n"
    "	sw $3, 0x88($2)\n"
    "	lui $3, %hi(func_00171D30)\n"
    "	addiu $3, $3, %lo(func_00171D30)\n"
    "	sw $2, %lo(D_1A1B70)($fp)\n"
    "	sw $3, 0x8C($2)\n"
    "	lui $3, %hi(func_0016F700)\n"
    "	addiu $3, $3, %lo(func_0016F700)\n"
    "	sw $0, 0xDC($2)\n"
    "	sw $3, 0x90($2)\n"
    "	lui $3, %hi(func_00173FC0)\n"
    "	addiu $3, $3, %lo(func_00173FC0)\n"
    "	sw $0, 0xE0($2)\n"
    "	sw $3, 0x94($2)\n"
    "	lui $3, %hi(func_00173210)\n"
    "	addiu $3, $3, %lo(func_00173210)\n"
    "	sw $0, 0xE4($2)\n"
    "	sw $3, 0x98($2)\n"
    "	lui $3, %hi(func_00172DC0)\n"
    "	addiu $3, $3, %lo(func_00172DC0)\n"
    "	sw $0, 0xF4($2)\n"
    "	sw $3, 0x9C($2)\n"
    "	lui $3, %hi(func_00173BF0)\n"
    "	addiu $3, $3, %lo(func_00173BF0)\n"
    "	sw $0, 0xFC($2)\n"
    "	sw $3, 0xA0($2)\n"
    "	lui $3, %hi(func_001508D0)\n"
    "	addiu $3, $3, %lo(func_001508D0)\n"
    "	sw $0, 0x100($2)\n"
    "	sw $3, 0xA4($2)\n"
    "	lui $3, %hi(func_00172B30)\n"
    "	addiu $3, $3, %lo(func_00172B30)\n"
    "	sw $0, 0x104($2)\n"
    "	sw $3, 0xA8($2)\n"
    "	lui $3, %hi(func_00173558)\n"
    "	addiu $3, $3, %lo(func_00173558)\n"
    "	sw $3, 0xAC($2)\n"
    "	lui $3, %hi(func_001737A8)\n"
    "	addiu $3, $3, %lo(func_001737A8)\n"
    "	sw $3, 0xB0($2)\n"
    "	lui $3, %hi(func_00173898)\n"
    "	addiu $3, $3, %lo(func_00173898)\n"
    "	sw $3, 0xB4($2)\n"
    "	lui $3, %hi(func_00173960)\n"
    "	addiu $3, $3, %lo(func_00173960)\n"
    "	sw $3, 0xB8($2)\n"
    "	lui $3, %hi(func_00173D28)\n"
    "	addiu $3, $3, %lo(func_00173D28)\n"
    "	sw $3, 0xBC($2)\n"
    "	lui $3, %hi(func_00173DE0)\n"
    "	addiu $3, $3, %lo(func_00173DE0)\n"
    "	sw $3, 0xC0($2)\n"
    "	lui $3, %hi(func_00173E90)\n"
    "	addiu $3, $3, %lo(func_00173E90)\n"
    "	sw $3, 0xC4($2)\n"
    "	lui $3, %hi(func_00171B58)\n"
    "	addiu $3, $3, %lo(func_00171B58)\n"
    "	sw $3, 0xC8($2)\n"
    "	sw $0, 0x108($2)\n"
    "	ld $16, 0x0($sp)\n"
    "	ld $17, 0x8($sp)\n"
    "	ld $18, 0x10($sp)\n"
    "	ld $19, 0x18($sp)\n"
    "	ld $20, 0x20($sp)\n"
    "	ld $21, 0x28($sp)\n"
    "	ld $22, 0x30($sp)\n"
    "	ld $23, 0x38($sp)\n"
    "	ld $fp, 0x40($sp)\n"
    "	sw $0, 0x10C($2)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x50\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00172248\n"
);
#endif
/* localdecomp:end func_00172248 */
