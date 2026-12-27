#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_anim_layer_new.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_00439CB8 */

extern struct MobyAnimLayer moby_anim_layers[];

/* Takes one of the 16 animation layers for the moby's class point `point`, with `buffer` as its
   buffer, and links it into the moby's list. Returns 0 when all are in use. */
struct MobyAnimLayer *moby_anim_layer_new(struct Moby *moby, s32 point, s32 buffer) {
    s32 i;
    struct MobyAnimLayer *layer;
    u8 *point_data;

    for (i = 0; i < 16 && moby_anim_layers[i].used != 0; i++) {
    }
    if (i == 16) {
        return 0;
    }
    layer = &moby_anim_layers[i];
    layer->used = 2;
    *(s32 *)&layer->pose = buffer;
    layer->point = point;
    *(s32 *)&layer->pclass = (s32)moby->pclass;
    point_data = ((u8 * *)moby->pclass->points)[(s16)point + 1];
    layer->joint_count = point_data[2];
    layer->joints = point_data + (point_data[0] + 4);
    layer->next = moby->anim_layer;
    moby->anim_layer = layer;
    return layer;
}
/* localdecomp:end func_L01_00439CB8 */

/* localdecomp:start func_L01_00439D70 */
typedef struct N436C90 {
    u8 pad[28];
    struct N436C90 *next;
} N436C90;


extern void fill_words(void *, s32, s32);

/* Unlinks the layer at `*pp` from the moby, clears it and zeroes the pointer. */
void moby_anim_layer_free(struct Moby *moby, N436C90 **layer_ptr) {
    N436C90 *prev;

    if (*layer_ptr == 0) {
        return;
    }
    if (moby->anim_layer == *layer_ptr) {
        moby->anim_layer = (*layer_ptr)->next;
    } else {
        prev = moby->anim_layer;
        while (prev->next != 0 && prev->next != *layer_ptr) {
            prev = prev->next;
        }
        if (prev->next == *layer_ptr) {
            prev->next = (*layer_ptr)->next;
        }
    }
    fill_words(*layer_ptr, 0, 64);
    *layer_ptr = 0;
}
/* localdecomp:end func_L01_00439D70 */

/* localdecomp:start func_L01_00439E10 */
typedef struct {
    u8 pad0[0x13];
    u8 unk_13;
    u8 pad14[0x1C - 0x14];
    u8 *keys[1];
} MobyAnimSequence;
typedef struct {
    u8 pad0[0x8];
    u8 unk_08;
    u8 pad9[0x10 - 9];
    u8 count;
    u8 pad11[0x13 - 0x11];
    u8 pad13;
    u8 pad14[0x48 - 0x14];
    MobyAnimSequence *anims[1];
} MobyAnimClass;
typedef struct {
    u8 pad0[2];
    s16 id;
    u8 state;
    u8 flags;
    u8 prev_loops;
    u8 loops;
    u8 pad8[0x10 - 8];
    s32 unk_10;
    MobyAnimClass *cls;
    u8 pad18[0x20 - 0x18];
    u8 from_keyframe;
    u8 to_keyframe;
    u8 from_sequence;
    u8 to_sequence;
    f32 time;
    f32 blend;
    f32 blend_rate;
    u8 pad30[0x38 - 0x30];
    s32 from_buf;
    s32 to_buf;
} MobyAnimLayer;

extern void flush_cache_syscall(s32);
extern void moby_anim_layer_keyframe_of_00439E10(void *, s32, s32, s32);
extern void anim_frame_unpack(void *, void *, s32, s32);
extern void moby_pose_build(MobyAnimLayer *);
extern void anim_joint_poses_blend(s32, s32, s32, f32);

/* Advances the layer's keyframe time and fetches the keyframes it blends between. */
void moby_anim_layer_update(void *moby, void *layer_arg) {
    MobyAnimLayer *layer = layer_arg;
    f32 step;
    f32 t;
    f32 keep_time;
    f32 frac;
    s32 keep_w10;
    s32 keep_w38;
    s32 to_buf;
    u8 loops;
    MobyAnimSequence *anim;

    layer->flags = 0;
    step = layer->blend * layer->blend_rate;
    if (step != 0.0f) {
        t = layer->time + step;
        layer->time = t;
        if (0.99f < t && t < 1.01f) {
            layer->time = 1.0f;
        }
        if (layer->time >= 1.0f) {
            loops = layer->loops;
            do {
                MobyAnimSequence *a;
                layer->flags |= 1;
                layer->from_keyframe = layer->to_keyframe;
                if (loops != 0 && layer->prev_loops == 0) {
                    layer->from_buf = layer->to_buf;
                }
                layer->prev_loops = layer->loops;
                layer->from_sequence = layer->to_sequence;
                layer->to_keyframe = layer->to_keyframe + 1;
                if (layer->to_keyframe >= layer->cls->anims[layer->to_sequence]->pad0[0x10]) {
                    layer->flags |= 2;
                    layer->to_keyframe = 0;
                }
                layer->time = (layer->time - 1.0f) / layer->blend_rate;
                a = layer->cls->anims[layer->from_sequence];
                if (a->unk_13 == 0xFF) {
                    layer->blend_rate = *(f32 *)a->keys[layer->from_keyframe];
                } else {
                    s16 n = *(s16 *)((u32)a->keys[layer->from_keyframe] & 0xFFFFFFF);
                    if (n == 0) {
                        *(s32 *)&layer->blend_rate = 0;
                    } else {
                        layer->blend_rate = 1.0f / (f32)n;
                    }
                }
                layer->time = layer->time * layer->blend_rate;
            } while (layer->time >= 1.0f);
        }
    }
    if (layer->loops != 0) {
        moby_anim_layer_keyframe_of_00439E10(layer, layer->to_sequence, layer->to_keyframe, layer->to_buf);
    } else {
        anim = layer->cls->anims[layer->to_sequence];
        if (anim->unk_13 == 0xFF) {
            layer->to_buf = (s32)anim->keys[layer->to_keyframe];
        } else {
            anim_frame_unpack((u8 *)anim + 0x1C + ((MobyAnimClass *)anim)->count * 4 + anim->unk_13 * 4, anim->keys[layer->to_keyframe], layer->to_buf, layer->cls->unk_08);
            flush_cache_syscall(0);
        }
    }
    if (layer->from_sequence == 0xFF) {
        keep_time = layer->time;
        keep_w10 = layer->unk_10;
        to_buf = layer->to_buf;
        keep_w38 = layer->from_buf;
        frac = step / (1.0f - (keep_time - step));
        layer->time = 0;
        layer->unk_10 = 0;
        layer->from_buf = to_buf;
        moby_pose_build(layer);
        layer->time = keep_time;
        layer->from_buf = keep_w38;
        layer->unk_10 = keep_w10;
        anim_joint_poses_blend(keep_w10, 0x70000000, layer->id, frac);
    } else {
        if (layer->prev_loops != 0) {
            moby_anim_layer_keyframe_of_00439E10(layer, layer->from_sequence, layer->from_keyframe, layer->from_buf);
        } else {
            anim = layer->cls->anims[layer->from_sequence];
            if (anim->unk_13 == 0xFF) {
                layer->from_buf = (s32)anim->keys[layer->from_keyframe];
            } else {
                anim_frame_unpack((u8 *)anim + 0x1C + ((MobyAnimClass *)anim)->count * 4 + anim->unk_13 * 4, anim->keys[layer->from_keyframe], layer->from_buf, layer->cls->unk_08);
                flush_cache_syscall(0);
            }
        }
        moby_pose_build(layer);
    }
    layer->state = 2;
}
/* localdecomp:end func_L01_00439E10 */

/* localdecomp:start func_L01_0043A1E8 */

typedef struct {
    u8 pad_0[0x20];
    u8 from_keyframe;              /* 0x20 */
    u8 to_keyframe;                /* 0x21 */
    u8 from_sequence;              /* 0x22 */
    u8 to_sequence;                /* 0x23 */
    s32 time;                      /* 0x24 */
    f32 blend;                     /* 0x28: 1 at the start of the blend */
    f32 blend_rate;                /* 0x2C: 1 / its ticks */
} Layer_43A1E8;

extern void moby_anim_layer_update(void *moby, void *layer);

/*
 * Blends the layer from the moby's current sequence and keyframe to sequence's keyframe over
 * ticks, and updates it now if update is set.
 */
void moby_anim_layer_set(struct Moby *moby, Layer_43A1E8 *layer, s32 sequence, s32 keyframe, s32 ticks, s32 update) {
    layer->from_sequence = moby->cur_seq;
    layer->from_keyframe = moby->cur_key;
    layer->to_sequence = sequence;
    layer->to_keyframe = keyframe;
    layer->time = 0;
    layer->blend = 1.0f;
    layer->blend_rate = 1.0f / ticks;
    if (update) moby_anim_layer_update(moby, layer);
}
/* localdecomp:end func_L01_0043A1E8 */

/* localdecomp:start func_L01_0043A250 */
/* Starts a layer blending from the pose it has now to `sequence`/`keyframe` over `ticks`,
   updating the layer first if `update` is set. */
void moby_anim_layer_blend_from_pose(struct Moby *moby, Layer_43A1E8 *layer, s32 sequence, s32 keyframe, s32 ticks, s32 update) {
    if (update) moby_anim_layer_update(moby, layer);
    layer->to_sequence = sequence;
    layer->to_keyframe = keyframe;
    layer->from_sequence = 0xFF;
    layer->from_keyframe = 0xFF;
    layer->time = 0;
    layer->blend = 1.0f;
    layer->blend_rate = 1.0f / ticks;
}
/* localdecomp:end func_L01_0043A250 */

/* localdecomp:start func_L01_0043A2E0 */
typedef struct {
    u8 pad0[6];
    s16 unk_06;
    s16 unk_08;
    s16 h10;
    s16 h12;
    s16 h14;
    unsigned long q[1];
} S_437200_B;

typedef struct {
    u8 pad0[28];
    S_437200_B *arr[1];
} S_437200_E;

typedef struct {
    u8 pad0[4];
    u8 idx[1];
} S_437200_I;

typedef struct {
    u8 pad0[8];
    u8 cnt;
    u8 pad9[19];
    S_437200_I *ix;
    u8 pad20[40];
    S_437200_E *arr[1];
} S_437200_H;

typedef struct {
    u8 pad0[8];
    u8 cnt;
} S_437200_C;

typedef struct {
    u8 pad0[20];
    S_437200_C *c;
    S_437200_H *h;
} S_437200_O;

extern void zero_qwords(void *, s32);
extern void copy_memory_aligned(void *, void *, s32);

/* Builds into `out` keyframe `keyframe` of sequence `sequence` in the layer's own class, spread
   over the moby's joint set. */
void moby_anim_layer_keyframe_of(S_437200_O *layer, s32 sequence, s32 keyframe, S_437200_B *out) {
    S_437200_B *frame;
    s32 moby_joints;
    s32 class_joints;
    s32 k;
    s32 n8;
    s32 m8;
    u16 t;
    s32 size;
    u8 *idx;
    unsigned long *sp;
    unsigned long *q;

    class_joints = layer->h->cnt;
    moby_joints = layer->c->cnt;
    frame = layer->h->arr[sequence]->arr[keyframe];
    zero_qwords(out, ((moby_joints + 3) * 8) & 0xFF0);
    n8 = moby_joints * 8;
    m8 = class_joints * 8;
    out->unk_06 = (moby_joints + frame->h10 + frame->h14 + 1) >> 1;
    out->unk_08 = n8;
    t = frame->h10;
    out->h10 = t;
    out->h12 = (t + moby_joints) * 8;
    out->h14 = frame->h14;
    {
        u8 *from = (u8 *)frame + (m8 + 16);
        size = frame->unk_06 * 16 - m8;
        if (size != 0) {
            copy_memory_aligned((u8 *)out + (n8 + 16), from, size);
        }
    }
    idx = layer->h->ix->idx;
    sp = frame->q;
    for (k = 0; k < class_joints; k++) {
        ((unsigned long *)out)[*idx + 2] = *sp;
        idx++;
        sp++;
    }
    q = (unsigned long *)((u8 *)out + out->unk_06 * 16);
    if (*q == 0) {
        *q = 1;
    }
    flush_cache_syscall(0);
}
/* localdecomp:end func_L01_0043A2E0 */

/* localdecomp:start func_L01_0043A430 */
/* Hooks a joint layer onto the joint of class point `point`, unless it is hooked already, with
   its scale set to 1. */
void joint_layer_hook(struct Moby *moby, s32 point, struct MobyCounterSpinVars *layer) {
    u8 *point_data;
    if (layer->layer.layer.active != 0) {
        return;
    }
    layer->layer.layer.point = point;
    layer->layer.layer.active = 1;
    layer->layer.layer.transform.w = 1.0f;
    layer->layer.layer.scale.x = 1.0f;
    layer->layer.layer.scale.y = 1.0f;
    layer->layer.layer.scale.z = 1.0f;
    if (point < *(s32 *)(moby->pclass->points)) {
        point_data = ((u8 **)moby->pclass->points)[(u8)point + 1];
        layer->layer.layer.joint_matrix = point_data[point_data[0] + 4] * 0x40 + 0x70000000;
        layer->layer.layer.next = moby->first_joint_layer;
        moby->first_joint_layer = layer;
    }
}
/* localdecomp:end func_L01_0043A430 */
