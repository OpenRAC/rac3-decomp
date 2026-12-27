#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/animation/anim_frame_reached.h"
#include "pvars/shared_animation.h"
#include "structs/moby.h"
#include "structs/shared_animation_records.h"
#include "structs/collision_types.h"

/* localdecomp:start func_L01_0044E130 */
#include "vu0.h"
extern void vec4_unpack_bytes(vu0_v4 *, s32);
extern void vec_scale(void *, void *, f32);

/* Decodes a packed vector: the x, y and z bytes less 127, scaled by the fourth byte times
   0.0001, probably. */
void vec_unpack_biased_bytes(void *out, s32 *packed) {
    vu0_v4 vector;
    vu0_v4 bias;
    f32 scale;

    *(vu0_q *)&bias = 0;
    bias.x = 127.0f;
    bias.y = 127.0f;
    bias.z = 127.0f;
    vec4_unpack_bytes(&vector, *packed);
    scale = vector.w;
    vec_sub_ab(&vector, &vector, &bias);
    vec_scale(out, &vector, scale * 0.0001f);
}
/* localdecomp:end func_L01_0044E130 */

LINKER_REMNANT("asm/levels", func_L01_0044E1A8);

/* localdecomp:start func_L01_0044E1B8 */

extern f32 moby_anim_frame_number(struct Moby *moby);

/*
 * Whether the moby's animation passed frame on the last tick (never while it blends), in 1/4096ths
 * of a frame.
 */
s32 anim_frame_reached(struct Moby *moby, f32 frame) {
    f32 now;
    f32 last;
    s32 frame_q;
    s32 now_q;
    s32 last_q;

    if (moby->prev_seq != moby->cur_seq) return 0;
    now = moby_anim_frame_number(moby);
    last = now - moby->anim_speed * 1.2f * 0.5f;
    frame_q = (s32)(frame * 4096.0f + 0.5f);
    now_q = (s32)(now * 4096.0f + 0.5f);
    last_q = (s32)(last * 4096.0f + 0.5f);
    if (moby->anim_speed < 0.0f) {
        if (frame_q >= now_q && frame_q < last_q) return 1;
        return 0;
    } else {
        if (now_q >= frame_q && last_q < frame_q) return 1;
        return 0;
    }
}
/* localdecomp:end func_L01_0044E1B8 */

LINKER_REMNANT("asm/levels", func_L01_0044E290);

/* localdecomp:start func_L01_0044E298 */
extern void matrix_from_angles(f32 *a0, f32 *a1);
extern void mat4_multiply(f32 *a0, f32 *a1, f32 *a2);
extern void matrix_to_angles(f32 *a0, f32 *a1);

/* Rotates a moby by the three angles, composing them with its current rotation and writing the
   angles back. */
void moby_rotate_angles(struct Moby *moby, f32 x, f32 y, f32 z) {
    f32 angles[4];
    f32 rotation[16];
    f32 current[16];

    angles[0] = x;
    angles[1] = y;
    angles[2] = z;
    matrix_from_angles(rotation, angles);
    matrix_from_angles(current, &moby->rotation.x);
    mat4_multiply(current, current, rotation);
    matrix_to_angles(current, &moby->rotation.x);
}
/* localdecomp:end func_L01_0044E298 */

/* localdecomp:start func_L01_0044E318 */
typedef int BatchA_A06_s32;
typedef short BatchA_A06_BatchAs16;

/* Starts a transform-history trail for a moby, if the block is not already active. From
   rac2-decomp's func_L00_00322A98. */
void initialize_moby_transform_history(struct Moby *moby, struct InitializeMobyTransformSound *history){
    if (history->unk_14C == 0) {
        history->moby = moby;
        history->unk_14C = 1;
        history->unk_142 = 0;
        history->unk_148 = 0;
        history->unk_140 = 0;
    }
}
/* localdecomp:end func_L01_0044E318 */

/* localdecomp:start func_L01_0044E340 */
typedef struct {
    u8 unk_00[0x23];
    u8 opacity;
    u8 unk_24[0xC];
    u8 b48;
    u8 b49;
    u16 h50;
    u16 h52;
    u8 unk_36[2];
    unsigned long d56;
    u8 unk_40[0x38];
    s32 w120;
    u16 h124;
    u8 unk_7E[0x1A];
    s32 w152;
    u8 unk_9C[0xE];
    s16 o_class;
} M_44B0B8;

typedef struct {
    u8 unk_00[0x2C];
    f32 f44;
} F_44B0B8;

typedef struct {
    u8 unk_00[0x100];
    s32 opacities[4];
    s32 delays[4];
    M_44B0B8 *copies[4];
    f32 stretches[4];
    u8 unk_140[4];
    M_44B0B8 *parent;
    s32 count;
} O_44B0B8;

extern struct Moby *moby_spawn(s32 oClass, s32 flags);

/* Adds a trailing copy of the trail's moby with the given opacity, delay in frames and stretch.
   Does nothing with 4 copies already or a delay of 9 or more. */
void moby_trail_add(O_44B0B8 *trail, s32 opacity, s32 delay, f32 stretch) {
    struct Moby *copy;

    if (trail->count == 4 || delay >= 9) {
        return;
    }
    copy = moby_spawn(trail->parent->o_class, 128);
    if (copy == 0) {
        return;
    }
    copy->bangles = trail->parent->h124;
    copy->draw_dist = trail->parent->h50;
    copy->light = trail->parent->d56;
    ((F_44B0B8 *)copy)->f44 = ((F_44B0B8 *)trail->parent)->f44;
    copy->glow_color = trail->parent->w120;
    copy->in_view = 1;
    copy->mode_flags = 0x80A;
    copy->update_dist = 0;
    copy->mode_flags = (trail->parent->h52 & 0x8000) | 0x80A;
    copy->collision = 0;
    copy->opacity = opacity;
    trail->delays[trail->count] = delay;
    trail->opacities[trail->count] = opacity;
    trail->stretches[trail->count] = stretch;
    trail->copies[trail->count] = copy;
    trail->count++;
}
/* localdecomp:end func_L01_0044E340 */

/* localdecomp:start func_L01_0044E468 */
typedef struct {
    vu0_q pos[8];
    vu0_q rotation[8];
    s32 opacities[4];
    s32 delay[4];
    struct Moby *copies[4];
    f32 scale[4];
    s16 index, history;
    struct Moby *parent;
    s32 count, active;
} AnimFrameReachedMobyTrail;

/* Records the trail moby's position and angles and places each copy its delay behind. It ends
   the trail when the moby is gone, or once a non-zero fade has made every copy invisible. */
void update_moby_transform_history(AnimFrameReachedMobyTrail *trail, s32 fade) {
    extern void clear_moby_transform_history();
    extern void moby_anim_keys(void *);
    extern void moby_update_bounds(u8 *);
    vu0_v4 delta;
    struct Moby *copy;
    s32 i, slot, done, amount;

    if (trail->active == 0) return;
    if (trail->parent == 0 || trail->parent->state == 254 || trail->parent->state == 253) {
        clear_moby_transform_history(trail);
        return;
    }
    *((vu0_q *)((trail->index << 4) + (u32)trail)) = *(vu0_q *)&trail->parent->position;
    ((vu0_q *)trail)[trail->index + 8] = *(vu0_q *)&trail->parent->rotation;
    trail->index = (trail->index + 1) % 8;
    trail->history++;
    if (trail->history > 8) trail->history = 8;
    for (i = 0; i < trail->count; i++) {
        s32 history = trail->history;
        s32 delay = trail->delay[i];
        if (history >= delay) {
            copy = trail->copies[i];
            slot = (trail->index - delay + 8) % 8;
            copy->prev_seq = trail->parent->prev_seq;
            copy->cur_seq = trail->parent->cur_seq;
            copy->prev_key = trail->parent->prev_key;
            copy->cur_key = trail->parent->cur_key;
            copy->anim_time = trail->parent->anim_time;
            if (copy->oclass == 0) {
                *(s32 *)&copy->prev_keyframe = *(s32 *)&trail->parent->prev_keyframe;
                *(s32 *)&copy->cur_keyframe = *(s32 *)&trail->parent->cur_keyframe;
            } else {
                moby_anim_keys(copy);
            }
            *(vu0_q *)&copy->position = *((vu0_q *)((slot << 4) + (u32)trail));
            *(vu0_q *)&copy->rotation = ((vu0_q *)trail)[slot + 8];
            {
                f32 scale = trail->scale[i];
                if (scale != 0.0f) {
                    vec_sub_ab(&delta, &*(vu0_q *)&copy->position, &*(vu0_q *)&trail->parent->position);
                    vec_scale(&delta, &delta, scale);
                    vec_add_ab(&*(vu0_q *)&copy->position, &*(vu0_q *)&copy->position, &delta);
                }
            }
            moby_update_bounds((u8 *)copy);
            {
                struct Moby *parent = trail->parent;
                if (parent->bangles & 0x8000) {
                    copy->matrix[0] = parent->matrix[0];
                    copy->matrix[1] = parent->matrix[1];
                    copy->matrix[2] = parent->matrix[2];
                }
            }
        }
    }
    if (fade != 0) {
        done = 1;
        for (i = 0; i < trail->count; i++) {
            struct Moby *item = trail->copies[i];
            if (item != 0) {
                amount = item->opacity;
                if (amount > fade) amount = fade;
                item->opacity -= amount;
                if (item->opacity != 0) done = 0;
            }
        }
        if (done != 0) clear_moby_transform_history(trail);
    }
}
/* localdecomp:end func_L01_0044E468 */

/* localdecomp:start func_L01_0044E740 */
typedef struct {
    u8 pad[288];
    void *items[10];
    s32 count;
    s32 active;
} S_44B4B8;

extern void moby_remove(void *);

/* Removes the trail's copies and marks the trail inactive. */
void clear_moby_transform_history(S_44B4B8 *history) {
    s32 i;

    if (history->active != 0) {
        for (i = 0; i < history->count; i++) {
            if (history->items[i] != 0) {
                moby_remove(history->items[i]);
                history->items[i] = 0;
            }
        }
        history->active = 0;
    }
}
/* localdecomp:end func_L01_0044E740 */

LINKER_REMNANT("asm/levels", func_L01_0044E7C0);

/* localdecomp:start func_L01_0044E7D8 */
extern void get_moby_color(s32, u32 *, u32 *, u32 *);

/* Returns the moby's tint packed into one word, red in the low byte, with 0x80 as the top byte. */
u32 moby_get_colour_packed(s32 moby) {
    u32 r, g, b;
    get_moby_color(moby, &r, &g, &b);
    return 0x80000000 | (b << 16) | (g << 8) | r;
}
/* localdecomp:end func_L01_0044E7D8 */

/* localdecomp:start func_L01_0044E820 */
extern void moby_set_colour(s32, u8, u8, u8);

/* Sets the moby's tint from a packed color word, red in the low byte. */
void moby_set_colour_packed(s32 moby, s32 colour) {
    u8 c = colour >> 16;
    u8 b = colour >> 8;
    moby_set_colour(moby, colour, b, c);
}
/* localdecomp:end func_L01_0044E820 */

/* localdecomp:start func_L01_0044E850 */
#include "vu0.h"
typedef struct {
    u8 pad0;
    u8 active;
    u8 pad2[0xE];
    vu0_v4 transform;
    vu0_v4 scale;
    u8 pad30[0x10];
    vu0_v4 rotation;
    vu0_v4 speed;
    vu0_v4 target;
    f32 factor;
    u8 pad74[4];
    struct Moby *owner;
} JointLayer;
/* Drives a joint layer for one frame: springs its rotation towards the target angles and applies
   the target scale, attaching the layer to the joint if needed and detaching it when everything
   is at rest. The targets are then reset. */
void joint_layer_drive(struct Moby *moby, JointLayer *layer, void *point, f32 gain, f32 damping) {
    extern void moby_remove_joint_layer_0044E850(s32, long);
    extern void angle_spring(f32 *, f32 *, f32, f32, f32, f32, s32);
    extern void joint_layer_hook(void *, void *, void *);
    extern void matrix_from_angles_xyz(void *, void *);
    if (layer->owner != 0) {
        if (layer->owner == moby) goto test;
        if (layer->active != 0 && layer->owner->state < 127) {
            moby_remove_joint_layer_0044E850((s32)layer->owner, (long)layer);
        }
        layer->active = 0;
    }
    layer->owner = moby;
test:
    if (layer->target.x == 0.0f && layer->target.y == 0.0f &&
        layer->target.z == 0.0f && layer->factor == 1.0f &&
        fabs_asm(layer->rotation.x) < 0.005f &&
        fabs_asm(layer->rotation.y) < 0.005f &&
        fabs_asm(layer->rotation.z) < 0.005f) {
        if (layer->active != 0) moby_remove_joint_layer_0044E850((s32)moby, (long)layer);
    } else {
        angle_spring(&layer->rotation.x, &layer->speed.x, layer->target.x, gain, damping, 0.0f, 0);
        angle_spring(&layer->rotation.y, &layer->speed.y, layer->target.y, gain, damping, 0.0f, 0);
        angle_spring(&layer->rotation.z, &layer->speed.z, layer->target.z, gain, damping, 0.0f, 0);
        if (layer->active == 0) joint_layer_hook(moby, point, layer);
        matrix_from_angles_xyz(&layer->transform, &layer->rotation);
        layer->scale.z = layer->scale.y = layer->scale.x = layer->factor;
        qzero(&layer->target);
        layer->factor = 1.0f;
    }
}
/* localdecomp:end func_L01_0044E850 */

/* localdecomp:start func_L01_0044EA78 */
#include "vu0.h"
extern void moby_remove_joint_layer(s32);

/* Detaches a joint layer from the moby if it is attached there, and resets its targets, rotation
   and speed. */
void joint_layer_reset(s32 moby, struct JointLayerResetRecord *layer) {
    s32 t = layer->unk_78;
    if (t != 0 && t == moby && layer->unk_01 != 0) {
        moby_remove_joint_layer(t);
    }
    qzero(&layer->unk_60);
    layer->unk_01 = 0;
    qzero(&layer->unk_40);
    qzero(&layer->unk_50);
    layer->unk_70 = 1.0f;
}
/* localdecomp:end func_L01_0044EA78 */

/* localdecomp:start func_L01_0044EAE0 */
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);

/* Bobs a moby up and down with a sine wave. With a positive base it sets z to base plus the
   wave; otherwise it moves z by the change in the wave since the last call. */
void moby_bob(struct Moby *moby, struct MobyBobVars *phase, f32 *offset, f32 amplitude, f32 step, f32 base) {
    if (base > 0.0f) {
        phase->angle = angle_add(phase->angle, step);
        moby->position.z = fast_sin(phase->angle) * amplitude + base;
    } else {
        phase->angle = angle_add(phase->angle, step);
        moby->position.z -= *offset;
        *offset = fast_sin(phase->angle) * amplitude;
        moby->position.z += *offset;
    }
}
/* localdecomp:end func_L01_0044EAE0 */

LINKER_REMNANT("asm/levels", func_L01_0044EB98);

/* localdecomp:start func_L01_0044EBA0 */
extern f32 fast_cos(f32);

/* Tilts a moby with a wobble: sets its x and y angles from two phases and advances both. */
void moby_wobble(struct Moby *moby, f32 *phase, f32 *turn, f32 amplitude, f32 phase_step, f32 turn_step) {
    moby->rotation.x = amplitude * fast_sin(*phase) * fast_sin(*turn);
    moby->rotation.y = amplitude * fast_sin(*phase) * fast_cos(*turn);
    *phase = angle_add(*phase, phase_step);
    *turn = angle_add(*turn, turn_step);
}
/* localdecomp:end func_L01_0044EBA0 */

LINKER_REMNANT("asm/levels", func_L01_0044EC68);

/* localdecomp:start func_L01_0044EC78 */

extern f32 vec_distance(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void copy_matrix_rows3(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} AnimFrameReachedDataView2;


/* Finds which of n joint matrices has its position nearest to point a, returns that index and
   gives back its position and the matrix built from it. */
int nearest_joint(int unused, u8 *joints, int count, vu0_q *point, vu0_q *b, vu0_q *position_out, void *matrix_out) {
    vu0_q tmp[2];
    vu0_q mat[4];
    f32 best = 9999.0f;
    int best_index = 0;
    int i;
    AnimFrameReachedDataView2 *p;
    vu0_q *pt = tmp;
    vu0_q *pm = mat;

    tmp[0] = *point;
    tmp[1] = *b;
    for (i = 0; i < count; i++) {
        f32 d = vec_distance(pt, joints + i * 64 + 48);
        if (d < best) {
            best = d;
            best_index = i;
        }
    }
    p = joints + best_index * 64;
    matrix_transpose_rotation(pm, p);
    copy_matrix_rows3(matrix_out, pm);
    *position_out = p->unk_30;
    return best_index;
}
/* localdecomp:end func_L01_0044EC78 */

/* localdecomp:start func_L01_0044ED88 */
#include "vu0.h"
typedef struct {
    vu0_q mat[3];
    vu0_q pos;
    s32 unk_40;
    u8 *parent;
    s16 id;
    u8 last, bone, flags, unk_4D, period, phase;
} Entry;
extern u8 *moby_array;
extern s32 moby_group_total;
__asm__(".extern D_L01_001E0058, 16");
extern s16 *moby_groups[];
__asm__(".extern D_L01_0021DE20, 16");
extern s32 tie_group_count;
__asm__(".extern D_L01_001D6768, 16");
extern s16 **tie_groups;
__asm__(".extern D_L01_001D6764, 4");
extern s32 shrub_group_count;
__asm__(".extern D_L01_001D6770, 4");
extern s16 **shrub_groups;
__asm__(".extern D_L01_001D676C, 16");
extern u8 *tie_instances;
extern u8 *shrub_instances;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} AnimFrameReachedDataView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 *unk_1C;
} AnimFrameReachedData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} AnimFrameReachedSource;


__asm__(".extern D_L01_001E0DD0, 16");
/* Builds the list of attachments for a moby: the members of a moby group, a tie group and a
   shrub group, each stored as a position and rotation relative to the source moby or, with a
   parent, to its nearest joint. The last entry is marked. */
void moby_build_attachment_transforms(u8 *source, Entry *links, s32 max_links, s32 moby_group, s32 tie_group, s32 shrub_group, s32 stagger, struct Moby *parent)
{
    extern void moby_joint_matrix(struct MobyBuildAttachmentParent *, int, vu0_q *);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void matrix_transpose_rotation(void *, void *);
    extern void copy_matrix_rows3(void *, void *);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void matrix_multiply(void *, void *, void *);
    extern s32 rand_int(s32, s32);
    extern int nearest_joint(int, u8 *, int, vu0_q *, vu0_q *, vu0_q *, void *);
    vu0_q joints[40][4];
    vu0_q inverse[3];
    vu0_q pos[1],a[1],b[1];
    vu0_q mat[4];
    s32 joint_count;
    s32 count;
    s32 i;
    if (max_links<=0) { links->last=0; return; }
    if (moby_group==-1 && tie_group==moby_group && shrub_group==tie_group) { links->last=0; return; }
    joint_count=0;
    if (parent!=0) {
        AnimFrameReachedData *data=parent->pclass;
        s32 *n=data->unk_1C;
        if(n!=0) joint_count=*n;
        if(joint_count==0 || joint_count>40) return;
        for(i=0;i<joint_count;i++) moby_joint_matrix(parent,i,joints[i]);
        parent->mode_flags|=1;
        parent->in_view=0;
    }
    count=0;
    mat3_from_euler_vu0(pos,source+0xF0);
    matrix_transpose_rotation(mat,pos);
    copy_matrix_rows3(inverse,mat);
    pos[0]=((AnimFrameReachedSource *)source)->unk_10;
    {
    s16 *list0;
    s16 *list;
    s32 j;
    if(moby_group!=-1 && moby_group<moby_group_total && (list0=moby_groups[moby_group])!=0) {
        j=0; do {
            s32 id=(u16)list0[j]&0x7FFF;
            struct MobyBuildAttachmentRecord *m0=moby_array+(id<<8);
            u8 *rotation0;
            if(count>=max_links) goto finish;
            links[count].id=id;
            links[count].last=2;
            links[count].flags=0;
            links[count].unk_40=0;
            if(parent!=0) {
                links[count].parent=parent;
                if(links[count].bone==255) {
                a[0]=*(vu0_q *)&m0->unk_10;
                b[0]=*(vu0_q *)&m0->rotation;
                links[count].bone=nearest_joint((int)parent,(u8 *)joints,joint_count,a,b,pos,inverse);
                }
            }
            vec_sub_ab(&links[count].pos,&m0->unk_10,pos);
            vec_rotate_by_matrix(&links[count].pos,&links[count].pos,inverse);
            rotation0=&m0->rotation;
            if(m0->unk_24==0) mat3_from_euler_vu0(rotation0,(u8 *)m0+0xF0);
            matrix_multiply(&links[count],inverse,rotation0);
            m0->unk_34|=0x104;
            count++;
        } while(list0[j++]>=0);
    }
    if(tie_group!=-1) {
        s32 anim=0;
        u8 per;
        if(stagger>0) anim=rand_int(0,stagger);
        if(tie_group<tie_group_count && (list=tie_groups[tie_group])!=0) {
            j=0; do {
                s32 id=(u16)list[j]&0x7FFF;
                u8 *m1=tie_instances+(id<<6);
                if(count>=max_links) goto finish;
                links[count].flags=1;
                links[count].id=id;
                links[count].last=2;
                links[count].unk_40=0;
                if(parent!=0) {
                    links[count].parent=parent;
                    if(links[count].bone==255) {
                    a[0]=((AnimFrameReachedDataView *)m1)->unk_30;
                    b[0]=*(vu0_q *)m1;
                    links[count].bone=nearest_joint((int)parent,(u8 *)joints,joint_count,a,b,pos,inverse);
                    }
                }
                if(stagger<=0) {
                    if(stagger<0) { per=255; links[count].period=per; } else links[count].period=0;
                } else {
                    per=stagger+1; links[count].period=per;
                    links[count].phase=anim;
                    anim=(anim+1)%links[count].period;
                }
                vec_sub_ba(&links[count].pos,m1+0x30,pos);
                vec_rotate_by_matrix(&links[count].pos,&links[count].pos,inverse);
                matrix_multiply(&links[count],inverse,m1);
                count++;
            } while(list[j++]>=0);
        }
    }
    if(shrub_group!=-1 && shrub_group<shrub_group_count && (list=shrub_groups[shrub_group])!=0) {
        j=0; do {
            s32 id=(u16)list[j]&0x7FFF;
            u8 *m2=shrub_instances+(id<<6);
            if(count>=max_links) goto finish;
            links[count].id=id;
            links[count].flags=2;
            links[count].last=2;
            links[count].unk_40=0;
            vec_sub_ab(&links[count].pos,m2+0x30,pos);
            vec_rotate_by_matrix(&links[count].pos,&links[count].pos,inverse);
            matrix_multiply(&links[count],inverse,m2);
            count++;
        } while(list[j++]>=0);
    }
    }
finish:
    if(count!=0) links[count-1].last=1;
    else links->last=0;
}
/* localdecomp:end func_L01_0044ED88 */

/* localdecomp:start func_L01_0044F280 */
#include "vu0.h"
/* Retail adds all four components; the shared helpers add xyz only. */
static __inline__ void add_xyzw_0044F280(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyzw %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
/* Computes an attached object's world position: origin plus the link's local offset turned by
   matrix, plus the link's extra offset if it has one, turned as its flags 0x30 say. */
void attachment_position(void *out, struct AttachmentPositionLink *link, void *origin, void *matrix, struct AttachmentOtherMatrix *other_matrix) {
    extern void vec_rotate_by_matrix(void *, void *, void *);
    vu0_v4 temp;
    vec_rotate_by_matrix(&temp, &link->unk_30, matrix);
    add_xyzw_0044F280(out, origin, &temp);
    if ((u8 *)link->unk_40) {
        switch (link->unk_4C & 0x30) {
        case 0x10:
            vec_rotate_by_matrix(&temp, (u8 *)link->unk_40 + 0x10, matrix);
            add_xyzw_0044F280(out, out, &temp);
            break;
        case 0x20:
            vec_rotate_by_matrix(&temp, (u8 *)link->unk_40 + 0x10, other_matrix);
            add_xyzw_0044F280(out, out, &temp);
            break;
        default:
            add_xyzw_0044F280(out, out, (u8 *)link->unk_40 + 0x10);
            break;
        }
    }
}
/* localdecomp:end func_L01_0044F280 */

/* localdecomp:start func_L01_0044F368 */
typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ void *extra;
    /* 0x44 */ u8 pad44[0x4C - 0x44];
    /* 0x4C */ u8 flags;
} M_44C0E8;
extern void matrix_multiply(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
/* Computes an attached object's rotation from the link's matrix and a, including the link's
   extra angles if set; flags 0xC0 choose the order of multiplication. */
void attachment_matrix(M_44C0E8 *link, void *parent_matrix, void *out) {
    vu0_q t[3];
    vu0_q u[3];
    if (link->extra == 0) {
        matrix_multiply(out, parent_matrix, link);
        return;
    }
    mat3_from_euler_vu0(t, link->extra);
    switch (link->flags & 0xC0) {
    case 0x40:
        matrix_multiply(u, t, link);
        matrix_multiply(out, parent_matrix, u);
        break;
    case 0x80:
        matrix_multiply(u, link, t);
        matrix_multiply(out, parent_matrix, u);
        break;
    default:
        matrix_multiply(u, parent_matrix, link);
        matrix_multiply(out, t, u);
        break;
    }
}
/* localdecomp:end func_L01_0044F368 */

/* localdecomp:start func_L01_0044F450 */
typedef struct {
    vu0_v4 matrix[4];
    void *extra;
    u8 *parent;
    s16 shrub_instance_index;
    u8 last, bone, flags, copy, period, phase;
} MobyAttachment;
extern u8 *shrub_bounds;
extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40, 4");
extern void *shrub_classes[];


/* Places every object in a link list relative to the source moby or, for links with a parent, to
   the parent's joint, then refreshes each object's bounds or visibility. */
void moby_attachments_place(struct Moby *source, MobyAttachment *links) {
    extern void copy_qwords(void *, void *, s32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void moby_joint_matrix(struct MobyBuildAttachmentParent *, int, vu0_q *);
    extern void copy_matrix_rows3(void *, void *);
    extern void attachment_matrix(M_44C0E8 *, void *, void *);
    extern void mat4_from_mat3(void *, void *);
    extern void matrix_to_angles(f32 *, f32 *);
    extern void moby_update_bounds(u8 *);
    extern void tie_instance_update_bounds(s32, s32);
    extern f32 vec_length(void *);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec4_scale(f32, void *, void *);
    vu0_v4 matrix[4];
    vu0_v4 temp[4];
    MobyAttachment *p;
    void **table;
    f32 factor;
    if (links->last == 0) return;
    if (links->copy) copy_qwords(matrix, &source->matrix[0], 0x30);
    else mat3_from_euler_vu0(matrix, &source->rotation);
    *(vu0_q *)&matrix[3] = *(vu0_q *)&source->position;
    table = shrub_classes;
    factor = 4096.0f;
    matrix[3].w = 0.0f;
    p = links;
    do {
        if (p->parent) {
            moby_joint_matrix(p->parent, p->bone, (vu0_q *)temp);
            copy_matrix_rows3(matrix, temp);
        }
        switch (p->flags & 3) {
        case 0: {
            struct MobyAttachmentsPlaceRecord *m = (struct MobyAttachmentsPlaceRecord *)(moby_array + (p->shrub_instance_index << 8));
            if (m->unk_24 == 0) mat3_from_euler_vu0(&m->unk_C0, &m->unk_F0);
            attachment_matrix((M_44C0E8 *)p, matrix, &m->unk_C0);
            if (m->unk_24 == 0) {
                mat4_from_mat3(temp, &m->unk_C0);
                matrix_to_angles((f32 *)temp, (f32 *)(&m->unk_F0));
            }
            break; }
        case 1: {
            attachment_matrix((M_44C0E8 *)p, matrix, tie_instances + (p->shrub_instance_index << 6));
            break; }
        case 2: {
            struct MobyAttachmentsPlaceRecord *m = (struct MobyAttachmentsPlaceRecord *)((p->shrub_instance_index << 6) + (s32)shrub_instances);
            f32 scale = m->scale;
            attachment_matrix((M_44C0E8 *)p, matrix, m);
            ((ShrubInstanceEntry *)shrub_instances)[p->shrub_instance_index].scale = scale;
            break; }
        }
        switch (p->flags & 3) {
        case 0: {
            struct MobyAttachmentsPlaceRecord *m = (struct MobyAttachmentsPlaceRecord *)(moby_array + (p->shrub_instance_index << 8));
            attachment_position(&m->unk_00[16], (u8 *)p, &matrix[3], matrix, &m->unk_C0);
            break; }
        case 1: {
            struct MobyAttachmentsPlaceRecord *m = (struct MobyAttachmentsPlaceRecord *)(tie_instances + (p->shrub_instance_index << 6));
            attachment_position(&m->unk_30[0], (u8 *)p, &matrix[3], matrix, m);
            break; }
        case 2: {
            struct MobyAttachmentsPlaceRecord *m = (struct MobyAttachmentsPlaceRecord *)(shrub_instances + (p->shrub_instance_index << 6));
            attachment_position(&m->unk_30[0], (u8 *)p, &matrix[3], matrix, m);
            break; }
        }
        switch (p->flags & 3) {
        case 0: {
            struct MobyAttachmentsPlaceRecord *m = (struct MobyAttachmentsPlaceRecord *)((p->shrub_instance_index << 8) + (s32)moby_array);
            if (m->unk_24) moby_update_bounds((u8 *)m);
            break; }
        case 1: {
            s32 active = 0;
            if (p->period == 0) active = 1;
            else if (p->period == 255) active = 0;
            else if (frame_counter % p->period == p->phase) active = 1;
            else active = 0;
            tie_instance_update_bounds(p->shrub_instance_index, active);
            break; }
        case 2: {
            struct MobyAttachmentsPlaceRecord *m = (struct MobyAttachmentsPlaceRecord *)(shrub_instances + (p->shrub_instance_index << 6));
            u8 *n = shrub_bounds + (p->shrub_instance_index << 5);
            f32 scale;
            s32 x, y;
            scale = vec_length(m);
            scale += vec_length(&m->unk_00[16]);
            scale *= 0.5f;
            x = (s32)(vec_length(&m->unk_20[0]) * factor);
            y = (s32)(scale * factor);
            if (x > 65536) x = 65536;
            if (y > 65536) y = 65536;
            m->unk_2C = y | (x << 16);
            vec_rotate_by_matrix(n, table[n[0x1A]], m);
            vec4_scale(m->unk_3C, n, n);
            vec_add_ba(n, n, &m->unk_30[0]);
            break; }
        }
    } while ((p++)->last != 1);
}
/* localdecomp:end func_L01_0044F450 */

/* localdecomp:start func_L01_0044F888 */
typedef struct {
    u8 unk_00[0x40];
    void *unk_40;
    u8 unk_44[4];
    s16 unk_48;
    u8 unk_4A;
    u8 unk_4B;
    u8 link_flags;
    u8 unk_4D[3];
} R_0044F888;

/* Sets the extra transform of the link matching a kind and id, and adds flag bits to it. */
void attachment_set_extra(R_0044F888 *links, s32 kind, s32 id, void *extra, s32 flags) {
    if (links->unk_4A != 0) {
        do {
            u8 link_flags = links->link_flags;

            if ((link_flags & 3) == kind && links->unk_48 == id) {
                links->unk_40 = extra;
                links->link_flags = link_flags | flags;
                return;
            }
        } while ((links++)->unk_4A != 1);
    }
}
/* localdecomp:end func_L01_0044F888 */

/* localdecomp:start func_L01_0044F8D8 */
typedef struct {
    u8 pad0[0x48];
    s16 moby_index;
    u8 unk_4A;
    u8 pad4B;
    u8 unk_4C;
    u8 pad4D[3];
} S_44C658;

extern u8 *tie_bounds;
extern void moby_sounds_stop(struct Moby *, s32);

/* Releases every object in a link list: mobys are removed, or with a1 zero reset and hidden in
   place; entries of the other two tables are switched off. */
void attachments_release(S_44C658 *links, s32 remove) {
    struct Moby *moby;
    do {
        switch (links->unk_4C & 3) {
        case 0:
            moby = moby_array + (links->moby_index << 8);
            if (remove != 0) {
                ((void (*)(u8 *))moby_remove)(moby);
            } else {
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
                moby->mode_flags |= 2;
            }
            break;
        case 1:
            (tie_bounds + (links->moby_index << 5))[0x1C] = 0;
            break;
        case 2:
            (shrub_bounds + (links->moby_index << 5))[0x16] |= 1;
            break;
        }
    } while ((links++)->unk_4A != 1);
}
/* localdecomp:end func_L01_0044F8D8 */

/* localdecomp:start func_L01_0044F9F8 */
typedef struct {
    u8 pad0[72];
    s16 index;
    u8 last;
    u8 pad75;
    u8 type;
    u8 pad77[3];
} E_0044C778;

extern s32 level_chunk_is_current_at(void *a);

/* Restores every object in a link list, giving it val as draw distance, and hides those outside
   the current level chunk unless force is set. */
void attachments_show(E_0044C778 *links, s32 draw_distance, s32 force) {
    struct AttachmentsShowObject *object;
    struct AttachmentsShowClassData *class_data;
    s32 mode_flags;

    do {
        switch (links->type & 3) {
        case 0:
            object = (*(u8 * *)&moby_array) + links->index * 256;
            mode_flags = object->mode_flags & 0xFFBE;
            object->mode_flags = mode_flags;
            class_data = object->class_data;
            mode_flags |= class_data->unk_44 & 0x1000;
            object->mode_flags = mode_flags;
            mode_flags &= 0xFFFD;
            object->unk_98 = class_data->unk_10;
            object->mode_flags = mode_flags;
            object->draw_distance_32 = draw_distance;
            if (force != 0 || level_chunk_is_current_at(object->point) != 0) {
                object->mode_flags &= 0xFF7F;
            } else {
                object->mode_flags |= 0x80;
            }
            break;
        case 1:
            object = (*(u8 * *)&tie_bounds) + links->index * 32;
            object->draw_distance_1C = draw_distance;
            if (force != 0 || level_chunk_is_current_at(object) != 0) {
                object->unk_1E &= 0xFB;
            } else {
                object->unk_1E |= 4;
            }
            break;
        case 2:
            object = (*(u8 * *)&shrub_bounds) + links->index * 32;
            if (force != 0 || level_chunk_is_current_at(object) != 0) {
                object->unk_16 &= 0xFE;
            } else {
                object->unk_16 |= 1;
            }
            break;
        }
    } while ((links++)->last != 1);
}
/* localdecomp:end func_L01_0044F9F8 */

/* localdecomp:start func_L01_0044FB80 */
extern void dir_from_angles(void *, f32, f32, f32);

/* Writes the point at the given length, yaw and pitch from in into out. */
void vec_add_dir_from_angles(s32 out, s32 in, f32 length, f32 yaw, f32 pitch) {
    vu0_v4 v;

    dir_from_angles(&v, length, yaw, pitch);
    vec_add_ba((void *)out, &v, (void *)in);
}
/* localdecomp:end func_L01_0044FB80 */

/* localdecomp:start func_L01_0044FBC8 */
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern void world_to_screen(f32 *, void *);

/* Projects a world point to the screen and returns its coordinates in whole pixels. */
void world_to_screen_pixels(struct LensFlareVars *point, s32 *x, s32 *y) {
    f32 screen[4];

    world_to_screen(screen, point);
    *x = (screen[0] - (f32)screen_offset_x) * 0.0625f;
    *y = (screen[1] - (f32)screen_offset_y) * 0.0625f;
}
/* localdecomp:end func_L01_0044FBC8 */
