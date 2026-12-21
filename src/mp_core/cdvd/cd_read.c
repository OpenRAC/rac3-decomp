#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_sce_cd_read */
extern volatile int mp_cd_normal_lock;
extern volatile int mp_cd_busy;
extern volatile int mp_cd_command;
typedef struct { u8 pad[0x24]; s32 server; } DiscClient_12AEA8;
extern s32 func_00126280(s32);
extern volatile s32 mp_cd_normal_lock;
extern s32 mp_cd_debug;
extern DiscClient_12AEA8 mp_cd_normal_client;
extern void func_001293E0();
extern s32 sce_sif_call_rpc();
extern int mp_cd_debug;
extern int func_00128BF0();
extern int func_00126280();
typedef struct DiscRead_0012BA20 {
    s32 firstSector;
    s32 sectors;
    s32 buffer;
    u8 mode[3];
    u8 pad_f;
    void *edges;
    void *result;
} DiscRead_0012BA20;
extern volatile s32 mp_cd_read_flags;
extern DiscRead_0012BA20 mp_cd_read_request;
extern u8 mp_cd_read_edges[];
extern s32 mp_cd_read_result;
extern char mp_cd_read_start_message[];
extern char mp_cd_read_sent_message[];

/* mp_sce_cd_read: Start an asynchronous read of sectors from firstSector into buffer using
 * mode. Return one when submitted or zero on failure. The callback repairs partial cache
 * lines. */
s32 mp_sce_cd_read(s32 firstSector, s32 sectors, s32 buffer, u8 *mode)
{
    extern s32 cd_check_read_ready();
    extern s32 cd_acquire_normal();
    extern void cd_finish_read();
    DiscRead_0012BA20 *request = &mp_cd_read_request;
    s32 bytes;

    if (!(mp_cd_read_flags & 1)) {
        if (cd_check_read_ready() == 6) {
            return 0;
        }
    }
    if (!cd_acquire_normal(4)) {
        return 0;
    }
    request->firstSector = firstSector;
    request->sectors = sectors;
    request->buffer = buffer;
    request->mode[0] = mode[0];
    request->mode[1] = mode[1];
    request->mode[2] = mode[2];
    request->edges = mp_cd_read_edges;
    request->result = &mp_cd_read_result;
    /* The data pattern selects 2048, 2328 or 2340 bytes per sector. */
    switch (mode[2]) {
    case 1:
        bytes = sectors * 0x918;
        break;
    case 2:
        bytes = sectors * 0x924;
        break;
    case 0:
    default:
        bytes = sectors << 11;
        break;
    }
    mp_cd_read_result = 0;
    if (!(mp_cd_read_flags & 2)) {
        func_001293E0(buffer, bytes);
    }
    func_001293E0(mp_cd_read_edges, 0x90);
    func_001293E0(request, 0x18);
    func_001293E0(&mp_cd_read_result, 4);
    if (mp_cd_debug > 0) {
        func_00128BF0(mp_cd_read_start_message);
    }
    mp_cd_command = 1;
    mp_cd_busy = 1;
    if (sce_sif_call_rpc(&mp_cd_normal_client, 1, 1, request, 0x18, 0, 0, cd_finish_read, mp_cd_read_edges) < 0) {
        mp_cd_command = 0;
        mp_cd_busy = 0;
        func_00126280(mp_cd_normal_lock);
        return 0;
    }
    if (mp_cd_debug > 0) {
        func_00128BF0(mp_cd_read_sent_message);
    }
    return 1;
}
/* localdecomp:end mp_sce_cd_read */
