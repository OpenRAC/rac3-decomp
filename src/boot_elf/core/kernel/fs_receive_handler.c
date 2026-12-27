#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/fs_receive_handler.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void interrupt_signal_sema_syscall(s32);
/* --- end of declarations from other files --- */

extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(SifRpcData *p);
s32 sif_rpc_get_fpacket_by_index(SifRpcClientTableView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 sif_rpc_get_fpacket(SifRpcData *);

/* localdecomp:start func_00122CC8 */
typedef struct {
    s32 state;
} __attribute__((packed)) Word_122CC8;
typedef struct {
    Word_122CC8 ret;
    Word_122CC8 func;
    Word_122CC8 dest;
    Word_122CC8 size;
} FsReplyHeader;
typedef struct {
    void *dest;
} __attribute__((packed)) RcvPtr_122CC8;
typedef struct {
    Word_122CC8 dest;
    Word_122CC8 size;
} FsReplyBuffer;
typedef struct {
    s32 n1;
    s32 n2;
    u8 *d1;
    u8 *d2;
    u8 buf1[0x40];
    u8 buf2[0x40];
} FsReadReply;
typedef struct {
    u8 b[0x144];
} __attribute__((packed)) Dirent_122CC8;
typedef struct {
    u8 b[0x40];
} __attribute__((packed)) Stat_122CC8;
extern volatile s32 fs_async_sema_table[];
extern u32 fs_last_reply_bank[];
extern s32 fs_reply_banked[];
extern u8 fs_receive_buffer[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} FsReceiveHandlerReply;


/* Command handler for file I/O replies from the other processor. It copies the result out, then
   handles what the particular call returns (the unaligned ends of a read, a directory entry,
   file status or a buffer), and signals the waiting semaphore. A negative id marks an entry of
   `fs_async_sema_table` to release instead. */
void fs_receive_handler(s32 *packet)
{
    extern void mem_copy(void *, void *, s32);
    extern void interrupt_signal_sema_syscall(s32);
    FsReplyHeader header;
    FsReplyHeader *src;
    FsReplyBuffer *bs;
    union {
        RcvPtr_122CC8 p;
        FsReplyBuffer b;
    } u;
    FsReadReply *read_reply;
    u8 *reply;
    u8 *base;
    u8 *dest;
    u8 *uncached_dest;
    u32 *last_bank = fs_last_reply_bank;
    s32 bank_index;
    s32 i;
    s64 ret;
    u32 copy_size;
    u32 addr;

    bank_index = fs_reply_banked[0] != 0 ? packet[3] : 0;
    *last_bank = bank_index;
    base = fs_receive_buffer;
    addr = (u32)base;
    addr += bank_index * 0x440;
    reply = (u8 *)(addr | 0x20000000);
    src = (FsReplyHeader *)reply;
    header.ret = src->ret;
    header.func = src->func;
    header.dest = src->dest;
    header.size = src->size;
    if (header.ret.state >= 0) {
        mem_copy((void *)header.dest.state, reply + 0x10, header.size.state);
    }
    switch (header.func.state) {
    case 2:
        read_reply = (FsReadReply *)(reply + 0x14);
        if (read_reply->n1 > 0) {
            dest = read_reply->d1;
            uncached_dest = (u8 *)((u32)dest | 0x20000000);
            for (i = 0; i < read_reply->n1; i++) {
                u8 c = read_reply->buf1[i];
                uncached_dest[i] = c;
                dest[i] = c;
            }
        }
        if (read_reply->n2 > 0) {
            dest = read_reply->d2;
            uncached_dest = (u8 *)((u32)dest | 0x20000000);
            for (i = 0; i < read_reply->n2; i++) {
                u8 c = read_reply->buf2[i];
                uncached_dest[i] = c;
                dest[i] = c;
            }
        }
        break;
    case 11:
        if (*(s32 *)header.dest.state > 0) {
            u.p = *(RcvPtr_122CC8 *)&((FsReceiveHandlerReply *)reply)->unk_14;
            *(Dirent_122CC8 *)u.p.dest = *(Dirent_122CC8 *)&((FsReceiveHandlerReply *)reply)->unk_18;
        }
        break;
    case 12:
        u.p = *(RcvPtr_122CC8 *)&((FsReceiveHandlerReply *)reply)->unk_14;
        *(Stat_122CC8 *)u.p.dest = *(Stat_122CC8 *)&((FsReceiveHandlerReply *)reply)->unk_18;
        break;
    case 23:
    case 25:
    case 26:
        bs = (FsReplyBuffer *)(reply + 0x14);
        u.b.dest = bs->dest;
        u.b.size = bs->size;
        copy_size = u.b.size.state;
        if (copy_size > 0x400) {
            u.b.size.state = 0x400;
            copy_size = 0x400;
        }
        mem_copy((void *)u.b.dest.state, reply + 0x1C, copy_size);
        break;
    }
    if (header.ret.state < 0) {
        u32 sema_id = 0u - header.ret.state;
        ret = (s32)sema_id;
        header.ret.state = sema_id;
        for (i = 0; i < 32; i++) {
            if (((s32 *)fs_async_sema_table)[i] == ret) {
                fs_async_sema_table[i] = -1;
                break;
            }
        }
        return;
    }
    interrupt_signal_sema_syscall(header.ret.state);
}
/* localdecomp:end func_00122CC8 */
