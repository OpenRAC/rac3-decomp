#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/* NTSC-U version of `moby_init`: no 50 Hz f48 = 0.8333333f case. */
/* localdecomp:start func_U_003C2898 */
extern void moby_anim_keys();
extern u32 D_U_001DA51C;
extern void fill_words();
typedef struct {
    /* 0x00 */ u8 unk_00[0x6];
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07[5];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u8 unk_46;
    /* 0x47 */ u8 unk_47;
    /* 0x48 */ MobyAnimSeqHead *unk_48;
} MobyClassDef;
extern u8 moby_class_slots_us[];
extern s16 moby_class_ids_us[];
extern s32 moby_unloaded_class_update_funcs_us[];
extern s32 moby_class_update_funcs_us[];
extern MobyClassDef *D_U_002DA7C0[];

/* Clears a moby and initializes it as class oclass: default opacity, tint, scale and light
   values, plus the class's update function, model data, animation and collision. A class that is
   not loaded gets only its update function and is flagged as such. */
void moby_init_boot_us(struct Moby *obj, s32 id)
{
    struct Moby *p = (struct Moby *)obj;
    u8 slot;
    s32 w;
    fill_words(p, 0, 0x100);
    slot = moby_class_slots_us[id];
    p->opacity = 128;
    p->class_slot = slot;
    p->hit = 255;
    p->group = 255;
    p->bounds_seq = 255;
    p->lod_dist = 255;
    w = (((s32)p - (s32)D_U_001DA51C) >> 8) << 16;
    p->light = 0x0040404000000000L;
    p->occlusion = 0x7F80;
    p->oclass = id;
    p->anim_trigger_count = 0;
    p->loop_sound = 255;
    p->grid_bounds[0] = 127;
    p->grid_bounds[2] = 128;
    p->sound_slot = 255;
    p->grid_bounds[1] = 127;
    p->pose_key = w;
    p->grid_bounds[3] = 128;
    if (moby_class_ids_us[p->class_slot] != id) {
        p->mode_flags |= 5;
        p->pclass = 0;
        p->collision = 0;
        p->update = moby_unloaded_class_update_funcs_us[p->class_slot];
        if (!(s32)p->update) p->mode_flags |= 2;
    } else {
        p->update = moby_class_update_funcs_us[p->class_slot];
        if (!(s32)p->update) p->mode_flags |= 2;
        p->pclass = D_U_002DA7C0[p->class_slot];
        p->lod_dist = p->pclass->lod_dist;
        p->mode_flags |= p->pclass->mode_flags;
        p->collision = p->pclass->collision;
        p->scale = p->pclass->scale;
        p->anim_speed = 1.0f;
        p->anim_step = 1.0f;
        if (p->pclass->glow_color) {
            p->mode_flags |= 0x10;
            p->glow_color = p->pclass->glow_color;
        }
        if (p->pclass->shadow_qw) {
            p->shadow_range = 24;
            p->mode_flags |= 0x400;
            *(s32 *)&p->ground_offset = 0;
            *(s32 *)&p->shadow_depth = 0;
            p->shadow_dir = 0;
        }
        if (p->pclass->metal_count) p->metal_dist = 24;
        if (((MobyAnimSeqHead *)p->pclass->sequences[0])) {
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
}
/* localdecomp:end func_U_003C2898 */
