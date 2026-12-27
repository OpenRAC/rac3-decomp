#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sif_call_rpc.h"
#include "cpu.h"
#include "structs/boot_elf_records.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 11FA10.c's earlier functions (tools/port_from_us.py) */
extern int delete_sema_syscall();
extern s32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
extern void cache_write_back(void *, s32);
extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(SifRpcData *p);
s32 sif_rpc_get_fpacket_by_index(SceReadView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 sif_rpc_get_fpacket(SifRpcData *);
typedef struct {
    u8 pad[0x14];
    void *paddr;
    s32 rpc_id;
    void *client;
    s32 rno;
} SifRpcBindPacket;
extern u8 sif_rpc_data[];
extern s32 delete_sema_syscall(s32);
extern void wait_sema_syscall(s32);

/* localdecomp:start func_00122810 */


extern char sif_call_sema_name[];
extern SifCallPacket *get_available_rpc_packet(void *);
extern s32 create_sema_syscall(SemaCreateParams *);

/* Calls function fno on a bound RPC server, sending ssize bytes and receiving rsize bytes. Mode
   bit 0 returns without waiting and bit 1 skips the data cache write-back. end_func, if given,
   runs on completion of a call that does not wait. Returns 0, -1 if no packet is free, -2 if the
   send fails or -3 if the semaphore cannot be created. */
s32 sif_call_rpc(SifCallRpcView *client, s32 fno, s32 mode, struct CdScmdSendBuffer *send, s32 send_size, void *recv, s32 recv_size,
                  void *end_func, void *end_param) {
    SifCallPacket *packet;
    SemaCreateParams sema_params;

    packet = get_available_rpc_packet(sif_rpc_data);
    if (packet == 0) {
        return -1;
    }
    client->end_param = end_param;
    client->rpc_id = packet->rpc_id;
    client->pkt = packet;
    client->end_func = end_func;
    client->gp = (s32)CpuGetGp();
    packet->fno = fno;
    packet->ssize = send_size;
    packet->recv = (s32)recv;
    packet->rsize = recv_size;
    packet->paddr = packet;
    packet->client = client;
    packet->server = client->server;
    if (!(mode & 2)) {
        if (send == recv) {
            cache_write_back(send, send_size < recv_size ? recv_size : send_size);
        } else {
            if (send_size > 0) {
                cache_write_back(send, send_size);
            }
            if (recv_size > 0) {
                cache_write_back(recv, recv_size);
            }
        }
    }
    if (mode & 1) {
        if (end_func == 0) {
            packet->rmode = 0;
        } else {
            packet->rmode = 1;
        }
        client->sema = -1;
        if (sceSifSendCmd(0x8000000A, (s32)packet, 0x40, (s32)send, client->buff, send_size) != 0) {
            return 0;
        }
        sif_rpc_free_packet(packet);
        return -2;
    }
    sema_params.init_count = 0;
    sema_params.option = 1;
    sema_params.name = sif_call_sema_name;
    client->sema = create_sema_syscall(&sema_params);
    if (client->sema < 0) {
        sif_rpc_free_packet(packet);
        return -3;
    }
    packet->rmode = 1;
    if (sceSifSendCmd(0x8000000A, (s32)packet, 0x40, (s32)send, client->buff, send_size) == 0) {
        delete_sema_syscall(client->sema);
        sif_rpc_free_packet(packet);
        return -2;
    }
    wait_sema_syscall(client->sema);
    delete_sema_syscall(client->sema);
    return 0;
}
/* localdecomp:end func_00122810 */
