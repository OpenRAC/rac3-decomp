#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_004BB4C0 */
extern s32 func_L39_004BB4B0(void);
extern void *bio_new(s32);
extern void bio_int_ctrl(s32, s32, s32, s32);

/* bio_wrap_socket: Allocate a socket BIO for fd with the requested close policy. Return the BIO
 * or null. */
void *bio_wrap_socket(s32 fd, s32 close_on_free) {
    void *bio;

    bio = bio_new(func_L39_004BB4B0());
    if (bio == 0) {
        return 0;
    }
    bio_int_ctrl((s32)bio, 0x68, close_on_free, fd);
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
s32 bio_socket_init(BioSocketInitView_004BB528 *bio) {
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
s32 bio_socket_destroy(void *bio_arg) {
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
/* log: 1) twin of `fd_read` (L39_005000E0.c): missing sign-extend; 2) callee returns s64 */
typedef struct BioSocketReadView_004BB5A8 {
    s32 pad0[7];
    s32 fd;
} BioSocketReadView_004BB5A8;

extern s32 *func_L01_003E4008(void);
extern s64 font_fit_scale_thunk(s32, void *, s32, s32);
extern void bio_reset_retry_flags(void *);
extern void bio_mark_read_retry(void *);
extern s32 bio_socket_should_retry(s32);

/* bio_socket_read: Read up to length bytes into dst from bio and set read retry flags as needed.
 * Return the socket result or zero for null dst. */
s32 bio_socket_read(BioSocketReadView_004BB5A8 *bio, void *dst, s32 length) {
    s32 received = 0;

    if (dst != 0) {
        *func_L01_003E4008() = 0;
        received = font_fit_scale_thunk(bio->fd, dst, length, 0);
        bio_reset_retry_flags(bio);
        if (received <= 0 && bio_socket_should_retry(received) != 0) {
            bio_mark_read_retry(bio);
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

extern s64 hud_gauges_stop(s32, void *, s32, s32);
extern void bio_mark_write_retry(void *);

/* bio_socket_write: Send length bytes from src through bio and update its retry flags. Return
 * the send result. */
s32 bio_socket_write(void *bio_arg, const char *src, s32 length) {
    BioSocketWriteView_004BB648 *bio = bio_arg;
    s32 written;

    *func_L01_003E4008() = 0;
    written = hud_gauges_stop(bio->fd, (void *)src, length, 0);
    bio_reset_retry_flags(bio);
    if (written <= 0 && bio_socket_should_retry(written) != 0) {
        bio_mark_write_retry(bio);
    }
    return written;
}
/* localdecomp:end func_L39_004BB648 */

/* localdecomp:start func_L39_004BB6D0 */
typedef struct SocketBio {
    s32 pad0[3];
    s32 init;
    s32 shutdown;
    s32 pad14[2];
    s32 num;
} SocketBio;

extern s32 bio_socket_destroy(void *);
extern s32 bio_socket_control_unsupported(s32, s32);

/* bio_socket_ctrl: Apply the socket BIO control command using argument and data. Return the
 * requested descriptor, flag or command status. */
s64 bio_socket_ctrl(SocketBio *bio, s32 command, s64 argument, s32 *data) {
    s64 ret = 1;

    switch (command) {
    case 1:
    case 0x80:
        ret = 1;
        break;
    /* Set the descriptor and take ownership from bit zero. */
    case 0x68:
        bio_socket_destroy(bio);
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
        ret = bio_socket_control_unsupported(bio->num, argument);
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
extern s32 mp_strlen(const char *);
extern s32 bio_socket_write(void *, const char *, s32);

/* bio_socket_puts: Send the bytes of text through bio without the terminating zero and return
 * the write result. */
s32 bio_socket_puts(void *bio, const char *text) {
    return bio_socket_write(bio, text, mp_strlen(text));
}
/* localdecomp:end func_L39_004BB838 */

/* localdecomp:start func_L39_004BB880 */
extern s32 ssl_certificate_methods[];
extern void mp_memset(void *, s32, s32);

/* ssl_clear_cert_methods: Clear the certificate dispatch table before installing the library
 * methods. */
void ssl_clear_cert_methods(void) {
    mp_memset(ssl_certificate_methods, 0, 0xE8);
}
/* localdecomp:end func_L39_004BB880 */
