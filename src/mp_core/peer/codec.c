#include "structs/mp_dme_item.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void peer_probe_route(PeerState *ctx, u32 id);
extern s32 peer_codec_type(void *p);
extern s32 peer_decode_frames(void *binding, u8 *src, s32 srcLen, u8 *dst, s32 dstLen);
extern s32 peer_coded_frame_size(void *p);
extern s32 peer_encode_audio(void *stream, u8 *in, s32 inLen, u8 *out, s32 outLen);
/* --- end of declarations from other files --- */

typedef struct {
    u8 type;
    u8 flags;
    u16 size;
    u16 source;
    u16 sequence;
} PeerHeader_178228;

extern u32 peer_next_packet_sequence(u32 *state);
extern s32 peer_send_packet(PeerState *, u32, const void *, const void *, u32);

/* localdecomp:start peer_probe_route */
/* peer_probe_route: Send id the current channel of peer as a two-byte discovery message. */
void peer_probe_route(PeerState *peer, u32 id) {
    PeerHeader_178228 header;
    u16 current;

    current = peer->current;
    header.type = 0x81;
    header.size = 2;
    header.sequence = peer_next_packet_sequence((u32 *)peer);
    header.flags = 0;
    header.source = peer->localId;
    peer_send_packet(peer, id, &header, &current, 2);
}
/* localdecomp:end peer_probe_route */
/* localdecomp:start peer_create_codec */
typedef struct {
    void *(*create)(void);
    void (*reset)(void *);
    void (*release)(void *);
    s32 (*encode)(void *, void *, s32);
    s32 (*decode)(void *, void *, s32, s32);
} PeerCodecOps_178298;

typedef struct {
    s32 type;
    s32 mode;
    s32 rawFrameSize;
    s32 codedFrameSize;
    s32 inputBlockSize;
    s32 outputBlockSize;
    s32 inputStride;
    s32 outputStride;
    void (*reset)(void *);
    void (*release)(void *);
    s32 (*encode)(void *, void *, s32);
    s32 (*decode)(void *, void *, s32, s32);
    u8 pad30[8];
    void *base;
    void *context;
} PeerCodec_178298;

extern s32 dme_heap_calloc(void *out, unsigned long size);
extern u32 peer_next_raw_handle(void);
extern void peer_free_codec();
extern void peer_release_raw(void);
extern void peer_reset_raw(void);
extern s32 peer_encode_raw_stub(void);
extern s32 peer_decode_raw_stub(void);
extern PeerCodecOps_178298 *dme_stream_type_22_api;
extern PeerCodecOps_178298 *dme_stream_type_24_api;
extern PeerCodecOps_178298 *dme_stream_type_23_api;

/* peer_create_codec: Allocate a codec for type in encode or decode mode and attach base for
 * statistics. Return null for an unsupported mode or failed setup. */
void *peer_create_codec(void *base, s32 type, s32 mode) {
    PeerCodec_178298 *codec;

    codec = 0;
    dme_heap_calloc(&codec, 0xA20);
    if (codec == 0) {
        return 0;
    }
    codec->type = type;
    codec->mode = mode;
    codec->base = base;
    if (codec->mode == 1) {
        switch (codec->type) {
        /* Types 0x21 and 0x3F bypass frame conversion. */
        case 0x21:
        case 0x3F:
            codec->context = (void *)peer_next_raw_handle();
            codec->reset = (void (*)(void *))peer_reset_raw;
            codec->release = (void (*)(void *))peer_release_raw;
            codec->rawFrameSize = 0;
            codec->codedFrameSize = 0;
            codec->inputBlockSize = 0;
            codec->outputBlockSize = 0;
            codec->inputStride = 0;
            codec->outputStride = 0;
            codec->encode = (s32 (*)(void *, void *, s32))peer_encode_raw_stub;
            codec->decode = (s32 (*)(void *, void *, s32, s32))peer_decode_raw_stub;
            break;
        case 0x22:
            codec->rawFrameSize = 0x140;
            codec->codedFrameSize = 0x21;
            codec->inputBlockSize = 0x140;
            codec->outputBlockSize = 0x140;
            codec->inputStride = 0x140;
            codec->outputStride = 0x140;
            if (dme_stream_type_22_api != 0) {
                codec->context = dme_stream_type_22_api->create();
                codec->reset = dme_stream_type_22_api->reset;
                codec->release = dme_stream_type_22_api->release;
                codec->encode = dme_stream_type_22_api->encode;
                codec->decode = dme_stream_type_22_api->decode;
            }
            break;
        case 0x23:
            codec->rawFrameSize = 0x168;
            codec->codedFrameSize = 7;
            codec->inputBlockSize = 0x168;
            codec->outputBlockSize = 0x168;
            codec->inputStride = 0x168;
            codec->outputStride = 0x168;
            if (dme_stream_type_23_api != 0) {
                codec->context = dme_stream_type_23_api->create();
                codec->reset = dme_stream_type_23_api->reset;
                codec->release = dme_stream_type_23_api->release;
                codec->encode = dme_stream_type_23_api->encode;
                codec->decode = dme_stream_type_23_api->decode;
            }
            break;
        case 0x24:
            codec->rawFrameSize = 0x140;
            codec->codedFrameSize = 8;
            codec->inputBlockSize = 0x140;
            codec->outputBlockSize = 0x140;
            codec->inputStride = 0x140;
            codec->outputStride = 0x140;
            if (dme_stream_type_24_api != 0) {
                codec->context = dme_stream_type_24_api->create();
                codec->reset = dme_stream_type_24_api->reset;
                codec->release = dme_stream_type_24_api->release;
                codec->encode = dme_stream_type_24_api->encode;
                codec->decode = dme_stream_type_24_api->decode;
            }
            break;
        }
    } else if (codec->mode == 2) {
        switch (codec->type) {
        case 0x21:
        case 0x3F:
            codec->context = (void *)peer_next_raw_handle();
            codec->reset = (void (*)(void *))peer_reset_raw;
            codec->release = (void (*)(void *))peer_release_raw;
            codec->rawFrameSize = 0;
            codec->codedFrameSize = 0;
            codec->inputBlockSize = 0;
            codec->outputBlockSize = 0;
            codec->inputStride = 0;
            codec->outputStride = 0;
            codec->encode = (s32 (*)(void *, void *, s32))peer_encode_raw_stub;
            codec->decode = (s32 (*)(void *, void *, s32, s32))peer_decode_raw_stub;
            break;
        case 0x22:
            codec->rawFrameSize = 0x140;
            codec->codedFrameSize = 0x21;
            codec->inputBlockSize = 0x140;
            codec->outputBlockSize = 0x140;
            codec->inputStride = 0x140;
            codec->outputStride = 0x140;
            if (dme_stream_type_22_api != 0) {
                codec->context = dme_stream_type_22_api->create();
                codec->reset = dme_stream_type_22_api->reset;
                codec->release = dme_stream_type_22_api->release;
                codec->encode = dme_stream_type_22_api->encode;
                codec->decode = dme_stream_type_22_api->decode;
            }
            break;
        case 0x23:
            codec->rawFrameSize = 0x168;
            codec->codedFrameSize = 7;
            codec->inputBlockSize = 0x168;
            codec->outputBlockSize = 0x168;
            codec->inputStride = 0x168;
            codec->outputStride = 0x168;
            if (dme_stream_type_23_api != 0) {
                codec->context = dme_stream_type_23_api->create();
                codec->reset = dme_stream_type_23_api->reset;
                codec->release = dme_stream_type_23_api->release;
                codec->encode = dme_stream_type_23_api->encode;
                codec->decode = dme_stream_type_23_api->decode;
            }
            break;
        case 0x24:
            codec->rawFrameSize = 0x140;
            codec->codedFrameSize = 8;
            codec->inputBlockSize = 0x140;
            codec->outputBlockSize = 0x140;
            codec->inputStride = 0x140;
            codec->outputStride = 0x140;
            if (dme_stream_type_24_api != 0) {
                codec->context = dme_stream_type_24_api->create();
                codec->reset = dme_stream_type_24_api->reset;
                codec->release = dme_stream_type_24_api->release;
                codec->encode = dme_stream_type_24_api->encode;
                codec->decode = dme_stream_type_24_api->decode;
            }
            break;
        }
    } else {
        peer_free_codec(codec);
        codec = 0;
    }
    if (codec != 0 && codec->context == 0) {
        peer_free_codec(codec);
        codec = 0;
    }
    return codec;
}
/* localdecomp:end peer_create_codec */

extern s32 dme_heap_free(void *);
typedef struct {
    u8 pad0[0x24];
    void (*release)(void *);
    u8 pad28[0x14];
    void *context;
} ReleaseNode;

/* localdecomp:start peer_free_codec */
/* peer_free_codec: Run the release hook for node and free the codec allocation. */
void peer_free_codec(ReleaseNode *node) {
    if (node) {
        if (node->release) {
            node->release(node->context);
        }
        dme_heap_free(&node);
    }
}
/* localdecomp:end peer_free_codec */

typedef struct {
    u8 pad00[0x20];
    void (*reset)(void *handle);
    u8 pad24[12];
    s32 rawUsed;
    s32 codedUsed;
    u32 stats;
    void *handle;
} PeerEndpoint;

/* localdecomp:start peer_reset_codec */
/* peer_reset_codec: Reset the codec context and both fill counts. Return 0 or -1 for a missing
 * codec or handle. */
s32 peer_reset_codec(PeerEndpoint *codec) {
    if (!codec || !codec->handle) {
        return -1;
    }
    if (codec->reset) {
        codec->reset(codec->handle);
    }
    codec->rawUsed = 0;
    codec->codedUsed = 0;
    return 0;
}
/* localdecomp:end peer_reset_codec */

/* localdecomp:start peer_codec_type */
/* peer_codec_type: Return the stream type of codec. */
s32 peer_codec_type(void *codec) {
    return *(s32 *)((u8 *)codec + 0x0);
}
/* localdecomp:end peer_codec_type */

/* localdecomp:start peer_codec_mode */
/* peer_codec_mode: Return the direction of codec for pool selection. */
s32 peer_codec_mode(void *codec) {
    return *(s32 *)((u8 *)codec + 0x4);
}
/* localdecomp:end peer_codec_mode */

/* localdecomp:start peer_coded_frame_size */
/* peer_coded_frame_size: Return the encoded frame size of codec in bytes. */
s32 peer_coded_frame_size(void *codec) {
    return *(s32 *)((u8 *)codec + 0xC);
}
/* localdecomp:end peer_coded_frame_size */

/* localdecomp:start peer_encode_audio */
typedef struct {
    u8 pad00[8];
    s32 inFrame;
    s32 outFrame;
    u8 pad10[0x18];
    s32 (*encode)(void *state, u8 *in, u8 *out);
    u8 pad2c[4];
    s32 inUsed;
    s32 outUsed;
    u32 *stats;
    void *state;
    u8 out[0x1E0];
    u8 in[0x800];
} Codec_1785E8;

extern void *func_0011D380(void *dst, const void *src, u32 size);
extern void *func_0011D430(void *dst, const void *src, u32 size);
extern void peer_start_codec_timer(void);
extern u32 peer_codec_elapsed(void);
extern void peer_count_encode(u32 *stats, u32 count, u32 bytes);

/* peer_encode_audio: Buffer inLen bytes from in on stream. Encode full frames into out up to
 * outLen and retain leftover input and output for the next call. Return bytes written. */
s32 peer_encode_audio(void *stream, u8 *in, s32 inLen, u8 *out, s32 outLen) {
    Codec_1785E8 *codec = stream;
    s32 total = 0;
    s32 chunk;
    s32 consumed;

    /* Unframed streams copy bytes directly and retain excess input. */
    if (codec->inFrame == 0) {
        while (inLen > 0 || outLen > 0) {
            if (outLen <= 0) {
                chunk = 0x800 - codec->inUsed;
                if (inLen < chunk) {
                    chunk = inLen;
                }
                if (chunk <= 0) {
                    goto done;
                }
                func_0011D380(codec->in + codec->inUsed, in, chunk);
                codec->inUsed += chunk;
                break;
            } else {
                if (codec->inUsed > 0) {
                    chunk = codec->inUsed;
                    if (outLen < chunk) {
                        chunk = outLen;
                    }
                    func_0011D380(out, codec->in, chunk);
                    codec->inUsed -= chunk;
                    out += chunk;
                    outLen -= chunk;
                    total += chunk;
                    if (codec->inUsed > 0) {
                        func_0011D430(codec->in, codec->in + chunk, codec->inUsed);
                    }
                } else {
                    if (inLen <= 0) {
                        goto done;
                    }
                    chunk = outLen < inLen ? outLen : inLen;
                    func_0011D380(out, in, chunk);
                    in += chunk;
                    out += chunk;
                    outLen -= chunk;
                    inLen -= chunk;
                    total += chunk;
                }
            }
        }
        goto done;
    }
    if (outLen > 0x1E0) {
        outLen = 0x1E0;
    }
    while (inLen > 0 || outLen >= codec->outFrame) {
        if (inLen > 0 && codec->inUsed < 0x800) {
            chunk = 0x800 - codec->inUsed;
            if (inLen < chunk) {
                chunk = inLen;
            }
            func_0011D380(codec->in + codec->inUsed, in, chunk);
            in += chunk;
            inLen -= chunk;
            codec->inUsed += chunk;
        } else if (outLen >= codec->outFrame && outLen < codec->outUsed + codec->outFrame) {
            chunk = codec->outUsed;
            while (outLen < chunk) {
                chunk -= codec->outFrame;
            }
            func_0011D380(out, codec->out, chunk);
            out += chunk;
            outLen -= chunk;
            total += chunk;
            codec->outUsed -= chunk;
            if (codec->outUsed > 0) {
                func_0011D430(codec->out, codec->out + chunk, codec->outUsed);
            }
        } else {
            consumed = 0;
            while (codec->inUsed - consumed >= codec->inFrame && codec->outUsed + codec->outFrame <= 0x1E0) {
                peer_start_codec_timer();
                codec->encode(codec->state, codec->in + consumed, codec->out + codec->outUsed);
                peer_count_encode(codec->stats, codec->inFrame, peer_codec_elapsed());
                codec->outUsed += codec->outFrame;
                consumed += codec->inFrame;
            }
            if (consumed <= 0) {
                goto done;
            }
            codec->inUsed -= consumed;
            if (codec->inUsed > 0) {
                func_0011D430(codec->in, codec->in + consumed, codec->inUsed);
            }
        }
    }
done:
    return total;
}
/* localdecomp:end peer_encode_audio */

/* localdecomp:start peer_decode_frames */
/* The frame codec state as func_00178960 reads it: the frame sizes, the decode entry, the
   bytes waiting in each buffer, the stats and the 480-byte input / 2048-byte output buffers. */
typedef struct {
    u8 pad00[8];
    s32 outFrame;
    s32 inFrame;
    u8 pad10[0x1C];
    s32 (*decode)(void *state, u8 *in, u8 *out);
    s32 outFill;
    s32 inFill;
    u32 *stats;
    void *state;
    u8 inBuf[0x1E0];
    u8 outBuf[0x800];
} Codec_178960;

extern void peer_count_decode(u32 *stats, u32 count, u32 bytes);

/* peer_decode_frames: Decode srcLen bytes of src through binding into dst up to dstLen. Return
 * output bytes and retain surplus frames. */
s32 peer_decode_frames(void *binding, u8 *src, s32 srcLen, u8 *dst, s32 dstLen) {
    Codec_178960 *codec = binding;
    s32 total = 0;
    s32 outFrame = codec->outFrame;
    s32 inFrame = codec->inFrame;
    s32 n;

    /* A zero frame size selects direct copying. */
    if (outFrame == 0) {
        outFrame = 0x800;
        while (srcLen > 0 || dstLen > 0) {
            if (dstLen <= 0) {
                n = outFrame - codec->outFill;
                if (srcLen < n) {
                    n = srcLen;
                }
                if (n > 0) {
                    func_0011D380(codec->outBuf + codec->outFill, src, n);
                    codec->outFill += n;
                }
                break;
            }
            if (codec->outFill > 0) {
                n = codec->outFill;
                if (dstLen < n) {
                    n = dstLen;
                }
                func_0011D380(dst, codec->outBuf, n);
                codec->outFill -= n;
                dst += n;
                total += n;
                dstLen -= n;
                if (codec->outFill > 0) {
                    func_0011D430(codec->outBuf, codec->outBuf + n, codec->outFill);
                }
            } else {
                if (srcLen <= 0) {
                    return total;
                }
                n = dstLen < srcLen ? dstLen : srcLen;
                func_0011D380(dst, src, n);
                dst += n;
                src += n;
                dstLen -= n;
                srcLen -= n;
                total += n;
            }
        }
        return total;
    }
    if (dstLen > 0 && codec->outFill > 0) {
        n = codec->outFill;
        if (dstLen < n) {
            n = dstLen;
        }
        func_0011D380(dst, codec->outBuf, n);
        dst += n;
        dstLen -= n;
        codec->outFill -= n;
        total += n;
        if (codec->outFill > 0) {
            func_0011D430(codec->outBuf, codec->outBuf + total, codec->outFill);
        }
    }
    while (codec->inFill >= inFrame) {
        if (dstLen >= outFrame) {
            peer_start_codec_timer();
            codec->decode(codec->state, codec->inBuf, dst);
            dst += outFrame;
            dstLen -= outFrame;
            n = peer_codec_elapsed();
            total += outFrame;
            peer_count_decode(codec->stats, outFrame, n);
            codec->inFill -= inFrame;
            if (codec->inFill > 0) {
                func_0011D430(codec->inBuf, codec->inBuf + inFrame, codec->inFill);
            }
        } else {
            if (codec->outFill + outFrame > 0x800) {
                break;
            }
            peer_start_codec_timer();
            codec->decode(codec->state, codec->inBuf, codec->outBuf + codec->outFill);
            peer_count_decode(codec->stats, outFrame, peer_codec_elapsed());
            codec->outFill += outFrame;
            codec->inFill -= inFrame;
            if (codec->inFill > 0) {
                func_0011D430(codec->inBuf, codec->inBuf + inFrame, codec->inFill);
            }
        }
    }
    while (srcLen > 0) {
        if (dstLen >= outFrame) {
            srcLen -= inFrame;
            peer_start_codec_timer();
            codec->decode(codec->state, src, dst);
            dst += outFrame;
            dstLen -= outFrame;
            peer_count_decode(codec->stats, outFrame, peer_codec_elapsed());
            src += inFrame;
            total += outFrame;
        } else {
            if (codec->outFill + outFrame <= 0x800) {
                srcLen -= inFrame;
                peer_start_codec_timer();
                codec->decode(codec->state, src, codec->outBuf + codec->outFill);
                src += inFrame;
                peer_count_decode(codec->stats, outFrame, peer_codec_elapsed());
                codec->outFill += outFrame;
            } else {
                if (codec->inFill + inFrame > 0x1E0) {
                    break;
                }
                if (srcLen < inFrame) {
                    break;
                }
                srcLen -= inFrame;
                func_0011D380(codec->inBuf + codec->inFill, src, inFrame);
                src += inFrame;
                codec->inFill += inFrame;
            }
        }
    }
    return total;
}
/* localdecomp:end peer_decode_frames */

extern u32 peer_raw_handle_counter;

/* localdecomp:start peer_next_raw_handle */
/* peer_next_raw_handle: Return a new counter value as the context for a pass-through codec. */
u32 peer_next_raw_handle(void) {
    return ++peer_raw_handle_counter;
}
/* localdecomp:end peer_next_raw_handle */

/* localdecomp:start peer_release_raw */
/* peer_release_raw: No cleanup is needed for a pass-through handle. */
void peer_release_raw(void) {
}
/* localdecomp:end peer_release_raw */


/* localdecomp:start peer_reset_raw */
/* peer_reset_raw: No codec history needs resetting for a pass-through stream. */
void peer_reset_raw(void) {
}
/* localdecomp:end peer_reset_raw */

/* localdecomp:start peer_encode_raw_stub */
/* peer_encode_raw_stub: Return 0 because unframed sends copy input outside the encoder. */
s32 peer_encode_raw_stub(void) {
    return 0;
}
/* localdecomp:end peer_encode_raw_stub */

/* localdecomp:start peer_decode_raw_stub */
/* peer_decode_raw_stub: Return 0 because unframed receives bypass the decoder. */
s32 peer_decode_raw_stub(void) {
    return 0;
}
/* localdecomp:end peer_decode_raw_stub */
