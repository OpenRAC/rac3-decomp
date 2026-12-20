#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016BE08(TransportConnection *, TransportPeer *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0016BE08 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 2 diffs: gcc loads conn->state before the ping byte's store, where retail
 * stores first (volatile on either access, a barrier, other statement orders give 2 to 40). The
 * file's flags row is @ee296 @newas -O2 -G0 (retail is ee-gcc 2.96 code). Retail's instructions,
 * with symbol names. */
#if 0 /* C version (2 diffs) */
/* TransportPeer (structs/mp_dme_item.h) as the update pass reads it: the keep-alive period
   and its timer, the flush period, the pending acknowledgement and its port. */
typedef struct {
    s32 kind;
    u8 pad04[0x18];
    DmeTime flushTimer;
    u8 pad24[8];
    u32 keepAlive;
    DmeTime keepAliveTimer;
    u32 keepAlives;
    u32 flushPeriod;
    s32 ackPending;
    u32 ackPort;
    u8 pad48[0x20];
    DmeRing outgoing;
} PeerState_0016BE08;

/* TransportConnection with the hello timer at 0x68. */
typedef struct {
    u8 pad00[8];
    s32 state;
    u8 pad0c[0x5C];
    DmeTime helloTimer;
} Connection_0016BE08;

extern s32 func_001532E0(DmeTime *, u32 *);
extern s32 func_001532B0(DmeTime *);
extern s32 func_0016CA28(void *, s32, s32, const void *, u32, s32);
extern s32 func_0016C908();
extern s32 func_00152418(u8 *dst, u16 value);
extern s32 func_0016E618();
extern s32 func_0016E288(TransportPeer *);
extern s32 func_00151B00(DmeRing *, u32 *);
extern s32 func_00151A30(DmeRing *, s32, u8 *);

s32 func_0016BE08(TransportConnection *connection, TransportPeer *transportPeer) {
    Connection_0016BE08 *conn = (Connection_0016BE08 *)connection;
    PeerState_0016BE08 *peer = (PeerState_0016BE08 *)transportPeer;
    u8 ping[16];
    u8 port[16];
    u32 elapsed;
    u32 used;
    s32 flush = 0;
    s32 recheck = 0;
    s32 type;
    u8 *data;
    u32 size;
    s32 result;

    {
        s32 byte = 0xA5; /* an s32 gives retail's positive constant */
        ping[0] = byte;
    }
    used = 0;
    elapsed = 0;
    if (conn->state == 8) {
        if (peer->keepAlive) {
            func_001532E0(&peer->keepAliveTimer, &elapsed);
            if (peer->keepAlive < elapsed) {
                result = func_0016CA28(peer, 5, 0xFFFF, ping, 1, 0);
                if (result != 0) {
                    return result;
                }
                func_001532B0(&peer->keepAliveTimer);
                peer->keepAlives++;
            }
        }
    } else if (conn->state == 6 && peer->kind == 1) {
        func_001532E0(&conn->helloTimer, &elapsed);
        if (elapsed > 200) {
            result = func_0016C908(conn, peer);
            if (result != 0) {
                return result;
            }
        }
    }
    if (peer->ackPending && peer->ackPort != 0xFFFF) {
        if (peer->ackPort == 0xFFFE) {
            type = 15;
            data = 0;
            size = 0;
        } else {
            type = 16;
            func_00152418(port, peer->ackPort);
            data = port;
            size = 2;
        }
        result = func_0016CA28(peer, type, 0xFFFF, data, size, 0);
        if (result != 0) {
            return result;
        }
    }
    func_001532E0(&peer->flushTimer, &elapsed);
    if (peer->flushPeriod < elapsed || peer->flushPeriod == 0 || peer->ackPending
        || conn->state != 8) {
        flush = 1;
        if (func_0016E618(peer) == 8) {
            recheck = 1;
        } else {
            peer->ackPending = 0;
        }
    }
    func_00151B00(&peer->outgoing, &used);
    if (!used) {
        return 0;
    }
    if (flush) {
        result = func_0016E288((TransportPeer *)peer);
        if (result != 0) {
            return result;
        }
        if (func_00151A30(&peer->outgoing, 0, 0) != 0) {
            return 21;
        }
    }
    if (recheck) {
        if (func_0016E618(peer) != 8) {
            peer->ackPending = 0;
        }
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_0016BE08\n"
    ".ent func_0016BE08\n"
    "func_0016BE08:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x70\n"
    "	addiu $2, $0, 0xA5\n"
    "	sd $17, 0x38($sp)\n"
    "	daddu $17, $5, $0\n"
    "	sd $19, 0x48($sp)\n"
    "	daddu $19, $4, $0\n"
    "	sd $20, 0x50($sp)\n"
    "	daddu $20, $0, $0\n"
    "	sd $21, 0x58($sp)\n"
    "	daddu $21, $0, $0\n"
    "	sd $16, 0x30($sp)\n"
    "	addiu $3, $0, 0x8\n"
    "	sd $18, 0x40($sp)\n"
    "	sd $31, 0x60($sp)\n"
    "	sb $2, 0x0($sp)\n"
    "	lw $4, 0x8($19)\n"
    "	sw $0, 0x24($sp)\n"
    "	bne $4, $3, .L0016BEC0\n"
    "	sw $0, 0x20($sp)\n"
    "	lw $2, 0x2C($17)\n"
    "	beqz $2, .L0016BF0C\n"
    "	addiu $16, $17, 0x30\n"
    "	addiu $5, $sp, 0x20\n"
    "	jal func_001532E0\n"
    "	daddu $4, $16, $0\n"
    "	lw $3, 0x2C($17)\n"
    "	lw $2, 0x20($sp)\n"
    "	sltu $3, $3, $2\n"
    "	beql $3, $0, .L0016BF10\n"
    "	lw $2, 0x40($17)\n"
    "	daddu $4, $17, $0\n"
    "	addiu $5, $0, 0x5\n"
    "	ori $6, $0, 0xFFFF\n"
    "	daddu $7, $sp, $0\n"
    "	addiu $8, $0, 0x1\n"
    "	jal func_0016CA28\n"
    "	daddu $9, $0, $0\n"
    "	bnel $2, $0, .L0016C044\n"
    "	ld $16, 0x30($sp)\n"
    "	jal func_001532B0\n"
    "	daddu $4, $16, $0\n"
    "	lw $3, 0x38($17)\n"
    "	addiu $3, $3, 0x1\n"
    "	b .L0016BF0C\n"
    "	sw $3, 0x38($17)\n"
    "	nop\n"
    ".L0016BEC0:\n"
    "	addiu $2, $0, 0x6\n"
    "	bnel $4, $2, .L0016BF10\n"
    "	lw $2, 0x40($17)\n"
    "	lw $3, 0x0($17)\n"
    "	addiu $2, $0, 0x1\n"
    "	bnel $3, $2, .L0016BF10\n"
    "	lw $2, 0x40($17)\n"
    "	addiu $4, $19, 0x68\n"
    "	jal func_001532E0\n"
    "	addiu $5, $sp, 0x20\n"
    "	lw $3, 0x20($sp)\n"
    "	sltiu $3, $3, 0xC9\n"
    "	bnel $3, $0, .L0016BF10\n"
    "	lw $2, 0x40($17)\n"
    "	daddu $4, $19, $0\n"
    "	jal func_0016C908\n"
    "	daddu $5, $17, $0\n"
    "	bnez $2, .L0016C044\n"
    "	ld $16, 0x30($sp)\n"
    ".L0016BF0C:\n"
    "	lw $2, 0x40($17)\n"
    ".L0016BF10:\n"
    "	beqz $2, .L0016BF80\n"
    "	addiu $4, $17, 0x1C\n"
    "	lw $3, 0x44($17)\n"
    "	ori $2, $0, 0xFFFF\n"
    "	beq $3, $2, .L0016BF80\n"
    "	nop\n"
    "	ori $2, $0, 0xFFFE\n"
    "	bne $3, $2, .L0016BF48\n"
    "	addiu $16, $sp, 0x10\n"
    "	addiu $18, $0, 0xF\n"
    "	daddu $7, $0, $0\n"
    "	b .L0016BF60\n"
    "	daddu $8, $0, $0\n"
    "	nop\n"
    ".L0016BF48:\n"
    "	lhu $5, 0x44($17)\n"
    "	daddu $4, $16, $0\n"
    "	jal func_00152418\n"
    "	addiu $18, $0, 0x10\n"
    "	daddu $7, $16, $0\n"
    "	addiu $8, $0, 0x2\n"
    ".L0016BF60:\n"
    "	daddu $5, $18, $0\n"
    "	daddu $4, $17, $0\n"
    "	ori $6, $0, 0xFFFF\n"
    "	jal func_0016CA28\n"
    "	daddu $9, $0, $0\n"
    "	bnez $2, .L0016C044\n"
    "	ld $16, 0x30($sp)\n"
    "	addiu $4, $17, 0x1C\n"
    ".L0016BF80:\n"
    "	jal func_001532E0\n"
    "	addiu $5, $sp, 0x20\n"
    "	lw $3, 0x3C($17)\n"
    "	lw $2, 0x20($sp)\n"
    "	sltu $2, $3, $2\n"
    "	bnez $2, .L0016BFBC\n"
    "	daddu $4, $17, $0\n"
    "	beqz $3, .L0016BFBC\n"
    "	nop\n"
    "	lw $2, 0x40($17)\n"
    "	bnez $2, .L0016BFBC\n"
    "	addiu $2, $0, 0x8\n"
    "	lw $3, 0x8($19)\n"
    "	beq $3, $2, .L0016BFD8\n"
    "	addiu $16, $17, 0x68\n"
    ".L0016BFBC:\n"
    "	jal func_0016E618\n"
    "	addiu $20, $0, 0x1\n"
    "	addiu $3, $0, 0x8\n"
    "	bnel $2, $3, .L0016BFD4\n"
    "	sw $0, 0x40($17)\n"
    "	addiu $21, $0, 0x1\n"
    ".L0016BFD4:\n"
    "	addiu $16, $17, 0x68\n"
    ".L0016BFD8:\n"
    "	addiu $5, $sp, 0x24\n"
    "	jal func_00151B00\n"
    "	daddu $4, $16, $0\n"
    "	lw $3, 0x24($sp)\n"
    "	beqz $3, .L0016C040\n"
    "	daddu $2, $0, $0\n"
    "	beqz $20, .L0016C020\n"
    "	nop\n"
    "	jal func_0016E288\n"
    "	daddu $4, $17, $0\n"
    "	bnel $2, $0, .L0016C044\n"
    "	ld $16, 0x30($sp)\n"
    "	daddu $4, $16, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal func_00151A30\n"
    "	daddu $6, $0, $0\n"
    "	bnez $2, .L0016C040\n"
    "	addiu $2, $0, 0x15\n"
    ".L0016C020:\n"
    "	beqz $21, .L0016C040\n"
    "	daddu $2, $0, $0\n"
    "	jal func_0016E618\n"
    "	daddu $4, $17, $0\n"
    "	addiu $3, $0, 0x8\n"
    "	bnel $2, $3, .L0016C03C\n"
    "	sw $0, 0x40($17)\n"
    ".L0016C03C:\n"
    "	daddu $2, $0, $0\n"
    ".L0016C040:\n"
    "	ld $16, 0x30($sp)\n"
    ".L0016C044:\n"
    "	ld $17, 0x38($sp)\n"
    "	ld $18, 0x40($sp)\n"
    "	ld $19, 0x48($sp)\n"
    "	ld $20, 0x50($sp)\n"
    "	ld $21, 0x58($sp)\n"
    "	ld $31, 0x60($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x70\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_0016BE08\n"
);
#endif
/* localdecomp:end func_0016BE08 */
