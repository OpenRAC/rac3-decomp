#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005AB330 */
extern void zero_qwords(void *buf, int size);

extern void copy_memory_aligned(void *target, void *base, int len);

extern int mp_flush_cache(int code);

/* The record the table entry points at: three shorts and an array of 64-bit slots. */
typedef struct L110E8Rec {
    char          pad00[0x06];
    short         unk_06;
    char          pad08[2];
    short         unk_0A;
    char          pad0C[2];
    short         unk_0E;
    unsigned long slots[1];
} L110E8Rec;

/* What the function writes: five shorts and the same array of 64-bit slots. */
typedef struct L110E8Out {
    char          pad00[0x06];
    short         unk_06;
    short         destination_offset;
    short         uh_a;
    short         unk_0C;
    short         uh_e;
    unsigned long slots[1];
} L110E8Out;

/* The object the two table pointers come from. */
typedef struct L110E8Src {
    char          pad00[0x14];
    char         *unk_14;
    char         *unk_18;
} L110E8Src;

typedef struct {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ int *unk_48;
} LevelBuildDataBlockP18;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ int unk_1C;
} L110E8SrcUnk18;




/* from rac2-decomp's func_L00_003110E8, renamed */
/* Expands a keyframe stored for another class into one for this layer's class: zeroes the
   rotations, copies the extra data and places each source joint's 8-byte rotation at the joint
   named by the remap table. */
void joint_layer_keyframe_expand(L110E8Src *layer, int sequence, int frame, L110E8Out *out_frame)
{
    char *p18 = layer->unk_18;
    char *p14 = layer->unk_14;
    unsigned char source_joints = (unsigned char)p18[8];
    unsigned char joint_count = (unsigned char)p14[8];
    int *q;
    L110E8Rec *keyframe;
    unsigned short *uf;
    unsigned short uhA;
    unsigned short uhE;
    L110E8Out *out = out_frame;
    short hA;
    short hE;
    int destinationOffset;
    int v;
    int len;

    p18 += sequence * 4;
    q = ((LevelBuildDataBlockP18 *)p18)->unk_48;
    q += frame;
    keyframe = ((L110E8Rec **)q)[7];
    uf = (unsigned short *)keyframe;
    zero_qwords(out, ((joint_count + 3) * 8) & 0xFF0);

    destinationOffset = joint_count * 8;
    {
        char *msrc = (char *)keyframe + (source_joints * 8 + 0x10);

        hA = keyframe->unk_0A;
        hE = keyframe->unk_0E;
        out->destination_offset = (short)destinationOffset;
        v = joint_count + hA;
        v += hE;
        v += 1;
        out->unk_06 = (short)(v >> 1);
        uhA = uf[5];
        out->uh_a = uhA;
        out->unk_0C = (short)((uhA + joint_count) * 8);
        uhE = uf[7];
        out->uh_e = uhE;

        len = keyframe->unk_06 * 16 - source_joints * 8;
        if (len != 0)
            copy_memory_aligned((char *)out + (destinationOffset + 0x10), msrc, len);
    }

    {
        unsigned char *joint_remap = (unsigned char *)(((L110E8SrcUnk18 *)layer->unk_18)->unk_1C) + 4;
        int i;
        unsigned long *src = (unsigned long *)((char *)keyframe + 0x10);

        if (source_joints != 0) {
            i = source_joints;

            while (i != 0) {
                ((unsigned long *)out)[joint_remap[0] + 2] = src[0];
                joint_remap++;
                src++;
                i--;
            }
        }
    }
    {
        unsigned long *p = (unsigned long *)((char *)out + out->unk_06 * 16);

        if (*p == 0)
            *p = 1;
    }
    mp_flush_cache(0);
}
/* localdecomp:end func_L39_005AB330 */
