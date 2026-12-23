#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_00236b90.h"
#include "names/levels/single/d_l01_00237800.h"

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0xB2 - 0x36];
    s16 fB2;
    u8 padB4[0x100 - 0xB4];
} GameModeHandlerLeaveMoby;

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x4B90 - 0x4958];
    u8 f4B90[1];
    u8 pad2[0x6D28 - 0x4B91];
    u8 fX[1];
} MenuDiscTableView;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 pad[3];
} Ent_0049AB20;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad[3];
} S_2EC7A8;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;
typedef struct {
    s32 v[12][3];
} OptionsButtonLabels;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} UnlockMenuRow;
typedef struct {
    s32 offset;
    s32 data;
    u16 size;
    s16 kind;
    s16 arg1;
    s16 arg0;
} GuiLayoutEntry;
typedef struct {
    s32 count;
    GuiLayoutEntry entries[1];
} GuiLayoutTable;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    u8 pad[11];
} S_2EC760_0049E648;

/* localdecomp:start func_L01_004A3848 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0xAA - 0x36];
    s16 fAA;
    u8 padAC[0xB2 - 0xAC];
    s16 fB2;
    u8 padB4[0x100 - 0xB4];
} CheckpointMoby;
typedef int u128_004A3848 __attribute__((mode(TI)));
typedef struct {
    s32 valid;
    u8 pad04[0xC];
    u128_004A3848 q10;
    u128_004A3848 q20;
    s32 w30;
    s32 w34;
    s32 w38;
    u8 b3C, b3D, b3E, b3F, b40, b41;
    u8 pad42[2];
    f32 f44, f48, f4C, f50;
    s32 w54;
    s32 w58;
    s32 w5C;
    u8 moby_patches[0xC04];
    s32 wC64;
    s32 wC68;
    u8 padC6C[4];
} CheckpointRecord;
typedef struct {
    u8 pad0[0x20];
    u8 v20[0x10];
    u8 pad30[0x68];
    f32 f98;
    u8 pad9C[0x1540 - 0x9C];
    u8 b1540[0x16CC - 0x1540];
    f32 f16CC;
    u8 pad16D0[0x25C0 - 0x16D0];
    u8 *p25C0;
    u8 pad25C4[0x25F7 - 0x25C4];
    u8 b25F7;
} HeroCheckpointView;
typedef struct {
    u8 pad0[0x40];
    u8 b40, b41, b42, b43;
    u8 pad44[0xB4 - 0x44];
    s32 wB4;
} CheckpointSoundSlotsView;
typedef struct {
    u8 pad0[0x48];
    s16 h48;
} CheckpointSoundStreamView;

extern HeroCheckpointView hero;
extern CheckpointRecord checkpoint_saved_record;
extern CheckpointRecord checkpoint_live_record;
extern CheckpointSoundSlotsView sound_slots_base;
extern CheckpointSoundStreamView sound_stream_state;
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
extern CheckpointMoby *moby_array;
extern CheckpointMoby *moby_array_end;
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
    hero.b25F7 = 15;
    if (checkpoint_saved_record.valid == 0) {
        fill_words(&checkpoint_live_record, 0, 0xC70);
        return;
    }
    copy_memory_aligned(&checkpoint_live_record, &checkpoint_saved_record, 0xC70);
    *(u128_004A3848 *)((u8 *)&hero + 0x80) = checkpoint_saved_record.q10;
    *(u128_004A3848 *)((u8 *)&hero + 0x90) = checkpoint_saved_record.q20;
    *(s32 *)(hero.p25C0 + 0x38) = checkpoint_saved_record.w30;
    *(s32 *)(hero.p25C0 + 0x3C) = checkpoint_saved_record.w34;
    sound_slots_base.wB4 = checkpoint_saved_record.w38;
    sound_slots_base.b40 = checkpoint_saved_record.b3C;
    sound_slots_base.b41 = checkpoint_saved_record.b3D;
    sound_slots_base.b42 = checkpoint_saved_record.b3E;
    sound_slots_base.b43 |= 7;
    sound_stream_state.h48 = checkpoint_saved_record.wC64;
    if (level_chunk_current[0] != checkpoint_saved_record.wC68) {
        level_chunk_load(checkpoint_saved_record.wC68, checkpoint_saved_record.wC64);
    }
    level_fog_red = checkpoint_saved_record.b3F;
    level_fog_green = checkpoint_saved_record.b40;
    level_fog_blue = checkpoint_saved_record.b41;
    level_fog_near_dist = checkpoint_saved_record.f44;
    level_fog_far_dist = checkpoint_saved_record.f48;
    level_fog_near_intensity = checkpoint_saved_record.f4C;
    level_fog_far_intensity = checkpoint_saved_record.f50;
    character = checkpoint_saved_record.w54;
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
            if (moby_array[i].fAA == class_id) {
                hero_set_character(checkpoint_saved_record.w54, checkpoint_saved_record.w5C, &moby_array[i]);
                break;
            }
        }
    }
    moby_update_bounds(hero.p25C0);
    mat3_from_euler_vu0(hero.p25C0 + 0xC0, (u8 *)&hero + 0x90);
    camera_reset_follow(0, 1);
    checkpoint_moby_patches_apply();
    vec_set_length(&camera_target, hero.v20, hero.f16CC);
    vec_add_ab(&camera_target, &camera_target, (u8 *)&hero + 0x80);
    fps_cam_reset(hero.b1540, &camera_target, hero.f98, 0.0f);
}
/* localdecomp:end func_L01_004A3848 */
