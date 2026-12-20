#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001629D0(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001629D0 */
/* The peer interface (PeerApi in mp_dme_transport.h), every slot as it is filled here. */
typedef struct {
    s32 (*initialize)();
    void (*shutdown)();
    s32 (*resolve)();
    s32 (*getRoute)();
    s32 (*getEndpoint)();
    s32 (*getAddress)();
    s32 (*getClient)();
    s32 (*slot1C)();
    s32 (*slot20)();
    s32 (*configure)();
    s32 (*slot28)();
    s32 (*slot2C)();
    s32 (*connect)();
    void (*disconnect)();
    s32 (*poll)();
    s32 (*update)();
    s32 (*send)();
    s32 (*setValue)();
    s32 (*sendAddress)();
    s32 (*slot4C)();
    s32 (*setCapacity)();
} PeerTable_1629D0;
extern PeerTable_1629D0 D_001D7D00;
extern PeerTable_1629D0 *D_001A1B74;
extern s32 func_00162B28();
extern void func_00162D70();
extern s32 func_00162DF0();
extern s32 func_00162E40();
extern s32 func_00162EB0();
extern s32 func_00162F70();
extern s32 func_00162FD0();
extern s32 func_00163050();
extern s32 func_00163290();
extern s32 func_001634B0();
extern s32 func_001634E0();
extern s32 func_00163560();
extern s32 func_00163788();
extern void func_001639C8();
extern s32 func_00163A88();
extern s32 func_00163AB8();
extern s32 func_00163B20(DmeService *svc, s32 target, u8 flags, const void *data, u32 size);
extern s32 func_00163CC8();
extern s32 func_00163D98();
extern s32 func_00163DC8();
extern s32 func_00163DF0();

/* Fills the peer interface table and publishes it in D_001A1B74. */
void func_001629D0(void) {
    D_001D7D00.initialize = func_00162B28;
    D_001D7D00.shutdown = func_00162D70;
    D_001D7D00.resolve = func_00162DF0;
    D_001D7D00.getRoute = func_00162E40;
    D_001D7D00.getEndpoint = func_00162EB0;
    D_001D7D00.getAddress = func_00162F70;
    D_001D7D00.getClient = func_00162FD0;
    D_001D7D00.slot1C = func_00163050;
    D_001D7D00.slot20 = func_00163290;
    D_001D7D00.configure = func_001634B0;
    D_001D7D00.slot28 = func_001634E0;
    D_001D7D00.slot2C = func_00163560;
    D_001D7D00.connect = func_00163788;
    D_001D7D00.disconnect = func_001639C8;
    D_001D7D00.poll = func_00163A88;
    D_001D7D00.update = func_00163AB8;
    D_001D7D00.send = func_00163B20;
    D_001D7D00.setValue = func_00163CC8;
    D_001D7D00.sendAddress = func_00163D98;
    D_001D7D00.slot4C = func_00163DC8;
    D_001D7D00.setCapacity = func_00163DF0;
    D_001A1B74 = &D_001D7D00;
}
/* localdecomp:end func_001629D0 */
/* localdecomp:start func_00162B28 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 3 diffs: with the callbacks read into locals pinned to retail's registers, the
 * load of params->onUpdate (0x38) is scheduled before those of 0x30 and 0x34 where retail loads
 * them in order (reorderings and a barrier give 3-21; without the pins 12, with the plain draft
 * 23). Retail's instructions, with symbol names. */
#if 0 /* C version (3 diffs) */
/* The service func_00162B28 allocates (DmeService in mp_dme_item.h, with the fields this
   function fills). */
typedef struct {
    DmeSlot slots[32];
    void *context;
    DmePeerRef *entries;
    u32 count;
    u32 packetSize;
    void *second;
    u8 pad194[0x14];
    s32 field1c;
    u8 pad1ac[4];
    void (*onClose)(s32);
    void (*onStatus)(s32);
    void (*onClient)(s32, s32);
    void (*onMessage)(s32, void *, s32);
    void (*onAddress)(u32, s32, void *, s32);
    void (*callback)(void *, s32, s32);
    void (*onUpdate)(s32, s32);
} Service_162B28;

/* The settings func_00165B08 reads. */
typedef struct {
    s32 port;
    s32 zero;
    s32 capacity;
    s32 packetSize;
    s32 first;
    s32 second;
    s32 timeout;
    s32 field18;
    s32 field1c;
    void (*handler)();
    Service_162B28 *service;
} Config_162B28;

typedef struct {
    u8 pad00[0x14];
    s32 (*setKeys)(s32, s32, s32);
} KeyApi_162B28;

extern KeyApi_162B28 *D_001A1DE0;
extern s32 func_00152150(void *, unsigned long);
extern s32 func_001520D8(void *, unsigned long);
extern void *func_0011D534(void *, s32, u32);
extern void func_00151D30(s32, const void *);
extern void func_00163E18();
extern s32 func_00165B08();

/* Allocates and sets up the peer service from params and returns it in *handle. */
s32 func_00162B28(PeerParams *params, void **handle) {
    Config_162B28 config;
    Service_162B28 *service = 0;
    u32 i;

    if ((u32)params->channels > 0x100) {
        return 2;
    }
    func_00152150(&service, sizeof(Service_162B28));
    if (!service) {
        return 3;
    }
    for (i = 0; i < 32; i++) {
        service->slots[i].handle = 0;
    }
    {
        register Service_162B28 *s __asm__("$7"); /* FAKEMATCH: register pin */
        register void (*onClose)(s32) __asm__("$13"); /* FAKEMATCH: register pin */
        register void (*onStatus)(s32) __asm__("$12"); /* FAKEMATCH: register pin */
        register void (*onClient)(s32, s32) __asm__("$10"); /* FAKEMATCH: register pin */
        register void (*onMessage)(s32, void *, s32) __asm__("$11"); /* FAKEMATCH: register pin */
        register void (*onAddress)(u32, s32, void *, s32) __asm__("$8"); /* FAKEMATCH: register pin */
        register void (*onUpdate)(s32, s32) __asm__("$9"); /* FAKEMATCH: register pin */

        s = service;
        onClose = params->onClose;
        s->count = params->channels;
        onStatus = params->onStatus;
        service->packetSize = params->packetSize;
        onClient = params->onClient;
        onMessage = params->onMessage;
        service->field1c = params->field1c;
        onAddress = params->onAddress;
        onUpdate = params->onUpdate;
        *handle = s;
        service->onClose = onClose;
        service->onStatus = onStatus;
        service->onClient = onClient;
        service->onMessage = onMessage;
        service->onAddress = onAddress;
        service->onUpdate = onUpdate;
    }
    func_0011D534(&config, 0, sizeof(config));
    config.port = params->port;
    config.zero = 0;
    config.capacity = 0x100;
    config.packetSize = params->packetSize;
    config.first = params->first;
    config.second = params->second;
    config.timeout = params->timeout;
    config.field18 = params->field18;
    config.field1c = params->field1c;
    config.handler = func_00163E18;
    config.service = service;
    func_00152150(&service->entries, 0x100 * sizeof(DmePeerRef));
    if (!service->entries) {
        return 3;
    }
    for (i = 0; i < 0x100; i++) {
        service->entries[i].first = 0;
        service->entries[i].second = 0;
    }
    func_001520D8(&service->second, service->packetSize);
    if (!service->second) {
        return 3;
    }
    func_00165B08(&service->context, &config);
    if (!service->context) {
        return 4;
    }
    if (D_001A1DE0) {
        func_00151D30(-1, params->key);
        D_001A1DE0->setKeys(-1, 0, 0);
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00162B28\n"
    ".ent func_00162B28\n"
    "func_00162B28:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x60\n"
    "	addiu $2, $0, 0x2\n"
    "	sd $16, 0x40($sp)\n"
    "	daddu $16, $4, $0\n"
    "	sd $17, 0x48($sp)\n"
    "	sd $31, 0x50($sp)\n"
    "	sw $0, 0x30($sp)\n"
    "	lw $3, 0x4($16)\n"
    "	sltiu $3, $3, 0x101\n"
    "	beqz $3, .L00162D5C\n"
    "	daddu $17, $5, $0\n"
    "	addiu $4, $sp, 0x30\n"
    "	jal func_00152150\n"
    "	addiu $5, $0, 0x1CC\n"
    "	lw $4, 0x30($sp)\n"
    "	beqz $4, .L00162D5C\n"
    "	addiu $2, $0, 0x3\n"
    "	b .L00162B80\n"
    "	daddu $6, $0, $0\n"
    "	nop\n"
    ".L00162B78:\n"
    "	lw $4, 0x30($sp)\n"
    "	nop\n"
    ".L00162B80:\n"
    "	sll $2, $6, 1\n"
    "	addu $2, $2, $6\n"
    "	addiu $6, $6, 0x1\n"
    "	sll $2, $2, 2\n"
    "	sltiu $3, $6, 0x20\n"
    "	addu $2, $4, $2\n"
    "	.word 0x1460FFF7\n" /* bnez $3, .L00162B78 -- raw so ee-as can't pad the short loop */
    "	sw $0, 0x0($2)\n"
    "	lw $7, 0x30($sp)\n"
    "	daddu $4, $sp, $0\n"
    "	lw $2, 0x4($16)\n"
    "	daddu $5, $0, $0\n"
    "	lw $13, 0x24($16)\n"
    "	addiu $6, $0, 0x2C\n"
    "	sw $2, 0x188($7)\n"
    "	lw $12, 0x28($16)\n"
    "	lw $3, 0x30($sp)\n"
    "	lw $2, 0x8($16)\n"
    "	lw $10, 0x2C($16)\n"
    "	sw $2, 0x18C($3)\n"
    "	lw $11, 0x30($16)\n"
    "	lw $3, 0x30($sp)\n"
    "	lw $2, 0x1C($16)\n"
    "	lw $8, 0x34($16)\n"
    "	sw $2, 0x1A8($3)\n"
    "	lw $9, 0x38($16)\n"
    "	lw $3, 0x30($sp)\n"
    "	sw $7, 0x0($17)\n"
    "	sw $13, 0x1B0($3)\n"
    "	lw $2, 0x30($sp)\n"
    "	sw $12, 0x1B4($2)\n"
    "	lw $3, 0x30($sp)\n"
    "	sw $10, 0x1B8($3)\n"
    "	lw $2, 0x30($sp)\n"
    "	sw $11, 0x1BC($2)\n"
    "	lw $3, 0x30($sp)\n"
    "	sw $8, 0x1C0($3)\n"
    "	lw $2, 0x30($sp)\n"
    "	jal func_0011D534\n"
    "	sw $9, 0x1C8($2)\n"
    "	lw $12, 0x0($16)\n"
    "	lw $13, 0x30($sp)\n"
    "	lui $2, %hi(func_00163E18)\n"
    "	lw $11, 0x8($16)\n"
    "	addiu $3, $0, 0x100\n"
    "	lw $10, 0xC($16)\n"
    "	addiu $2, $2, %lo(func_00163E18)\n"
    "	lw $9, 0x10($16)\n"
    "	addiu $4, $13, 0x184\n"
    "	lw $8, 0x14($16)\n"
    "	addiu $5, $0, 0x3400\n"
    "	lw $6, 0x18($16)\n"
    "	lw $7, 0x1C($16)\n"
    "	sw $2, 0x24($sp)\n"
    "	sw $3, 0x8($sp)\n"
    "	sw $12, 0x0($sp)\n"
    "	sw $11, 0xC($sp)\n"
    "	sw $10, 0x10($sp)\n"
    "	sw $9, 0x14($sp)\n"
    "	sw $8, 0x18($sp)\n"
    "	sw $6, 0x1C($sp)\n"
    "	sw $7, 0x20($sp)\n"
    "	sw $0, 0x4($sp)\n"
    "	jal func_00152150\n"
    "	sw $13, 0x28($sp)\n"
    "	lw $4, 0x30($sp)\n"
    "	lw $3, 0x184($4)\n"
    "	beqz $3, .L00162D5C\n"
    "	addiu $2, $0, 0x3\n"
    "	b .L00162CA8\n"
    "	daddu $6, $0, $0\n"
    "	nop\n"
    ".L00162CA0:\n"
    "	lw $4, 0x30($sp)\n"
    "	nop\n"
    ".L00162CA8:\n"
    "	sll $2, $6, 1\n"
    "	lw $4, 0x184($4)\n"
    "	addu $2, $2, $6\n"
    "	sll $2, $2, 2\n"
    "	addu $2, $2, $6\n"
    "	addiu $6, $6, 0x1\n"
    "	sll $2, $2, 2\n"
    "	sltiu $5, $6, 0x100\n"
    "	addu $4, $2, $4\n"
    "	sw $0, 0x4($4)\n"
    "	lw $3, 0x30($sp)\n"
    "	lw $4, 0x184($3)\n"
    "	addu $2, $2, $4\n"
    "	.word 0x14A0FFF0\n" /* bnez $5, .L00162CA0 -- raw so ee-as can't pad the short loop */
    "	sw $0, 0x8($2)\n"
    "	lw $4, 0x30($sp)\n"
    "	lwu $5, 0x18C($4)\n"
    "	jal func_001520D8\n"
    "	addiu $4, $4, 0x190\n"
    "	lw $4, 0x30($sp)\n"
    "	lw $3, 0x190($4)\n"
    "	beqz $3, .L00162D5C\n"
    "	addiu $2, $0, 0x3\n"
    "	addiu $4, $4, 0x180\n"
    "	jal func_00165B08\n"
    "	daddu $5, $sp, $0\n"
    "	lw $3, 0x30($sp)\n"
    "	lw $4, 0x180($3)\n"
    "	beqz $4, .L00162D5C\n"
    "	addiu $2, $0, 0x4\n"
    "	lui $2, %hi(D_1A1DE0)\n"
    "	addiu $17, $2, %lo(D_1A1DE0)\n"
    "	lw $3, 0x0($17)\n"
    "	beql $3, $0, .L00162D5C\n"
    "	daddu $2, $0, $0\n"
    "	lw $5, 0x20($16)\n"
    "	jal func_00151D30\n"
    "	addiu $4, $0, -0x1\n"
    "	lw $3, 0x0($17)\n"
    "	addiu $4, $0, -0x1\n"
    "	daddu $5, $0, $0\n"
    "	lw $2, 0x14($3)\n"
    "	jalr $2\n"
    "	daddu $6, $0, $0\n"
    "	daddu $2, $0, $0\n"
    ".L00162D5C:\n"
    "	ld $16, 0x40($sp)\n"
    "	ld $17, 0x48($sp)\n"
    "	ld $31, 0x50($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x60\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00162B28\n"
);
#endif
/* localdecomp:end func_00162B28 */
