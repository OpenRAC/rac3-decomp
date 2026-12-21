#include "structs/mp_voice_encoder.h"
#include "structs/mp_voice_network.h"
#include "structs/mp_net_voice.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern struct VoiceCodec *voice_open_network_codec(void);
extern void voice_close_network_codec(struct VoiceCodec *);
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void voice_clear_decoder_queues(void);
extern s32 voice_encode_capture_frame(s32 encoder, VoiceFrame *frame, u8 *dst, s16 *active);
extern s32 voice_mix_ready(void);
extern s32 voice_mix_network_frame(s32 decoder, u8 *frame);
extern s32 voice_queue_packet(s32 decoder, u8 *data);
extern void voice_poll_complete_stub(void);
/* --- end of declarations from other files --- */

extern VoicePacket voice_packet_queues[3][128];
extern u8 voice_packet_counts[];

extern s16 voice_encoder_samples[];
extern s16 voice_mixed_samples[];
extern VoiceCodec voice_network_codec_storage;
extern u8 voice_encoder_packet[] __attribute__((section(".sdata")));
extern u8 voice_decoder_packet_a[];
extern u8 voice_decoder_packet_b[];
extern u8 voice_decoder_packet_c[];
extern char voice_codec_assert_source[];
extern char voice_input_samples_assert[];
extern char voice_input_packet_assert[];
extern char voice_output_samples_assert[];
extern char voice_first_packet_assert[];
extern char voice_second_packet_assert[];
extern char voice_third_packet_assert[];
extern void *func_0011D534(void *, s32, s32);
extern void assert_failed(const char *, s32, const char *);
extern s32 voice_describe_codec(CodecInfo *);
extern s32 voice_select_vu_mode(s32);
extern s32 voice_create_decoders(DecoderHandle **, DecoderHandle **, DecoderHandle **);
extern s32 voice_open_encoder(VoiceHandle **);
extern s32 voice_create_activity(VoiceHandle *);
extern void voice_configure_activity(VoiceHandle *);

extern s32 voice_free_activity(VoiceHandle *);
extern s32 voice_destroy_decoders(DecoderHandle **, DecoderHandle **, DecoderHandle **);
extern s32 voice_close_encoder(VoiceHandle **);

/* localdecomp:start voice_poll_complete_stub */
/* voice_poll_complete_stub: Empty completion hook paired with the voice program reset before a
 * DME poll. */
void voice_poll_complete_stub(void)
{
}
/* localdecomp:end voice_poll_complete_stub */

/* localdecomp:start voice_open_network_codec */
/* voice_open_network_codec: Initialize the shared microphone encoder, three decoders and their
 * packet queues. Set up activity detection and return the shared codec. */
VoiceCodec *voice_open_network_codec(void)
{
    CodecInfo info;
    VoiceCodec *codec = &voice_network_codec_storage;
    long bits;
    s32 packetSize;
    s32 decoderIndex;

    if (codec) {
        func_0011D534(codec, 0, sizeof(*codec));
        codec->encoder = 0;
        codec->decoder[0] = 0;
        codec->decoder[1] = 0;
        codec->decoder[2] = 0;
        voice_describe_codec(&info);
        bits = info.bits;
        /* Round up the bit count before adding two bytes of framing. */
        packetSize = bits >> 3;
        if (bits & 7) {
            packetSize++;
        }

        codec->input.samples = voice_encoder_samples;
        if (!codec->input.samples) {
            assert_failed(voice_codec_assert_source, 475, voice_input_samples_assert);
        }
        func_0011D534(codec->input.samples, 0, info.samples * 2);
        codec->input.sampleCount = info.samples;
        codec->input.packet = voice_encoder_packet;
        if (!codec->input.packet) {
            assert_failed(voice_codec_assert_source, 481, voice_input_packet_assert);
        }
        packetSize += 2;
        func_0011D534(codec->input.packet, 0, packetSize);
        codec->input.capacity = packetSize;
        codec->input.used = 0;
        codec->input.field10 = 0;
        codec->input.field12 = 0;
        codec->input.field14 = 0;

        codec->output[0].samples = voice_mixed_samples;
        if (!codec->output[0].samples) {
            assert_failed(voice_codec_assert_source, 495, voice_output_samples_assert);
        }
        func_0011D534(codec->output[0].samples, 0, info.samples * 2);

        codec->output[0].packet = voice_decoder_packet_a;
        if (!codec->output[0].packet) {
            assert_failed(voice_codec_assert_source, 501, voice_first_packet_assert);
        }
        func_0011D534(codec->output[0].packet, 0, packetSize);
        codec->output[0].capacity = packetSize;
        codec->output[0].used = 0;
        codec->output[0].field10 = 0;
        codec->output[0].field12 = 0;
        codec->output[0].field14 = 0;

        /* All three decoders mix into the same PCM buffer. */
        codec->output[1].samples = codec->output[0].samples;
        codec->output[1].packet = voice_decoder_packet_b;
        if (!codec->output[1].packet) {
            assert_failed(voice_codec_assert_source, 519, voice_second_packet_assert);
        }
        func_0011D534(codec->output[1].packet, 0, packetSize);
        codec->output[1].capacity = packetSize;
        codec->output[1].used = 0;
        codec->output[1].field10 = 0;
        codec->output[1].field12 = 0;
        codec->output[1].field14 = 0;

        codec->output[2].samples = codec->output[0].samples;
        codec->output[2].packet = voice_decoder_packet_c;
        if (!codec->output[2].packet) {
            assert_failed(voice_codec_assert_source, 535, voice_third_packet_assert);
        }
        func_0011D534(codec->output[2].packet, 0, packetSize);
        codec->output[2].capacity = packetSize;
        codec->output[2].used = 0;
        codec->output[2].field10 = 0;
        codec->output[2].field12 = 0;
        codec->output[2].field14 = 0;

        voice_select_vu_mode(4);
        voice_create_decoders(&codec->decoder[0], &codec->decoder[1], &codec->decoder[2]);
        voice_open_encoder(&codec->encoder);
        for (decoderIndex = 0; decoderIndex < 3; decoderIndex++) {
            func_0011D534(voice_packet_queues[decoderIndex], 0, sizeof(voice_packet_queues[decoderIndex]));
            voice_packet_counts[decoderIndex] = 0;
        }
        voice_create_activity(codec->encoder);
        voice_configure_activity(codec->encoder);
    }
    return codec;
}
/* localdecomp:end voice_open_network_codec */

/* localdecomp:start voice_close_network_codec */
/* voice_close_network_codec: Release the activity detector and decoder and encoder handles owned
 * by codec when present. */
void voice_close_network_codec(VoiceCodec *codec)
{
    if (codec) {
        voice_free_activity(codec->encoder);
        voice_destroy_decoders(&codec->decoder[0], &codec->decoder[1], &codec->decoder[2]);
        voice_close_encoder(&codec->encoder);
    }
}
/* localdecomp:end voice_close_network_codec */

LINKER_REMNANT("asm/mp_core/remnants", func_0019CEA8);

extern VoicePacket voice_packet_queues[3][128];
extern u8 voice_packet_counts[];
extern u8 voice_decoder_holds[] __attribute__((section(".sdata")));
/* Linker name of the first of the three decoder state words. */
extern s32 voice_decoder_active;
extern s32 voice_second_active[] __attribute__((section(".sdata")));
extern s32 voice_third_active[] __attribute__((section(".sdata")));
extern s32 net_vblanks[] __attribute__((section(".sdata")));
extern char voice_mix_error_text[];
extern void *func_0011D534(void *, s32, s32);
extern void *func_0011D430(void *, const void *, s32);
extern void *func_0011D380(void *, const void *, s32);
extern s32 func_0011E718(const char *, ...);
extern s32 voice_prepare_decoder_memory(DecoderHandle *, DecoderHandle *, DecoderHandle *);
extern s32 voice_decode_mix(DecoderHandle *, DecoderHandle *, DecoderHandle *, VoiceBuffer *, VoiceBuffer *, VoiceBuffer *);
extern s32 voice_get_synth_byte(DecoderHandle *, u8 *);
extern void voice_save_decoder_state(DecoderHandle *, DecoderHandle *, DecoderHandle *);
extern void voice_prepare_encoder_memory(void);
extern s32 voice_encode_frame(VoiceHandle *, VoiceBuffer *);
extern s32 voice_get_activity(VoiceHandle *, s16 *);
extern char voice_encode_error_text[];
extern char voice_activity_error_text[];

/* localdecomp:start voice_encode_capture_frame */
/* voice_encode_capture_frame: Use codecHandle to encode one captured frame into destination.
 * Write speech activity to active. Return eight bytes or 0 on encoding failure. */
s32 voice_encode_capture_frame(s32 codecHandle, VoiceFrame *frame, u8 *destination, s16 *active)
{
    VoiceCodec *codec = (VoiceCodec *)codecHandle;
    s32 status;

    voice_prepare_encoder_memory();
    func_0011D534(&codec->input, 0, sizeof(codec->input));
    codec->input.samples = (s16 *)frame;
    codec->input.packet = destination;
    codec->input.capacity = 9;
    status = voice_encode_frame(codec->encoder, &codec->input);
    if (status) {
        func_0011E718(voice_encode_error_text, status);
        return 0;
    }
    status = voice_get_activity(codec->encoder, active);
    if (status) {
        func_0011E718(voice_activity_error_text, status);
    }
    return 8;
}
/* localdecomp:end voice_encode_capture_frame */

/* localdecomp:start voice_mix_ready */
/* voice_mix_ready: Return 1 if an active decoder has data or a new decoder has buffered five
 * packets. Otherwise return 0. */
s32 voice_mix_ready(void)
{
    s32 decoder;

    for (decoder = 0; decoder < 3; decoder++) {
        if ((&voice_decoder_active)[decoder] == 1) {
            if (voice_packet_counts[decoder]) {
                return 1;
            }
        } else if (voice_packet_counts[decoder] >= 5) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end voice_mix_ready */

/* localdecomp:start voice_mix_network_frame */
/* voice_mix_network_frame: Mix up to three queued streams through codecHandle into frame. Return
 * the number of PCM bytes copied or 0 if no mix is ready or decoding fails. */
s32 voice_mix_network_frame(s32 codecHandle, u8 *frame)
{
    VoiceCodec *codec = (VoiceCodec *)codecHandle;
    u8 frameComplete;
    s32 bytesWritten = 0;
    s32 stream;
    s32 status;

    /* Each decoder consumes at most one eight-byte packet per pass. */
    if (!voice_mix_ready()) {
        return 0;
    }
    for (stream = 0; stream < 3; stream++) {
        /* Once mixing starts, a second stream may join with four packets. */
        if (voice_packet_counts[stream] >= 4 || (&voice_decoder_active)[stream] == 1) {
            if (!voice_packet_counts[stream]) {
                func_0011D534(codec->output[stream].packet, 0, sizeof(VoicePacket));
            } else {
                (&voice_decoder_active)[stream] = 1;
                /* Hold the decoder for four empty updates before releasing it. */
                voice_decoder_holds[stream] = 4;
                *(VoicePacket *)codec->output[stream].packet = voice_packet_queues[stream][0];
                voice_packet_counts[stream]--;
                func_0011D430(voice_packet_queues[stream], &voice_packet_queues[stream][1],
                              sizeof(voice_packet_queues[stream]) - sizeof(VoicePacket));
            }
        } else {
            func_0011D534(codec->output[stream].packet, 0, sizeof(VoicePacket));
        }
    }
    if (!voice_decoder_active && !voice_second_active[0] && !voice_third_active[0]) {
        return 0;
    }

    voice_prepare_decoder_memory(codec->decoder[0], codec->decoder[1], codec->decoder[2]);
    codec->output[0].used = 0;
    codec->output[1].used = 0;
    codec->output[2].used = 0;
    do {
        status = voice_decode_mix(codec->decoder[0], codec->decoder[1], codec->decoder[2],
                              &codec->output[0], &codec->output[1], &codec->output[2]);
        if (status) {
            func_0011E718(voice_mix_error_text, net_vblanks[0], status);
            return 0;
        }
        if (codec->output[0].sampleCount) {
            func_0011D380(frame + bytesWritten, codec->output[0].samples, codec->output[0].sampleCount * 2);
            bytesWritten += codec->output[0].sampleCount * 2;
        }
        voice_get_synth_byte(codec->decoder[0], &frameComplete);
    } while (!frameComplete);
    voice_save_decoder_state(codec->decoder[0], codec->decoder[1], codec->decoder[2]);
    return bytesWritten;
}
/* localdecomp:end voice_mix_network_frame */

extern u8 voice_packet_counts[];
extern VoicePacket voice_packet_queues_0019D210[];
extern VoicePacket voice_second_queue[];
extern VoicePacket voice_third_queue[];

extern u8 voice_decoder_holds_0019D210;
extern u8 voice_second_hold[] __attribute__((section(".sdata")));
extern u8 voice_third_hold[] __attribute__((section(".sdata")));
/* Linker name of the first of the three decoder state words. */
extern s32 voice_decoder_active;
extern s32 voice_second_active[] __attribute__((section(".sdata")));
extern s32 voice_third_active[] __attribute__((section(".sdata")));
extern s32 voice_set_hold(VoiceHandle *, u16);
extern s32 voice_set_sensitivity(VoiceHandle *, u16);

/* localdecomp:start voice_configure_activity */
/* voice_configure_activity: Apply the network voice hold value of 300 and sensitivity of 160 to
 * encoder. */
void voice_configure_activity(VoiceHandle *encoder)
{
    voice_set_hold(encoder, 300);
    voice_set_sensitivity(encoder, 160);
}
/* localdecomp:end voice_configure_activity */

/* localdecomp:start voice_queue_packet */
/* voice_queue_packet: Append one eight-byte packet from data to decoder 0, 1 or 2. Return 8 on
 * acceptance or 0 for an invalid decoder or a count above 128. */
s32 voice_queue_packet(s32 decoder, u8 *data)
{
    /* The PAL test includes a count of 128. Keep its exact comparison. */
    switch (decoder) {
    case 0:
        if (voice_packet_counts[0] <= 128) {
            voice_packet_queues_0019D210[voice_packet_counts[0]] = *(VoicePacket *)data;
            voice_packet_counts[0]++;
            return 8;
        }
        return 0;
    case 1:
        if (voice_packet_counts[1] <= 128) {
            voice_second_queue[voice_packet_counts[1]] = *(VoicePacket *)data;
            voice_packet_counts[1]++;
            return 8;
        }
        return 0;
    case 2:
        if (voice_packet_counts[2] <= 128) {
            voice_third_queue[voice_packet_counts[2]] = *(VoicePacket *)data;
            voice_packet_counts[2]++;
            return 8;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end voice_queue_packet */

/* localdecomp:start voice_clear_decoder_queues */
/* voice_clear_decoder_queues: Reset all three decoder activity flags, packet counts and hold
 * counters. */
void voice_clear_decoder_queues(void)
{
    voice_decoder_active = 0;
    voice_packet_counts[0] = 0;
    voice_packet_counts[2] = 0;
    voice_packet_counts[1] = 0;
    voice_second_active[0] = 0;
    voice_third_active[0] = 0;
    voice_third_hold[0] = 0;
    voice_second_hold[0] = 0;
    voice_decoder_holds_0019D210 = 0;
}
/* localdecomp:end voice_clear_decoder_queues */
