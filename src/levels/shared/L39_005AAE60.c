#include "common.h"

/* localdecomp:start func_L39_005AAE60 */
/* from rac2-decomp's func_L00_00310D30 */
typedef union Frame_005AAE60 {
    u32 word;
    u8 *ptr;
    f32 *duration;
} Frame_005AAE60;
typedef struct Track_005AAE60 {
    u8 pad00[0x10];
    u8 frames;
    u8 pad11[2];
    u8 extra;
    u8 pad14[8];
    Frame_005AAE60 data[1];
} Track_005AAE60;
typedef struct Model_005AAE60 {
    u8 pad00[8];
    u8 joints;
    u8 pad09[0x3f];
    Track_005AAE60 *tracks[1];
} Model_005AAE60;
typedef struct State_005AAE60 {
    s16 index, count;
    u8 mode, events, currentPacked, nextPacked;
    char pad08[8];
    char *output;
    Model_005AAE60 *model;
    char pad18[8];
    u8 currentFrame, nextFrame, currentTrack, nextTrack;
    f32 phase, rate, frameScale;
    char pad30[8];
    u8 *currentData, *nextData;
} State_005AAE60;
extern void func_L39_005AB330(State_005AAE60 *, int, int, u8 *);
extern void func_L01_0043C8F8(u8 *, u32, u8 *, int);
extern int func_001264E0(int);
extern void func_L01_0043E8D0(State_005AAE60 *);
extern void func_L01_00441658(char *, int, int, f32);
/* Advances one animation layer by a frame: steps the blend phase through keyframes, unpacks the
   current and next ones and builds the pose. When current_track is 0xFF it blends the previous
   pose towards the next keyframe instead. */
void func_L39_005AAE60(void *unused, State_005AAE60 *layer)
{
    u32 keyframe;
    s16 duration;
    f32 step;
    layer->events = 0;
    {
        step = layer->rate * layer->frameScale;
        if (step != 0.0f) {
            layer->phase += step;
            if (layer->phase > 0.99f && layer->phase < 1.01f)
                layer->phase = 1.0f;
            while (layer->phase >= 1.0f) {
                Track_005AAE60 *nextTrack, *track;
                /* Event bit 1: a new keyframe was reached; bit 2: the sequence wrapped. */
                layer->events |= 1;
                layer->currentFrame = layer->nextFrame;
                if (layer->nextPacked && !layer->currentPacked)
                    layer->currentData = layer->nextData;
                layer->currentPacked = layer->nextPacked;
                layer->currentTrack = layer->nextTrack;
                layer->nextFrame++;
                nextTrack = layer->model->tracks[layer->nextTrack];
                if (layer->nextFrame >= nextTrack->frames) {
                    layer->nextFrame = 0;
                    layer->events |= 2;
                }
                layer->phase = (layer->phase - 1.0f) / layer->frameScale;
                track = layer->model->tracks[layer->currentTrack];
                if (track->extra == 0xFF) {
                    layer->frameScale = *track->data[layer->currentFrame].duration;
                } else {
                    keyframe = track->data[layer->currentFrame].word;
                    duration = *(s16 *)(keyframe & 0x0FFFFFFF);
                    if (duration == 0)
                        layer->frameScale = 0.0f;
                    else
                        layer->frameScale = 1.0f / duration;
                }
                layer->phase = layer->phase * layer->frameScale;
            }
        }
    }
    if (layer->nextPacked) {
        func_L39_005AB330(layer, layer->nextTrack, layer->nextFrame, layer->nextData);
    } else {
        Track_005AAE60 *track = layer->model->tracks[layer->nextTrack];
        if (track->extra == 0xFF) {
            layer->nextData = track->data[layer->nextFrame].ptr;
        } else {
            func_L01_0043C8F8((u8 *)(track->data + track->frames) + track->extra * 4,
                track->data[layer->nextFrame].word, layer->nextData, layer->model->joints);
            func_001264E0(0);
        }
    }
    if (layer->currentTrack == 0xFF) {
        f32 phase = layer->phase;
        f32 ratio = step / (1.0f - (phase - step));
        char *output = layer->output;
        u8 *cur = layer->currentData;
        layer->phase = 0.0f;
        layer->output = 0;
        layer->currentData = layer->nextData;
        func_L01_0043E8D0(layer);
        layer->phase = phase;
        layer->currentData = cur;
        layer->output = output;
        func_L01_00441658(output, 0x70000000, layer->count, ratio);
    } else {
        if (layer->currentPacked) {
            func_L39_005AB330(layer, layer->currentTrack, layer->currentFrame, layer->currentData);
        } else {
            Track_005AAE60 *track = layer->model->tracks[layer->currentTrack];
            if (track->extra == 0xFF) {
                layer->currentData = track->data[layer->currentFrame].ptr;
            } else {
                func_L01_0043C8F8((u8 *)(track->data + track->frames) + track->extra * 4,
                    track->data[layer->currentFrame].word, layer->currentData, layer->model->joints);
                func_001264E0(0);
            }
        }
        func_L01_0043E8D0(layer);
    }
    layer->mode = 2;
}
/* localdecomp:end func_L39_005AAE60 */
