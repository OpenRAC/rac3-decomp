#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005AAE60 */
/* from rac2-decomp's func_L00_00310D30 */
typedef union AnimKeyframeRef {
    u32 word;
    u8 *ptr;
    f32 *duration;
} AnimKeyframeRef;
typedef struct AnimSequenceData {
    u8 pad00[0x10];
    u8 frames;
    u8 pad11[2];
    u8 extra;
    u8 pad14[8];
    AnimKeyframeRef data[1];
} AnimSequenceData;
typedef struct AnimModelData {
    u8 pad00[8];
    u8 joints;
    u8 pad09[0x3f];
    AnimSequenceData *tracks[1];
} AnimModelData;
typedef struct AnimLayerPlayback {
    s16 index, count;
    u8 mode, events, currentPacked, nextPacked;
    char pad08[8];
    char *output;
    AnimModelData *model;
    char pad18[8];
    u8 currentFrame, nextFrame, currentTrack, nextTrack;
    f32 phase, rate, frameScale;
    char pad30[8];
    u8 *currentData, *nextData;
} AnimLayerPlayback;
extern void joint_layer_keyframe_expand(AnimLayerPlayback *, int, int, u8 *);
extern void anim_frame_unpack(u8 *, u32, u8 *, int);
extern int mp_flush_cache(int);
extern void moby_pose_build(AnimLayerPlayback *);
extern void anim_joint_poses_blend(char *, int, int, f32);
/* Advances one animation layer by a frame: steps the blend phase through keyframes, unpacks the
   current and next ones and builds the pose. When current_track is 0xFF it blends the previous
   pose towards the next keyframe instead. */
void moby_anim_layer_update_mp(void *unused, AnimLayerPlayback *layer)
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
                AnimSequenceData *nextTrack, *track;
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
        joint_layer_keyframe_expand(layer, layer->nextTrack, layer->nextFrame, layer->nextData);
    } else {
        AnimSequenceData *track = layer->model->tracks[layer->nextTrack];
        if (track->extra == 0xFF) {
            layer->nextData = track->data[layer->nextFrame].ptr;
        } else {
            anim_frame_unpack((u8 *)(track->data + track->frames) + track->extra * 4,
                track->data[layer->nextFrame].word, layer->nextData, layer->model->joints);
            mp_flush_cache(0);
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
        moby_pose_build(layer);
        layer->phase = phase;
        layer->currentData = cur;
        layer->output = output;
        anim_joint_poses_blend(output, 0x70000000, layer->count, ratio);
    } else {
        if (layer->currentPacked) {
            joint_layer_keyframe_expand(layer, layer->currentTrack, layer->currentFrame, layer->currentData);
        } else {
            AnimSequenceData *track = layer->model->tracks[layer->currentTrack];
            if (track->extra == 0xFF) {
                layer->currentData = track->data[layer->currentFrame].ptr;
            } else {
                anim_frame_unpack((u8 *)(track->data + track->frames) + track->extra * 4,
                    track->data[layer->currentFrame].word, layer->currentData, layer->model->joints);
                mp_flush_cache(0);
            }
        }
        moby_pose_build(layer);
    }
    layer->mode = 2;
}
/* localdecomp:end func_L39_005AAE60 */
