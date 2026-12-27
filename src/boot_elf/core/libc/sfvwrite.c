#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_system.h"
#include "structs/libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */


extern s32 mem_move();


/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */


extern s32 libc_fwalk(void *, void *);


extern s32 libc_fflush(FflushFile *);


/* localdecomp:start func_00118E78 */
extern s32 libc_swsetup(SfvwriteFile *);
extern u8 *libc_memchr(u8 *, s32, u32);

/* Writes the list of memory segments in uio to stream fp, honoring unbuffered, fully buffered
   and line buffered modes. Returns 0, or -1 on error with the stream's error flag set. */
s32 sfvwrite(SfvwriteFile *fp, WriteUio *uio) {
    u32 len;
    u8 *src;
    WriteIovec *iov;
    s32 written;
    s32 chunk_len;
    u8 *newline;
    s32 newline_known;
    s32 newline_dist;

    if ((len = uio->resid) == 0) {
        return 0;
    }
    if ((((fp->flags & 8) == 0) || (fp->base == 0)) && libc_swsetup(fp)) {
        return -1;
    }
    iov = uio->iov;
    len = 0;
    if (fp->flags & 2) {
        do {
            while (len == 0) {
                src = iov->base;
                len = iov->len;
                iov++;
            }
            written = fp->write(fp->cookie, src, len < 0x400 ? len : 0x400);
            if (written <= 0) {
                goto err;
            }
            src += written;
            len -= written;
        } while ((uio->resid -= written) != 0);
    } else if ((fp->flags & 1) == 0) {
        do {
            while (len == 0) {
                src = iov->base;
                len = iov->len;
                iov++;
            }
            written = fp->w;
            if (fp->flags & 0x200) {
                if (len < written) {
                    written = len;
                }
                mem_move(fp->p, src, written);
                fp->w -= written;
                fp->p += written;
                written = len;
            } else if (fp->p > fp->base && len > written) {
                mem_move(fp->p, src, written);
                fp->p += written;
                if (libc_fflush((FflushFile *)fp)) {
                    goto err;
                }
            } else if (len >= (written = fp->size)) {
                written = fp->write(fp->cookie, src, written);
                if (written <= 0) {
                    goto err;
                }
            } else {
                written = len;
                mem_move(fp->p, src, written);
                fp->w -= written;
                fp->p += written;
            }
            src += written;
            len -= written;
        } while ((uio->resid -= written) != 0);
    } else {
        newline_known = 0;
        do {
            while (len == 0) {
                newline_known = 0;
                src = iov->base;
                len = iov->len;
                iov++;
            }
            if (!newline_known) {
                newline = libc_memchr(src, '\n', len);
                newline_dist = newline ? newline + 1 - src : len + 1;
                newline_known = 1;
            }
            chunk_len = len < newline_dist ? len : newline_dist;
            written = fp->w + fp->size;
            if (fp->p > fp->base && chunk_len > written) {
                mem_move(fp->p, src, written);
                fp->p += written;
                if (libc_fflush((FflushFile *)fp)) {
                    goto err;
                }
            } else if (chunk_len >= (written = fp->size)) {
                written = fp->write(fp->cookie, src, written);
                if (written <= 0) {
                    goto err;
                }
            } else {
                written = chunk_len;
                mem_move(fp->p, src, written);
                fp->w -= written;
                fp->p += written;
            }
            if ((newline_dist -= written) == 0) {
                if (libc_fflush((FflushFile *)fp)) {
                    goto err;
                }
                newline_known = 0;
            }
            src += written;
            len -= written;
        } while ((uio->resid -= written) != 0);
    }
    return 0;
err:
    fp->flags |= 0x40;
    return -1;
}
/* localdecomp:end func_00118E78 */

/* localdecomp:start func_00119258 */
/* Calls callback on every stream in use (non-zero flags) across reent's stream blocks and
   returns the results ORed together. */
s32 libc_fwalk(void *reent_ptr, void *callback) {
    FwalkReent *reent = reent_ptr;
    s32 (*func)(FwalkFile *) = (s32 (*)(FwalkFile *))callback;
    FwalkFile *fp;
    s32 remaining;
    s32 ret = 0;
    StreamGlue *glue;
    for (glue = &reent->glue; glue != 0; glue = glue->next) {
        for (fp = glue->iobs, remaining = glue->niobs; --remaining >= 0; fp++) {
            if (fp->flags != 0) {
                ret |= (*func)(fp);
            }
        }
    }
    return ret;
}
/* localdecomp:end func_00119258 */

LINKER_REMNANT("asm/boot_elf/remnants", func_001192EC);
