#include "common.h"

/* localdecomp:start func_L39_004BB4C0 */
extern s32 func_L39_004BB4B0(void);
extern void *func_L39_004DA968(s32);
extern void func_L39_004DAE28(s32, s32, s32, s32);

/* bio_wrap_socket: Allocate a socket BIO for fd with the requested close policy. Return the BIO
 * or null. */
void *func_L39_004BB4C0(s32 fd, s32 close_on_free) {
    void *bio;

    bio = func_L39_004DA968(func_L39_004BB4B0());
    if (bio == 0) {
        return 0;
    }
    func_L39_004DAE28((s32)bio, 0x68, close_on_free, fd);
    return bio;
}
/* localdecomp:end func_L39_004BB4C0 */

/* localdecomp:start func_L39_004BB528 */
typedef struct {
    u8 pad0[0xC];
    s32 initialized;
    u8 pad10[0x4];
    s32 flags;
    u8 pad18[0x4];
    s32 fd;
    s32 data;
} BioSocketInitView_004BB528;

/* bio_socket_init: Clear descriptor, state and data for a fresh socket BIO. Return 1. */
s32 func_L39_004BB528(BioSocketInitView_004BB528 *bio) {
    bio->initialized = 0;
    bio->fd = 0;
    bio->data = 0;
    bio->flags = 0;
    return 1;
}
/* localdecomp:end func_L39_004BB528 */

/* localdecomp:start func_L39_004BB540 */
typedef struct BioSocketDestroyView_004BB540 {
    s32 pad0[3];
    s32 initialized;
    s32 close_on_free;
    s32 flags;
    s32 pad18;
    s32 fd;
} BioSocketDestroyView_004BB540;

extern s32 func_L01_00422FE0(s32, s32);

/* bio_socket_destroy: Release an owned socket and clear bio state. Return zero for a null BIO or
 * 1 otherwise. */
s32 func_L39_004BB540(void *bio_arg) {
    BioSocketDestroyView_004BB540 *bio = bio_arg;

    if (bio == 0) {
        return 0;
    }
    if (bio->close_on_free == 0) {
        return 1;
    }
    if (bio->initialized == 0) {
        bio->flags = 0;
    } else {
        func_L01_00422FE0(bio->fd, 2);
        func_L01_00422FE0(bio->fd, 2);
        bio->flags = 0;
    }
    bio->initialized = 0;
    return 1;
}
/* localdecomp:end func_L39_004BB540 */

/* localdecomp:start func_L39_004BB5A8 */
/* log: 1) twin of func_L39_00500568 (L39_005000E0.c): missing sign-extend; 2) callee returns s64 */
typedef struct BioSocketReadView_004BB5A8 {
    s32 pad0[7];
    s32 fd;
} BioSocketReadView_004BB5A8;

extern s32 *func_L01_003E4008(void);
extern s64 func_L01_00412E50(s32, void *, s32, s32);
extern void func_L39_004BB428(void *);
extern void func_L39_004BB400(void *);
extern s32 func_L39_004CA228(s32);

/* bio_socket_read: Read up to length bytes into dst from bio and set read retry flags as needed.
 * Return the socket result or zero for null dst. */
s32 func_L39_004BB5A8(BioSocketReadView_004BB5A8 *bio, void *dst, s32 length) {
    s32 received = 0;

    if (dst != 0) {
        *func_L01_003E4008() = 0;
        received = func_L01_00412E50(bio->fd, dst, length, 0);
        func_L39_004BB428(bio);
        if (received <= 0 && func_L39_004CA228(received) != 0) {
            func_L39_004BB400(bio);
        }
    }
    return received;
}
/* localdecomp:end func_L39_004BB5A8 */

/* localdecomp:start func_L39_004BB648 */
typedef struct BioSocketWriteView_004BB648 {
    s32 pad0[7];
    s32 fd;
} BioSocketWriteView_004BB648;

extern s64 func_L01_0047C518(s32, void *, s32, s32);
extern void func_L39_004BB410(void *);

/* bio_socket_write: Send length bytes from src through bio and update its retry flags. Return
 * the send result. */
s32 func_L39_004BB648(void *bio_arg, const char *src, s32 length) {
    BioSocketWriteView_004BB648 *bio = bio_arg;
    s32 written;

    *func_L01_003E4008() = 0;
    written = func_L01_0047C518(bio->fd, (void *)src, length, 0);
    func_L39_004BB428(bio);
    if (written <= 0 && func_L39_004CA228(written) != 0) {
        func_L39_004BB410(bio);
    }
    return written;
}
/* localdecomp:end func_L39_004BB648 */

/* localdecomp:start func_L39_004BB6D0 */
typedef struct BioSocketCtrlView_004BB6D0 {
    s32 pad0[3];
    s32 init;
    s32 shutdown;
    s32 pad14[2];
    s32 num;
} BioSocketCtrlView_004BB6D0;

extern s32 func_L39_004BB540(void *);
extern s32 func_L39_004CA1F8(s32, s32);

/* bio_socket_ctrl: Apply the socket BIO control command using argument and data. Return the
 * requested descriptor, flag or command status. */
s64 func_L39_004BB6D0(BioSocketCtrlView_004BB6D0 *bio, s32 command, s64 argument, s32 *data) {
    s64 ret = 1;

    switch (command) {
    case 1:
    case 0x80:
        ret = 1;
        break;
    /* Set the descriptor and take ownership from bit zero. */
    case 0x68:
        func_L39_004BB540(bio);
        bio->num = *data;
        bio->shutdown = (argument & 1) ? 1 : 0;
        bio->init = 1;
        break;
    /* Get the descriptor only after initialization. */
    case 0x69:
        if (bio->init) {
            if (data != 0) {
                *data = bio->num;
            }
            ret = bio->num;
        } else {
            ret = -1;
        }
        break;
    case 8:
        ret = bio->shutdown;
        break;
    case 9:
        bio->shutdown = (argument & 1) ? 1 : 0;
        break;
    case 0x66:
        ret = func_L39_004CA1F8(bio->num, argument);
        break;
    case 3:
    case 0x85:
    case 10:
    case 13:
        ret = 0;
        break;
    case 11:
    case 12:
        ret = 1;
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}
/* localdecomp:end func_L39_004BB6D0 */

/* localdecomp:start func_L39_004BB838 */
extern s32 func_00120884(const char *);
extern s32 func_L39_004BB648(void *, const char *, s32);

/* bio_socket_puts: Send the bytes of text through bio without the terminating zero and return
 * the write result. */
s32 func_L39_004BB838(void *bio, const char *text) {
    return func_L39_004BB648(bio, text, func_00120884(text));
}
/* localdecomp:end func_L39_004BB838 */

/* localdecomp:start func_L39_004BB880 */
extern s32 D_L39_004433B8[];
extern void func_0011D534(void *, s32, s32);

/* ssl_clear_cert_methods: Clear the certificate dispatch table before installing the library
 * methods. */
void func_L39_004BB880(void) {
    func_0011D534(D_L39_004433B8, 0, 0xE8);
}
/* localdecomp:end func_L39_004BB880 */
