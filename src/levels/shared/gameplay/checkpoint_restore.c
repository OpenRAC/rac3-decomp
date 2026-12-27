#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_00236b90.h"
#include "names/levels/single/d_l01_00237800.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/ui_types.h"
#include "structs/stream.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L01_004A3848 */
#include "vu0.h"

typedef struct {
    s32 valid;
    u8 pad04[0xC];
    vu0_q unk_10;
    vu0_q unk_20;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    u8 unk_3C, unk_3D, unk_3E, unk_3F, unk_40, unk_41;
    u8 pad42[2];
    f32 unk_44, unk_48, unk_4C, unk_50;
    s32 character;
    s32 unk_58;
    s32 state;
    u8 moby_patches[0xC04];
    s32 unk_C64;
    s32 unk_C68;
    u8 padC6C[4];
} CheckpointRecord;
typedef struct {
    u8 pad0[0x40];
    u8 unk_40, unk_41, unk_42, unk_43;
    u8 pad44[0xB4 - 0x44];
    s32 unk_B4;
} CheckpointSoundSlotsView;
extern struct Hero hero;
extern struct CheckpointSavedRecord checkpoint_saved_record;
extern CheckpointRecord checkpoint_live_record;
extern CheckpointSoundSlotsView sound_slots_base;
extern StreamState sound_stream_state;
extern s32 level_chunk_current[];
extern u8 level_fog_red;
__asm__(".extern D_L01_001DF9E4, 16");
extern u8 level_fog_green;
__asm__(".extern D_L01_001DF9E5, 16");
extern u8 level_fog_blue;
__asm__(".extern D_L01_001DF9E6, 16");
extern f32 level_fog_near_dist;
__asm__(".extern D_L01_001DF9E8, 16");
extern f32 level_fog_far_dist;
__asm__(".extern D_L01_001DF9EC, 16");
extern f32 level_fog_near_intensity;
__asm__(".extern D_L01_001DF9F0, 16");
extern f32 level_fog_far_intensity;
extern struct Moby *moby_array;
extern struct Moby *moby_array_end;
__asm__(".extern D_L01_001E001C, 16");
__asm__(".extern D_L01_001E0020, 16");
extern void fill_words(void *, s32, s32);
extern void copy_memory_aligned(void *, void *, s32);
extern void level_chunk_load(s32, s32);
extern void hero_set_character(s32, s32, void *);
extern void moby_update_bounds(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void camera_reset_follow(s32, s32);
extern void checkpoint_moby_patches_apply(void);
extern void vec_set_length(void *, void *, f32);
extern void fps_cam_reset(void *, void *, f32, f32);

/* Restores the saved checkpoint: hero position, rotation and settings, the level chunk, the
   hero's character and the patched moby variables, then resets the camera. With no saved
   checkpoint it only clears the working copy. */
void checkpoint_restore(void) {
    vu0_v4 camera_target;
    s32 i;
    s32 character;
    hero.area = 15;
    if (checkpoint_saved_record.valid == 0) {
        fill_words(&checkpoint_live_record, 0, 0xC70);
        return;
    }
    copy_memory_aligned(&checkpoint_live_record, &checkpoint_saved_record, 0xC70);
    *(vu0_q *)&hero.pos = checkpoint_saved_record.unk_10;
    *(vu0_q *)&hero.rot = checkpoint_saved_record.unk_20;
    *(s32 *)&hero.body_moby->light = checkpoint_saved_record.unk_30;
    *(s32 *)hero.body_moby->colour = checkpoint_saved_record.unk_34;
    sound_slots_base.unk_B4 = checkpoint_saved_record.unk_38;
    sound_slots_base.unk_40 = checkpoint_saved_record.unk_3C;
    sound_slots_base.unk_41 = checkpoint_saved_record.unk_3D;
    sound_slots_base.unk_42 = checkpoint_saved_record.unk_3E;
    sound_slots_base.unk_43 |= 7;
    sound_stream_state.channels[0].track = checkpoint_saved_record.unk_C64;
    if (level_chunk_current[0] != checkpoint_saved_record.unk_C68) {
        level_chunk_load(checkpoint_saved_record.unk_C68, checkpoint_saved_record.unk_C64);
    }
    level_fog_red = checkpoint_saved_record.unk_3F;
    level_fog_green = checkpoint_saved_record.unk_40;
    level_fog_blue = checkpoint_saved_record.unk_41;
    level_fog_near_dist = checkpoint_saved_record.unk_44;
    level_fog_far_dist = checkpoint_saved_record.unk_48;
    level_fog_near_intensity = checkpoint_saved_record.unk_4C;
    level_fog_far_intensity = checkpoint_saved_record.unk_50;
    character = checkpoint_saved_record.unk_54;
    if (character != 0 && character != 3) {
        s32 class_id = 0;
        switch (character) {
        case 1:
            class_id = 0x57;
            break;
        case 2:
            class_id = 0x1A3;
            break;
        default:
            break;
        }
        for (i = 0; &moby_array[i] < moby_array_end; i++) {
            if (moby_array[i].oclass == class_id) {
                hero_set_character(checkpoint_saved_record.unk_54, checkpoint_saved_record.unk_5C, &moby_array[i]);
                break;
            }
        }
    }
    moby_update_bounds(hero.body_moby);
    mat3_from_euler_vu0(hero.body_moby->matrix, &hero.rot);
    camera_reset_follow(0, 1);
    checkpoint_moby_patches_apply();
    vec_set_length(&camera_target, &hero.unk_10[16], hero.look_eye_height);
    vec_add_ab(&camera_target, &camera_target, &hero.pos);
    fps_cam_reset(hero.look_cam_matrix, &camera_target, hero.rot.z, 0.0f);
}
/* localdecomp:end func_L01_004A3848 */
