#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/dnas/dnas_ssl_read.h"

/* localdecomp:start func_L39_004B9160 */
extern s32 ssl_read(void *, u8 *, s32);
extern s32 *func_L01_003E4008(void);
extern s32 dnas_socket_error(s32);

/* dnas_ssl_read: Read up to len bytes into buf through ssl, stopping at EOF. Return bytes read
 * or a negative DNAS error. */
s32 dnas_ssl_read(void *ssl, u8 *buf, s32 len) {
    s32 remaining;
    s32 received;

    for (remaining = len; remaining > 0; remaining -= received, buf += received) {
        received = ssl_read(ssl, buf, remaining);
        if (received < 0) {
            if (*func_L01_003E4008() == 0x71) {
                return dnas_socket_error(*func_L01_003E4008());
            }
            return -0x262;
        }
        if (received == 0) {
            break;
        }
    }
    return len - remaining;
}
/* localdecomp:end func_L39_004B9160 */

/* localdecomp:start func_L39_004B9218 */
extern s64 font_fit_scale_thunk(s32, void *, s32, s32);

/* dnas_socket_read: Receive up to len bytes from fd into buf, stopping at EOF. Return the count
 * or a negative DNAS error. */
s32 dnas_socket_read(s32 fd, u8 *buf, s32 len) {
    s32 remaining;
    s32 received;

    for (remaining = len; remaining > 0; remaining -= received, buf += received) {
        received = font_fit_scale_thunk(fd, buf, remaining, 0);
        if (received < 0) {
            return dnas_socket_error(*func_L01_003E4008());
        }
        if (received == 0) {
            break;
        }
    }
    return len - remaining;
}
/* localdecomp:end func_L39_004B9218 */

/* localdecomp:start func_L39_004B92B8 */
extern s32 dnas_arm_timeout(void);
extern s32 dnas_cancel_timeout(void);
extern s32 dnas_socket_read(s32, u8 *, s32);
extern s32 dnas_ssl_enabled;
extern void *dnas_ssl_connection;
extern s32 dnas_socket;

/* dnas_transport_read: Read len bytes into buf using the configured transport and timeout.
 * Return bytes read or a negative error. */
s32 dnas_transport_read(u8 *buf, s32 len) {
    s32 alarm_id;
    s32 received;

    alarm_id = dnas_arm_timeout();
    if (dnas_ssl_enabled != 0) {
        received = dnas_ssl_read(dnas_ssl_connection, buf, len);
    } else {
        received = dnas_socket_read(dnas_socket, buf, len);
    }
    if (alarm_id >= 0) {
        dnas_cancel_timeout();
    }
    return received;
}
/* localdecomp:end func_L39_004B92B8 */

/* localdecomp:start func_L39_004B9350 */
extern s32 SSL_shutdown(void *);
extern void ssl_connection_free(void *);
extern s32 func_L01_00422FE0(s32, s32);
extern s32 dnas_connected;

/* dnas_transport_close: Shut down SSL and close the active socket under the timeout. Clear the
 * connected flag and return zero. */
s32 dnas_transport_close(void) {
    s32 alarm_id;

    alarm_id = dnas_arm_timeout();
    if (dnas_ssl_enabled != 0) {
        if (dnas_ssl_connection != 0) {
            SSL_shutdown(dnas_ssl_connection);
            ssl_connection_free(dnas_ssl_connection);
            dnas_ssl_connection = 0;
        }
    }
    if (dnas_socket >= 0) {
        func_L01_00422FE0(dnas_socket, 0);
        dnas_socket = -1;
    }
    dnas_connected = 0;
    if (alarm_id >= 0) {
        dnas_cancel_timeout();
    }
    return 0;
}
/* localdecomp:end func_L39_004B9350 */

/* localdecomp:start func_L39_004B93F8 */
typedef struct DnasTransportCleanupView {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ void *decoded_name;
} DnasTransportCleanupView;

extern s32 dnas_ssl_enabled;
extern DnasTransportCleanupView dnas_trust_anchors[];
extern void *dnas_ssl_context;
extern s32 dnas_network_thread;
extern s32 dnas_resolver_gate;
extern char dnas_remote_host[];
extern void ssl_dispatch_name_free(void *);
extern void SSL_CTX_free(void *);
extern void ssl_library_cleanup(void);
extern void moby_ground_probe_thunk(s32);
extern void mp_delete_sema(s32);
extern s32 dnas_random(void);

/* dnas_transport_cleanup: Release trusted names, SSL context and worker network resources. Clear
 * the host and return zero. */
s32 dnas_transport_cleanup(void) {
    u32 i;
    u32 j;
    char *bytes;

    if (dnas_ssl_enabled != 0) {
        for (i = 0; i < 6; i++) {
            if (dnas_trust_anchors[i].decoded_name != 0) {
                ssl_dispatch_name_free(dnas_trust_anchors[i].decoded_name);
                dnas_trust_anchors[i].decoded_name = 0;
            }
        }
        if (dnas_ssl_context != 0) {
            SSL_CTX_free(dnas_ssl_context);
            dnas_ssl_context = 0;
        }
        ssl_library_cleanup();
    }
    moby_ground_probe_thunk(dnas_network_thread);
    dnas_network_thread = -1;
    mp_delete_sema(dnas_resolver_gate);
    dnas_resolver_gate = -1;
    bytes = dnas_remote_host;
    for (j = 0; j < 0x200; j++) {
        bytes[j] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
    return 0;
}
/* localdecomp:end func_L39_004B93F8 */

/* localdecomp:start func_L39_004B9570 */
extern s32 dnas_socket;
extern s32 dnas_network_thread;
extern s32 dnas_resolver_gate;
extern s32 mp_poll_sema(s32);
extern void crate_remove_with_holder(void *);
extern s32 level_hook_clear(void);

/* dnas_transport_interrupt: Request cancellation using the socket or saved thread ID according
 * to the resolver semaphore. Return the selected callback result. */
s32 dnas_transport_interrupt(void) {
    s32 ret;

    if (mp_poll_sema(dnas_resolver_gate) < 0) {
        ret = ((s32 (*)(s32))crate_remove_with_holder)(dnas_socket);
    } else {
        ret = ((s32 (*)(s32))level_hook_clear)(dnas_network_thread);
    }
    return ret;
}
/* localdecomp:end func_L39_004B9570 */

/* localdecomp:start func_L39_004B95C0 */
/* dnas_socket_error: Map a socket error number to the negative DNAS status reported to the
 * worker. */
s32 dnas_socket_error(s32 error) {
    switch (error) {
    case 116: return -0x269;
    case 4:
    case 113: return -0x259;
    case 12: return -0x26D;
    case 22:
    case 125: return -0x270;
    case 127: return -0x268;
    case 110:
    case 128: return -0x26C;
    case 111: return -0x26A;
    case 104: return -0x272;
    case 118: return -0x26B;
    case 16:
    case 115: return -0x271;
    }
    return -0x271;
}
/* localdecomp:end func_L39_004B95C0 */

/* localdecomp:start func_L39_004B9640 */
extern s32 *func_L01_003E4008(void);
extern s32 dnas_socket_error(s32);

/* dnas_resolver_error: Return the DNAS status for the host lookup failure err. */
s32 dnas_resolver_error(s32 err) {
    s32 ret;

    switch (err) {
    case -1:
        ret = dnas_socket_error(*func_L01_003E4008());
        if (ret == -0x271) {
            ret = -0x267;
        }
        break;
    case 1:
        ret = -0x263;
        break;
    case 2:
        ret = -0x264;
        break;
    case 3:
        ret = -0x265;
        break;
    case 4:
        ret = -0x266;
        break;
    default:
        ret = -0x267;
        break;
    }
    return ret;
}
/* localdecomp:end func_L39_004B9640 */

/* localdecomp:start func_L39_004B96D0 */
extern s32 dnas_endpoint_set;
extern char dnas_remote_host[];
extern u16 dnas_remote_port;
extern void *mp_strcpy(void *, void *);

/* dnas_set_endpoint: Remember the server name and port for the next connection and return zero. */
s32 dnas_set_endpoint(char *name, u16 port) {
    dnas_endpoint_set = 1;
    mp_strcpy(dnas_remote_host, name);
    dnas_remote_port = port;
    return 0;
}
/* localdecomp:end func_L39_004B96D0 */

/* localdecomp:start func_L39_004B9720 */
#include "dnas.h"

/* the first library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver(s32, s32, s32, u32);
extern s64 font_fit_scale_thunk(s32, void *, s32, s32);
extern s32 *func_L01_003E4008(void);
extern s32 dnas_socket_error(s32);
extern void mp_strncpy(void *, void *, s32);
extern s32 dnas_random(void);
extern u8 ctype_flags[];

/* dnas_read_proxy_response: Read the HTTP status and consume headers through the blank line on
 * fd. Return the status code or a negative error. */
s32 dnas_read_proxy_response(s32 fd) {
    char status_line[5];
    char current;
    char previous;
    char *byte;
    s32 ret;
    s32 i;

    ret = 0;
    byte = &current;
    DNAS_BEGIN(func_L39_004B9720, 0, func_L39_004BD350);
    mp_strncpy(status_line, DNAS_STRING("HTTP/"), 5);
    DNAS_END(func_L39_004B9720, 0, func_L39_004BD350);
    for (i = 0; i < 5 && ret >= 0; i++) {
        if (font_fit_scale_thunk(fd, byte, 1, 0) < 0) {
            ret = dnas_socket_error(*func_L01_003E4008());
        } else if (current != status_line[i]) {
            ret = -0x25A;
        }
    }
    if (ret >= 0) {
        while (!(*(ctype_flags + current) & 8) && ret >= 0) {
            if (font_fit_scale_thunk(fd, byte, 1, 0) < 0) {
                ret = dnas_socket_error(*func_L01_003E4008());
            }
        }
        for (i = 0; i < 3 && ret >= 0; i++) {
            if (font_fit_scale_thunk(fd, byte, 1, 0) < 0) {
                ret = dnas_socket_error(*func_L01_003E4008());
            } else if (*(ctype_flags + current) & 4) {
                ret = ret * 10 + current - '0';
            } else {
                ret = -0x25A;
            }
        }
        if (ret >= 0) {
            i = 0;
            while (ret > 0) {
                previous = current;
                if (font_fit_scale_thunk(fd, byte, 1, 0) < 0) {
                    ret = dnas_socket_error(*func_L01_003E4008());
                } else {
                    if (current == 0) {
                        ret = -0x25A;
                    }
                    if (current == '\n' && previous == '\r') {
                        i++;
                    } else if (current != '\r') {
                        i = 0;
                    }
                    if (i == 2) {
                        break;
                    }
                }
            }
        }
    }
    {
        u8 *q = (u8 *)&current;
        u32 k;

        for (k = 0; k < sizeof(current); k++) {
            q[k] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = (u8 *)&previous;
        u32 k;

        for (k = 0; k < sizeof(previous); k++) {
            q[k] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = (u8 *)status_line;
        u32 k;

        for (k = 0; k < sizeof(status_line); k++) {
            q[k] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = (u8 *)&byte;
        u32 k;

        for (k = 0; k < sizeof(byte); k++) {
            q[k] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004B9720 */

/* localdecomp:start func_L39_004B9C78 */
extern s32 dnas_ssl_enabled;
/* dnas_set_ssl_enabled: Select SSL or plain socket I/O for the next connection and return zero. */
s32 dnas_set_ssl_enabled(s32 enabled) {
    dnas_ssl_enabled = enabled;
    return 0;
}
/* localdecomp:end func_L39_004B9C78 */
