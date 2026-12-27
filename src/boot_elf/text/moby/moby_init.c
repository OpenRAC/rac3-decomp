#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_init.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "pvars/florana.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_moby.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void moby_remove(s32 p);
extern void anim_pose_slots_update(void);
extern void anim_pose_slots_update();
extern u32 moby_pvar_table_init(s32, s32);
extern void anim_pose_slots_clear();
extern void anim_pose_slots_clear(void);
extern void moby_anim_keys();
/* --- end of declarations from other files --- */

extern void moby_init(struct Moby *, s32);
extern void moby_joint_matrix();

extern void moby_joint_matrix(struct Moby *, s32, struct FloranaEnemyProjectileVars *);

/* declarations of 3C1058.c's earlier functions */
extern u32 moby_table_start;
extern u32 moby_dynamic_start;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 level_frame_counter;
extern void vec_scale(f32 *, void *, f32);
extern void fill_words();

/* localdecomp:start func_003C2990 */
extern u8 moby_class_slots[];
extern s16 moby_class_ids[];
extern s32 moby_unloaded_class_update_funcs[];
extern s32 moby_class_update_funcs[];
extern struct MobyClass *moby_class_defs[];

/* Clears a moby and initializes it as class id: default opacity, tint, scale and light values,
   plus the class's update function, model data, animation and collision. A class that is not
   loaded gets only its update function and is flagged as such. */
void moby_init(struct Moby *moby, s32 oclass)
{
    u8 class_slot;
    s32 w;
    fill_words(moby, 0, 0x100);
    class_slot = moby_class_slots[oclass];
    moby->opacity = 128;
    moby->class_slot = class_slot;
    moby->hit = 255;
    moby->group = 255;
    moby->bounds_seq = 255;
    moby->lod_dist = 255;
    w = (((s32)moby - (s32)moby_table_start) >> 8) << 16;
    moby->light = 0x0040404000000000L;
    moby->occlusion = 0x7F80;
    moby->oclass = oclass;
    moby->anim_trigger_count = 0;
    moby->loop_sound = 255;
    moby->grid_bounds[0] = 127;
    moby->grid_bounds[2] = 128;
    moby->sound_slot = 255;
    moby->grid_bounds[1] = 127;
    moby->pose_key = w;
    moby->grid_bounds[3] = 128;
    if (moby_class_ids[moby->class_slot] != oclass) {
        moby->mode_flags |= 5;
        moby->pclass = 0;
        moby->collision = 0;
        moby->update = moby_unloaded_class_update_funcs[moby->class_slot];
        if (!(s32)moby->update) moby->mode_flags |= 2;
    } else {
        moby->update = moby_class_update_funcs[moby->class_slot];
        if (!(s32)moby->update) moby->mode_flags |= 2;
        moby->pclass = moby_class_defs[moby->class_slot];
        moby->lod_dist = moby->pclass->lod_dist;
        moby->mode_flags |= moby->pclass->mode_flags;
        moby->collision = moby->pclass->collision;
        moby->scale = moby->pclass->scale;
        moby->anim_speed = 1.0f;
        moby->anim_step = 1.0f;
        if (moby->pclass->glow_color) {
            moby->mode_flags |= 0x10;
            moby->glow_color = moby->pclass->glow_color;
        }
        if (moby->pclass->shadow_qw) {
            moby->shadow_range = 24;
            moby->mode_flags |= 0x400;
            *(s32 *)&moby->ground_offset = 0;
            *(s32 *)&moby->shadow_depth = 0;
            moby->shadow_dir = 0;
        }
        if (moby->pclass->metal_count) moby->metal_dist = 24;
        if (((void *)moby->pclass->sequences[0])) {
            moby_anim_keys(moby);
            if (((MobyAnimSeqHead *)((void *)moby->pclass->sequences[0]))->unk_10 >= 2) moby->mode_flags &= ~2;
            if (moby->pclass->seq_count == 1) {
                if (((MobyAnimSeqHead *)((void *)moby->pclass->sequences[0]))->unk_10 < 2) {
                    moby->anim_speed = 0.0f;
                    if (((MobyAnimSeqHead *)((void *)moby->pclass->sequences[0]))->unk_11 < 0) moby->mode_flags |= 0x40;
                } else if (!(s32)moby->update) {
                    moby->anim_speed = 0.8333333f;
                }
            }
        }
        moby->armor_tint |= moby->pclass->armor_tint;
    }
}
/* localdecomp:end func_003C2990 */


/* localdecomp:start func_003C2C38 */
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
    if ((u32)moby < moby_dynamic_start) {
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
/* localdecomp:end func_003C2C38 */

extern int moby_pvar_table_end;
extern int moby_pvar_table;
extern int moby_pvar_first_free;
extern int moby_pvar_table_head;
extern int moby_pvar_table_tail;
extern void fill_words(void *, int, int);
/* localdecomp:start func_003C2D00 */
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
/* localdecomp:end func_003C2D00 */

/* localdecomp:start func_003C2D68 */
extern u8 level_toc_buffer[];
/* Points the moby's previous and current keyframe pointers at the frames chosen by its sequence
   and keyframe numbers. Previous sequence 0xFF means it blends from a saved pose slot instead. */
void moby_anim_keys(struct Moby *moby)
{
  u8 *frame_slot;
  int key_offset;
  if (moby->prev_seq != 0xFF)
  {
    frame_slot = ((u8 *)moby->pclass->sequences[moby->prev_seq]) + (moby->prev_key * 4);
    moby->prev_keyframe = (s32) ((struct MobySequence *) frame_slot)->frames[0];
    moby->anim_trigger_count = moby->pclass->sequences[moby->prev_seq]->trigger_count;
    moby->loop_sound = moby->pclass->sequences[moby->prev_seq]->sound;
  }
  else
  {
    moby->loop_sound = moby->prev_seq;
    moby->anim_trigger_count = 0;
    moby->prev_keyframe = (s32) (level_toc_buffer + (moby->prev_key << 11));
  }
  moby->cur_keyframe = (s32) ((struct MobySequence *) (((u8 *)moby->pclass->sequences[moby->cur_seq]) + (key_offset = moby->cur_key * 4)))->frames[0];
}
/* localdecomp:end func_003C2D68 */

/* localdecomp:start func_003C2E28 */
extern u8 sound_slots_base[];
extern void sound_stop(u32);
extern s32 moby_play_sound();
/* Keeps the moby's looping sound in step with it: drops the sound slot if it was taken over,
   stops it when the sound id changes or the moby's flags forbid it, and starts it when none is
   playing. */
void moby_update_sound(struct Moby *moby) {
    struct MobyUpdateSoundSlot *slot;
    if (moby->sound_slot != 0xFF) {
        slot = sound_slots_base + moby->sound_slot * 128;
        if (slot->unk_DC != moby) {
            moby->sound_slot = 0xFF;
            return;
        }
        if (slot->unk_CA != moby->loop_sound || (moby->mode_flags & 0x40) || (moby->bangles & 0x8000)) {
            sound_stop(moby->sound_slot);
            moby->sound_slot = 0xFF;
        }
    } else {
        if (moby->loop_sound == 0xFF) return;
        if (moby->mode_flags & 0x40) return;
        if (*(unsigned long *)&moby->glow_color & 0x4800000000000UL) return;
        moby->sound_slot = moby_play_sound(moby->loop_sound, 4, moby);
    }
}
/* localdecomp:end func_003C2E28 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C2F08);

/* localdecomp:start func_003C2F40 */
#include "vu0.h"
/* MATCH */
extern s32 D_002FC020[];
extern s32 D_001DA4E0;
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
    D_001DA4E0 = 1;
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
/* localdecomp:end func_003C2F40 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C3040);

/* localdecomp:start func_003C3050 */
extern void fill_words(void *, s32, s32);
/*
 * Unlinks a joint layer from the moby's list and clears its 0x40 bytes. Does nothing for a null
 * layer.
 */
void moby_remove_joint_layer(struct Moby *moby, MobyJointLayer *layer) {
    MobyJointLayer *prev;
    MobyJointLayer *head;
    if (layer != 0) {
        head = moby->first_joint_layer;
        if (head == layer) {
            moby->first_joint_layer = layer->next;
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
/* localdecomp:end func_003C3050 */

/* localdecomp:start func_003C30E8 */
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
/* localdecomp:end func_003C30E8 */

/* localdecomp:start func_003C3140 */
/* Empties all 16 saved-pose slots. */
void anim_pose_slots_clear(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        anim_pose_slot_owners[i] = 0;
        anim_pose_slot_ages[i] = 0;
    }
}
/* localdecomp:end func_003C3140 */


/* localdecomp:start func_003C3178 */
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
extern S_BDa *anim_pose_slot_owners_003C3178[16];
extern s32 anim_pose_slot_ages_003C3178[16];
extern void moby_anim_advance();
/* Ages the saved-pose slots, releasing those whose moby is gone or no longer blends from a saved
   pose. After 20 ticks, a blend of a moby with +0x31 clear may be pushed to completion and
   stepped. */
void anim_pose_slots_update(void) {
    s32 i = 0;
    struct Moby *moby;
    do {
        moby = anim_pose_slot_owners_003C3178[i];
        if (moby != 0) {
            if (moby->state & 0x80) { anim_pose_slot_owners_003C3178[i] = 0; goto z; }
            if (moby->prev_seq != 0xFF) { anim_pose_slot_owners_003C3178[i] = 0; goto z; }
            if (moby->in_view == 0 && anim_pose_slot_ages_003C3178[i] >= 20) {
                if (moby->pclass->sequences[moby->cur_seq]->format == moby->prev_seq) {
                    moby->anim_time = 1.0f - moby->anim_step;
                    moby_anim_advance(anim_pose_slot_owners_003C3178[i]);
                }
            } else {
                anim_pose_slot_ages_003C3178[i]++;
            }
        } else {
z:
            anim_pose_slot_ages_003C3178[i] = 0;
        }
        i++;
    } while (i < 16);
}
/* localdecomp:end func_003C3178 */

/* localdecomp:start func_003C3278 */
extern void moby_pose_chain();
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
/* localdecomp:end func_003C3278 */

/* localdecomp:start func_003C3310 */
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
/* localdecomp:end func_003C3310 */
