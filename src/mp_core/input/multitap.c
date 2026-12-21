#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start multitap_log_stub */
/* multitap_log_stub: Discard the format string and optional arguments from the multitap RPC
 * error paths. */
void multitap_log_stub(void *format, ...) {
}
/* localdecomp:end multitap_log_stub */

/* localdecomp:start multitap_set_buffer */
extern s32 sce_sif_call_rpc();
extern s32 mp_multitap_client_0013BF30[];
extern s32 mp_multitap_packet[];

/* multitap_set_buffer: Register bufferAddress with the multitap server or pass zero to detach
 * it. Return the reply status or zero on RPC failure. */
s32 multitap_set_buffer(s32 bufferAddress) {
    s32 status;
    mp_multitap_packet[1] = bufferAddress;
    status = sce_sif_call_rpc(mp_multitap_client_0013BF30, 6, 0, mp_multitap_packet, 0x80, mp_multitap_packet, 0x80, 0, 0);
    if (status >= 0) {
        return mp_multitap_packet[0];
    }
    return 0;
}
/* localdecomp:end multitap_set_buffer */

/* localdecomp:start multitap_init */
extern void sce_sif_init_rpc(s32);
extern s32 sce_sif_bind_rpc(void *, s32, s32);
extern int func_00128BF0();
typedef struct {
    u8 pad0[0x24];
    int server;
} MultitapClient_12EA38;
extern MultitapClient_12EA38 mp_multitap_client;
extern u8 mp_multitap_buffer[];
extern char mp_multitap_bind_message[];
extern char mp_multitap_version_message[];
extern char mp_multitap_version_format[];
extern int multitap_get_version(void);
extern void multitap_log_stub(void *, ...);
extern s32 multitap_set_buffer();
extern s32 func_0011D534();

/* multitap_init: Bind to the multitap service and register a cleared buffer for both
 * controller ports. Return zero on bind or version failure and one after requesting
 * registration. */
int multitap_init(void)
{
    int delay;
    int version;

    sce_sif_init_rpc(0);
    for (;;) {
        if (sce_sif_bind_rpc(&mp_multitap_client, 0x80000900, 0) < 0) {
            multitap_log_stub(mp_multitap_bind_message);
            return 0;
        }
        if (mp_multitap_client.server != 0) {
            break;
        }
        delay = 0x10000;
        while (delay--) {
        }
    }
    version = multitap_get_version();
    /* Allow any patch level with version bits 0x31 in the upper nibbles. */
    if ((version >> 4) != 0x31) {
        func_00128BF0(mp_multitap_version_message);
        func_00128BF0(mp_multitap_version_format, 3, 0x10, version >> 8, version & 0xFF);
        return 0;
    }
    func_0011D534(mp_multitap_buffer, 0, 0x80);
    multitap_set_buffer((s32)mp_multitap_buffer);
    return 1;
}
/* localdecomp:end multitap_init */
