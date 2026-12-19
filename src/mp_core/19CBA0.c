#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern struct VoiceCodec *func_0019CBA8(void);
extern void func_0019CE60(struct VoiceCodec *);
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_0019CBA0(void);
/* --- end of declarations from other files --- */

typedef struct VoiceCodec {
    VoiceHandle *encoder;
    DecoderHandle *decoder[3];
    VoiceBuffer input;
    VoiceBuffer output[3];
} VoiceCodec;

typedef struct {
    u8 data[8];
} VoicePacket;

extern VoicePacket D_0023EE60[3][128];
extern u8 D_002406E0[];


extern s16 D_0023FCE0[];
extern s16 D_0023FA60[];
extern VoiceCodec D_0023FF60;
extern u8 D_00240710[] __attribute__((section(".sdata")));
extern u8 D_002406F0[];
extern u8 D_002406FA[];
extern u8 D_00240704[];
extern char D_002417B8[];
extern char D_002417D8[];
extern char D_002417F8[];
extern char D_00241820[];
extern char D_00241848[];
extern char D_00241870[];
extern char D_00241898[];
extern void *func_0011D534(void *, s32, s32);
extern void func_00118E98(const char *, s32, const char *);
extern s32 func_0018DE58(CodecInfo *);
extern s32 func_00184950(s32);
extern s32 func_0018E258(DecoderHandle **, DecoderHandle **, DecoderHandle **);
extern s32 func_0018BA50(VoiceHandle **);
extern s32 func_00189FE8(VoiceHandle *);
extern void func_0019D210(VoiceHandle *);

extern s32 func_0018A098(VoiceHandle *);
extern s32 func_0018E458(DecoderHandle **, DecoderHandle **, DecoderHandle **);
extern s32 func_0018BB80(VoiceHandle **);

/* localdecomp:start func_0019CBA0 */
void func_0019CBA0(void)
{
}
/* localdecomp:end func_0019CBA0 */

/* localdecomp:start func_0019CBA8 */
VoiceCodec *func_0019CBA8(void)
{
    CodecInfo info;
    VoiceCodec *codec = &D_0023FF60;
    long bits;
    s32 packetSize;
    s32 i;

    if (codec) {
        func_0011D534(codec, 0, sizeof(*codec));
        codec->encoder = 0;
        codec->decoder[0] = 0;
        codec->decoder[1] = 0;
        codec->decoder[2] = 0;
        func_0018DE58(&info);
        bits = info.bits;
        /* Round up the bit count before adding two bytes of framing. */
        packetSize = bits >> 3;
        if (bits & 7) {
            packetSize++;
        }

        codec->input.samples = D_0023FCE0;
        if (!codec->input.samples) {
            func_00118E98(D_002417B8, 475, D_002417D8);
        }
        func_0011D534(codec->input.samples, 0, info.samples * 2);
        codec->input.sampleCount = info.samples;
        codec->input.packet = D_00240710;
        if (!codec->input.packet) {
            func_00118E98(D_002417B8, 481, D_002417F8);
        }
        packetSize += 2;
        func_0011D534(codec->input.packet, 0, packetSize);
        codec->input.capacity = packetSize;
        codec->input.used = 0;
        codec->input.field10 = 0;
        codec->input.field12 = 0;
        codec->input.field14 = 0;

        codec->output[0].samples = D_0023FA60;
        if (!codec->output[0].samples) {
            func_00118E98(D_002417B8, 495, D_00241820);
        }
        func_0011D534(codec->output[0].samples, 0, info.samples * 2);

        codec->output[0].packet = D_002406F0;
        if (!codec->output[0].packet) {
            func_00118E98(D_002417B8, 501, D_00241848);
        }
        func_0011D534(codec->output[0].packet, 0, packetSize);
        codec->output[0].capacity = packetSize;
        codec->output[0].used = 0;
        codec->output[0].field10 = 0;
        codec->output[0].field12 = 0;
        codec->output[0].field14 = 0;

        codec->output[1].samples = codec->output[0].samples;
        codec->output[1].packet = D_002406FA;
        if (!codec->output[1].packet) {
            func_00118E98(D_002417B8, 519, D_00241870);
        }
        func_0011D534(codec->output[1].packet, 0, packetSize);
        codec->output[1].capacity = packetSize;
        codec->output[1].used = 0;
        codec->output[1].field10 = 0;
        codec->output[1].field12 = 0;
        codec->output[1].field14 = 0;

        codec->output[2].samples = codec->output[0].samples;
        codec->output[2].packet = D_00240704;
        if (!codec->output[2].packet) {
            func_00118E98(D_002417B8, 535, D_00241898);
        }
        func_0011D534(codec->output[2].packet, 0, packetSize);
        codec->output[2].capacity = packetSize;
        codec->output[2].used = 0;
        codec->output[2].field10 = 0;
        codec->output[2].field12 = 0;
        codec->output[2].field14 = 0;

        func_00184950(4);
        func_0018E258(&codec->decoder[0], &codec->decoder[1], &codec->decoder[2]);
        func_0018BA50(&codec->encoder);
        for (i = 0; i < 3; i++) {
            func_0011D534(D_0023EE60[i], 0, sizeof(D_0023EE60[i]));
            D_002406E0[i] = 0;
        }
        func_00189FE8(codec->encoder);
        func_0019D210(codec->encoder);
    }
    return codec;
}
/* localdecomp:end func_0019CBA8 */

/* localdecomp:start func_0019CE60 */
void func_0019CE60(VoiceCodec *codec)
{
    if (codec) {
        func_0018A098(codec->encoder);
        func_0018E458(&codec->decoder[0], &codec->decoder[1], &codec->decoder[2]);
        func_0018BB80(&codec->encoder);
    }
}
/* localdecomp:end func_0019CE60 */

LINKER_REMNANT("asm/mp_core/remnants", func_0019CEA8);
