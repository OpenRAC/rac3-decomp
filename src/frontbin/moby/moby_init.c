#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_init.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "pvars/florana.h"
#include "structs/boot_elf_records.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u32 moby_pvar_table_init(s32, s32);
/* --- end of declarations from other files --- */

extern void moby_init();

extern void moby_init(struct Moby *, s32);

/* declarations of 3C0CA0.c's earlier functions */
extern void moby_remove(s32 p);
extern void anim_pose_slots_update(void);
extern void moby_joint_matrix();
extern void anim_pose_slots_update();
extern void anim_pose_slots_clear();
extern void moby_anim_keys();
extern u32 moby_array_begin;
extern u32 moby_array_end;
extern s32 level_frame_counter;
extern void fill_words();

/* localdecomp:start func_003C25D8 */
typedef struct {
    u8 unk_00[0x21]; u8 unk_21; u8 class_slot; u8 unk_23; struct MobyClass *class_data; u8 unk_28[4]; f32 scale; u8 unk_30[4]; u16 unk_34;
    s16 unk_36; long unk_38; u8 unk_40[8]; f32 unk_48; f32 unk_4C; u8 unk_50[0x11]; u8 unk_61; u8 lod_dist; u8 unk_63; s32 unk_64;
    u8 unk_68[4]; u8 unk_6C; u8 unk_6D; u8 unk_6E; u8 unk_6F; s32 unk_70; s32 unk_74; s32 glow_color; u8 unk_7C[2]; u8 unk_7E;
    u8 unk_7F[0x19]; s32 collision; u8 unk_9C[8]; u8 unk_A4; u8 unk_A5; u8 unk_A6; u8 unk_A7; u8 unk_A8; u8 unk_A9; s16 oclass;
    s32 unk_AC; u8 unk_B0[0xD]; u8 unk_BD; u8 unk_BE[0x42];
} MobyInstance;
extern u8 moby_class_index_by_id[];
extern s16 moby_class_ids[];
extern s32 moby_unloaded_class_update_funcs[];
extern s32 moby_class_update_funcs[];
extern struct MobyClass *moby_class_table[];
__asm__(".extern D_001DA49C, 16");
/* Clears a moby and initializes it as class oclass: default opacity, tint, scale and light
   values, plus the class's update function, model data, animation and collision. A class that is
   not loaded gets only its update function and is flagged as such. */
void moby_init(struct Moby *moby_ptr, s32 oclass) {
    MobyInstance *moby = (MobyInstance *)moby_ptr;
    struct MobyClass *class_data;
    u8 class_slot;
    fill_words(moby, 0, 0x100);
    moby->class_slot = moby_class_index_by_id[oclass];
    class_slot = moby->class_slot;
    moby->unk_23 = 0x80;
    moby->unk_A8 = 0xFF;
    moby->unk_21 = 0xFF;
    moby->unk_61 = 0xFF;
    moby->lod_dist = 0xFF;
    moby->unk_38 = 0x40404000000000;
    moby->unk_36 = 0x7F80;
    moby->unk_AC = ((s32)((u32)moby - moby_array_begin) >> 8) << 16;
    moby->oclass = oclass;
    moby->unk_6E = 0;
    moby->unk_6C = 0xFF;
    moby->unk_A4 = 0x7F;
    moby->unk_A6 = 0x80;
    moby->unk_6D = 0xFF;
    moby->unk_A5 = 0x7F;
    moby->unk_A7 = 0x80;
    if (moby_class_ids[class_slot] != oclass) {
        moby->unk_34 |= 5;
        moby->class_data = 0;
        moby->collision = 0;
        moby->unk_64 = moby_unloaded_class_update_funcs[moby->class_slot];
        if (moby->unk_64 == 0) moby->unk_34 |= 2;
        return;
    }
    moby->unk_64 = moby_class_update_funcs[class_slot];
    if (moby->unk_64 == 0) moby->unk_34 |= 2;
    class_data = moby_class_table[moby->class_slot];
    moby->class_data = class_data;
    moby->lod_dist = class_data->lod_dist;
    moby->unk_34 |= class_data->mode_flags;
    moby->collision = class_data->collision;
    moby->scale = class_data->scale;
    moby->unk_48 = 1.0f;
    moby->unk_4C = 1.0f;
    if (class_data->glow_color) {
        moby->unk_34 |= 0x10;
        moby->glow_color = class_data->glow_color;
    }
    if (moby->class_data->shadow_qw) {
        moby->unk_6F = 0x18;
        moby->unk_34 |= 0x400;
        moby->unk_70 = 0;
        moby->unk_74 = 0;
        moby->unk_BD = 0;
    }
    if (moby->class_data->metal_count) moby->unk_63 = 0x18;
    if (moby->class_data->sequences[0]) {
        moby_anim_keys(moby);
        if (((MobyInitMobyAnimSeqHead *)moby->class_data->sequences[0])->unk_10 >= 2) moby->unk_34 &= ~2;
        if (moby->class_data->seq_count == 1) {
            if (((MobyInitMobyAnimSeqHead *)moby->class_data->sequences[0])->unk_10 < 2) {
                moby->unk_48 = 0.0f;
                if (((MobyInitMobyAnimSeqHead *)moby->class_data->sequences[0])->unk_11 < 0) moby->unk_34 |= 0x40;
            } else if (moby->unk_64 == 0) {
                moby->unk_48 = 0.8333333f;
            }
        }
    }
    moby->unk_7E |= moby->class_data->armor_tint;
}
/* localdecomp:end func_003C25D8 */


/* localdecomp:start func_003C2880 */
__asm__(".extern D_001DA4A0, 16");
__asm__(".extern D_001DA4B0, 16");
__asm__(".extern D_001DA4B4, 16");
__asm__(".extern D_001D9D00, 16");
extern s32 moby_pvar_blocks; 
extern s32 moby_pvar_block_count; 
extern void moby_pvar_free();
extern void moby_remove_joint_layer();
extern void update_moby_grids();
/* Deletes a moby: marks its slot free, releases its pvar block and joint layers, and holds the
   slot back from reuse for two ticks. */
void moby_remove(s32 moby_addr) {
    struct Moby *moby = (struct Moby *)moby_addr;
    s32 pvars;
    if ((u32)moby < moby_array_end) {
        /* Slots below the dynamic part of the table get 0xFD instead of 0xFE. */
        moby->state = 0xFD;
    } else {
        moby->state = 0xFE;
        pvars = *(s32 *)&moby->pvar;
        if (pvars) {
            if (pvars >= moby_pvar_blocks && pvars < moby_pvar_blocks + moby_pvar_block_count * 64) {
                moby_pvar_free(pvars);
                *(s32 *)&moby->pvar = 0;
            }
        }
        while (*(s32 *)&moby->first_joint_layer) {
            moby_remove_joint_layer(moby, *(s32 *)&moby->first_joint_layer);
        }
    }
    *(s32 *)&moby->free_until = level_frame_counter + 2;
    update_moby_grids(moby, 0x80807F7F);
}
/* localdecomp:end func_003C2880 */

extern int moby_pvar_table_end;
extern int moby_pvar_table;
extern int moby_pvar_first_free;
extern int moby_pvar_table_head;
extern int moby_pvar_table_tail;
extern void fill_words(void *, int, int);
/* localdecomp:start func_003C2948 */
__asm__(".extern D_001DA4CC, 16");
__asm__(".extern D_001DA4BC, 16");
__asm__(".extern D_001DA4C8, 16");
__asm__(".extern D_001DA4C0, 16");
/* Sets up an empty list of count words at base: zeroes them, records the start and end, and
   clears the counters. Returns the first 64-byte aligned address after the list. */
u32 moby_pvar_table_init(s32 count, s32 base) {
    s32 size_bytes = count * 4;
    moby_pvar_table_end = base + size_bytes;
    moby_pvar_table = base;
    moby_pvar_first_free = base;
    moby_pvar_table_head = 0;
    moby_pvar_table_tail = 0;
    fill_words((void *)base, 0, size_bytes);
    base = moby_pvar_table_end;
    return (base + 0x3F) & 0xFFFFFFC0;
}
/* localdecomp:end func_003C2948 */

/* localdecomp:start func_003C29B0 */
extern u8 front_end_image_buffer[];
/* Points the moby's previous and current keyframe pointers at the frames chosen by its sequence
   and keyframe numbers. Previous sequence 0xFF means it blends from a saved pose slot instead. */
void moby_anim_keys(MobyKeyframeState *moby)
{
  u8 *frame_slot;
  int key_offset;
  if (moby->unk_42 != 0xFF)
  {
    frame_slot = moby->unk_24->tbl[moby->unk_42] + (moby->unk_40 * 4);
    moby->unk_58 = *((s32 *) (frame_slot + 0x1C));
    moby->unk_6E = moby->unk_24->tbl[moby->unk_42][0x12];
    moby->unk_6C = moby->unk_24->tbl[moby->unk_42][0x11];
  }
  else
  {
    moby->unk_6C = moby->unk_42;
    moby->unk_6E = 0;
    moby->unk_58 = (s32) (front_end_image_buffer + (moby->unk_40 << 11));
  }
  moby->unk_5C = *((s32 *) ((moby->unk_24->tbl[moby->unk_43] + (key_offset = moby->unk_41 * 4)) + 0x1C));
}
/* localdecomp:end func_003C29B0 */

/* localdecomp:start func_003C2A70 */
extern u8 sound_slots_base[];
extern void sound_stop(u32);
extern s32 moby_play_sound();
/* Keeps the moby's looping sound in step with it: drops the sound slot if it was taken over,
   stops it when the sound id changes or the moby's flags forbid it, and starts it when none is
   playing. */
void moby_update_sound(MobyLoopSound *moby) {
    struct MobyUpdateSoundSlot *slot;
    if (moby->unk_6D != 0xFF) {
        slot = sound_slots_base + moby->unk_6D * 128;
        if (slot->unk_DC != moby) {
            moby->unk_6D = 0xFF;
            return;
        }
        if (slot->unk_CA != moby->unk_6C || (moby->unk_34 & 0x40) || (moby->unk_7C & 0x8000)) {
            sound_stop(moby->unk_6D);
            moby->unk_6D = 0xFF;
        }
    } else {
        if (moby->unk_6C == 0xFF) return;
        if (moby->unk_34 & 0x40) return;
        if (*(unsigned long *)&moby->unk_6E[10] & 0x4800000000000UL) return;
        moby->unk_6D = moby_play_sound(moby->unk_6C, 4, moby);
    }
}
/* localdecomp:end func_003C2A70 */

LINKER_REMNANT("asm/remnants", func_003C2B50);

/* localdecomp:start func_003C2B88 */
#include "vu0.h"
/* MATCH */
extern s32 D_002FC020[];
extern s32 moby_shadow_request_count;
__asm__(".extern D_001DA4E0, 16");
extern void build_moby_shadow_shapes();
/* Has `build_moby_shadow_shapes` build a list for the moby in scratchpad memory and copies it to dst (the
   start of scratchpad when dst is 0) as 0x20-byte entries. Returns the entry count, or 0 if the
   moby or its class data is missing. */
s32 moby_shadow_shapes_build_to(struct Moby *moby, struct MobyShadowShapesBuildToOut *dst) {
    struct MobyShadowShapesBuildToOut *out = (struct MobyShadowShapesBuildToOut *)0x70000000;
    struct MobyShadowShapesBuildToOut *src;
    s32 i;
    s32 *count = (s32 *)0x70002000;
    if (dst != 0) out = dst;
    if (moby == 0) goto fail;
    if (moby->pclass == 0) return 0;
    if ((((u8 *)moby->pclass))[0xF] == 0) goto fail;
    D_002FC020[0] = (s32)moby;
    moby_shadow_request_count = 1;
    D_002FC020[1] = 0x1000;
    build_moby_shadow_shapes(count, 0x2000);
    if (*count == 0) {
fail:
        return 0;
    }
    src = (struct MobyShadowShapesBuildToOut *)0x70002030;
    i = 0;
    while (i < *count) {
        if (*(s16 *)src == 0) {
            vu0_q v = *(vu0_q *)&src->unk_10;
            qzero(&out->unk_10);
            src = (struct MobyShadowShapesBuildToOut *)&src->unk_20;
            *(vu0_q *)out = v;
            out = (struct MobyShadowShapesBuildToOut *)&out->unk_20;
        } else if (*(s16 *)src == 1) {
            *(vu0_q *)out = *(vu0_q *)&src->unk_10;
            out->unk_10 = src->unk_20;
            src++;
            out = (struct MobyShadowShapesBuildToOut *)&out->unk_20;
        }
        i++;
    }
    return *count;
}
/* localdecomp:end func_003C2B88 */

LINKER_REMNANT("asm/remnants", func_003C2C88);

/* localdecomp:start func_003C2C98 */
extern void fill_words(void *, s32, s32);
/*
 * Unlinks a joint layer from the moby's list and clears its 0x40 bytes. Does nothing for a null
 * layer.
 */
void moby_remove_joint_layer(MobyJointLayerList *moby, MobyJointLayer *layer) {
    MobyJointLayer *prev;
    MobyJointLayer *head;
    if (layer != 0) {
        head = moby->head;
        if (head == layer) {
            moby->head = layer->next;
        } else if (head != 0) {
            prev = head;
            while (prev->next != 0 && prev->next != layer) {
                prev = prev->next;
            }
            if (prev->next == layer) {
                prev->next = layer->next;
            }
        }
        fill_words(layer, 0, 0x40);
    }
}
/* localdecomp:end func_003C2C98 */

/* localdecomp:start func_003C2D30 */
extern s32 anim_pose_slot_owners[];
extern s32 anim_pose_slot_ages[];
/* Claims one of the 16 saved-pose slots for owner, reusing the one it already holds, and resets
   the slot's age. Returns the slot index, or -1 when all are taken. */
s32 anim_pose_slot_claim(s32 owner) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (anim_pose_slot_owners[i] == 0 || anim_pose_slot_owners[i] == owner) {
            anim_pose_slot_owners[i] = owner;
            anim_pose_slot_ages[i] = 0;
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_003C2D30 */

/* localdecomp:start func_003C2D88 */
/* Empties all 16 saved-pose slots. */
void anim_pose_slots_clear(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        anim_pose_slot_owners[i] = 0;
        anim_pose_slot_ages[i] = 0;
    }
}
/* localdecomp:end func_003C2D88 */


/* localdecomp:start func_003C2DC0 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ MobyInitView *arr[1];
} S_BDt;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ S_BDt *unk_24;
    /* 0x28 */ u8 unk_28[9];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x10];
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 arr_index;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 unk_48[4];
    /* 0x4C */ f32 unk_4C;
} S_BDa;
extern S_BDa *anim_pose_slot_owners_003C2DC0[16];
extern s32 anim_pose_slot_ages_003C2DC0[16];
extern void moby_anim_advance();
/* Ages the saved-pose slots, releasing those whose moby is gone or no longer blends from a saved
   pose. After 20 ticks, a blend of a moby with +0x31 clear may be pushed to completion and
   stepped. */
void anim_pose_slots_update(void) {
    s32 i = 0;
    S_BDa *moby;
    do {
        moby = anim_pose_slot_owners_003C2DC0[i];
        if (moby != 0) {
            if (moby->unk_20 & 0x80) { anim_pose_slot_owners_003C2DC0[i] = 0; goto z; }
            if (moby->unk_42 != 0xFF) { anim_pose_slot_owners_003C2DC0[i] = 0; goto z; }
            if (moby->unk_31 == 0 && anim_pose_slot_ages_003C2DC0[i] >= 20) {
                if (moby->unk_24->arr[moby->arr_index]->unk_13 == moby->unk_42) {
                    moby->unk_44 = 1.0f - moby->unk_4C;
                    moby_anim_advance(anim_pose_slot_owners_003C2DC0[i]);
                }
            } else {
                anim_pose_slot_ages_003C2DC0[i]++;
            }
        } else {
z:
            anim_pose_slot_ages_003C2DC0[i] = 0;
        }
        i++;
    } while (i < 16);
}
/* localdecomp:end func_003C2DC0 */

/* localdecomp:start func_003C2EC0 */
extern void moby_pose_chain();
extern void vec_scale(f32 *, void *, f32);
extern void mat4_from_mat3();
extern void mat4_multiply();
/* Writes the world-space matrix of one of the moby's joints to out, applying the moby's scale,
   rotation and position. */
void moby_joint_matrix(struct Moby *moby, s32 joint, struct FloranaEnemyProjectileVars *out) {
    s32 joint_list;
    f32 rotation[16];
    f32 scale;
    vu0_q x, y;
    joint_list = joint;
    scale = moby->scale * 0.0009765625f;
    moby_pose_chain(moby, 1, &joint_list, out);
    vec_scale((f32 *)&out->position, &out->position, scale);
    mat4_from_mat3(rotation, &moby->matrix[0]);
    mat4_multiply(out, rotation, out);
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(moby->position));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(out->position));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(out->position) : "j"(x));

}
/* localdecomp:end func_003C2EC0 */

/* localdecomp:start func_003C2F58 */
extern void vec_rotate_by_matrix(void *, void *, void *);
/* Writes the world-space position of one of the moby's joints to out. */
void moby_point_position(struct Moby *moby, s32 joint, f32 *out) {
    s32 joint_list;
    f32 buf[12];
    f32 v[4];
    f32 scale;
    vu0_q x, y;
    joint_list = joint;
    scale = moby->scale * 0.0009765625f;
    moby_pose_chain(moby, 1, &joint_list, buf);
    vec_scale(out, v, scale);
    vec_rotate_by_matrix(out, out, &moby->matrix[0]);
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(moby->position));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(Vec4f *)out));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(*(Vec4f *)out) : "j"(x));

}
/* localdecomp:end func_003C2F58 */
