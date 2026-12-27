#include "common.h"
#include "names/us/frontbin.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/* NTSC-U version of `moby_init`: no 0.8333333f (50/60 Hz) fallback for f48. */
/* localdecomp:start func_U_003BD0D8 */
extern void moby_anim_keys();
extern void fill_words();
typedef struct {
    /* 0x00 */ u8 unk_00[0x6];
    /* 0x06 */ u8 metal_count;
    /* 0x07 */ u8 unk_07[5];
    /* 0x0C */ u8 seq_count;
    /* 0x0D */ u8 sound_count;
    /* 0x0E */ u8 lod_dist;
    /* 0x0F */ u8 shadow_qw;
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ f32 scale;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ s32 glow_color;
    /* 0x44 */ u16 mode_flags;
    /* 0x46 */ u8 kind;
    /* 0x47 */ u8 armor_tint;
    /* 0x48 */ MobyInitMobyAnimSeqHead *unk_48;
} MobyClassDef;
extern u8 moby_class_slots_us[];
extern s16 moby_class_ids_us[];
extern s32 moby_unloaded_class_update_funcs_us[];
extern s32 moby_class_update_funcs_us[];
extern MobyClassDef *D_U_002D67C0[];
extern u32 D_U_001DA51C;
__asm__(".extern D_U_001DA51C, 16");
/* Clears a moby and initializes it as class oclass: default opacity, tint, scale and light
   values, plus the class's update function, model data, animation and collision. A class that is
   not loaded gets only its update function and is flagged as such. */
void moby_init(struct Moby *moby, s32 idx) {
    struct Moby *p = (struct Moby *)moby;
    MobyClassDef *s;
    u8 c;
    fill_words(p, 0, 0x100);
    p->class_slot = moby_class_slots_us[idx];
    c = p->class_slot;
    p->opacity = 0x80;
    p->hit = 0xFF;
    p->group = 0xFF;
    p->bounds_seq = 0xFF;
    p->lod_dist = 0xFF;
    p->light = 0x40404000000000;
    p->occlusion = 0x7F80;
    p->pose_key = ((s32)((u32)p - D_U_001DA51C) >> 8) << 16;
    p->oclass = idx;
    p->anim_trigger_count = 0;
    p->loop_sound = 0xFF;
    p->grid_bounds[0] = 0x7F;
    p->grid_bounds[2] = 0x80;
    p->sound_slot = 0xFF;
    p->grid_bounds[1] = 0x7F;
    p->grid_bounds[3] = 0x80;
    if (moby_class_ids_us[c] != idx) {
        p->mode_flags |= 5;
        p->pclass = 0;
        p->collision = 0;
        p->update = moby_unloaded_class_update_funcs_us[p->class_slot];
        if ((s32)p->update == 0) p->mode_flags |= 2;
        return;
    }
    p->update = moby_class_update_funcs_us[c];
    if ((s32)p->update == 0) p->mode_flags |= 2;
    s = D_U_002D67C0[p->class_slot];
    p->pclass = s;
    p->lod_dist = s->lod_dist;
    p->mode_flags |= s->mode_flags;
    p->collision = s->collision;
    p->scale = s->scale;
    p->anim_speed = 1.0f;
    p->anim_step = 1.0f;
    if (s->glow_color) {
        p->mode_flags |= 0x10;
        p->glow_color = s->glow_color;
    }
    if (p->pclass->shadow_qw) {
        p->shadow_range = 0x18;
        p->mode_flags |= 0x400;
        *(s32 *)&p->ground_offset = 0;
        *(s32 *)&p->shadow_depth = 0;
        p->shadow_dir = 0;
    }
    if (p->pclass->metal_count) p->metal_dist = 0x18;
    if (((MobyInitMobyAnimSeqHead *)p->pclass->sequences[0])) {
        moby_anim_keys(p);
        if (p->pclass->sequences[0]->frame_count >= 2) p->mode_flags &= ~2;
        if (p->pclass->seq_count == 1) {
            if (p->pclass->sequences[0]->frame_count < 2) {
                p->anim_speed = 0.0f;
                if (p->pclass->sequences[0]->sound < 0) p->mode_flags |= 0x40;
            }
        }
    }
    p->armor_tint |= p->pclass->armor_tint;
}
/* localdecomp:end func_U_003BD0D8 */
