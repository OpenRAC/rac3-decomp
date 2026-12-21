#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int multitap_get_version(void);
/* --- end of declarations from other files --- */

/* localdecomp:start multitap_open_port */
extern s32 sce_sif_call_rpc();
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
typedef struct {
    u8 pad0[0x24];
    int server;

} MultitapClient_12EA38;
extern MultitapClient_12EA38 mp_multitap_client;
extern void multitap_log_stub(void *, ...);
extern u8 mp_multitap_packet[];
extern u8 mp_multitap_open_message[];
/* multitap_open_port: Send multitap command one for port zero or one during pad setup. Return
 * the result in word one or zero on transport failure. */
s32 multitap_open_port(void *port) {
    s32 *packet;
    s32 unusedStatus;
    s32 unusedResult;
    *(void **)mp_multitap_packet = port;
    packet = (s32 *)mp_multitap_packet;
    if (sce_sif_call_rpc(&mp_multitap_client, 1, 0, packet, 0x80, packet, 0x80, 0, 0) < 0) {
        multitap_log_stub(mp_multitap_open_message);
        return 0;
    }
    return packet[1];
}
/* localdecomp:end multitap_open_port */

typedef struct { s32 port; s32 result; u8 padding[0x78]; } MultitapPortPacket;
extern MultitapPortPacket mp_multitap_packet_0013C120;
extern u8 mp_multitap_client_0013C120[];
extern char mp_multitap_close_message[];
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern void multitap_log_stub(void *, ...);

/* localdecomp:start multitap_close_port */
/* multitap_close_port: Send command two to close the multitap port during shutdown. Return
 * the server result or zero on transport failure. */
s32 multitap_close_port(s32 port) {
    mp_multitap_packet_0013C120.port = port;
    if (sce_sif_call_rpc(mp_multitap_client_0013C120, 2, 0, &mp_multitap_packet_0013C120, 0x80, &mp_multitap_packet_0013C120, 0x80, 0, 0) < 0) {
        multitap_log_stub(mp_multitap_close_message);
        return 0;
    }
    return mp_multitap_packet_0013C120.result;
}
/* localdecomp:end multitap_close_port */

/* localdecomp:start multitap_port_status */
extern s32 sce_sif_call_rpc();
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern void multitap_log_stub(void *, ...);
extern s32 mp_multitap_packet_0013C190[];
extern u8 mp_multitap_client_0013C190[];
extern u8 mp_multitap_status_message[];
/* multitap_port_status: Query the multitap status shared by all four slots on port. Return
 * the second reply word or zero on RPC failure. */
s32 multitap_port_status(s32 port) {
    s32 status;
    mp_multitap_packet_0013C190[0] = port;
    status = sce_sif_call_rpc(mp_multitap_client_0013C190, 3, 0, mp_multitap_packet_0013C190, 0x80, mp_multitap_packet_0013C190, 0x80, 0, 0);
    if (status < 0) {
        multitap_log_stub(mp_multitap_status_message);
        return 0;
    }
    return mp_multitap_packet_0013C190[1];
}
/* localdecomp:end multitap_port_status */

/* localdecomp:start multitap_get_version */
extern s32 sce_sif_call_rpc();
extern s32 mp_multitap_client_0013C200[];
extern s32 mp_multitap_packet_0013C200[];
extern u8 mp_multitap_query_version_message[];
extern void multitap_log_stub(void *, ...);

/* multitap_get_version: Request the packed multitap module version for the startup check.
 * Return the first reply word or zero on transport failure. */
s32 multitap_get_version(void) {
    s32 status;
    status = sce_sif_call_rpc(mp_multitap_client_0013C200, 5, 0, mp_multitap_packet_0013C200, 0x80, mp_multitap_packet_0013C200, 0x80, 0, 0);
    if (status < 0) {
        multitap_log_stub(mp_multitap_query_version_message);
        return 0;
    }
    return mp_multitap_packet_0013C200[0];
}
/* localdecomp:end multitap_get_version */
TEXT_FILL(1);
