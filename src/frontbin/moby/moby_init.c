#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void moby_init();
typedef struct { u8 pad[6]; u8 f6; u8 pad7[5]; u8 fC; u8 padD[0x48 - 0xD]; void *f48[1]; } CutsceneActorClass;
typedef struct {
    u8 pad[0x24]; CutsceneActorClass *f24; u8 pad28[0x32 - 0x28]; s16 f32; u16 f34; u8 pad36[2];
    long f38; u8 pad40[2]; u8 f42; u8 f43; u8 pad44[0x62 - 0x44]; u8 f62; u8 f63; u8 pad64[4];
    u8 *f68; u8 pad6C[0x98 - 0x6C]; s32 f98; u8 pad9C[0xAA - 0x9C]; s16 fAA;
} CutsceneActorSetup;
extern void moby_init(CutsceneActorSetup *, s32);
extern u32 moby_pvar_table_init(s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 3C0CA0.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void moby_remove(s32 p);
typedef int u128_t __attribute__((mode(TI)));
extern void anim_pose_slots_update(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void moby_joint_matrix();
extern void anim_pose_slots_update();
extern void anim_pose_slots_clear();
extern void moby_anim_keys();
extern u32 moby_array_begin;
extern u32 moby_array_end;
extern s32 level_frame_counter;
extern void fill_words();

/* localdecomp:start func_003C25D8 */
typedef struct { u8 p0[0x10]; u8 b10; s8 b11; } MobyAnimSeqHead;
typedef struct {
    u8 p0[0x6]; u8 b6; u8 p7[5]; u8 bC; u8 pD; u8 bE; u8 bF; s32 w10; u8 p14[0x10]; f32 f24;
    u8 p28[0x18]; s32 w40; u16 h44; u8 p46; u8 b47; MobyAnimSeqHead *w48;
} MobyClassDef;
typedef struct {
    u8 p0[0x21]; u8 b21; u8 b22; u8 b23; MobyClassDef *w24; u8 p28[4]; f32 f2C; u8 p30[4]; u16 h34;
    s16 h36; long d38; u8 p40[8]; f32 f48; f32 f4C; u8 p50[0x11]; u8 b61; u8 b62; u8 b63; s32 w64;
    u8 p68[4]; u8 b6C; u8 b6D; u8 b6E; u8 b6F; s32 w70; s32 w74; s32 w78; u8 p7C[2]; u8 b7E;
    u8 p7F[0x19]; s32 w98; u8 p9C[8]; u8 bA4; u8 bA5; u8 bA6; u8 bA7; u8 bA8; u8 pA9; s16 hAA;
    s32 wAC; u8 pB0[0xD]; u8 bBD; u8 pBE[0x42];
} MobyInstance;
extern u8 moby_class_index_by_id[];
extern s16 moby_class_ids[];
extern s32 moby_unloaded_class_update_funcs[];
extern s32 moby_class_update_funcs[];
extern MobyClassDef *moby_class_table_003C25D8[];
extern u32 moby_array_begin;
__asm__(".extern D_001DA49C, 16");
/* Clears a moby and initializes it as class oclass: default opacity, tint, scale and light
   values, plus the class's update function, model data, animation and collision. A class that is
   not loaded gets only its update function and is flagged as such. */
void moby_init(CutsceneActorSetup *moby_ptr, s32 oclass) {
    MobyInstance *moby = (MobyInstance *)moby_ptr;
    MobyClassDef *class_data;
    u8 class_slot;
    fill_words(moby, 0, 0x100);
    moby->b22 = moby_class_index_by_id[oclass];
    class_slot = moby->b22;
    moby->b23 = 0x80;
    moby->bA8 = 0xFF;
    moby->b21 = 0xFF;
    moby->b61 = 0xFF;
    moby->b62 = 0xFF;
    moby->d38 = 0x40404000000000;
    moby->h36 = 0x7F80;
    moby->wAC = ((s32)((u32)moby - moby_array_begin) >> 8) << 16;
    moby->hAA = oclass;
    moby->b6E = 0;
    moby->b6C = 0xFF;
    moby->bA4 = 0x7F;
    moby->bA6 = 0x80;
    moby->b6D = 0xFF;
    moby->bA5 = 0x7F;
    moby->bA7 = 0x80;
    if (moby_class_ids[class_slot] != oclass) {
        moby->h34 |= 5;
        moby->w24 = 0;
        moby->w98 = 0;
        moby->w64 = moby_unloaded_class_update_funcs[moby->b22];
        if (moby->w64 == 0) moby->h34 |= 2;
        return;
    }
    moby->w64 = moby_class_update_funcs[class_slot];
    if (moby->w64 == 0) moby->h34 |= 2;
    class_data = moby_class_table_003C25D8[moby->b22];
    moby->w24 = class_data;
    moby->b62 = class_data->bE;
    moby->h34 |= class_data->h44;
    moby->w98 = class_data->w10;
    moby->f2C = class_data->f24;
    moby->f48 = 1.0f;
    moby->f4C = 1.0f;
    if (class_data->w40) {
        moby->h34 |= 0x10;
        moby->w78 = class_data->w40;
    }
    if (moby->w24->bF) {
        moby->b6F = 0x18;
        moby->h34 |= 0x400;
        moby->w70 = 0;
        moby->w74 = 0;
        moby->bBD = 0;
    }
    if (moby->w24->b6) moby->b63 = 0x18;
    if (moby->w24->w48) {
        moby_anim_keys(moby);
        if (moby->w24->w48->b10 >= 2) moby->h34 &= ~2;
        if (moby->w24->bC == 1) {
            if (moby->w24->w48->b10 < 2) {
                moby->f48 = 0.0f;
                if (moby->w24->w48->b11 < 0) moby->h34 |= 0x40;
            } else if (moby->w64 == 0) {
                moby->f48 = 0.8333333f;
            }
        }
    }
    moby->b7E |= moby->w24->b47;
}
/* localdecomp:end func_003C25D8 */

typedef struct { u8 p0[0x6]; u8 b6; u8 p7[5]; u8 bC; u8 pD; u8 bE; u8 bF; s32 w10; u8 p14[0x10]; f32 f24; u8 p28[0x18]; s32 w40; u16 h44; u8 p46; u8 b47; struct { u8 p[0x10]; u8 b10; s8 b11; } *w48; } S_3BD0D8;
typedef struct {
    u8 p0[0x21]; u8 b21; u8 b22; u8 b23; S_3BD0D8 *w24; u8 p28[4]; f32 f2C; u8 p30[4]; u16 h34; s16 h36; u8 d38[8]; u8 p40[8]; s32 w48; f32 f4C; u8 p50[0x11]; u8 b61; u8 b62; u8 b63; s32 w64; u8 p68[4]; u8 b6C; u8 b6D; u8 b6E; u8 b6F; s32 w70; s32 w74; s32 w78; u8 p7C[2]; u8 b7E; u8 p7F[0x19]; s32 w98; u8 p9C[8]; u8 bA4; u8 bA5; u8 bA6; u8 bA7; u8 bA8; u8 pA9; s16 hAA; s32 wAC; u8 pB0[0xD]; u8 bBD;
} P_3BD0D8;
extern u8 moby_class_index_by_id[];
extern s16 moby_class_ids[];
extern s32 moby_unloaded_class_update_funcs[];
extern s32 moby_class_update_funcs[];
extern S_3BD0D8 *moby_class_table[];
extern u32 moby_array_begin;

/* localdecomp:start func_003C2880 */
__asm__(".extern D_001DA4A0, 16");
__asm__(".extern D_001DA4B0, 16");
__asm__(".extern D_001DA4B4, 16");
__asm__(".extern D_001D9D00, 16");
typedef struct { u8 pad[0x20]; u8 b20; u8 pad21[0x33]; s32 f54; u8 pad58[0x10]; s32 f68; u8 pad6C[0x34]; s32 fA0; } DeletedMobyView;
extern u32 moby_array_end; 
extern s32 moby_pvar_blocks; 
extern s32 moby_pvar_block_count; 
extern s32 level_frame_counter; 
extern void moby_pvar_free();
extern void moby_remove_joint_layer();
extern void update_moby_grids();
/* Deletes a moby: marks its slot free, releases its pvar block and joint layers, and holds the
   slot back from reuse for two ticks. */
void moby_remove(s32 moby_addr) {
    DeletedMobyView *moby = (DeletedMobyView *)moby_addr;
    s32 pvars;
    if ((u32)moby < moby_array_end) {
        /* Slots below the dynamic part of the table get 0xFD instead of 0xFE. */
        moby->b20 = 0xFD;
    } else {
        moby->b20 = 0xFE;
        pvars = moby->f68;
        if (pvars) {
            if (pvars >= moby_pvar_blocks && pvars < moby_pvar_blocks + moby_pvar_block_count * 64) {
                moby_pvar_free(pvars);
                moby->f68 = 0;
            }
        }
        while (moby->f54) {
            moby_remove_joint_layer(moby, moby->f54);
        }
    }
    moby->fA0 = level_frame_counter + 2;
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
typedef struct { u8 p0[0x48]; u8 *tbl[1]; } MobyClassSeqTable;
typedef struct { u8 p0[0x24]; MobyClassSeqTable *f24; u8 p28[0x18]; u8 b40; u8 b41; u8 b42; u8 b43; u8 p44[0x14]; s32 f58; s32 f5C; u8 p60[0xC]; u8 b6C; u8 p6D; u8 b6E; } MobyKeyframeState;
extern u8 front_end_image_buffer[];
/* Points the moby's previous and current keyframe pointers at the frames chosen by its sequence
   and keyframe numbers. Previous sequence 0xFF means it blends from a saved pose slot instead. */
void moby_anim_keys(MobyKeyframeState *moby)
{
  u8 *frame_slot;
  int key_offset;
  if (moby->b42 != 0xFF)
  {
    frame_slot = moby->f24->tbl[moby->b42] + (moby->b40 * 4);
    moby->f58 = *((s32 *) (frame_slot + 0x1C));
    moby->b6E = moby->f24->tbl[moby->b42][0x12];
    moby->b6C = moby->f24->tbl[moby->b42][0x11];
  }
  else
  {
    moby->b6C = moby->b42;
    moby->b6E = 0;
    moby->f58 = (s32) (front_end_image_buffer + (moby->b40 << 11));
  }
  moby->f5C = *((s32 *) ((moby->f24->tbl[moby->b43] + (key_offset = moby->b41 * 4)) + 0x1C));
}
/* localdecomp:end func_003C29B0 */

/* localdecomp:start func_003C2A70 */
typedef struct { u8 p0[0x24]; void *f24; u8 p28[0xC]; u16 h34; u8 p36[0x36]; u8 b6C; u8 b6D; u8 p6E[0xE]; u16 h7C; } MobyLoopSound;
extern u8 sound_slots_base[];
extern void sound_stop(u32);
extern s32 moby_play_sound();
/* Keeps the moby's looping sound in step with it: drops the sound slot if it was taken over,
   stops it when the sound id changes or the moby's flags forbid it, and starts it when none is
   playing. */
void moby_update_sound(MobyLoopSound *moby) {
    u8 *slot;
    if (moby->b6D != 0xFF) {
        slot = sound_slots_base + moby->b6D * 128;
        if (*(MobyLoopSound **)(slot + 0xDC) != moby) {
            moby->b6D = 0xFF;
            return;
        }
        if (*(s16 *)(slot + 0xCA) != moby->b6C || (moby->h34 & 0x40) || (moby->h7C & 0x8000)) {
            sound_stop(moby->b6D);
            moby->b6D = 0xFF;
        }
    } else {
        if (moby->b6C == 0xFF) return;
        if (moby->h34 & 0x40) return;
        if (*(unsigned long *)((u8 *)moby + 0x78) & 0x4800000000000UL) return;
        moby->b6D = moby_play_sound(moby->b6C, 4, moby);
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
s32 func_003C2B88(u8 *moby, u8 *dst) {
    u8 *out = (u8 *)0x70000000;
    u8 *src;
    s32 i;
    s32 *count = (s32 *)0x70002000;
    if (dst != 0) out = dst;
    if (moby == 0) goto fail;
    if (*(u8 **)(moby + 0x24) == 0) return 0;
    if ((*(u8 **)(moby + 0x24))[0xF] == 0) goto fail;
    D_002FC020[0] = (s32)moby;
    moby_shadow_request_count = 1;
    D_002FC020[1] = 0x1000;
    build_moby_shadow_shapes(count, 0x2000);
    if (*count == 0) {
fail:
        return 0;
    }
    src = (u8 *)0x70002030;
    i = 0;
    while (i < *count) {
        if (*(s16 *)src == 0) {
            u128_t v = *(u128_t *)(src + 0x10);
            qzero(out + 0x10);
            src += 0x20;
            *(u128_t *)out = v;
            out += 0x20;
        } else if (*(s16 *)src == 1) {
            *(u128_t *)out = *(u128_t *)(src + 0x10);
            *(u128_t *)(out + 0x10) = *(u128_t *)(src + 0x20);
            src += 0x30;
            out += 0x20;
        }
        i++;
    }
    return *count;
}
/* localdecomp:end func_003C2B88 */

LINKER_REMNANT("asm/remnants", func_003C2C88);

/* localdecomp:start func_003C2C98 */
typedef struct MobyJointLayer { u8 p0[8]; struct MobyJointLayer *next; } MobyJointLayer;
typedef struct { u8 p0[0x54]; MobyJointLayer *head; } MobyJointLayerList;
extern void fill_words(void *, s32, s32);
/* Unlinks a joint layer from the moby's list at +0x54 and clears its 0x40 bytes. Does nothing
   for a null layer. */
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
extern s32 anim_pose_slot_owners[];
extern s32 anim_pose_slot_ages[];
/* Empties all 16 saved-pose slots. */
void anim_pose_slots_clear(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        anim_pose_slot_owners[i] = 0;
        anim_pose_slot_ages[i] = 0;
    }
}
/* localdecomp:end func_003C2D88 */

/* US draft of `anim_pose_slots_update` (rac3-uya-decomp func_003BD8A0, commit 13cf5c5), names moved to PAL addresses
   where known. The US callee was the unmapped symbol func_003C1A90; in PAL the retail call
   target is `moby_anim_advance` (src/frontbin/3C6FB0.c), which takes the same struct pointer. */


/* localdecomp:start func_003C2DC0 */
typedef struct { u8 p0[0x13]; u8 f13; } S_BDb;
typedef struct { u8 p0[0x48]; S_BDb *arr[1]; } S_BDt;
typedef struct { u8 p0[0x20]; u8 f20; u8 p21[3]; S_BDt *f24; u8 p28[9]; u8 f31; u8 p32[0x10]; u8 f42; u8 f43; f32 f44; u8 p48[4]; f32 f4C; } S_BDa;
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
            if (moby->f20 & 0x80) { anim_pose_slot_owners_003C2DC0[i] = 0; goto z; }
            if (moby->f42 != 0xFF) { anim_pose_slot_owners_003C2DC0[i] = 0; goto z; }
            if (moby->f31 == 0 && anim_pose_slot_ages_003C2DC0[i] >= 20) {
                if (moby->f24->arr[moby->f43]->f13 == moby->f42) {
                    moby->f44 = 1.0f - moby->f4C;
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
typedef struct { f32 x, y, z, w; } V4_3BD9A0;
typedef int Q_3BD9A0 __attribute__((mode(TI)));
extern void moby_pose_chain();
extern void vec_scale(f32 *, void *, f32);
extern void mat4_from_mat3();
extern void mat4_multiply();
/* Writes the world-space matrix of one of the moby's joints to out, applying the moby's scale,
   rotation and position. */
void moby_joint_matrix(u8 *moby, s32 joint, u8 *out) {
    s32 joint_list;
    f32 rotation[16];
    f32 scale;
    Q_3BD9A0 x, y;
    joint_list = joint;
    scale = *(f32 *)(moby + 0x2C) * 0.0009765625f;
    moby_pose_chain(moby, 1, &joint_list, out);
    vec_scale((f32 *)(out + 0x30), out + 0x30, scale);
    mat4_from_mat3(rotation, moby + 0xC0);
    mat4_multiply(out, rotation, out);
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V4_3BD9A0 *)(moby + 0x10)));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(V4_3BD9A0 *)(out + 0x30)));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(*(V4_3BD9A0 *)(out + 0x30)) : "j"(x));

}
/* localdecomp:end func_003C2EC0 */

/* localdecomp:start func_003C2F58 */
typedef struct { f32 x, y, z, w; } V4_3BDA38;
typedef int Q_3BDA38 __attribute__((mode(TI)));
extern void moby_pose_chain();
extern void vec_scale(f32 *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
/* Writes the world-space position of one of the moby's joints to out. */
void moby_point_position(u8 *moby, s32 joint, f32 *out) {
    s32 joint_list;
    f32 buf[12];
    f32 v[4];
    f32 scale;
    Q_3BDA38 x, y;
    joint_list = joint;
    scale = *(f32 *)(moby + 0x2C) * 0.0009765625f;
    moby_pose_chain(moby, 1, &joint_list, buf);
    vec_scale(out, v, scale);
    vec_rotate_by_matrix(out, out, moby + 0xC0);
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V4_3BDA38 *)(moby + 0x10)));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(V4_3BDA38 *)out));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(*(V4_3BDA38 *)out) : "j"(x));

}
/* localdecomp:end func_003C2F58 */
