#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_0024078C;
extern s32 func_00184978(void *);
extern s32 func_00184988(void *);
extern s32 func_0018ADB0(const s16 *, VoiceEncoder *, f32 *);
extern void func_00185628(s32 *, QuantizerState *, f32 *);
extern void func_001885F8(s32 *, u8 *, u16 *, u8 *, s32, u16);

/* localdecomp:start func_0018B8F8 */
s32 func_0018B8F8(VoiceHandle *handle, VoiceBuffer *buffer)
{
    f32 frame[17];
    s32 codes[17];

    if (!buffer) {
        return 6170;
    }
    if (!buffer->packet) {
        return 6130;
    }
    if (!buffer->samples) {
        return 6125;
    }
    if (buffer->used >= buffer->capacity) {
        return 6145;
    }
    if (buffer->field12 >= buffer->capacity) {
        return 6150;
    }
    if (buffer->field10 >= 8) {
        return 6135;
    }
    if (buffer->field14 >= 8) {
        return 6140;
    }
    if (!handle || handle->magic != 0xFACE) {
        return 6100;
    }
    if (handle->type != 10) {
        return 6110;
    }
    if (D_0024078C == 3) {
        func_00184978(handle);
    }
    func_0018ADB0(buffer->samples, handle->channel, frame);
    func_00185628(codes, (QuantizerState *)handle->channel, frame);
    func_001885F8(codes, buffer->packet, &buffer->field12, &buffer->field14, buffer->capacity, 0);
    if (D_0024078C == 3) {
        func_00184988(handle);
    }
    return 0;
}
/* localdecomp:end func_0018B8F8 */

extern s32 func_00184F08(s32);
extern s32 func_0011E718(const char *, ...);
extern const char D_002409A8[];
extern const char D_001C06E0[];
extern void *(*D_00240780)(s32, s32);
extern u16 D_00240788;

extern s32 func_0018AF98(VoiceEncoder **, void *);
extern s32 func_0018BB80(VoiceHandle **);

/* localdecomp:start func_0018BA50 */
s32 func_0018BA50(VoiceHandle **out)
{
    VoiceHandle *handle;
    s32 status;

    if (!out) {
        return 6170;
    }
    *out = 0;
    status = func_00184F08(0);
    if (status == 1) {
        func_0011E718(D_002409A8);
        return 6501;
    }
    if (status == -1) {
        func_0011E718(D_001C06E0);
        return 6501;
    }
    handle = D_00240780(1, sizeof(*handle));
    if (!handle) {
        return 6000;
    }
    *out = handle;
    handle->type = 10;
    handle->magic = 0xFACE;
    handle->version = 100;
    handle->flags = 3000;
    if (D_0024078C == 3) {
        handle->work = D_00240780(4096, 1);
        if (!handle->work) {
            return 6000;
        }
        handle->scratch = D_00240780(4096, 1);
        if (!handle->scratch) {
            return 6000;
        }
    }
    if (func_0018AF98(&handle->channel, handle->context)) {
        func_0018BB80(out);
        return 6000;
    }
    D_00240788++;
    return 0;
}
/* localdecomp:end func_0018BA50 */

extern void (*D_00240784)(void *);
extern s32 func_0018B0D8(VoiceEncoder **);

/* localdecomp:start func_0018BB80 */
s32 func_0018BB80(VoiceHandle **out)
{
    VoiceHandle *handle;

    if (!out) {
        return 6170;
    }
    if (!*out || (*out)->magic != 0xFACE) {
        return 6100;
    }
    if ((*out)->type != 10) {
        return 6115;
    }
    D_00240788--;
    handle = *out;
    handle->magic = 0;
    func_0018B0D8(&handle->channel);
    if (handle->work) {
        D_00240784(handle->work);
        handle->work = 0;
    }
    if (handle->scratch) {
        D_00240784(handle->scratch);
        handle->scratch = 0;
    }
    if (handle) {
        D_00240784(handle);
    }
    *out = 0;
    return 0;
}
/* localdecomp:end func_0018BB80 */
