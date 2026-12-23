#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005F40B8 */
extern s32 mp_front_end_rpc_client[10] __attribute__((section(".sdata")));
extern void sce_sif_init_rpc(s32);
extern s32 sce_sif_bind_rpc(void *, s32, s32);
extern s32 sce_sif_check_stat_rpc(void *);
extern s32 sce_sif_call_rpc(void *, s32, s32, s32, s32, void *, s32, s32, s32);

/* Binds the front end's RPC client to IOP server 0x11, retrying until the server answers, then
   calls its function 2. */
void front_end_rpc_init(void) {
    s32 result[4];
    s32 i;

    sce_sif_init_rpc(0);
    while (1) {
        if (sce_sif_bind_rpc(mp_front_end_rpc_client, 0x11, 1) < 0) {
            while (1) {
            }
        }
        while (sce_sif_check_stat_rpc(mp_front_end_rpc_client) != 0) {
        }
        if (mp_front_end_rpc_client[9] != 0) {
            break;
        }
        i = 0xFFFF;
        while (--i != -1) {
        }
    }
    sce_sif_call_rpc(mp_front_end_rpc_client, 2, 0, 0, 0, result, 0x10, 0, 0);
}
/* localdecomp:end func_L39_005F40B8 */

/* localdecomp:start func_L39_005F4188 */
typedef struct {
    int start;       
    int end;         
    int pad[10];     
    int cursor;      
    int count;       
} IopTransferArena;
extern IopTransferArena mp_transfer_arena __attribute__((section(".sdata")));
extern char mp_transfer_arena_entries[];
extern int mp_sif_set_dma(int *dma, int flag);

/* from rac2-decomp's func_002EED58, renamed */
/* Queues a DMA transfer of p1 quadwords from EE memory into the IOP transfer arena, reserving p2
   quadwords there. Returns the entry's index, -1 if the arena is full, or -2 if 64 entries are
   used. */
int iop_arena_upload(int source, int transfer_qwords, int reserved_qwords, int tag)
{
    int dma[4];
    int count, index;
    if (mp_transfer_arena.end - (mp_transfer_arena.cursor - mp_transfer_arena.start) < reserved_qwords * 16)
        return -1;
    if (mp_transfer_arena.count == 64)
        return -2;
    dma[0] = source;
    dma[1] = mp_transfer_arena.cursor;
    dma[2] = transfer_qwords * 16;
    dma[3] = 0;
    mp_sif_set_dma(dma, 1);
    count = mp_transfer_arena.count;
    index = count;
    count = count + 1;
    mp_transfer_arena.count = count;
    *(int *)(mp_transfer_arena_entries + index * 16) = mp_transfer_arena.cursor;
    *(int *)(mp_transfer_arena_entries + index * 16 + 4) = reserved_qwords;
    *(int *)(mp_transfer_arena_entries + index * 16 + 8) = tag;
    mp_transfer_arena.cursor = mp_transfer_arena.cursor + reserved_qwords * 16;
    return index;
}
/* localdecomp:end func_L39_005F4188 */
