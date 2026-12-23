#include "common.h"

/* localdecomp:start func_L39_004B9160 */
extern s32 func_L39_004C3D20(void *, u8 *, s32);
extern s32 *func_L01_003E4008(void);
extern s32 func_L39_004B95C0(s32);

/* dnas_ssl_read: Read up to len bytes into buf through ssl, stopping at EOF. Return bytes read
 * or a negative DNAS error. */
s32 func_L39_004B9160(void *ssl, u8 *buf, s32 len) {
    s32 remaining;
    s32 received;

    for (remaining = len; remaining > 0; remaining -= received, buf += received) {
        received = func_L39_004C3D20(ssl, buf, remaining);
        if (received < 0) {
            if (*func_L01_003E4008() == 0x71) {
                return func_L39_004B95C0(*func_L01_003E4008());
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
extern s64 func_L01_00412E50(s32, void *, s32, s32);

/* dnas_socket_read: Receive up to len bytes from fd into buf, stopping at EOF. Return the count
 * or a negative DNAS error. */
s32 func_L39_004B9218(s32 fd, u8 *buf, s32 len) {
    s32 remaining;
    s32 received;

    for (remaining = len; remaining > 0; remaining -= received, buf += received) {
        received = func_L01_00412E50(fd, buf, remaining, 0);
        if (received < 0) {
            return func_L39_004B95C0(*func_L01_003E4008());
        }
        if (received == 0) {
            break;
        }
    }
    return len - remaining;
}
/* localdecomp:end func_L39_004B9218 */

/* localdecomp:start func_L39_004B92B8 */
extern s32 func_L39_004B80D8(void);
extern s32 func_L39_004B8150(void);
extern s32 func_L39_004B9218(s32, u8 *, s32);
extern s32 D_L39_00464788;
extern void *D_L39_00464790;
extern s32 D_L39_00464774;

/* dnas_transport_read: Read len bytes into buf using the configured transport and timeout.
 * Return bytes read or a negative error. */
s32 func_L39_004B92B8(u8 *buf, s32 len) {
    s32 alarm_id;
    s32 received;

    alarm_id = func_L39_004B80D8();
    if (D_L39_00464788 != 0) {
        received = func_L39_004B9160(D_L39_00464790, buf, len);
    } else {
        received = func_L39_004B9218(D_L39_00464774, buf, len);
    }
    if (alarm_id >= 0) {
        func_L39_004B8150();
    }
    return received;
}
/* localdecomp:end func_L39_004B92B8 */

/* localdecomp:start func_L39_004B9350 */
extern s32 func_L39_004C3DC0(void *);
extern void func_L39_004C39F8(void *);
extern s32 func_L01_00422FE0(s32, s32);
extern s32 D_L39_00464778;

/* dnas_transport_close: Shut down SSL and close the active socket under the timeout. Clear the
 * connected flag and return zero. */
s32 func_L39_004B9350(void) {
    s32 alarm_id;

    alarm_id = func_L39_004B80D8();
    if (D_L39_00464788 != 0) {
        if (D_L39_00464790 != 0) {
            func_L39_004C3DC0(D_L39_00464790);
            func_L39_004C39F8(D_L39_00464790);
            D_L39_00464790 = 0;
        }
    }
    if (D_L39_00464774 >= 0) {
        func_L01_00422FE0(D_L39_00464774, 0);
        D_L39_00464774 = -1;
    }
    D_L39_00464778 = 0;
    if (alarm_id >= 0) {
        func_L39_004B8150();
    }
    return 0;
}
/* localdecomp:end func_L39_004B9350 */

/* localdecomp:start func_L39_004B93F8 */
typedef struct DnasTransportCleanupView_004B93F8 {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ void *decoded_name;
} DnasTransportCleanupView_004B93F8;

extern s32 D_L39_00464788;
extern DnasTransportCleanupView_004B93F8 D_L39_004646F8[];
extern void *D_L39_0046478C;
extern s32 D_L39_0046477C;
extern s32 D_L39_00464780;
extern char D_L39_00442C50[];
extern void func_L39_004BBE28(void *);
extern void func_L39_004C46A8(void *);
extern void func_L39_004C33C8(void);
extern void func_L01_00447450(s32);
extern void func_00126270(s32);
extern s32 func_L39_004D0C78(void);

/* dnas_transport_cleanup: Release trusted names, SSL context and worker network resources. Clear
 * the host and return zero. */
s32 func_L39_004B93F8(void) {
    u32 i;
    u32 j;
    char *bytes;

    if (D_L39_00464788 != 0) {
        for (i = 0; i < 6; i++) {
            if (D_L39_004646F8[i].decoded_name != 0) {
                func_L39_004BBE28(D_L39_004646F8[i].decoded_name);
                D_L39_004646F8[i].decoded_name = 0;
            }
        }
        if (D_L39_0046478C != 0) {
            func_L39_004C46A8(D_L39_0046478C);
            D_L39_0046478C = 0;
        }
        func_L39_004C33C8();
    }
    func_L01_00447450(D_L39_0046477C);
    D_L39_0046477C = -1;
    func_00126270(D_L39_00464780);
    D_L39_00464780 = -1;
    bytes = D_L39_00442C50;
    for (j = 0; j < 0x200; j++) {
        bytes[j] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
    return 0;
}
/* localdecomp:end func_L39_004B93F8 */

/* localdecomp:start func_L39_004B9570 */
extern s32 D_L39_00464774;
extern s32 D_L39_0046477C;
extern s32 D_L39_00464780;
extern s32 func_001262B0(s32);
extern void func_L01_0033D298(void *);
extern s32 func_L39_00518830(void);

/* dnas_transport_interrupt: Request cancellation using the socket or saved thread ID according
 * to the resolver semaphore. Return the selected callback result. */
s32 func_L39_004B9570(void) {
    s32 ret;

    if (func_001262B0(D_L39_00464780) < 0) {
        ret = ((s32 (*)(s32))func_L01_0033D298)(D_L39_00464774);
    } else {
        ret = ((s32 (*)(s32))func_L39_00518830)(D_L39_0046477C);
    }
    return ret;
}
/* localdecomp:end func_L39_004B9570 */

/* localdecomp:start func_L39_004B95C0 */
/* dnas_socket_error: Map a socket error number to the negative DNAS status reported to the
 * worker. */
s32 func_L39_004B95C0(s32 error) {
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
extern s32 func_L39_004B95C0(s32);

/* dnas_resolver_error: Return the DNAS status for the host lookup failure err. */
s32 func_L39_004B9640(s32 err) {
    s32 ret;

    switch (err) {
    case -1:
        ret = func_L39_004B95C0(*func_L01_003E4008());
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
extern s32 D_L39_00464770;
extern char D_L39_00442C50[];
extern u16 D_L39_00442E50;
extern void *func_001206F4(void *, void *);

/* dnas_set_endpoint: Remember the server name and port for the next connection and return zero. */
s32 func_L39_004B96D0(char *name, u16 port) {
    D_L39_00464770 = 1;
    func_001206F4(D_L39_00442C50, name);
    D_L39_00442E50 = port;
    return 0;
}
/* localdecomp:end func_L39_004B96D0 */

/* localdecomp:start func_L39_004B9720 */
#include "dnas.h"

/* the first library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L39_004BD350(s32, s32, s32, u32);
extern s64 func_L01_00412E50(s32, void *, s32, s32);
extern s32 *func_L01_003E4008(void);
extern s32 func_L39_004B95C0(s32);
extern void func_00120D28(void *, void *, s32);
extern s32 func_L39_004D0C78(void);
extern u8 D_001B3331_004B9720[];

/* dnas_read_proxy_response: Read the HTTP status and consume headers through the blank line on
 * fd. Return the status code or a negative error. */
s32 func_L39_004B9720(s32 fd) {
    char status_line[5];
    char current;
    char previous;
    char *byte;
    s32 ret;
    s32 i;

    ret = 0;
    byte = &current;
    DNAS_BEGIN(func_L39_004B9720, 0, func_L39_004BD350);
    func_00120D28(status_line, DNAS_STRING("HTTP/"), 5);
    DNAS_END(func_L39_004B9720, 0, func_L39_004BD350);
    for (i = 0; i < 5 && ret >= 0; i++) {
        if (func_L01_00412E50(fd, byte, 1, 0) < 0) {
            ret = func_L39_004B95C0(*func_L01_003E4008());
        } else if (current != status_line[i]) {
            ret = -0x25A;
        }
    }
    if (ret >= 0) {
        while (!(*(D_001B3331_004B9720 + current) & 8) && ret >= 0) {
            if (func_L01_00412E50(fd, byte, 1, 0) < 0) {
                ret = func_L39_004B95C0(*func_L01_003E4008());
            }
        }
        for (i = 0; i < 3 && ret >= 0; i++) {
            if (func_L01_00412E50(fd, byte, 1, 0) < 0) {
                ret = func_L39_004B95C0(*func_L01_003E4008());
            } else if (*(D_001B3331_004B9720 + current) & 4) {
                ret = ret * 10 + current - '0';
            } else {
                ret = -0x25A;
            }
        }
        if (ret >= 0) {
            i = 0;
            while (ret > 0) {
                previous = current;
                if (func_L01_00412E50(fd, byte, 1, 0) < 0) {
                    ret = func_L39_004B95C0(*func_L01_003E4008());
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
            q[k] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = (u8 *)&previous;
        u32 k;

        for (k = 0; k < sizeof(previous); k++) {
            q[k] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = (u8 *)status_line;
        u32 k;

        for (k = 0; k < sizeof(status_line); k++) {
            q[k] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = (u8 *)&byte;
        u32 k;

        for (k = 0; k < sizeof(byte); k++) {
            q[k] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004B9720 */

/* localdecomp:start func_L39_004B9C78 */
extern s32 D_L39_00464788;
/* dnas_set_ssl_enabled: Select SSL or plain socket I/O for the next connection and return zero. */
s32 func_L39_004B9C78(s32 enabled) {
    D_L39_00464788 = enabled;
    return 0;
}
/* localdecomp:end func_L39_004B9C78 */
