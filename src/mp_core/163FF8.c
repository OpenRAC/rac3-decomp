#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00163FF8(DmeService *, DmeRemote *, s32);
extern void func_001641A8(void);
extern void func_001641B0(DmeService *, DmeRemote *, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00163FF8 */
/* DmeHandshakeApi (structs/mp_dme_item.h) with the key maker at 0x54. */
typedef struct {
    u8 pad00[0x2C];
    void (*setKey)(s32 handle, s32 slot, u8 *key);
    u8 pad30[0x54 - 0x30];
    void (*makeKey)(u8 *key);
} KeyApi_163FF8;

extern KeyApi_163FF8 *D_001A1DE0;
extern void func_00164700(DmeService *, s32 *, s32 *);
extern s32 func_00164770(DmeService *ctx);
extern void func_00166520();
extern s32 func_00166DF0(DmeEndpointState *ctx, DmeRemote *conn);
extern s32 func_00166EE8(DmeEndpointState *, DmeRemote *);
extern s32 func_001532E0(DmeTime *timer, u32 *elapsed);
extern s32 func_001532B0(DmeTime *timer);

/* A remote asks to join. Kind 7: it gets a free peer entry and a fresh key, else it is refused.
   Otherwise it waits in one of 32 slots and is refused after 30 s, or when no slot is free. */
void func_00163FF8(DmeService *svc, DmeRemote *remote, s32 unused) {
    u8 key[0x40];
    s32 kind = 0;
    s32 index = -2;
    u32 elapsed;
    DmeSlot *slot;
    DmePeerRef *ref;
    u32 i;
    u32 free;
    s32 entry;

    func_00164700(svc, &kind, &index);
    if (kind == 7) {
        entry = func_00164770(svc);
        if (entry != -2) {
            ref = &svc->entries[entry];
            ref->type = 2;
            ref->first = remote;
            ref->second = 0;
            func_00166520(remote, entry);
            if (D_001A1DE0 != 0) {
                D_001A1DE0->makeKey(key);
                D_001A1DE0->setKey(-1, entry, key);
            }
            func_00166DF0(svc->context, remote);
        } else {
            func_00166EE8(svc->context, remote);
        }
        return;
    }
    free = 32;
    for (i = 0, slot = svc->slots; i < 32; i++, slot++) {
        if (slot->handle == remote) {
            func_001532E0(&slot->timer, &elapsed);
            if (elapsed <= 30000)
                return;
            func_00166EE8(svc->context, remote);
            slot->handle = 0;
            return;
        }
        if (slot->handle == 0 && free == 32)
            free = i;
    }
    if (free != 32) {
        svc->slots[free].handle = remote;
        func_001532B0(&svc->slots[free].timer);
    } else {
        func_00166EE8(svc->context, remote);
    }
}
/* localdecomp:end func_00163FF8 */

/* localdecomp:start func_001641A8 */
void func_001641A8(void) {
}
/* localdecomp:end func_001641A8 */

/* localdecomp:start func_001641B0 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 5 diffs: only the entry test of the loop over the peers: retail compares
 * func_00164808's result (known 0) against count with `sltu`, this C tests `beqz count` (seeding i
 * from the result, a do-while with a guard and other loop forms give 5-15). Retail's instructions,
 * with symbol names. */
#if 0 /* C version (5 diffs) */

extern void func_00164700(DmeService *, s32 *, s32 *);
extern s32 func_001532B0(DmeTime *timer);

/* The hello func_00164808 builds (DmeHelloMessage in 164808.c); `last` marks the final one
   sent to a new peer. */
typedef struct {
    u32 magic;
    u32 type;
    u32 address[2];
    u16 port[2];
    s16 peer;
    u8 local;
    u8 last;
    u8 data[0x40];
} Hello_1641B0;

extern s32 func_001646B0(DmeService *, DmeRemote *);
extern void func_00166490(DmeEndpointState *, DmeRemote *);
extern s32 func_00164808(); /* DmeHelloMessage * in 164808.c; unprototyped so the two struct names do not conflict */
extern s32 func_00165390(DmeService *svc, u32 index);
extern s32 func_00165300(DmeService *owner, DmePeerRef *entry, u8 mode, s32 arg3, s32 arg4);

/* A remote's connection is up. Marks which of the peer's two links it is; a peer that was
   added (type 2) is told about every other peer and they about it, a connected one (type 1)
   becomes type 4. */
void func_001641B0(DmeService *svc, DmeRemote *remote, s32 unused) {
    Hello_1641B0 hello;
    Hello_1641B0 other;
    s32 kind = 0;
    s32 index = -2;
    s32 peer;
    DmePeerRef *ref;
    DmePeerRef *entry;
    u32 i;

    func_00164700(svc, &kind, &index);
    peer = func_001646B0(svc, remote);
    if (peer == -2) {
        func_00166490(svc->context, remote);
        return;
    }
    ref = &svc->entries[peer];
    if (ref->first == remote) {
        ref->primaryEnabled = 1;
        func_001532B0(&svc->pendingTimer);
        svc->pending = 0;
    } else if (ref->second == remote) {
        ref->secondaryEnabled = 1;
        func_001532B0(&svc->pendingTimer);
        svc->pending = 0;
    }
    if (ref->type == 2) {
        ref->type = 3;
        if (kind == 7) {
            if (index) {
                if (func_00164808(svc, index, &hello)) {
                    return;
                }
                if (func_00165300(svc, ref, 7, (s32)&hello, sizeof(hello))) {
                    return;
                }
            }
            if (func_00164808(svc, peer, &hello)) {
                return;
            }
            for (i = 0, entry = svc->entries; i < svc->count; i++, entry++) {
                if (entry->type == 3 && i != peer && i != index) {
                    func_00164808(svc, i, &other);
                    if (func_00165300(svc, ref, 7, (s32)&other, sizeof(other))) {
                        return;
                    }
                    if (func_00165300(svc, entry, 7, (s32)&hello, sizeof(hello))) {
                        return;
                    }
                }
            }
            hello.last = 1;
            if (func_00165300(svc, ref, 7, (s32)&hello, sizeof(hello))) {
                return;
            }
        }
    } else if (ref->type == 1) {
        ref->type = 4;
    } else {
        return;
    }
    func_00165390(svc, peer);
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_001641B0\n"
    ".ent func_001641B0\n"
    "func_001641B0:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x110\n"
    "	sd $16, 0xD0($sp)\n"
    "	addiu $16, $0, -0x2\n"
    "	sd $17, 0xD8($sp)\n"
    "	daddu $17, $4, $0\n"
    "	sd $18, 0xE0($sp)\n"
    "	daddu $18, $5, $0\n"
    "	addiu $6, $sp, 0xC4\n"
    "	addiu $5, $sp, 0xC0\n"
    "	sd $20, 0xF0($sp)\n"
    "	sd $19, 0xE8($sp)\n"
    "	sd $21, 0xF8($sp)\n"
    "	sd $22, 0x100($sp)\n"
    "	sd $31, 0x108($sp)\n"
    "	sw $0, 0xC0($sp)\n"
    "	jal func_00164700\n"
    "	sw $16, 0xC4($sp)\n"
    "	daddu $4, $17, $0\n"
    "	jal func_001646B0\n"
    "	daddu $5, $18, $0\n"
    "	daddu $20, $2, $0\n"
    "	bnel $20, $16, .L00164220\n"
    "	sll $2, $20, 1\n"
    "	lw $4, 0x180($17)\n"
    "	jal func_00166490\n"
    "	daddu $5, $18, $0\n"
    "	b .L001643E0\n"
    "	ld $16, 0xD0($sp)\n"
    ".L00164220:\n"
    "	lw $4, 0x184($17)\n"
    "	addu $2, $2, $20\n"
    "	sll $2, $2, 2\n"
    "	addu $2, $2, $20\n"
    "	sll $2, $2, 2\n"
    "	addu $19, $4, $2\n"
    "	lw $3, 0x4($19)\n"
    "	bnel $3, $18, .L00164258\n"
    "	lw $2, 0x8($19)\n"
    "	addiu $2, $0, 0x1\n"
    "	addiu $4, $17, 0x198\n"
    "	b .L0016426C\n"
    "	sw $2, 0xC($19)\n"
    "	nop\n"
    ".L00164258:\n"
    "	bnel $2, $18, .L0016427C\n"
    "	lw $3, 0x0($19)\n"
    "	addiu $2, $0, 0x1\n"
    "	addiu $4, $17, 0x198\n"
    "	sw $2, 0x10($19)\n"
    ".L0016426C:\n"
    "	jal func_001532B0\n"
    "	nop\n"
    "	sw $0, 0x194($17)\n"
    "	lw $3, 0x0($19)\n"
    ".L0016427C:\n"
    "	addiu $2, $0, 0x2\n"
    "	bne $3, $2, .L001643C0\n"
    "	addiu $2, $0, 0x1\n"
    "	addiu $2, $0, 0x3\n"
    "	addiu $4, $0, 0x7\n"
    "	sw $2, 0x0($19)\n"
    "	lw $3, 0xC0($sp)\n"
    "	bne $3, $4, .L001643D4\n"
    "	daddu $4, $17, $0\n"
    "	lw $5, 0xC4($sp)\n"
    "	beql $5, $0, .L001642E4\n"
    "	daddu $5, $20, $0\n"
    "	jal func_00164808\n"
    "	daddu $6, $sp, $0\n"
    "	bnez $2, .L001643E0\n"
    "	ld $16, 0xD0($sp)\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $19, $0\n"
    "	addiu $6, $0, 0x7\n"
    "	daddu $7, $sp, $0\n"
    "	jal func_00165300\n"
    "	addiu $8, $0, 0x58\n"
    "	bnez $2, .L001643E0\n"
    "	ld $16, 0xD0($sp)\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $20, $0\n"
    ".L001642E4:\n"
    "	jal func_00164808\n"
    "	daddu $6, $sp, $0\n"
    "	bnez $2, .L001643E0\n"
    "	ld $16, 0xD0($sp)\n"
    "	lw $3, 0x188($17)\n"
    "	daddu $18, $0, $0\n"
    "	sltu $2, $2, $3\n"
    "	beqz $2, .L0016438C\n"
    "	lw $16, 0x184($17)\n"
    "	addiu $22, $0, 0x3\n"
    "	addiu $21, $sp, 0x60\n"
    ".L00164310:\n"
    "	lw $2, 0x0($16)\n"
    "	bnel $2, $22, .L00164380\n"
    "	addiu $18, $18, 0x1\n"
    "	beq $18, $20, .L0016437C\n"
    "	lw $2, 0xC4($sp)\n"
    "	beq $18, $2, .L0016437C\n"
    "	daddu $5, $18, $0\n"
    "	daddu $6, $21, $0\n"
    "	jal func_00164808\n"
    "	daddu $4, $17, $0\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $19, $0\n"
    "	addiu $6, $0, 0x7\n"
    "	daddu $7, $21, $0\n"
    "	jal func_00165300\n"
    "	addiu $8, $0, 0x58\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $16, $0\n"
    "	addiu $6, $0, 0x7\n"
    "	daddu $7, $sp, $0\n"
    "	bnez $2, .L001643DC\n"
    "	addiu $8, $0, 0x58\n"
    "	jal func_00165300\n"
    "	nop\n"
    "	bnel $2, $0, .L001643E0\n"
    "	ld $16, 0xD0($sp)\n"
    "	lw $3, 0x188($17)\n"
    ".L0016437C:\n"
    "	addiu $18, $18, 0x1\n"
    ".L00164380:\n"
    "	sltu $2, $18, $3\n"
    "	bnez $2, .L00164310\n"
    "	addiu $16, $16, 0x34\n"
    ".L0016438C:\n"
    "	addiu $2, $0, 0x1\n"
    "	daddu $5, $19, $0\n"
    "	daddu $4, $17, $0\n"
    "	addiu $6, $0, 0x7\n"
    "	daddu $7, $sp, $0\n"
    "	addiu $8, $0, 0x58\n"
    "	jal func_00165300\n"
    "	sb $2, 0x17($sp)\n"
    "	beqz $2, .L001643D0\n"
    "	ld $16, 0xD0($sp)\n"
    "	b .L001643E4\n"
    "	ld $17, 0xD8($sp)\n"
    "	nop\n"
    ".L001643C0:\n"
    "	bne $3, $2, .L001643E0\n"
    "	ld $16, 0xD0($sp)\n"
    "	addiu $2, $0, 0x4\n"
    "	sw $2, 0x0($19)\n"
    ".L001643D0:\n"
    "	daddu $4, $17, $0\n"
    ".L001643D4:\n"
    "	jal func_00165390\n"
    "	daddu $5, $20, $0\n"
    ".L001643DC:\n"
    "	ld $16, 0xD0($sp)\n"
    ".L001643E0:\n"
    "	ld $17, 0xD8($sp)\n"
    ".L001643E4:\n"
    "	ld $18, 0xE0($sp)\n"
    "	ld $19, 0xE8($sp)\n"
    "	ld $20, 0xF0($sp)\n"
    "	ld $21, 0xF8($sp)\n"
    "	ld $22, 0x100($sp)\n"
    "	ld $31, 0x108($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x110\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_001641B0\n"
);
#endif
/* localdecomp:end func_001641B0 */
