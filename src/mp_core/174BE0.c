#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00175AC0(s32, s32);
extern s32 func_0017C288(PeerState *, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00174BE0 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 4 diffs: the order of four stores into config (retail stores +0x08 first, then
 * +0x00, +0x04, +0x10); all 24 orders of those four assignments were tried. Retail's instructions,
 * with symbol names. */
#if 0 /* C version (4 diffs) */
typedef struct {
    s32 field00;
    s32 field04;
    u32 count;
    s32 field0C;
    s32 mode;
    s32 field14;
    s32 field18;
    s32 field1C;
    s32 field20;
    s32 field24;
    s32 field28;
    s32 field2C;
    s32 field30;
    s32 field34;
    s32 field38;
    s32 field3C;
    s32 field40;
    void *onQuery;
    void *queryContext;
    void *onData;
    void *dataContext;
} StreamParams;

typedef struct {
    s32 id;
    s32 capacity;
    s32 active;
    s32 status;
    StreamParams params;
    void *handle;
    s32 ready;
    s32 enabled;
    s32 keys[64];
} StreamGroup;

typedef struct {
    s32 port;
    s32 field04;
    s32 field08;
    s32 field0C;
    s32 field10;
    s32 field14;
    s32 field18;
    s32 field1C;
    s32 field20;
    u8 pad24[4];
    s32 field28;
    s32 field2C;
    void *onOpen;
    void *onClose;
    void *onQuery;
    void *onData;
} StreamConfig;

typedef struct {
    s32 type;
    u8 address[16];
    s32 port;
} StreamServer;

/* 0017C130.c defines it void, but it leaves func_00175FB8's result in $v0 and this caller uses it. */

extern DmeRuntime *D_001A1B38;

extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00120048(char *dst, const char *format, ...);
extern s32 func_0014FF00(void **out);

s32 func_00174BE0(s32 id, s32 count, StreamParams *params) {
    extern char D_001BC228[];
    extern StreamGroup *func_00174F58(s32 id, s32 count);
    extern s32 func_0017C130(void **out, void *params);
    extern s32 func_00175AC0(s32, s32);
    extern s32 func_00175438(s32 mode, s32 *value);
    extern s32 func_0017C198(void *handle, s32 mode, s32 *key, char *name);
    extern s32 func_0017C288(void *handle, s32 key);
    extern s32 func_0017C180(void *handle, u8 *address, s32 port, void *callback);
    extern s32 func_00175670(s32 id, s32 *out, s32 x, s32 y);
    extern s32 func_00175708(s32 id, s32 key, s32 x, s32 y, s32 z);
    extern s32 func_001757C0(void *id, void *first, void *second, void *third);
    extern s32 func_00175868(void *id, void *data, s32 size);
    extern s32 func_00175A18(void *handle);
    char name[64];
    StreamConfig config;
    s32 mode;
    StreamServer *server = 0;
    s32 key = 0;
    StreamGroup *group;
    s32 result;
    u32 i;

    if (params->count > 64) {
        return 23;
    }
    group = func_00174F58(id, count);
    if (group == 0) {
        return 41;
    }
    func_0011D380(&group->params, params, sizeof(StreamParams));
    func_0011D534(&config, 0, sizeof(config));
    config.field28 = group->params.field0C;
    config.port = D_001A1B38->port;
    config.field04 = params->field14;
    config.field10 = params->field20;
    config.field08 = params->field18;
    config.field14 = params->field24;
    config.field0C = params->field1C;
    config.field18 = params->field28;
    config.field1C = params->field3C;
    config.field20 = params->field40;
    config.field2C = D_001A1B38->field60;
    if (params->field34 != 0 || params->field2C != 0) {
        config.onOpen = func_00175670;
        config.onClose = func_00175708;
    }
    if (params->onQuery != 0) {
        config.onQuery = func_001757C0;
    }
    if (params->onData != 0) {
        config.onData = func_00175868;
    }
    result = func_00175AC0(func_0017C130(&group->handle, &config), 42);
    if (result != 0) {
        return result;
    }
    result = func_00175438(group->params.mode, &mode);
    if (result != 0) {
        return result;
    }
    i = 0;
    if (group->params.count != 0) {
        do {
            func_00120048(name, D_001BC228, i);
            result = func_00175AC0(func_0017C198(group->handle, mode, &key, name), 42);
            if (result != 0) {
                return result;
            }
            group->keys[i] = key;
            i++;
        } while (i < group->params.count);
    }
    if (i != 0) {
        result = func_00175AC0(func_0017C288(group->handle, key), 42);
        if (result != 0) {
            return result;
        }
    }
    group->active = 1;
    result = func_0014FF00((void **)&server);
    if (result != 0) {
        return result;
    }
    if (server == 0) {
        return 10;
    }
    if (server->type == 3) {
        group->ready = 0;
        result = func_00175AC0(func_0017C180(group->handle, server->address, server->port, func_00175A18), 42);
        if (result != 0) {
            return result;
        }
    } else {
        group->enabled = 1;
    }
    group->status = 1;
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00174BE0\n"
    ".ent func_00174BE0\n"
    "func_00174BE0:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0xC0\n"
    "	addiu $2, $0, 0x17\n"
    "	sd $16, 0x90($sp)\n"
    "	daddu $16, $6, $0\n"
    "	sd $17, 0x98($sp)\n"
    "	sd $18, 0xA0($sp)\n"
    "	sd $19, 0xA8($sp)\n"
    "	sd $31, 0xB0($sp)\n"
    "	sw $0, 0x88($sp)\n"
    "	lw $3, 0x8($16)\n"
    "	sltiu $3, $3, 0x41\n"
    "	beqz $3, .L00174E34\n"
    "	sw $0, 0x84($sp)\n"
    "	jal func_00174F58\n"
    "	nop\n"
    "	daddu $18, $2, $0\n"
    "	beqz $18, .L00174E34\n"
    "	addiu $2, $0, 0x29\n"
    "	addiu $4, $18, 0x10\n"
    "	daddu $5, $16, $0\n"
    "	jal func_0011D380\n"
    "	addiu $6, $0, 0x54\n"
    "	daddu $5, $0, $0\n"
    "	addiu $17, $sp, 0x40\n"
    "	addiu $6, $0, 0x40\n"
    "	jal func_0011D534\n"
    "	daddu $4, $17, $0\n"
    "	lw $3, 0x1C($18)\n"
    "	lui $2, %hi(D_1A1B38)\n"
    "	lw $10, 0x14($16)\n"
    "	lw $11, %lo(D_1A1B38)($2)\n"
    "	sw $3, 0x68($sp)\n"
    "	lw $2, 0x5C($11)\n"
    "	lw $3, 0x18($16)\n"
    "	lw $9, 0x20($16)\n"
    "	lw $4, 0x24($16)\n"
    "	lw $5, 0x1C($16)\n"
    "	lw $6, 0x28($16)\n"
    "	lw $7, 0x3C($16)\n"
    "	lw $8, 0x40($16)\n"
    "	sw $3, 0x48($sp)\n"
    "	sw $2, 0x40($sp)\n"
    "	sw $10, 0x44($sp)\n"
    "	sw $9, 0x50($sp)\n"
    "	sw $4, 0x54($sp)\n"
    "	sw $5, 0x4C($sp)\n"
    "	sw $6, 0x58($sp)\n"
    "	sw $7, 0x5C($sp)\n"
    "	sw $8, 0x60($sp)\n"
    "	lw $3, 0x34($16)\n"
    "	lw $2, 0x60($11)\n"
    "	bnez $3, .L00174CC0\n"
    "	sw $2, 0x6C($sp)\n"
    "	lw $2, 0x2C($16)\n"
    "	beql $2, $0, .L00174CDC\n"
    "	lw $2, 0x44($16)\n"
    ".L00174CC0:\n"
    "	lui $2, %hi(func_00175670)\n"
    "	lui $3, %hi(func_00175708)\n"
    "	addiu $2, $2, %lo(func_00175670)\n"
    "	addiu $3, $3, %lo(func_00175708)\n"
    "	sw $2, 0x70($sp)\n"
    "	sw $3, 0x74($sp)\n"
    "	lw $2, 0x44($16)\n"
    ".L00174CDC:\n"
    "	beqz $2, .L00174CEC\n"
    "	lui $2, %hi(func_001757C0)\n"
    "	addiu $2, $2, %lo(func_001757C0)\n"
    "	sw $2, 0x78($sp)\n"
    ".L00174CEC:\n"
    "	lw $2, 0x4C($16)\n"
    "	beqz $2, .L00174D00\n"
    "	lui $2, %hi(func_00175868)\n"
    "	addiu $2, $2, %lo(func_00175868)\n"
    "	sw $2, 0x7C($sp)\n"
    ".L00174D00:\n"
    "	daddu $5, $17, $0\n"
    "	jal func_0017C130\n"
    "	addiu $4, $18, 0x64\n"
    "	addiu $5, $0, 0x2A\n"
    "	jal func_00175AC0\n"
    "	daddu $4, $2, $0\n"
    "	bnez $2, .L00174E38\n"
    "	ld $16, 0x90($sp)\n"
    "	lw $4, 0x20($18)\n"
    "	jal func_00175438\n"
    "	addiu $5, $sp, 0x80\n"
    "	bnez $2, .L00174E38\n"
    "	ld $16, 0x90($sp)\n"
    "	lw $2, 0x18($18)\n"
    "	beqz $2, .L00174D9C\n"
    "	daddu $17, $0, $0\n"
    "	lui $19, %hi(D_001BC228)\n"
    "	addiu $16, $18, 0x70\n"
    ".L00174D48:\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $6, $17, $0\n"
    "	addiu $5, $19, %lo(D_001BC228)\n"
    "	jal func_00120048\n"
    "	addiu $17, $17, 0x1\n"
    "	lw $4, 0x64($18)\n"
    "	lw $5, 0x80($sp)\n"
    "	addiu $6, $sp, 0x84\n"
    "	jal func_0017C198\n"
    "	daddu $7, $sp, $0\n"
    "	addiu $5, $0, 0x2A\n"
    "	jal func_00175AC0\n"
    "	daddu $4, $2, $0\n"
    "	bnel $2, $0, .L00174E38\n"
    "	ld $16, 0x90($sp)\n"
    "	lw $2, 0x84($sp)\n"
    "	sw $2, 0x0($16)\n"
    "	lw $2, 0x18($18)\n"
    "	sltu $2, $17, $2\n"
    "	bnez $2, .L00174D48\n"
    "	addiu $16, $16, 0x4\n"
    ".L00174D9C:\n"
    "	beqz $17, .L00174DC0\n"
    "	lw $5, 0x84($sp)\n"
    "	jal func_0017C288\n"
    "	lw $4, 0x64($18)\n"
    "	addiu $5, $0, 0x2A\n"
    "	jal func_00175AC0\n"
    "	daddu $4, $2, $0\n"
    "	bnez $2, .L00174E38\n"
    "	ld $16, 0x90($sp)\n"
    ".L00174DC0:\n"
    "	addiu $16, $0, 0x1\n"
    "	addiu $4, $sp, 0x88\n"
    "	jal func_0014FF00\n"
    "	sw $16, 0x8($18)\n"
    "	bnel $2, $0, .L00174E38\n"
    "	ld $16, 0x90($sp)\n"
    "	lw $3, 0x88($sp)\n"
    "	beqz $3, .L00174E34\n"
    "	addiu $2, $0, 0xA\n"
    "	lw $3, 0x0($3)\n"
    "	addiu $2, $0, 0x3\n"
    "	bnel $3, $2, .L00174E28\n"
    "	sw $16, 0x6C($18)\n"
    "	sw $0, 0x68($18)\n"
    "	lui $7, %hi(func_00175A18)\n"
    "	lw $4, 0x64($18)\n"
    "	addiu $7, $7, %lo(func_00175A18)\n"
    "	lw $5, 0x88($sp)\n"
    "	lw $6, 0x14($5)\n"
    "	jal func_0017C180\n"
    "	addiu $5, $5, 0x4\n"
    "	addiu $5, $0, 0x2A\n"
    "	jal func_00175AC0\n"
    "	daddu $4, $2, $0\n"
    "	bnez $2, .L00174E38\n"
    "	ld $16, 0x90($sp)\n"
    ".L00174E28:\n"
    "	addiu $3, $0, 0x1\n"
    "	daddu $2, $0, $0\n"
    "	sw $3, 0xC($18)\n"
    ".L00174E34:\n"
    "	ld $16, 0x90($sp)\n"
    ".L00174E38:\n"
    "	ld $17, 0x98($sp)\n"
    "	ld $18, 0xA0($sp)\n"
    "	ld $19, 0xA8($sp)\n"
    "	ld $31, 0xB0($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0xC0\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00174BE0\n"
);
#endif
/* localdecomp:end func_00174BE0 */
