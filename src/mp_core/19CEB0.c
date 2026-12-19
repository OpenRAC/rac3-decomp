#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
typedef struct {
    u8 data[320];
} VoiceFrame;
extern s32 func_0019CEB0(s32 encoder, VoiceFrame *frame, u8 *dst, s16 *active);
extern s32 func_0019CF70(void);
extern s32 func_0019CFD0(s32 decoder, u8 *frame);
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
extern u8 D_002406E8[] __attribute__((section(".sdata")));
/* Linker name of the first of the three decoder state words. */
extern s32 D_002417A8;
extern s32 D_002417AC[] __attribute__((section(".sdata")));
extern s32 D_002417B0[] __attribute__((section(".sdata")));
extern s32 D_00241704[] __attribute__((section(".sdata")));
extern char D_002419A8[];
extern void *func_0011D534(void *, s32, s32);
extern void *func_0011D430(void *, const void *, s32);
extern void *func_0011D380(void *, const void *, s32);
extern s32 func_0011E718(const char *, ...);
extern s32 func_00184AB0(DecoderHandle *, DecoderHandle *, DecoderHandle *);
extern s32 func_0018DF38(DecoderHandle *, DecoderHandle *, DecoderHandle *, VoiceBuffer *, VoiceBuffer *, VoiceBuffer *);
extern s32 func_0018E608(DecoderHandle *, u8 *);
extern void func_00184B48(DecoderHandle *, DecoderHandle *, DecoderHandle *);
extern void func_00184A38(void);
extern s32 func_0018B8F8(VoiceHandle *, VoiceBuffer *);
extern s32 func_0018A1B8(VoiceHandle *, s16 *);
extern char D_00241960[];
extern char D_00241980[];

/* localdecomp:start func_0019CEB0 */
s32 func_0019CEB0(s32 encoder, VoiceFrame *frame, u8 *dst, s16 *active)
{
    VoiceCodec *codec = (VoiceCodec *)encoder;
    s32 status;

    func_00184A38();
    func_0011D534(&codec->input, 0, sizeof(codec->input));
    codec->input.samples = (s16 *)frame;
    codec->input.packet = dst;
    codec->input.capacity = 9;
    status = func_0018B8F8(codec->encoder, &codec->input);
    if (status) {
        func_0011E718(D_00241960, status);
        return 0;
    }
    status = func_0018A1B8(codec->encoder, active);
    if (status) {
        func_0011E718(D_00241980, status);
    }
    return 8;
}
/* localdecomp:end func_0019CEB0 */

/* localdecomp:start func_0019CF70 */
s32 func_0019CF70(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if ((&D_002417A8)[i] == 1) {
            if (D_002406E0[i]) {
                return 1;
            }
        } else if (D_002406E0[i] >= 5) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_0019CF70 */

/* localdecomp:start func_0019CFD0 */
s32 func_0019CFD0(s32 decoder, u8 *frame)
{
    VoiceCodec *codec = (VoiceCodec *)decoder;
    u8 done;
    s32 total = 0;
    s32 i;
    s32 status;

    /* Each decoder consumes at most one eight-byte packet per pass. */
    if (!func_0019CF70()) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (D_002406E0[i] >= 4 || (&D_002417A8)[i] == 1) {
            if (!D_002406E0[i]) {
                func_0011D534(codec->output[i].packet, 0, sizeof(VoicePacket));
            } else {
                (&D_002417A8)[i] = 1;
                D_002406E8[i] = 4;
                *(VoicePacket *)codec->output[i].packet = D_0023EE60[i][0];
                D_002406E0[i]--;
                func_0011D430(D_0023EE60[i], &D_0023EE60[i][1],
                              sizeof(D_0023EE60[i]) - sizeof(VoicePacket));
            }
        } else {
            func_0011D534(codec->output[i].packet, 0, sizeof(VoicePacket));
        }
    }
    if (!D_002417A8 && !D_002417AC[0] && !D_002417B0[0]) {
        return 0;
    }

    func_00184AB0(codec->decoder[0], codec->decoder[1], codec->decoder[2]);
    codec->output[0].used = 0;
    codec->output[1].used = 0;
    codec->output[2].used = 0;
    do {
        status = func_0018DF38(codec->decoder[0], codec->decoder[1], codec->decoder[2],
                              &codec->output[0], &codec->output[1], &codec->output[2]);
        if (status) {
            func_0011E718(D_002419A8, D_00241704[0], status);
            return 0;
        }
        if (codec->output[0].sampleCount) {
            func_0011D380(frame + total, codec->output[0].samples, codec->output[0].sampleCount * 2);
            total += codec->output[0].sampleCount * 2;
        }
        func_0018E608(codec->decoder[0], &done);
    } while (!done);
    func_00184B48(codec->decoder[0], codec->decoder[1], codec->decoder[2]);
    return total;
}
/* localdecomp:end func_0019CFD0 */
