#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_parse_pack_header.h"
#include "structs/globals_movie.h"
#include "structs/kernel_types.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
extern s32 _Error();
int mpeg_get_bits_001345A8(void *s, int n);
int DIntr(void);
int EIntr(void);
int ksnprintf(char *buf, int n, const char *fmt, ...);
void mpeg_convert_picture_boot();
void _cpr8();
void mpeg_output_field_pair(MpegFieldState *s, MpegField *a1, MpegField *a2, int n);

/* localdecomp:start func_00137450 */
/* libmpeg: skip a PS system header (then its stream entries); 2.9-ee-991111 */
typedef struct {
    u64 buf;
    u64 pos;
    u32 unk_10;
    u8 *ptr;
    s32 bits;
    u8 *start;
    u8 *end;
} MpegParsePackHeaderMpegSystemBits;

/* Drops `bit_count` bits from the 64-bit buffer, refills it a byte at a time from the ring
   buffer and advances the bit position. */
static __inline__ void skip_137450(MpegParsePackHeaderMpegSystemBits *bs, s32 bit_count) {
    bs->buf <<= bit_count;
    bs->bits -= bit_count;
    while (bs->bits <= 56) {
        bs->buf |= (u64)*bs->ptr++ << (56 - bs->bits);
        if (bs->ptr >= bs->end) bs->ptr = bs->start;
        bs->bits += 8;
    }
    bs->pos += bit_count;
}

/* Returns the next `bit_count` bits without consuming them. */
static __inline__ u32 show_137450(MpegParsePackHeaderMpegSystemBits *bs, s32 bit_count) {
    return bs->buf >> (64 - bit_count);
}

/* Skips an MPEG system header: the fixed 96 bits, then each 24-bit stream entry, which starts
   with a 1 bit. Returns 1. */
s32 mpeg_skip_system_header_boot(MpegParsePackHeaderMpegSystemBits *bs) {
    skip_137450(bs, 56);
    skip_137450(bs, 40);
    while (show_137450(bs, 1) == 1) {
        skip_137450(bs, 24);
    }
    return 1;
}
/* localdecomp:end func_00137450 */

/* localdecomp:start func_00137620 */


extern s32 mpeg_skip_system_header_boot_00137620(MpegPackBits *, MpegPackHeader *);

/* Drops `bit_count` bits from the 64-bit buffer, refills it a byte at a time from the ring
   buffer and advances the bit position. */
static __inline__ void skip_137620(MpegPackBits *bs, s32 bit_count) {
    bs->buf <<= bit_count;
    bs->bits -= bit_count;
    while (bs->bits <= 56) {
        bs->buf |= (u64)*bs->ptr++ << (56 - bs->bits);
        if (bs->ptr >= bs->end) bs->ptr = bs->start;
        bs->bits += 8;
    }
    bs->pos += bit_count;
}

/* Reads and consumes the next `bit_count` bits. */
static __inline__ u32 getbits_137620(MpegPackBits *bs, s32 bit_count) {
    u32 value = bs->buf >> (64 - bit_count);
    skip_137620(bs, bit_count);
    return value;
}

/* Parses an MPEG-2 pack header into `ph` (the system clock reference and its extension), skips
   the stuffing bytes and any system header that follows. Returns 1. */
s32 mpeg_parse_pack_header(MpegPackBits *bs, MpegPackHeader *ph) {
    u32 scr_top3, scr_mid15, scr_low15, stuffing_bytes, i;

    skip_137620(bs, 34);
    scr_top3 = getbits_137620(bs, 3);
    skip_137620(bs, 1);
    scr_mid15 = getbits_137620(bs, 15);
    skip_137620(bs, 1);
    scr_low15 = getbits_137620(bs, 15);
    skip_137620(bs, 1);
    ph->ext = getbits_137620(bs, 9);
    skip_137620(bs, 30);
    stuffing_bytes = getbits_137620(bs, 3);
    ph->scr = (scr_top3 << 30) | (scr_mid15 << 15) | scr_low15;
    ph->scr_hi = scr_top3 >> 2;
    for (i = 0; i < stuffing_bytes; i++) {
        skip_137620(bs, 8);
    }
    if ((s32)(bs->buf >> 32) == 0x1BB) {
        ph->sys = 1;
        mpeg_skip_system_header_boot_00137620(bs, ph);
    } else {
        ph->sys = 0;
    }
    return 1;
}
/* localdecomp:end func_00137620 */

/* localdecomp:start func_00137CC8 */
/* MPEG-2 program stream: parse one PES packet header from the bit reader bs into out
   (Sony libmpeg, built with ee-gcc 2.9-ee-991111). */
typedef struct {
    unsigned long buf;   /* 0x00 */
    unsigned long pos;   /* 0x08: bit position */
    u8 *base;            /* 0x10 */
    u8 *ptr;             /* 0x14 */
    s32 cnt;             /* 0x18 */
    u8 *top;             /* 0x1C */
    u8 *end;             /* 0x20 */
    s32 size;            /* 0x24 */
} MpegParsePackHeaderMpegPsBitStream;


extern const struct MpegPesTrickModeBits mpeg_pes_trick_mode_bits;
extern char mpeg_pack_header_field_message[];

/* Refill the 64-bit bit buffer a byte at a time from the ring buffer. */
static __inline__ void fill_137CC8(MpegParsePackHeaderMpegPsBitStream *bs) {
    while (bs->cnt < 57) {
        bs->buf |= (unsigned long)*bs->ptr++ << (56 - bs->cnt);
        if (bs->ptr >= bs->end) bs->ptr = bs->top;
        bs->cnt += 8;
    }
}

/* Reads and consumes the next `bit_count` bits, refilling the buffer and advancing the bit
   position. */
static __inline__ u32 getbits_137CC8(MpegParsePackHeaderMpegPsBitStream *bs, s32 bit_count) {
    u32 value;
    value = bs->buf >> (64 - bit_count);
    bs->buf <<= bit_count;
    bs->cnt -= bit_count;
    fill_137CC8(bs);
    bs->pos += bit_count;
    return value;
}

/* Consumes `bit_count` bits, refilling the buffer and advancing the bit position. */
static __inline__ void skipbits_137CC8(MpegParsePackHeaderMpegPsBitStream *bs, s32 bit_count) {
    bs->buf <<= bit_count;
    bs->cnt -= bit_count;
    fill_137CC8(bs);
    bs->pos += bit_count;
}

/* Jumps `byte_count` bytes ahead: moves the bit position, repoints into the ring buffer
   (wrapping at its end) and refills. */
static __inline__ void seek_137CC8(MpegParsePackHeaderMpegPsBitStream *bs, s32 byte_count) {
    bs->buf = 0;
    bs->cnt = 0;
    bs->pos += byte_count * 8;
    bs->ptr = bs->base + (s32)(bs->pos >> 3);
    if (bs->ptr >= bs->end) bs->ptr -= bs->size;
    skipbits_137CC8(bs, 0);
}

/* Parses one PES packet header into `header` (stream id, length, PTS, DTS, payload position and
   length) and leaves the reader after the whole packet. Private streams get their 4 substream
   bytes appended to the id. Returns 0, after reporting an error, if the header carries a pack
   header field, else 1. */
s32 mpeg_parse_pes_header(void *mp, MpegParsePackHeaderMpegPsBitStream *bs, MpegPacket *header) {
    struct MpegPesTrickModeBits optional_field_bits = mpeg_pes_trick_mode_bits;
    u32 value;
    u32 pts_dts_flags, escr_flag, trick_flags, extension_flag, header_data_len;
    s32 header_data_start;
    s32 payload_len;

    header->pktpos = bs->pos;
    skipbits_137CC8(bs, 24);
    header->id = (unsigned long)getbits_137CC8(bs, 8) << 32;
    value = getbits_137CC8(bs, 16);
    header->len = value;
    header->dts = -1;
    header->pts = -1;
    if (header->id != 0xBC00000000 && header->id != 0xBE00000000 && header->id != 0xBF00000000
        && header->id != 0xF000000000 && header->id != 0xF100000000 && header->id != 0xFF00000000
        && header->id != 0xF200000000 && header->id != 0xF800000000) {
        skipbits_137CC8(bs, 2);
        value = getbits_137CC8(bs, 2);
        header->scrambling = value;
        skipbits_137CC8(bs, 4);
        pts_dts_flags = getbits_137CC8(bs, 2);
        escr_flag = getbits_137CC8(bs, 1);
        trick_flags = getbits_137CC8(bs, 4);
        extension_flag = getbits_137CC8(bs, 1);
        header_data_len = getbits_137CC8(bs, 8);
        header_data_start = bs->pos;
        if (pts_dts_flags & 2) {
            u32 ts_top3, ts_mid15, ts_low15, ts_low32;
            skipbits_137CC8(bs, 4);
            ts_top3 = getbits_137CC8(bs, 3);
            skipbits_137CC8(bs, 1);
            ts_mid15 = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            ts_low15 = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            ts_low32 = (ts_top3 << 30) | (ts_mid15 << 15) | ts_low15;
            header->pts = (((unsigned long)(ts_top3 >> 2)) << 32) | ts_low32;
        }
        if (pts_dts_flags == 3) {
            u32 ts_top3, ts_mid15, ts_low15, ts_low32;
            skipbits_137CC8(bs, 4);
            ts_top3 = getbits_137CC8(bs, 3);
            skipbits_137CC8(bs, 1);
            ts_mid15 = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            ts_low15 = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            ts_low32 = (ts_top3 << 30) | (ts_mid15 << 15) | ts_low15;
            header->dts = (((unsigned long)(ts_top3 >> 2)) << 32) | ts_low32;
        }
        if (escr_flag == 1) {
            skipbits_137CC8(bs, 48);
        }
        if (trick_flags) {
            s32 n = optional_field_bits.unk_00[trick_flags];
            skipbits_137CC8(bs, n);
        }
        if (extension_flag == 1) {
            u32 private_data_flag, pack_field_flag, sequence_counter_flag, pstd_flag, extension2_flag;
            private_data_flag = getbits_137CC8(bs, 1);
            pack_field_flag = getbits_137CC8(bs, 1);
            sequence_counter_flag = getbits_137CC8(bs, 1);
            pstd_flag = getbits_137CC8(bs, 1);
            skipbits_137CC8(bs, 3);
            extension2_flag = getbits_137CC8(bs, 1);
            if (private_data_flag == 1) {
                skipbits_137CC8(bs, 48);
                skipbits_137CC8(bs, 48);
                skipbits_137CC8(bs, 32);
            }
            if (pack_field_flag == 1) {
                _Error(mp, mpeg_pack_header_field_message);
                return 0;
            }
            if (sequence_counter_flag == 1) {
                skipbits_137CC8(bs, 16);
            }
            if (pstd_flag == 1) {
                skipbits_137CC8(bs, 16);
            }
            if (extension2_flag == 1) {
                u32 n, i;
                skipbits_137CC8(bs, 1);
                n = getbits_137CC8(bs, 7);
                for (i = 0; i < n; i++) {
                    skipbits_137CC8(bs, 8);
                }
            }
        }
        {
            s32 unread_bytes = header_data_len - (s32)((bs->pos - header_data_start) >> 3);
            if (unread_bytes) {
                seek_137CC8(bs, unread_bytes);
            }
        }
        payload_len = header->len - header_data_len - 3;
        header->datalen = payload_len;
        header->datapos = bs->pos;
        if (header->id == 0xBD00000000) {
            header->id |= getbits_137CC8(bs, 32);
            payload_len -= 4;
        }
        if (payload_len) {
            seek_137CC8(bs, payload_len);
        }
    } else if (header->id == 0xBC00000000 || header->id == 0xBF00000000 || header->id == 0xF000000000
               || header->id == 0xF100000000 || header->id == 0xFF00000000 || header->id == 0xF200000000
               || header->id == 0xF800000000) {
        s32 n = header->len;
        if (header->id == 0xBF00000000) {
            header->id |= getbits_137CC8(bs, 32);
            n -= 4;
        }
        if (n) {
            seek_137CC8(bs, n);
        }
    } else if (header->id == 0xBE00000000) {
        s32 n = header->len;
        if (n) {
            seek_137CC8(bs, n);
        }
    }
    return 1;
}
/* localdecomp:end func_00137CC8 */
