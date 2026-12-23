#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void moby_remove(s32 p);
typedef int u128_t __attribute__((mode(TI)));
extern void anim_pose_slots_update(void);
extern void moby_init();
extern void moby_joint_matrix(u8 *, s32, u8 *);
extern void moby_joint_matrix();
typedef struct { u8 pad[6]; u8 f6; u8 pad7[5]; u8 fC; u8 padD[0x48 - 0xD]; void *f48[1]; } CutsceneActorClass;
typedef struct {
    u8 pad[0x24]; CutsceneActorClass *f24; u8 pad28[0x32 - 0x28]; s16 f32; u16 f34; u8 pad36[2];
    long f38; u8 pad40[2]; u8 f42; u8 f43; u8 pad44[0x62 - 0x44]; u8 f62; u8 f63; u8 pad64[4];
    u8 *f68; u8 pad6C[0x98 - 0x6C]; s32 f98; u8 pad9C[0xAA - 0x9C]; s16 fAA;
} CutsceneSpawnMoby;
extern void moby_init(CutsceneSpawnMoby *, s32);
extern void anim_pose_slots_update();
extern u32 moby_pvar_table_init(s32, s32);
extern void anim_pose_slots_clear();
extern void anim_pose_slots_clear(void);
extern void moby_anim_keys();
/* --- end of declarations from other files --- */

/* declarations of 3C1058.c's earlier functions */
extern u32 moby_table_start;
extern u32 moby_dynamic_start;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 level_frame_counter;
extern void vec_scale(f32 *, void *, f32);
extern void fill_words();

/* localdecomp:start func_003C2990 */
typedef struct { u8 p[0x10]; u8 b10; s8 b11; } MobyAnimSeqHead;
typedef struct { u8 p0[0x6]; u8 b6; u8 p7[5]; u8 bC; u8 pD; u8 bE; u8 bF; s32 w10; u8 p14[0x10]; f32 f24; u8 p28[0x18]; s32 w40; u16 h44; u8 p46; u8 b47; MobyAnimSeqHead *w48; } MobyClassDef;
typedef struct {
    u8 p0[0x21]; u8 b21; u8 b22; u8 b23; MobyClassDef *w24; u8 p28[4]; f32 f2C; u8 p30[4]; u16 h34; s16 h36; long d38; u8 p40[8]; f32 f48; f32 f4C; u8 p50[0x11]; u8 b61; u8 b62; u8 b63; s32 w64; u8 p68[4]; u8 b6C; u8 b6D; u8 b6E; u8 b6F; s32 w70; s32 w74; s32 w78; u8 p7C[2]; u8 b7E; u8 p7F[0x19]; s32 w98; u8 p9C[8]; u8 bA4; u8 bA5; u8 bA6; u8 bA7; u8 bA8; u8 pA9; s16 hAA; s32 wAC; u8 pB0[0xD]; u8 bBD;
} MobyInstance;
extern u8 moby_class_slots[];
extern s16 moby_class_ids[];
extern s32 moby_unloaded_class_update_funcs[];
extern s32 moby_class_update_funcs[];
extern MobyClassDef *moby_class_defs_003C2990[];
extern u32 moby_table_start;

/* Clears a moby and initializes it as class id: default opacity, tint, scale and light values,
   plus the class's update function, model data, animation and collision. A class that is not
   loaded gets only its update function and is flagged as such. */
void moby_init(CutsceneSpawnMoby *moby_ptr, s32 oclass)
{
    MobyInstance *moby = (MobyInstance *)moby_ptr;
    u8 class_slot;
    s32 w;
    fill_words(moby, 0, 0x100);
    class_slot = moby_class_slots[oclass];
    moby->b23 = 128;
    moby->b22 = class_slot;
    moby->bA8 = 255;
    moby->b21 = 255;
    moby->b61 = 255;
    moby->b62 = 255;
    w = (((s32)moby - (s32)moby_table_start) >> 8) << 16;
    moby->d38 = 0x0040404000000000L;
    moby->h36 = 0x7F80;
    moby->hAA = oclass;
    moby->b6E = 0;
    moby->b6C = 255;
    moby->bA4 = 127;
    moby->bA6 = 128;
    moby->b6D = 255;
    moby->bA5 = 127;
    moby->wAC = w;
    moby->bA7 = 128;
    if (moby_class_ids[moby->b22] != oclass) {
        moby->h34 |= 5;
        moby->w24 = 0;
        moby->w98 = 0;
        moby->w64 = moby_unloaded_class_update_funcs[moby->b22];
        if (!moby->w64) moby->h34 |= 2;
    } else {
        moby->w64 = moby_class_update_funcs[moby->b22];
        if (!moby->w64) moby->h34 |= 2;
        moby->w24 = moby_class_defs_003C2990[moby->b22];
        moby->b62 = moby->w24->bE;
        moby->h34 |= moby->w24->h44;
        moby->w98 = moby->w24->w10;
        moby->f2C = moby->w24->f24;
        moby->f48 = 1.0f;
        moby->f4C = 1.0f;
        if (moby->w24->w40) {
            moby->h34 |= 0x10;
            moby->w78 = moby->w24->w40;
        }
        if (moby->w24->bF) {
            moby->b6F = 24;
            moby->h34 |= 0x400;
            moby->w70 = 0;
            moby->w74 = 0;
            moby->bBD = 0;
        }
        if (moby->w24->b6) moby->b63 = 24;
        if (moby->w24->w48) {
            moby_anim_keys(moby);
            if (moby->w24->w48->b10 >= 2) moby->h34 &= ~2;
            if (moby->w24->bC == 1) {
                if (moby->w24->w48->b10 < 2) {
                    moby->f48 = 0.0f;
                    if (moby->w24->w48->b11 < 0) moby->h34 |= 0x40;
                } else if (!moby->w64) {
                    moby->f48 = 0.8333333f;
                }
            }
        }
        moby->b7E |= moby->w24->b47;
    }
}
/* localdecomp:end func_003C2990 */

typedef struct { u8 p0[0x6]; u8 b6; u8 p7[5]; u8 bC; u8 pD; u8 bE; u8 bF; s32 w10; u8 p14[0x10]; f32 f24; u8 p28[0x18]; s32 w40; u16 h44; u8 p46; u8 b47; struct { u8 p[0x10]; u8 b10; s8 b11; } *w48; } S_3BD0D8;
typedef struct {
    u8 p0[0x21]; u8 b21; u8 b22; u8 b23; S_3BD0D8 *w24; u8 p28[4]; f32 f2C; u8 p30[4]; u16 h34; s16 h36; u8 d38[8]; u8 p40[8]; s32 w48; f32 f4C; u8 p50[0x11]; u8 b61; u8 b62; u8 b63; s32 w64; u8 p68[4]; u8 b6C; u8 b6D; u8 b6E; u8 b6F; s32 w70; s32 w74; s32 w78; u8 p7C[2]; u8 b7E; u8 p7F[0x19]; s32 w98; u8 p9C[8]; u8 bA4; u8 bA5; u8 bA6; u8 bA7; u8 bA8; u8 pA9; s16 hAA; s32 wAC; u8 pB0[0xD]; u8 bBD;
} P_3BD0D8;
extern u8 moby_class_slots[];
extern s16 moby_class_ids[];
extern s32 moby_unloaded_class_update_funcs[];
extern s32 moby_class_update_funcs[];
extern S_3BD0D8 *moby_class_defs[];
extern u32 moby_table_start;

/* localdecomp:start func_003C2C38 */
__asm__(".extern D_001DA4A0, 16");
__asm__(".extern D_001DA4B0, 16");
__asm__(".extern D_001DA4B4, 16");
__asm__(".extern D_001D9D00, 16");
typedef struct { u8 pad[0x20]; u8 b20; u8 pad21[0x33]; s32 f54; u8 pad58[0x10]; s32 f68; u8 pad6C[0x34]; s32 fA0; } DeletedMobyView;
extern u32 moby_dynamic_start; 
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
    if ((u32)moby < moby_dynamic_start) {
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
typedef struct { u8 p0[0x48]; u8 *tbl[1]; } MobyClassSeqTable;
typedef struct { u8 p0[0x24]; MobyClassSeqTable *f24; u8 p28[0x18]; u8 b40; u8 b41; u8 b42; u8 b43; u8 p44[0x14]; s32 f58; s32 f5C; u8 p60[0xC]; u8 b6C; u8 p6D; u8 b6E; } MobyKeyframeState;
extern u8 level_toc_buffer[];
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
    moby->f58 = (s32) (level_toc_buffer + (moby->b40 << 11));
  }
  moby->f5C = *((s32 *) ((moby->f24->tbl[moby->b43] + (key_offset = moby->b41 * 4)) + 0x1C));
}
/* localdecomp:end func_003C2D68 */

/* localdecomp:start func_003C2E28 */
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
s32 func_003C2F40(u8 *moby, u8 *dst) {
    u8 *out = (u8 *)0x70000000;
    u8 *src;
    s32 i;
    s32 *count = (s32 *)0x70002000;
    if (dst != 0) out = dst;
    if (moby == 0) goto fail;
    if (*(u8 **)(moby + 0x24) == 0) return 0;
    if ((*(u8 **)(moby + 0x24))[0xF] == 0) goto fail;
    D_002FC020[0] = (s32)moby;
    D_001DA4E0 = 1;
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
/* localdecomp:end func_003C2F40 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C3040);

/* localdecomp:start func_003C3050 */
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
/* localdecomp:end func_003C3140 */

/* PAL candidate for `anim_pose_slots_update` (from US draft rac3-uya-decomp func_003C3060, commit 13cf5c5).
   PAL retail calls `moby_anim_advance` (the PAL address of the callee), not the US name func_003C7250. */


/* localdecomp:start func_003C3178 */
typedef struct { u8 p0[0x13]; u8 f13; } S_BDb;
typedef struct { u8 p0[0x48]; S_BDb *arr[1]; } S_BDt;
typedef struct { u8 p0[0x20]; u8 f20; u8 p21[3]; S_BDt *f24; u8 p28[9]; u8 f31; u8 p32[0x10]; u8 f42; u8 f43; f32 f44; u8 p48[4]; f32 f4C; } S_BDa;
extern S_BDa *anim_pose_slot_owners_003C3178[16];
extern s32 anim_pose_slot_ages_003C3178[16];
extern void moby_anim_advance();
/* Ages the saved-pose slots, releasing those whose moby is gone or no longer blends from a saved
   pose. After 20 ticks, a blend of a moby with +0x31 clear may be pushed to completion and
   stepped. */
void anim_pose_slots_update(void) {
    s32 i = 0;
    S_BDa *moby;
    do {
        moby = anim_pose_slot_owners_003C3178[i];
        if (moby != 0) {
            if (moby->f20 & 0x80) { anim_pose_slot_owners_003C3178[i] = 0; goto z; }
            if (moby->f42 != 0xFF) { anim_pose_slot_owners_003C3178[i] = 0; goto z; }
            if (moby->f31 == 0 && anim_pose_slot_ages_003C3178[i] >= 20) {
                if (moby->f24->arr[moby->f43]->f13 == moby->f42) {
                    moby->f44 = 1.0f - moby->f4C;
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
/* localdecomp:end func_003C3278 */

/* localdecomp:start func_003C3310 */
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
/* localdecomp:end func_003C3310 */
