#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00199C80(void);
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00199C80 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 245 diffs:
 * the same code and 0x240 frame, but the slot loop's registers: retail keeps
 * &settings.names (sp+0x10) in $s5 and builds each -1 in a temporary, where this keeps -1 in $s4
 * and recomputes the name address, and the scheduling follows.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (245 diffs) */
#include "structs/mp_net.h"
#include "structs/mp_dme.h"

/* The local player's session as func_00199C80 reads it (see NetSession in 19A180.c). */
typedef struct {
    u8 pad0[8];
    s32 client;
    s32 localCount;
    u8 pad10[4];
    s32 level;
    s32 team;
    s32 skin;
    u8 pad20[0x34 - 0x20];
    s32 account;
    u8 pad38[0x5E - 0x38];
    char name[16];
    u8 pad6E[0x80 - 0x6E];
    char tag[8];
    f32 rating[4];
    f32 value[4];
    u8 padA8[0x128 - 0xA8];
    s32 time;
    u8 pad12C[4];
    s32 playerCount;
    u8 pad134[4];
    s32 publicSlots;
    s32 privateSlots;
    u8 pad140[0x170 - 0x140];
    s32 offline;
    u8 pad174[0x638 - 0x174];
    s16 mapOption;
} CreateSession;

/* The 22 option bytes of the game, copied in one block as func_0019AE60 does. */
typedef struct {
    s8 first;
    s8 remaining[21];
} CreateOptions __attribute__((aligned(8)));

typedef struct {
    u8 pad00[0xDC];
    f32 guestRatingB;
    f32 maxGuestRatingA;
} CreateRatings;

/* The lobby message that announces the new game. */
typedef struct {
    u8 client;
    u8 flag;
    u8 pad02[0x15 - 2];
    char key[19];
    s32 account;
} CreateRequest;

extern CreateSession D_001A5CD0;
extern MpGameSettings *D_00241640;
extern MpGameSettings D_002359E0;
extern CreateRatings D_001A6950;
extern s8 D_00241648;
extern u8 D_240634[];
extern s32 D_00240628[] __attribute__((section(".sdata")));
extern s32 D_0024062C[];
extern s32 D_00240638[];
extern char D_00241688[];
extern const char D_002416A0[3];
extern char D_2416A8[];

extern s32 func_00197550(s32 mode);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00120048(char *dest, const char *format, ...);
extern s32 func_00199C48(s32 gameType, s32 teamsEnabled, s32 team, s32 slot);
extern s32 func_0016EC18(s32 *, s32, s32, s32, s32, s32, s32, void *, char *, s32);
extern s32 func_0016ED00(NetObject **, s32);
extern s32 func_0016EF40(s32, s32);
extern s32 func_0017DF20(char *);
extern s32 func_0017EA38(u8 *request, void (*callback)(void *), void *context);
extern void func_001998C0(void *message);

/* Creates the game as its host: the settings with the local players in the first slots,
   the network object for them (or the local copy offline), then the lobby message. */
s32 func_00199C80(void) {
    union {
        MpGameSettings game;
        CreateRequest request;
    } u;
    s32 id;
    NetObject *object;
    s32 ratingIndex;
    s32 i;

    if (D_00241640 != 0) {
        return 1;
    }
    ratingIndex = func_00197550(D_00240628[0]);
    func_0011D534(&u.game, 0, sizeof(u.game));
    u.game.playerCount = D_001A5CD0.localCount;
    u.game.matchStart = -1;
    u.game.map = D_001A5CD0.level;
    u.game.field17e = D_001A5CD0.mapOption;
    u.game.gameType = D_00240628[0];
    u.game.rules = D_0024062C[0];
    u.game.option16 = D_240634[0];
    *(CreateOptions *)u.game.options = *(CreateOptions *)&D_00241648;
    u.game.mapStart = -1;
    u.game.talking = 0;
    for (i = 0; i < 8; i++) {
        if (i < D_001A5CD0.localCount) {
            if (i == 0) {
                func_00120048(u.game.names[0], D_002416A0, D_001A5CD0.name);
                func_00120048(u.game.clanTags[0], D_002416A0, D_001A5CD0.tag);
                u.game.ratingA[0] = D_001A5CD0.rating[ratingIndex];
                u.game.ratingB[0] = D_001A5CD0.value[ratingIndex];
                u.game.accounts[0] = D_001A5CD0.account;
            } else {
                func_00120048(u.game.names[i], D_2416A8, D_001A5CD0.name, i + 1);
                u.game.ratingA[i] = D_001A5CD0.rating[ratingIndex] > D_001A6950.maxGuestRatingA ?
                    D_001A6950.maxGuestRatingA : D_001A5CD0.rating[ratingIndex];
                u.game.ratingB[i] = D_001A6950.guestRatingB;
                u.game.accounts[i] = -1;
            }
            u.game.states[i] = 0;
            u.game.clients[i] = D_001A5CD0.client;
            u.game.teams[i] = func_00199C48(u.game.gameType, u.game.teamsEnabled != 0, D_001A5CD0.team, i);
            u.game.skins[i] = D_001A5CD0.skin;
            u.game.reservations[i] = 3;
        } else {
            u.game.names[i][0] = 0;
            u.game.clanTags[i][0] = 0;
            u.game.states[i] = 0;
            u.game.clients[i] = -1;
            u.game.teams[i] = -1;
            u.game.skins[i] = -1;
            u.game.reservations[i] = 0;
            u.game.accounts[i] = -1;
            u.game.ratingA[i] = -1.0f;
            u.game.ratingB[i] = -1.0f;
        }
    }
    if (!D_001A5CD0.offline) {
        if (func_0016EC18(&id, 1, 4, 0, 0, 0, 0, &u.game, D_00241688, D_00240638[0])) {
            return 1;
        }
        if (func_0016ED00(&object, id)) {
            return 1;
        }
        if (!object) {
            return 1;
        }
        D_00241640 = object->data;
        D_00241640->objectId = id;
    } else {
        D_00241640 = &D_002359E0;
        *D_00241640 = u.game;
        D_00241640->objectId = -1;
    }
    D_001A5CD0.playerCount = D_00241640->playerCount;
    if (D_001A5CD0.privateSlots > 0) {
        D_001A5CD0.privateSlots--;
    } else if (D_001A5CD0.publicSlots > 0) {
        D_001A5CD0.publicSlots--;
    }
    func_0016EF40(-1, id);
    u.request.client = D_001A5CD0.client;
    u.request.account = D_001A5CD0.account;
    u.request.flag = 0;
    func_0017DF20(u.request.key);
    func_0017EA38((u8 *)&u.request, func_001998C0, 0);
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00199C80\n"
    ".ent func_00199C80\n"
    "func_00199C80:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x240\n"
    "	lw $2, -0x6980($gp)\n"
    "	sd $16, 0x1E0($sp)\n"
    "	sd $17, 0x1E8($sp)\n"
    "	sd $18, 0x1F0($sp)\n"
    "	sd $19, 0x1F8($sp)\n"
    "	sd $20, 0x200($sp)\n"
    "	sd $21, 0x208($sp)\n"
    "	sd $22, 0x210($sp)\n"
    "	sd $23, 0x218($sp)\n"
    "	sd $fp, 0x220($sp)\n"
    "	sd $31, 0x228($sp)\n"
    "	bnez $2, .L00199FE0\n"
    "	swc1 $f20, 0x230($sp)\n"
    "	lui $4, %hi(D_240628)\n"
    "	lw $4, %lo(D_240628)($4)\n"
    "	lui $at, (0xBF800000 >> 16)\n"
    "	mtc1 $at, $f20\n"
    "	jal func_00197550\n"
    "	daddu $17, $0, $0\n"
    "	daddu $16, $2, $0\n"
    "	addiu $4, $sp, 0x10\n"
    "	daddu $5, $0, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0x1A4\n"
    "	addiu $2, $sp, 0x100\n"
    "	addiu $3, $sp, 0xF0\n"
    "	sw $2, 0x1D8($sp)\n"
    "	addiu $4, $sp, 0xE0\n"
    "	addiu $5, $sp, 0xD0\n"
    "	addiu $6, $sp, 0x110\n"
    "	sw $4, 0x1D0($sp)\n"
    "	lui $2, %hi(D_001A5CD0)\n"
    "	sw $6, 0x1DC($sp)\n"
    "	addiu $2, $2, %lo(D_001A5CD0)\n"
    "	sw $3, 0x1D4($sp)\n"
    "	daddu $18, $2, $0\n"
    "	sw $5, 0x1CC($sp)\n"
    "	sll $16, $16, 2\n"
    "	addiu $4, $gp, -0x6978\n"
    "	lui $9, %hi(D_240628)\n"
    "	lw $9, %lo(D_240628)($9)\n"
    "	lw $11, 0xC($2)\n"
    "	addiu $13, $0, -0x1\n"
    "	lhu $12, 0x14($2)\n"
    "	addiu $21, $sp, 0x10\n"
    "	lhu $10, 0x638($2)\n"
    "	addiu $fp, $sp, 0x120\n"
    "	addiu $2, $18, 0x88\n"
    "	lhu $14, 0x14($4)\n"
    "	addu $20, $16, $2\n"
    "	lui $8, %hi(D_24062C)\n"
    "	lw $8, %lo(D_24062C)($8)\n"
    "	addiu $2, $18, 0x98\n"
    "	lui $7, %hi(D_240634)\n"
    "	lbu $7, %lo(D_240634)($7)\n"
    "	addu $16, $16, $2\n"
    "	ld $6, -0x6978($gp)\n"
    "	sw $16, 0x1C8($sp)\n"
    "	addiu $23, $sp, 0x140\n"
    "	addiu $22, $sp, 0x160\n"
    "	ld $5, 0x8($4)\n"
    "	lw $3, 0x10($4)\n"
    "	sw $11, 0x188($sp)\n"
    "	sw $13, 0x184($sp)\n"
    "	sh $12, 0x18C($sp)\n"
    "	sh $10, 0x18E($sp)\n"
    "	sw $9, 0x190($sp)\n"
    "	sw $8, 0x194($sp)\n"
    "	sb $7, 0x1AF($sp)\n"
    "	sd $6, 0x198($sp)\n"
    "	sd $5, 0x1A0($sp)\n"
    "	sw $3, 0x1A8($sp)\n"
    "	sh $14, 0x1AC($sp)\n"
    "	sw $13, 0x180($sp)\n"
    "	sb $0, 0x1AE($sp)\n"
    "	lw $2, 0xC($18)\n"
    "	nop\n"
    ".L00199DB8:\n"
    "	slt $2, $17, $2\n"
    "	beqz $2, .L00199EE8\n"
    "	sll $2, $17, 4\n"
    "	bnez $17, .L00199E10\n"
    "	addiu $16, $17, 0x1\n"
    "	daddu $4, $21, $0\n"
    "	addiu $5, $gp, -0x6920\n"
    "	addiu $6, $18, 0x5E\n"
    "	jal func_00120048\n"
    "	addiu $19, $0, 0x1\n"
    "	addiu $4, $sp, 0x90\n"
    "	addiu $5, $gp, -0x6920\n"
    "	jal func_00120048\n"
    "	addiu $6, $18, 0x80\n"
    "	lw $7, 0x1C8($sp)\n"
    "	lwc1 $f0, 0x0($20)\n"
    "	lwc1 $f1, 0x0($7)\n"
    "	lw $2, 0x34($18)\n"
    "	swc1 $f0, 0x120($sp)\n"
    "	swc1 $f1, 0x140($sp)\n"
    "	b .L00199E80\n"
    "	sw $2, 0x160($sp)\n"
    ".L00199E10:\n"
    "	lui $8, %hi(D_2416A8)\n"
    "	sll $4, $17, 4\n"
    "	addiu $5, $8, %lo(D_2416A8)\n"
    "	addu $4, $21, $4\n"
    "	addiu $6, $18, 0x5E\n"
    "	daddu $7, $16, $0\n"
    "	jal func_00120048\n"
    "	daddu $19, $16, $0\n"
    "	lui $9, %hi(D_1A6950)\n"
    "	lwc1 $f0, 0x0($20)\n"
    "	addiu $9, $9, %lo(D_1A6950)\n"
    "	sll $2, $17, 2\n"
    "	lwc1 $f2, 0xE0($9)\n"
    "	addu $4, $fp, $2\n"
    "	c.lt.s $f2, $f0\n"
    "	nop\n"
    "	bc1f .L00199E5C\n"
    "	mov.s $f1, $f0\n"
    "	mov.s $f1, $f2\n"
    ".L00199E5C:\n"
    "	lui $3, %hi(D_1A6950)\n"
    "	addiu $3, $3, %lo(D_1A6950)\n"
    "	lwc1 $f0, 0xDC($3)\n"
    "	swc1 $f1, 0x0($4)\n"
    "	addu $3, $23, $2\n"
    "	addu $2, $22, $2\n"
    "	swc1 $f0, 0x0($3)\n"
    "	addiu $4, $0, -0x1\n"
    "	sw $4, 0x0($2)\n"
    ".L00199E80:\n"
    "	lw $5, 0x1D8($sp)\n"
    "	sll $16, $17, 1\n"
    "	lw $6, 0x1D4($sp)\n"
    "	daddu $7, $17, $0\n"
    "	lhu $4, 0x8($18)\n"
    "	addu $2, $5, $16\n"
    "	addu $3, $6, $16\n"
    "	sh $0, 0x0($2)\n"
    "	sh $4, 0x0($3)\n"
    "	lb $5, 0x1AD($sp)\n"
    "	lw $4, 0x190($sp)\n"
    "	lw $6, 0x18($18)\n"
    "	jal func_00199C48\n"
    "	sltu $5, $0, $5\n"
    "	lw $7, 0x1D0($sp)\n"
    "	lhu $4, 0x1C($18)\n"
    "	addu $3, $7, $16\n"
    "	sh $2, 0x0($3)\n"
    "	lw $8, 0x1CC($sp)\n"
    "	addu $2, $8, $16\n"
    "	sh $4, 0x0($2)\n"
    "	addiu $2, $0, 0x3\n"
    "	lw $9, 0x1DC($sp)\n"
    "	addu $16, $9, $16\n"
    "	b .L00199F64\n"
    "	sh $2, 0x0($16)\n"
    ".L00199EE8:\n"
    "	sll $3, $17, 3\n"
    "	addu $2, $21, $2\n"
    "	addu $5, $sp, $3\n"
    "	sb $0, 0x0($2)\n"
    "	sll $4, $17, 1\n"
    "	sb $0, 0x90($5)\n"
    "	addiu $6, $0, -0x1\n"
    "	addiu $19, $17, 0x1\n"
    "	lw $3, 0x1D8($sp)\n"
    "	addu $2, $3, $4\n"
    "	sh $0, 0x0($2)\n"
    "	lw $5, 0x1D4($sp)\n"
    "	addu $3, $5, $4\n"
    "	sh $6, 0x0($3)\n"
    "	addiu $5, $0, -0x1\n"
    "	lw $7, 0x1D0($sp)\n"
    "	addu $2, $7, $4\n"
    "	sh $6, 0x0($2)\n"
    "	sll $2, $17, 2\n"
    "	lw $8, 0x1CC($sp)\n"
    "	addu $3, $8, $4\n"
    "	sh $6, 0x0($3)\n"
    "	addu $3, $22, $2\n"
    "	lw $9, 0x1DC($sp)\n"
    "	addu $4, $9, $4\n"
    "	sh $0, 0x0($4)\n"
    "	addu $4, $fp, $2\n"
    "	sw $5, 0x0($3)\n"
    "	addu $2, $23, $2\n"
    "	swc1 $f20, 0x0($4)\n"
    "	swc1 $f20, 0x0($2)\n"
    ".L00199F64:\n"
    "	daddu $17, $19, $0\n"
    "	slti $2, $17, 0x8\n"
    "	bnel $2, $0, .L00199DB8\n"
    "	lw $2, 0xC($18)\n"
    "	lui $6, %hi(D_001A5CD0)\n"
    "	addiu $2, $6, %lo(D_001A5CD0)\n"
    "	lw $3, 0x170($2)\n"
    "	bnez $3, .L0019A00C\n"
    "	lui $2, %hi(D_2359E0)\n"
    "	lui $2, %hi(D_241688)\n"
    "	lui $3, %hi(D_240638)\n"
    "	lw $3, %lo(D_240638)($3)\n"
    "	addiu $2, $2, %lo(D_241688)\n"
    "	addiu $4, $sp, 0x1C0\n"
    "	sw $2, 0x0($sp)\n"
    "	addiu $5, $0, 0x1\n"
    "	sw $3, 0x8($sp)\n"
    "	addiu $6, $0, 0x4\n"
    "	daddu $7, $0, $0\n"
    "	daddu $8, $0, $0\n"
    "	daddu $9, $0, $0\n"
    "	daddu $10, $0, $0\n"
    "	jal func_0016EC18\n"
    "	addiu $11, $sp, 0x10\n"
    "	bnez $2, .L0019A14C\n"
    "	addiu $2, $0, 0x1\n"
    "	lw $5, 0x1C0($sp)\n"
    "	jal func_0016ED00\n"
    "	addiu $4, $sp, 0x1C4\n"
    "	beqz $2, .L00199FE8\n"
    "	lw $2, 0x1C4($sp)\n"
    ".L00199FE0:\n"
    "	b .L0019A14C\n"
    "	addiu $2, $0, 0x1\n"
    ".L00199FE8:\n"
    "	nop\n"
    "	nop\n"
    "	.word 0x1040FFFB\n" /* beqz $2, .L00199FE0 -- raw so ee-as can't pad the short loop */
    "	addiu $16, $sp, 0x25\n"
    "	lw $3, 0x1C($2)\n"
    "	lw $2, 0x1C0($sp)\n"
    "	lui $17, (0x1A0000 >> 16)\n"
    "	b .L0019A0CC\n"
    "	sw $3, -0x6980($gp)\n"
    ".L0019A00C:\n"
    "	daddu $4, $21, $0\n"
    "	addiu $2, $2, %lo(D_2359E0)\n"
    "	daddu $5, $2, $0\n"
    "	andi $3, $5, 0x7\n"
    "	beqz $3, .L0019A084\n"
    "	sw $2, -0x6980($gp)\n"
    "	addiu $2, $sp, 0x1B0\n"
    "	addiu $16, $sp, 0x25\n"
    "	lui $17, (0x1A0000 >> 16)\n"
    ".L0019A030:\n"
    "	ldl $7, 0x7($4)\n"
    "	ldr $7, 0x0($4)\n"
    "	ldl $8, 0xF($4)\n"
    "	ldr $8, 0x8($4)\n"
    "	ldl $9, 0x17($4)\n"
    "	ldr $9, 0x10($4)\n"
    "	ldl $3, 0x1F($4)\n"
    "	ldr $3, 0x18($4)\n"
    "	sdl $7, 0x7($5)\n"
    "	sdr $7, 0x0($5)\n"
    "	sdl $8, 0xF($5)\n"
    "	sdr $8, 0x8($5)\n"
    "	sdl $9, 0x17($5)\n"
    "	sdr $9, 0x10($5)\n"
    "	sdl $3, 0x1F($5)\n"
    "	sdr $3, 0x18($5)\n"
    "	addiu $4, $4, 0x20\n"
    "	bne $4, $2, .L0019A030\n"
    "	addiu $5, $5, 0x20\n"
    "	b .L0019A0C0\n"
    "	lw $3, -0x6980($gp)\n"
    ".L0019A084:\n"
    "	addiu $2, $sp, 0x1B0\n"
    "	addiu $16, $sp, 0x25\n"
    "	lui $17, %hi(func_001998C0)\n"
    ".L0019A090:\n"
    "	ld $6, 0x0($4)\n"
    "	ld $7, 0x8($4)\n"
    "	ld $8, 0x10($4)\n"
    "	ld $9, 0x18($4)\n"
    "	sd $6, 0x0($5)\n"
    "	sd $7, 0x8($5)\n"
    "	sd $8, 0x10($5)\n"
    "	sd $9, 0x18($5)\n"
    "	addiu $4, $4, 0x20\n"
    "	.word 0x1482FFF6\n" /* bne $4, $2, .L0019A090 -- raw so ee-as can't pad the short loop */
    "	addiu $5, $5, 0x20\n"
    "	lw $3, -0x6980($gp)\n"
    ".L0019A0C0:\n"
    "	addiu $2, $0, -0x1\n"
    "	lw $6, 0x0($4)\n"
    "	sw $6, 0x0($5)\n"
    ".L0019A0CC:\n"
    "	sw $2, 0x1A0($3)\n"
    "	lw $3, -0x6980($gp)\n"
    "	lui $2, %hi(D_001A5CD0)\n"
    "	addiu $5, $2, %lo(D_001A5CD0)\n"
    "	lw $2, 0x178($3)\n"
    "	lw $4, 0x13C($5)\n"
    "	blez $4, .L0019A0F8\n"
    "	sw $2, 0x130($5)\n"
    "	addiu $2, $4, -0x1\n"
    "	b .L0019A108\n"
    "	sw $2, 0x13C($5)\n"
    ".L0019A0F8:\n"
    "	lw $2, 0x138($5)\n"
    "	blez $2, .L0019A108\n"
    "	addiu $2, $2, -0x1\n"
    "	sw $2, 0x138($5)\n"
    ".L0019A108:\n"
    "	lw $5, 0x1C0($sp)\n"
    "	jal func_0016EF40\n"
    "	addiu $4, $0, -0x1\n"
    "	lui $3, %hi(D_001A5CD0)\n"
    "	daddu $4, $16, $0\n"
    "	addiu $2, $3, %lo(D_001A5CD0)\n"
    "	lbu $3, 0x8($2)\n"
    "	lw $5, 0x34($2)\n"
    "	sb $3, 0x10($sp)\n"
    "	sw $5, 0x38($sp)\n"
    "	jal func_0017DF20\n"
    "	sb $0, 0x11($sp)\n"
    "	addiu $5, $17, %lo(func_001998C0)\n"
    "	addiu $4, $sp, 0x10\n"
    "	jal func_0017EA38\n"
    "	daddu $6, $0, $0\n"
    "	daddu $2, $0, $0\n"
    ".L0019A14C:\n"
    "	ld $16, 0x1E0($sp)\n"
    "	ld $17, 0x1E8($sp)\n"
    "	ld $18, 0x1F0($sp)\n"
    "	ld $19, 0x1F8($sp)\n"
    "	ld $20, 0x200($sp)\n"
    "	ld $21, 0x208($sp)\n"
    "	ld $22, 0x210($sp)\n"
    "	ld $23, 0x218($sp)\n"
    "	ld $fp, 0x220($sp)\n"
    "	ld $31, 0x228($sp)\n"
    "	lwc1 $f20, 0x230($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x240\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00199C80\n"
);
#endif
/* localdecomp:end func_00199C80 */
