#include "common.h"

/* localdecomp:start func_L39_004DA968 */
void *func_L39_004BEED8(s32);
void func_L39_004BEF28(void *);
void func_L39_004BC6C8(s32, s32, s32, s32, s32);
s32 func_L39_004DA9E8(void *, s32);
/* bio_new: Allocate a BIO and initialize it with method. Return the BIO or null. */
void *func_L39_004DA968(s32 method) {
    void *bio = func_L39_004BEED8(0x48);
    if (bio == 0) {
        func_L39_004BC6C8(0x20, 0x67, 0x21, 0, 0);
        return 0;
    }
    if (func_L39_004DA9E8(bio, method) == 0) {
        func_L39_004BEF28(bio);
        bio = 0;
    }
    return bio;
}
/* localdecomp:end func_L39_004DA968 */

/* localdecomp:start func_L39_004DA9E8 */
extern void *func_L39_004DBA08(void);
extern void func_L39_004DEF48(s32, void *, void *);

typedef struct {
    s32 method, callback, callback_arg, initialized, shutdown, flags, retry_reason, number, data, next, prev, references;
    s64 bytes_read, bytes_written;
    void *extra;
} BioInitView_004DA9E8;

typedef struct {
    u8 pad0[0x1C];
    s32 (*create)(BioInitView_004DA9E8 *);
} BioInitView2_004DA9E8;

/* bio_init: Initialize target with method and one reference. Allocate extension data and run the
 * method constructor. Return 1 or zero on failure. */
s32 func_L39_004DA9E8(void *target, s32 method) {
    BioInitView_004DA9E8 *bio = target;
    BioInitView2_004DA9E8 *ops = (BioInitView2_004DA9E8 *)method;
    s32 ex_class = *(s32 *)func_L39_004DBA08();
    void *extra;
    s32 result;

    bio->method = method;
    bio->callback = 0;
    bio->callback_arg = 0;
    bio->initialized = 0;
    bio->flags = 0;
    bio->retry_reason = 0;
    bio->number = 0;
    bio->data = 0;
    bio->prev = 0;
    bio->next = 0;
    bio->bytes_read = 0;
    bio->bytes_written = 0;
    bio->shutdown = 1;
    bio->references = 1;
    extra = func_L39_004BEED8(8);
    bio->extra = (void *)extra;
    if (extra == 0) {
        return 0;
    }
    func_L39_004DEF48(ex_class, bio, extra);
    if (ops->create != 0) {
        result = ops->create(bio);
        if (result == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_004DA9E8 */

/* localdecomp:start func_L39_004DAAB0 */
extern char D_L39_004761A0[];
extern void *func_L39_004DBA08(void);
extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);
extern void func_L39_004DEE70(s32, void *, s32);

typedef struct {
    char _p0[0x20];
    s32 (*destroy)(void *);
} BioFreeView_004DAAB0;

typedef struct {
    BioFreeView_004DAAB0 *method;
    long (*callback)(void *, s32, s32, s32, s32, s32);
    char _p8[0x2C - 0x8];
    char references[0x14];
    void *extra;
} BioFreeView2_004DAAB0;

/* bio_free: Drop a reference to bio and run its destruction hooks on final release. Return 1 on
 * success or a callback or failure status. */
s32 func_L39_004DAAB0(BioFreeView2_004DAAB0 *bio) {
    s32 result;
    s32 *globals = (s32 *)func_L39_004DBA08();
    s32 ex_class = *globals;

    if (bio == 0) {
        return 0;
    }
    if (func_L39_004BECF0(bio->references, -1, 0x12, D_L39_004761A0, 0x7F) > 0) {
        return 1;
    }
    if (bio->callback != 0 && (result = (s32)bio->callback(bio, 1, 0, 0, 0, 1)) <= 0) {
        return result;
    }
    if (bio->extra != 0) {
        func_L39_004DEE70(ex_class, bio, (s32)bio->extra);
        func_L39_004BEF28(bio->extra);
    }
    if (bio->method != 0) {
        if (bio->method->destroy != 0) {
            bio->method->destroy(bio);
            func_L39_004BEF28(bio);
        }
    }
    return 1;
}
/* localdecomp:end func_L39_004DAAB0 */

/* localdecomp:start func_L39_004DAB90 */
/* OpenSSL's BIO_read (public source); see BIO_write (func_L39_004DACB0) in this file */
typedef struct BioReadView_004DAB90 BioReadView_004DAB90;
typedef struct {
    s32 type;
    char *name;
    s32 (*write)(BioReadView_004DAB90 *, const char *, s32);
    s32 (*read)(BioReadView_004DAB90 *, char *, s32);
} BioReadView2_004DAB90;
struct BioReadView_004DAB90 {
    BioReadView2_004DAB90 *method;
    long (*callback)();
    char *callback_arg;
    s32 initialized;
    s32 shutdown;
    s32 flags;
    s32 retry_reason;
    s32 number;
    void *data;
    BioReadView_004DAB90 *next;
    BioReadView_004DAB90 *prev;
    s32 references;
    unsigned long bytes_read;
    unsigned long bytes_written;
};

/* BIO_read: Read up to outl bytes into out through bio. Notify callbacks and count successful
 * bytes. Return the result or -2 for an invalid method or state. */
s32 func_L39_004DAB90(BioReadView_004DAB90 *bio, char *out, s32 outl) {
    s32 result;
    long (*cb)();

    if ((bio == 0) || (bio->method == 0) || (bio->method->read == 0)) {
        func_L39_004BC6C8(0x20, 0x69, 0x6F, 0, 0);
        return -2;
    }
    cb = bio->callback;
    if ((cb != 0) && ((result = (s32)cb(bio, 2, out, outl, 0L, 1L)) <= 0)) {
        return result;
    }
    if (!bio->initialized) {
        func_L39_004BC6C8(0x20, 0x69, 0x6E, 0, 0);
        return -2;
    }
    result = bio->method->read(bio, out, outl);
    if (result > 0) {
        bio->bytes_read += (unsigned long)result;
    }
    if (cb != 0) {
        result = (s32)cb(bio, 0x82, out, outl, 0L, (long)result);
    }
    return result;
}
/* localdecomp:end func_L39_004DAB90 */

/* localdecomp:start func_L39_004DACB0 */
extern void func_L39_004BC6C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void func_L39_004DAE48(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);

typedef struct BioWriteView_004DACB0 BioWriteView_004DACB0;
typedef struct {
    s32 type;
    char *name;
    s32 (*write)(BioWriteView_004DACB0 *, const char *, s32);
} BioWriteView2_004DACB0;
struct BioWriteView_004DACB0 {
    BioWriteView2_004DACB0 *method;
    long (*callback)();
    char *callback_arg;
    s32 initialized;
    s32 shutdown;
    s32 flags;
    s32 retry_reason;
    s32 number;
    void *data;
    BioWriteView_004DACB0 *next;
    BioWriteView_004DACB0 *prev;
    s32 references;
    unsigned long bytes_read;
    unsigned long bytes_written;
};

/* OpenSSL's BIO_write (public source), with this build's extra flush and reference checks */
/* BIO_write: Write inl bytes of in through bio. Notify callbacks, count bytes and flush if
 * requested. Return the result or a negative status. */
s32 func_L39_004DACB0(BioWriteView_004DACB0 *bio, const char *in, s32 inl) {
    s32 result;
    long (*cb)();

    if (bio == 0) {
        return 0;
    }
    cb = bio->callback;
    if ((bio->method == 0) || (bio->method->write == 0)) {
        func_L39_004BC6C8(0x20, 0x6A, 0x6F, 0, 0);
        return -2;
    }
    if ((cb != 0) && ((result = (s32)cb(bio, 3, in, inl, 0L, 1L)) <= 0)) {
        return result;
    }
    if (!bio->initialized) {
        func_L39_004BC6C8(0x20, 0x6A, 0x6E, 0, 0);
        return -2;
    }
    result = bio->method->write(bio, in, inl);
    if (result > 0) {
        bio->bytes_written += (unsigned long)result;
    }
    if (bio->flags & 0x10) {
        result = (s32)((long (*)(BioWriteView_004DACB0 *, s32, long, void *))func_L39_004DAE48)(bio, 0xB, 0, 0);
        if (result <= 0) {
            return result;
        }
    }
    if (bio->references <= 0) {
        func_L39_004BC6C8(0x20, 0x6A, 0x2A, 0, 0);
        return 0;
    }
    if (cb != 0) {
        result = (s32)cb(bio, 0x83, in, inl, 0L, (long)result);
    }
    return result;
}
/* localdecomp:end func_L39_004DACB0 */
