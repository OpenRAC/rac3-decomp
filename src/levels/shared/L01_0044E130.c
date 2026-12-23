#include "common.h"

/* localdecomp:start func_L01_0044E130 */
#include "vu0.h"
extern void func_L01_0040E858(vu0_v4 *, s32);
extern void func_0038CE20(void *, void *, f32);

/* Decodes a packed vector: the x, y and z bytes less 127, scaled by the fourth byte times
   0.0001, probably. */
void func_L01_0044E130(void *out, s32 *packed) {
    vu0_v4 vector;
    vu0_v4 bias;
    f32 scale;

    *(vu0_q *)&bias = 0;
    bias.x = 127.0f;
    bias.y = 127.0f;
    bias.z = 127.0f;
    func_L01_0040E858(&vector, *packed);
    scale = vector.w;
    vec_sub_ab(&vector, &vector, &bias);
    func_0038CE20(out, &vector, scale * 0.0001f);
}
/* localdecomp:end func_L01_0044E130 */

LINKER_REMNANT("asm/levels", func_L01_0044E1A8);

/* localdecomp:start func_L01_0044E1B8 */
typedef struct {
    u8 pad_0[0x42];
    u8 prev_sequence;              /* 0x42: differs from +0x43 while it blends */
    u8 sequence;                   /* 0x43 */
    u8 pad_44[0x48 - 0x44];
    f32 anim_speed;                /* 0x48: negative plays it backwards */
} Moby_44E1B8;

extern f32 func_L01_004395E0(Moby_44E1B8 *moby);

/* anim_frame_reached: whether the moby's animation passed frame on the last tick (never while
 * it blends), in 1/4096ths of a frame. */
s32 func_L01_0044E1B8(Moby_44E1B8 *moby, f32 frame) {
    f32 now;
    f32 last;
    s32 frame_q;
    s32 now_q;
    s32 last_q;

    if (moby->prev_sequence != moby->sequence) return 0;
    now = func_L01_004395E0(moby);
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
extern void func_0038D328(f32 *a0, f32 *a1);
extern void func_0038D640(f32 *a0, f32 *a1, f32 *a2);
extern void func_003C48A8(f32 *a0, f32 *a1);

/* Rotates a moby by the three angles, composing them with its current rotation and writing the
   angles back. */
void func_L01_0044E298(u8 *moby, f32 x, f32 y, f32 z) {
    f32 angles[4];
    f32 rotation[16];
    f32 current[16];

    angles[0] = x;
    angles[1] = y;
    angles[2] = z;
    func_0038D328(rotation, angles);
    func_0038D328(current, (f32 *)(moby + 240));
    func_0038D640(current, current, rotation);
    func_003C48A8(current, (f32 *)(moby + 240));
}
/* localdecomp:end func_L01_0044E298 */

/* localdecomp:start func_L01_0044E318 */
typedef int BatchA_A06_s32;
typedef short BatchA_A06_BatchAs16;

/* Starts a transform-history trail for a moby, if the block is not already active. From
   rac2-decomp's func_L00_00322A98. */
void func_L01_0044E318(void *moby, char *history){
    if (*(BatchA_A06_s32 *)(history + 0x14C) == 0) {
        *(void **)(history + 0x144) = moby;
        *(BatchA_A06_s32 *)(history + 0x14C) = 1;
        *(BatchA_A06_BatchAs16 *)(history + 0x142) = 0;
        *(BatchA_A06_s32 *)(history + 0x148) = 0;
        *(BatchA_A06_BatchAs16 *)(history + 0x140) = 0;
    }
}
/* localdecomp:end func_L01_0044E318 */

/* localdecomp:start func_L01_0044E340 */
typedef struct {
    u8 p0[0x23];
    u8 b35;
    u8 p24[0xC];
    u8 b48;
    u8 b49;
    u16 h50;
    u16 h52;
    u8 p36[2];
    unsigned long d56;
    u8 p40[0x38];
    s32 w120;
    u16 h124;
    u8 p7E[0x1A];
    s32 w152;
    u8 p9C[0xE];
    s16 h170;
} M_44B0B8;

typedef struct {
    u8 p0[0x2C];
    f32 f44;
} F_44B0B8;

typedef struct {
    u8 p0[0x100];
    s32 opacities[4];
    s32 delays[4];
    M_44B0B8 *copies[4];
    f32 stretches[4];
    u8 p140[4];
    M_44B0B8 *parent;
    s32 count;
} O_44B0B8;

extern M_44B0B8 *func_003C24B0(s32 oClass, s32 flags);

/* Adds a trailing copy of the trail's moby with the given opacity, delay in frames and stretch.
   Does nothing with 4 copies already or a delay of 9 or more. */
void func_L01_0044E340(O_44B0B8 *trail, s32 opacity, s32 delay, f32 stretch) {
    M_44B0B8 *copy;

    if (trail->count == 4 || delay >= 9) {
        return;
    }
    copy = func_003C24B0(trail->parent->h170, 128);
    if (copy == 0) {
        return;
    }
    copy->h124 = trail->parent->h124;
    copy->h50 = trail->parent->h50;
    copy->d56 = trail->parent->d56;
    ((F_44B0B8 *)copy)->f44 = ((F_44B0B8 *)trail->parent)->f44;
    copy->w120 = trail->parent->w120;
    copy->b49 = 1;
    copy->h52 = 0x80A;
    copy->b48 = 0;
    copy->h52 = (trail->parent->h52 & 0x8000) | 0x80A;
    copy->w152 = 0;
    copy->b35 = opacity;
    trail->delays[trail->count] = delay;
    trail->opacities[trail->count] = opacity;
    trail->stretches[trail->count] = stretch;
    trail->copies[trail->count] = copy;
    trail->count++;
}
/* localdecomp:end func_L01_0044E340 */

/* localdecomp:start func_L01_0044E468 */
typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0x40 - 0x24];
    u8 b40, b41, b42, b43;
    f32 f44;
    u8 pad48[0x58 - 0x48];
    s32 f58, f5C;
    u8 pad60[0x7C - 0x60];
    u16 flags;
    u8 pad7E[0xAA - 0x7E];
    s16 mode;
    u8 padAC[0xC0 - 0xAC];
    vu0_q matrix[3];
    vu0_q rotation;
} M_0044E468;
typedef struct {
    vu0_q pos[8];
    vu0_q rotation[8];
    s32 opacities[4];
    s32 delay[4];
    M_0044E468 *copies[4];
    f32 scale[4];
    s16 index, history;
    M_0044E468 *parent;
    s32 count, active;
} O_0044E468;

/* Records the trail moby's position and angles and places each copy its delay behind. It ends
   the trail when the moby is gone, or once a non-zero fade has made every copy invisible. */
void func_L01_0044E468(O_0044E468 *trail, s32 fade) {
    extern void func_L01_0044E740();
    extern void func_003C29B0(void *);
    extern void func_003C7C38(u8 *);
    vu0_v4 delta;
    M_0044E468 *copy;
    s32 i, slot, done, amount;

    if (trail->active == 0) return;
    if (trail->parent == 0 || trail->parent->state == 254 || trail->parent->state == 253) {
        func_L01_0044E740(trail);
        return;
    }
    *((vu0_q *)((trail->index << 4) + (u32)trail)) = trail->parent->pos;
    ((vu0_q *)trail)[trail->index + 8] = trail->parent->rotation;
    trail->index = (trail->index + 1) % 8;
    trail->history++;
    if (trail->history > 8) trail->history = 8;
    for (i = 0; i < trail->count; i++) {
        s32 history = trail->history;
        s32 delay = trail->delay[i];
        if (history >= delay) {
            copy = trail->copies[i];
            slot = (trail->index - delay + 8) % 8;
            copy->b42 = trail->parent->b42;
            copy->b43 = trail->parent->b43;
            copy->b40 = trail->parent->b40;
            copy->b41 = trail->parent->b41;
            copy->f44 = trail->parent->f44;
            if (copy->mode == 0) {
                copy->f58 = trail->parent->f58;
                copy->f5C = trail->parent->f5C;
            } else {
                func_003C29B0(copy);
            }
            copy->pos = *((vu0_q *)((slot << 4) + (u32)trail));
            copy->rotation = ((vu0_q *)trail)[slot + 8];
            {
                f32 scale = trail->scale[i];
                if (scale != 0.0f) {
                    vec_sub_ab(&delta, &copy->pos, &trail->parent->pos);
                    func_0038CE20(&delta, &delta, scale);
                    vec_add_ab(&copy->pos, &copy->pos, &delta);
                }
            }
            func_003C7C38((u8 *)copy);
            {
                M_0044E468 *parent = trail->parent;
                if (parent->flags & 0x8000) {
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
            M_0044E468 *item = trail->copies[i];
            if (item != 0) {
                amount = item->alpha;
                if (amount > fade) amount = fade;
                item->alpha -= amount;
                if (item->alpha != 0) done = 0;
            }
        }
        if (done != 0) func_L01_0044E740(trail);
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

extern void func_003C2880(void *);

/* Removes the trail's copies and marks the trail inactive. */
void func_L01_0044E740(S_44B4B8 *history) {
    s32 i;

    if (history->active != 0) {
        for (i = 0; i < history->count; i++) {
            if (history->items[i] != 0) {
                func_003C2880(history->items[i]);
                history->items[i] = 0;
            }
        }
        history->active = 0;
    }
}
/* localdecomp:end func_L01_0044E740 */

LINKER_REMNANT("asm/levels", func_L01_0044E7C0);

/* localdecomp:start func_L01_0044E7D8 */
extern void func_003C6FB0(s32, u32 *, u32 *, u32 *);

/* Returns the moby's tint packed into one word, red in the low byte, with 0x80 as the top byte. */
u32 func_L01_0044E7D8(s32 moby) {
    u32 r, g, b;
    func_003C6FB0(moby, &r, &g, &b);
    return 0x80000000 | (b << 16) | (g << 8) | r;
}
/* localdecomp:end func_L01_0044E7D8 */

/* localdecomp:start func_L01_0044E820 */
extern void func_L01_0043B9E8(s32, u8, u8, u8);

/* Sets the moby's tint from a packed color word, red in the low byte. */
void func_L01_0044E820(s32 moby, s32 colour) {
    u8 c = colour >> 16;
    u8 b = colour >> 8;
    func_L01_0043B9E8(moby, colour, b, c);
}
/* localdecomp:end func_L01_0044E820 */

/* localdecomp:start func_L01_0044E850 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x20];
    u8 state;
} Owner_0044E850;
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
    Owner_0044E850 *owner;
} State_0044E850;
/* Drives a joint layer for one frame: springs its rotation towards the target angles and applies
   the target scale, attaching the layer to the joint if needed and detaching it when everything
   is at rest. The targets are then reset. */
void func_L01_0044E850(Owner_0044E850 *moby, State_0044E850 *layer, void *point, f32 gain, f32 damping) {
    extern void func_003C2C98_0044E850(s32, long);
    extern void func_L01_00448728(f32 *, f32 *, f32, f32, f32, f32, s32);
    extern void func_L01_0043A430(void *, void *, void *);
    extern void func_003C3FC0(void *, void *);
    if (layer->owner != 0) {
        if (layer->owner == moby) goto test;
        if (layer->active != 0 && layer->owner->state < 127) {
            func_003C2C98_0044E850((s32)layer->owner, (long)layer);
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
        if (layer->active != 0) func_003C2C98_0044E850((s32)moby, (long)layer);
    } else {
        func_L01_00448728(&layer->rotation.x, &layer->speed.x, layer->target.x, gain, damping, 0.0f, 0);
        func_L01_00448728(&layer->rotation.y, &layer->speed.y, layer->target.y, gain, damping, 0.0f, 0);
        func_L01_00448728(&layer->rotation.z, &layer->speed.z, layer->target.z, gain, damping, 0.0f, 0);
        if (layer->active == 0) func_L01_0043A430(moby, point, layer);
        func_003C3FC0(&layer->transform, &layer->rotation);
        layer->scale.z = layer->scale.y = layer->scale.x = layer->factor;
        qzero(&layer->target);
        layer->factor = 1.0f;
    }
}
/* localdecomp:end func_L01_0044E850 */

/* localdecomp:start func_L01_0044EA78 */
#include "vu0.h"
extern void func_003C2C98(s32);

/* Detaches a joint layer from the moby if it is attached there, and resets its targets, rotation
   and speed. */
void func_L01_0044EA78(s32 moby, u8 *layer) {
    s32 t = *(s32 *)(layer + 0x78);
    if (t != 0 && t == moby && layer[1] != 0) {
        func_003C2C98(t);
    }
    qzero(layer + 0x60);
    layer[1] = 0;
    qzero(layer + 0x40);
    qzero(layer + 0x50);
    *(f32 *)(layer + 0x70) = 1.0f;
}
/* localdecomp:end func_L01_0044EA78 */

/* localdecomp:start func_L01_0044EAE0 */
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);

/* Bobs a moby up and down with a sine wave. With a positive base it sets z to base plus the
   wave; otherwise it moves z by the change in the wave since the last call. */
void func_L01_0044EAE0(u8 *moby, f32 *phase, f32 *offset, f32 amplitude, f32 step, f32 base) {
    if (base > 0.0f) {
        *phase = func_0038DAB8(*phase, step);
        *(f32 *)(moby + 0x18) = func_0038D0B0(*phase) * amplitude + base;
    } else {
        *phase = func_0038DAB8(*phase, step);
        *(f32 *)(moby + 0x18) -= *offset;
        *offset = func_0038D0B0(*phase) * amplitude;
        *(f32 *)(moby + 0x18) += *offset;
    }
}
/* localdecomp:end func_L01_0044EAE0 */

LINKER_REMNANT("asm/levels", func_L01_0044EB98);

/* localdecomp:start func_L01_0044EBA0 */
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038DAB8(f32, f32);

/* Tilts a moby with a wobble: sets its x and y angles from two phases and advances both. */
void func_L01_0044EBA0(u8 *moby, f32 *phase, f32 *turn, f32 amplitude, f32 phase_step, f32 turn_step) {
    *(f32 *)(moby + 240) = amplitude * func_0038D0B0(*phase) * func_0038D0B0(*turn);
    *(f32 *)(moby + 244) = amplitude * func_0038D0B0(*phase) * func_0038D098(*turn);
    *phase = func_0038DAB8(*phase, phase_step);
    *turn = func_0038DAB8(*turn, turn_step);
}
/* localdecomp:end func_L01_0044EBA0 */

LINKER_REMNANT("asm/levels", func_L01_0044EC68);

/* localdecomp:start func_L01_0044EC78 */
typedef int s128_44B9F8 __attribute__((mode(TI)));

extern f32 func_0038CF00(void *, void *);
extern void func_0038D5B0(void *, void *);
extern void func_0038D590(void *, void *);

/* Finds which of n joint matrices has its position nearest to point a, returns that index and
   gives back its position and the matrix built from it. */
int func_L01_0044EC78(int unused, u8 *joints, int count, s128_44B9F8 *point, s128_44B9F8 *b, s128_44B9F8 *position_out, void *matrix_out) {
    s128_44B9F8 tmp[2];
    s128_44B9F8 mat[4];
    f32 best = 9999.0f;
    int best_index = 0;
    int i;
    u8 *p;
    s128_44B9F8 *pt = tmp;
    s128_44B9F8 *pm = mat;

    tmp[0] = *point;
    tmp[1] = *b;
    for (i = 0; i < count; i++) {
        f32 d = func_0038CF00(pt, joints + i * 64 + 48);
        if (d < best) {
            best = d;
            best_index = i;
        }
    }
    p = joints + best_index * 64;
    func_0038D5B0(pm, p);
    func_0038D590(matrix_out, pm);
    *position_out = *(s128_44B9F8 *)(p + 48);
    return best_index;
}
/* localdecomp:end func_L01_0044EC78 */

/* localdecomp:start func_L01_0044ED88 */
#include "vu0.h"
typedef int Q_0044ED88 __attribute__((mode(TI)));
typedef struct {
    Q_0044ED88 mat[3];
    Q_0044ED88 pos;
    s32 f40;
    u8 *parent;
    s16 id;
    u8 last, bone, flags, f4D, period, phase;
} Entry_0044ED88;
extern u8 *D_L01_001E001C;
extern s32 D_L01_001E0058;
__asm__(".extern D_L01_001E0058, 16");
extern s16 *D_L01_0021DE20[];
__asm__(".extern D_L01_0021DE20, 16");
extern s32 D_L01_001D6768;
__asm__(".extern D_L01_001D6768, 16");
extern s16 **D_L01_001D6764;
__asm__(".extern D_L01_001D6764, 4");
extern s32 D_L01_001D6770;
__asm__(".extern D_L01_001D6770, 4");
extern s16 **D_L01_001D676C;
__asm__(".extern D_L01_001D676C, 16");
extern u8 *D_L01_001E0EDC;
extern u8 *D_L01_001E0DD0;
__asm__(".extern D_L01_001E0DD0, 16");
/* Builds the list of attachments for a moby: the members of a moby group, a tie group and a
   shrub group, each stored as a position and rotation relative to the source moby or, with a
   parent, to its nearest joint. The last entry is marked. */
void func_L01_0044ED88(u8 *source, Entry_0044ED88 *links, s32 max_links, s32 moby_group, s32 tie_group, s32 shrub_group, s32 stagger, u8 *parent)
{
    extern void func_003C2EC0(u8 *, int, Q_0044ED88 *);
    extern void func_0038D308(void *, void *);
    extern void func_0038D5B0(void *, void *);
    extern void func_0038D590(void *, void *);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038D5F0(void *, void *, void *);
    extern s32 func_00382498(s32, s32);
    extern int func_L01_0044EC78(int, u8 *, int, Q_0044ED88 *, Q_0044ED88 *, Q_0044ED88 *, void *);
    Q_0044ED88 joints[40][4];
    Q_0044ED88 inverse[3];
    Q_0044ED88 pos[1],a[1],b[1];
    Q_0044ED88 mat[4];
    s32 joint_count;
    s32 count;
    s32 i;
    if (max_links<=0) { links->last=0; return; }
    if (moby_group==-1 && tie_group==moby_group && shrub_group==tie_group) { links->last=0; return; }
    joint_count=0;
    if (parent!=0) {
        u8 *data=*(u8 **)(parent+0x24);
        s32 *n=*(s32 **)(data+0x1C);
        if(n!=0) joint_count=*n;
        if(joint_count==0 || joint_count>40) return;
        for(i=0;i<joint_count;i++) func_003C2EC0(parent,i,joints[i]);
        *(u16 *)(parent+0x34)|=1;
        parent[0x31]=0;
    }
    count=0;
    func_0038D308(pos,source+0xF0);
    func_0038D5B0(mat,pos);
    func_0038D590(inverse,mat);
    pos[0]=*(Q_0044ED88 *)(source+0x10);
    {
    s16 *list0;
    s16 *list;
    s32 j;
    if(moby_group!=-1 && moby_group<D_L01_001E0058 && (list0=D_L01_0021DE20[moby_group])!=0) {
        j=0; do {
            s32 id=(u16)list0[j]&0x7FFF;
            u8 *m0=D_L01_001E001C+(id<<8);
            u8 *rotation0;
            if(count>=max_links) goto finish;
            links[count].id=id;
            links[count].last=2;
            links[count].flags=0;
            links[count].f40=0;
            if(parent!=0) {
                links[count].parent=parent;
                if(links[count].bone==255) {
                a[0]=*(Q_0044ED88 *)(m0+0x10);
                b[0]=*(Q_0044ED88 *)(m0+0xC0);
                links[count].bone=func_L01_0044EC78((int)parent,(u8 *)joints,joint_count,a,b,pos,inverse);
                }
            }
            vec_sub_ab(&links[count].pos,m0+0x10,pos);
            func_0038D000(&links[count].pos,&links[count].pos,inverse);
            rotation0=m0+0xC0;
            if(*(s32 *)(m0+0x24)==0) func_0038D308(rotation0,m0+0xF0);
            func_0038D5F0(&links[count],inverse,rotation0);
            *(u16 *)(m0+0x34)|=0x104;
            count++;
        } while(list0[j++]>=0);
    }
    if(tie_group!=-1) {
        s32 anim=0;
        u8 per;
        if(stagger>0) anim=func_00382498(0,stagger);
        if(tie_group<D_L01_001D6768 && (list=D_L01_001D6764[tie_group])!=0) {
            j=0; do {
                s32 id=(u16)list[j]&0x7FFF;
                u8 *m1=D_L01_001E0EDC+(id<<6);
                if(count>=max_links) goto finish;
                links[count].flags=1;
                links[count].id=id;
                links[count].last=2;
                links[count].f40=0;
                if(parent!=0) {
                    links[count].parent=parent;
                    if(links[count].bone==255) {
                    a[0]=*(Q_0044ED88 *)(m1+0x30);
                    b[0]=*(Q_0044ED88 *)m1;
                    links[count].bone=func_L01_0044EC78((int)parent,(u8 *)joints,joint_count,a,b,pos,inverse);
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
                func_0038D000(&links[count].pos,&links[count].pos,inverse);
                func_0038D5F0(&links[count],inverse,m1);
                count++;
            } while(list[j++]>=0);
        }
    }
    if(shrub_group!=-1 && shrub_group<D_L01_001D6770 && (list=D_L01_001D676C[shrub_group])!=0) {
        j=0; do {
            s32 id=(u16)list[j]&0x7FFF;
            u8 *m2=D_L01_001E0DD0+(id<<6);
            if(count>=max_links) goto finish;
            links[count].id=id;
            links[count].flags=2;
            links[count].last=2;
            links[count].f40=0;
            vec_sub_ab(&links[count].pos,m2+0x30,pos);
            func_0038D000(&links[count].pos,&links[count].pos,inverse);
            func_0038D5F0(&links[count],inverse,m2);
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
void func_L01_0044F280(void *out, u8 *link, void *origin, void *matrix, void *other_matrix) {
    extern void func_0038D000(void *, void *, void *);
    vu0_v4 temp;
    func_0038D000(&temp, link + 0x30, matrix);
    add_xyzw_0044F280(out, origin, &temp);
    if (*(u8 **)(link + 0x40)) {
        switch (link[0x4C] & 0x30) {
        case 0x10:
            func_0038D000(&temp, *(u8 **)(link + 0x40) + 0x10, matrix);
            add_xyzw_0044F280(out, out, &temp);
            break;
        case 0x20:
            func_0038D000(&temp, *(u8 **)(link + 0x40) + 0x10, other_matrix);
            add_xyzw_0044F280(out, out, &temp);
            break;
        default:
            add_xyzw_0044F280(out, out, *(u8 **)(link + 0x40) + 0x10);
            break;
        }
    }
}
/* localdecomp:end func_L01_0044F280 */

/* localdecomp:start func_L01_0044F368 */
typedef int s128_44C0E8 __attribute__((mode(TI)));
typedef struct { u8 pad[0x40]; void *extra; u8 pad44[0x4C - 0x44]; u8 flags; } M_44C0E8;
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038D308(void *, void *);
/* Computes an attached object's rotation from the link's matrix and a, including the link's
   extra angles if set; flags 0xC0 choose the order of multiplication. */
void func_L01_0044F368(M_44C0E8 *link, void *parent_matrix, void *out) {
    s128_44C0E8 t[3];
    s128_44C0E8 u[3];
    if (link->extra == 0) {
        func_0038D5F0(out, parent_matrix, link);
        return;
    }
    func_0038D308(t, link->extra);
    switch (link->flags & 0xC0) {
    case 0x40:
        func_0038D5F0(u, t, link);
        func_0038D5F0(out, parent_matrix, u);
        break;
    case 0x80:
        func_0038D5F0(u, link, t);
        func_0038D5F0(out, parent_matrix, u);
        break;
    default:
        func_0038D5F0(u, parent_matrix, link);
        func_0038D5F0(out, t, u);
        break;
    }
}
/* localdecomp:end func_L01_0044F368 */

/* localdecomp:start func_L01_0044F450 */
typedef struct {
    vu0_v4 matrix[4];
    void *extra;
    u8 *parent;
    s16 id;
    u8 last, bone, flags, copy, period, phase;
} Link_0044F450;
extern u8 *D_L01_001E001C;
extern u8 *D_L01_001E0DC8;
extern u8 *D_L01_001E0EDC;
extern u8 *D_L01_001E0DD0;
extern s32 D_L01_001DFB40;
__asm__(".extern D_L01_001DFB40, 4");
extern void *D_L01_00238470[];
/* Places every object in a link list relative to the source moby or, for links with a parent, to
   the parent's joint, then refreshes each object's bounds or visibility. */
void func_L01_0044F450(u8 *source, Link_0044F450 *links) {
    extern void func_0038CD28(void *, void *, s32);
    extern void func_0038D308(void *, void *);
    extern void func_003C2EC0(u8 *, int, s128_44C0E8 *);
    extern void func_0038D590(void *, void *);
    extern void func_L01_0044F368(M_44C0E8 *, void *, void *);
    extern void func_0038D570(void *, void *);
    extern void func_003C48A8(f32 *, f32 *);
    extern void func_003C7C38(u8 *);
    extern void func_L01_004B3338(s32, s32);
    extern f32 func_0038CEA8(void *);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038CE50(f32, void *, void *);
    vu0_v4 matrix[4];
    vu0_v4 temp[4];
    Link_0044F450 *p;
    void **table;
    f32 factor;
    if (links->last == 0) return;
    if (links->copy) func_0038CD28(matrix, source + 0xC0, 0x30);
    else func_0038D308(matrix, source + 0xF0);
    *(vu0_q *)&matrix[3] = *(vu0_q *)(source + 0x10);
    table = D_L01_00238470;
    factor = 4096.0f;
    matrix[3].w = 0.0f;
    p = links;
    do {
        if (p->parent) {
            func_003C2EC0(p->parent, p->bone, (s128_44C0E8 *)temp);
            func_0038D590(matrix, temp);
        }
        switch (p->flags & 3) {
        case 0: {
            u8 *m = D_L01_001E001C + (p->id << 8);
            if (*(s32 *)(m + 0x24) == 0) func_0038D308(m + 0xC0, m + 0xF0);
            func_L01_0044F368((M_44C0E8 *)p, matrix, m + 0xC0);
            if (*(s32 *)(m + 0x24) == 0) {
                func_0038D570(temp, m + 0xC0);
                func_003C48A8((f32 *)temp, (f32 *)(m + 0xF0));
            }
            break; }
        case 1: {
            func_L01_0044F368((M_44C0E8 *)p, matrix, D_L01_001E0EDC + (p->id << 6));
            break; }
        case 2: {
            u8 *m = (u8 *)((p->id << 6) + (s32)D_L01_001E0DD0);
            f32 scale = *(f32 *)(m + 0x1C);
            func_L01_0044F368((M_44C0E8 *)p, matrix, m);
            *(f32 *)((p->id << 6) + (s32)D_L01_001E0DD0 + 0x1C) = scale;
            break; }
        }
        switch (p->flags & 3) {
        case 0: {
            u8 *m = D_L01_001E001C + (p->id << 8);
            func_L01_0044F280(m + 0x10, (u8 *)p, &matrix[3], matrix, m + 0xC0);
            break; }
        case 1: {
            u8 *m = D_L01_001E0EDC + (p->id << 6);
            func_L01_0044F280(m + 0x30, (u8 *)p, &matrix[3], matrix, m);
            break; }
        case 2: {
            u8 *m = D_L01_001E0DD0 + (p->id << 6);
            func_L01_0044F280(m + 0x30, (u8 *)p, &matrix[3], matrix, m);
            break; }
        }
        switch (p->flags & 3) {
        case 0: {
            u8 *m = (u8 *)((p->id << 8) + (s32)D_L01_001E001C);
            if (*(s32 *)(m + 0x24)) func_003C7C38(m);
            break; }
        case 1: {
            s32 active = 0;
            if (p->period == 0) active = 1;
            else if (p->period == 255) active = 0;
            else if (D_L01_001DFB40 % p->period == p->phase) active = 1;
            else active = 0;
            func_L01_004B3338(p->id, active);
            break; }
        case 2: {
            u8 *m = D_L01_001E0DD0 + (p->id << 6);
            u8 *n = D_L01_001E0DC8 + (p->id << 5);
            f32 scale;
            s32 x, y;
            scale = func_0038CEA8(m);
            scale += func_0038CEA8(m + 0x10);
            scale *= 0.5f;
            x = (s32)(func_0038CEA8(m + 0x20) * factor);
            y = (s32)(scale * factor);
            if (x > 65536) x = 65536;
            if (y > 65536) y = 65536;
            *(s32 *)(m + 0x2C) = y | (x << 16);
            func_0038D000(n, table[n[0x1A]], m);
            func_0038CE50(*(f32 *)(m + 0x3C), n, n);
            vec_add_ba(n, n, m + 0x30);
            break; }
        }
    } while ((p++)->last != 1);
}
/* localdecomp:end func_L01_0044F450 */

/* localdecomp:start func_L01_0044F888 */
typedef struct {
    u8 p0[0x40];
    void *x40;
    u8 p44[4];
    s16 x48;
    u8 x4A;
    u8 x4B;
    u8 x4C;
    u8 p4D[3];
} R_0044F888;

/* Sets the extra transform of the link matching a kind and id, and adds flag bits to it. */
void func_L01_0044F888(R_0044F888 *links, s32 kind, s32 id, void *extra, s32 flags) {
    if (links->x4A != 0) {
        do {
            u8 link_flags = links->x4C;

            if ((link_flags & 3) == kind && links->x48 == id) {
                links->x40 = extra;
                links->x4C = link_flags | flags;
                return;
            }
        } while ((links++)->x4A != 1);
    }
}
/* localdecomp:end func_L01_0044F888 */

/* localdecomp:start func_L01_0044F8D8 */
extern void func_003C2880(void *);
typedef struct {
    u8 pad0[0x48];
    s16 h48;
    u8 b4A;
    u8 pad4B;
    u8 b4C;
    u8 pad4D[3];
} S_44C658;

extern u8 *D_L01_001E001C;
extern u8 *D_L01_001E0ED4;
extern u8 *D_L01_001E0DC8;
extern void func_L01_004AA7E8(u8 *, s32);

/* Releases every object in a link list: mobys are removed, or with a1 zero reset and hidden in
   place; entries of the other two tables are switched off. */
void func_L01_0044F8D8(S_44C658 *links, s32 remove) {
    u8 *moby;
    do {
        switch (links->b4C & 3) {
        case 0:
            moby = D_L01_001E001C + (links->h48 << 8);
            if (remove != 0) {
                ((void (*)(u8 *))func_003C2880)(moby);
            } else {
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                func_L01_004AA7E8(moby, 1);
                *(u16 *)(moby + 0x34) |= 2;
            }
            break;
        case 1:
            (D_L01_001E0ED4 + (links->h48 << 5))[0x1C] = 0;
            break;
        case 2:
            (D_L01_001E0DC8 + (links->h48 << 5))[0x16] |= 1;
            break;
        }
    } while ((links++)->b4A != 1);
}
/* localdecomp:end func_L01_0044F8D8 */

/* localdecomp:start func_L01_0044F9F8 */
extern u8 *D_L01_001E0DC8;
extern u8 *D_L01_001E0ED4;
extern u8 *D_L01_001E001C;
typedef struct {
    u8 pad0[72];
    s16 index;
    u8 last;
    u8 pad75;
    u8 type;
    u8 pad77[3];
} E_0044C778;

extern s32 func_L01_0044C108(void *a);

/* Restores every object in a link list, giving it val as draw distance, and hides those outside
   the current level chunk unless force is set. */
void func_L01_0044F9F8(E_0044C778 *links, s32 draw_distance, s32 force) {
    u8 *object;
    u8 *class_data;
    s32 mode_flags;

    do {
        switch (links->type & 3) {
        case 0:
            object = (*(u8 * *)&D_L01_001E001C) + links->index * 256;
            mode_flags = *(u16 *)(object + 52) & 0xFFBE;
            *(u16 *)(object + 52) = mode_flags;
            class_data = *(u8 **)(object + 36);
            mode_flags |= *(u16 *)(class_data + 68) & 0x1000;
            *(u16 *)(object + 52) = mode_flags;
            mode_flags &= 0xFFFD;
            *(s32 *)(object + 152) = *(s32 *)(class_data + 16);
            *(u16 *)(object + 52) = mode_flags;
            *(u16 *)(object + 50) = draw_distance;
            if (force != 0 || func_L01_0044C108(object + 16) != 0) {
                *(u16 *)(object + 52) &= 0xFF7F;
            } else {
                *(u16 *)(object + 52) |= 0x80;
            }
            break;
        case 1:
            object = (*(u8 * *)&D_L01_001E0ED4) + links->index * 32;
            object[28] = draw_distance;
            if (force != 0 || func_L01_0044C108(object) != 0) {
                object[30] &= 0xFB;
            } else {
                object[30] |= 4;
            }
            break;
        case 2:
            object = (*(u8 * *)&D_L01_001E0DC8) + links->index * 32;
            if (force != 0 || func_L01_0044C108(object) != 0) {
                object[22] &= 0xFE;
            } else {
                object[22] |= 1;
            }
            break;
        }
    } while ((links++)->last != 1);
}
/* localdecomp:end func_L01_0044F9F8 */

/* localdecomp:start func_L01_0044FB80 */
extern void func_00382760(void *, f32, f32, f32);

/* Writes the point at the given length, yaw and pitch from in into out. */
void func_L01_0044FB80(s32 out, s32 in, f32 length, f32 yaw, f32 pitch) {
    vu0_v4 v;

    func_00382760(&v, length, yaw, pitch);
    vec_add_ba((void *)out, &v, (void *)in);
}
/* localdecomp:end func_L01_0044FB80 */

/* localdecomp:start func_L01_0044FBC8 */
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
extern void func_003860A8(f32 *, void *);

/* Projects a world point to the screen and returns its coordinates in whole pixels. */
void func_L01_0044FBC8(void *point, s32 *x, s32 *y) {
    f32 screen[4];

    func_003860A8(screen, point);
    *x = (screen[0] - (f32)D_001D4BD0) * 0.0625f;
    *y = (screen[1] - (f32)D_001D4BD4) * 0.0625f;
}
/* localdecomp:end func_L01_0044FBC8 */
