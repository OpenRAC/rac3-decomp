#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/gameplay/level_sound_play.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 level_sound_play(s32, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 39DB38.c's earlier functions (tools/port_from_us.py) */
typedef struct {
    u8 pad0[0x100];
    f32 cur[16];
    f32 prev[16];
    u8 pad180[0xE];
    s16 head;
    s32 cnt;
    u8 pad194[0xC];
    s32 x1A0;
    s32 x1A4;
    s32 x1A8;
    s32 x1AC;
    s32 x1B0;
    s32 x1B4;
    s32 x1B8;
    s32 x1BC;
    s32 x1C0;
    s32 x1C4;
    s32 x1C8;
    s32 x1CC;
    s32 x1D0;
    s32 x1D4;
    s32 x1D8;
    u8 pad1DC[4];
    s32 hist[30];
    f32 ang[30];
    f32 mag[30];
    s32 x348;
    s32 idx;
    s32 count;
    s32 btn[7];
    s32 btn2[7];
    f32 an[7][16];
    u8 pad54C;
    u8 x54D;
    u8 x54E;
    u8 x54F;
    u8 pad550[0x18];
    s32 delay;
} PadInput;
extern s32 game_mode;
extern u8 mirror_mode_enabled[];
extern f32 vec_length_xy(f32 *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
#define SWAP_LR(x) \
    if ((x) & 0x8000) { (x) = ((x) & ~0x8000) | 0x2000; } \
    else if ((x) & 0x2000) { (x) = ((x) & ~0x2000) | 0x8000; }
typedef struct PadDevice {
    u8 pad[0x188]; u8 f188; u8 f189; u8 pad18A[0x198 - 0x18A];
    s32 f198; s32 f19C; s32 f1A0; u8 pad1A4[8]; s32 f1AC; s32 f1B0; u8 pad1B4[8]; s32 f1BC;
    u8 pad1C0[0x1DC - 0x1C0]; s32 f1DC; u8 pad1E0[0x348 - 0x1E0]; s32 f348;
    u8 pad34C[0x54C - 0x34C]; u8 f54C; u8 pad54D[3]; u8 f550; u8 f551[6]; u8 f557; u8 f558; u8 pad559[3];
    s32 f55C; s32 f560; s32 f564; u8 pad568[4];
    void (*f56C)(struct PadDevice *, u8 *, s32, s32); s32 f570; u8 f574; u8 f575;
} PadDevice;
extern PadDevice *pad_player;
extern u8 pad_player_not_ready;
extern u8 pad_raw_packet[8];
extern void pad_update(PadInput *, u8 *, s32);
extern s32 sce_pad_get_state(s32, s32);
extern s32 sce_pad_info_mode(s32, s32, s32, s32);
extern s32 sce_pad_set_main_mode(s32, s32, s32, s32);
extern s32 sce_pad_get_req_state(s32, s32);
extern s32 sce_pad_info_act(s32, s32, s32, s32);
extern s32 sce_pad_set_actuator_align(s32, s32, u8 *);
extern s32 sce_pad_has_full_button_mask(s32, s32);
extern s32 sce_pad_enter_press_mode(s32, s32);
extern s32 mtap_get_connection(s32);
extern s32 sce_pad_read(s32, s32, u8 *);
extern s32 sce_pad_set_actuators(s32, s32, u8 *);
typedef struct { u8 pad[0x5C0]; } S_39E8E0;
extern S_39E8E0 D_001CD0C0[];
void pad_device_update(S_39E8E0 *);
typedef struct { u8 pad[0xA4]; u8 arr[1]; } PadButtonOptions;
extern PadButtonOptions game_settings;
extern u8 hero_body_kind[];
typedef struct { u8 pad[8]; s32 f8; s32 fC; u8 pad2[9]; u8 f19; } SoundEntry;
extern s32 front_published_camera[];
extern f32 vec_distance(void *, void *);
extern s32 sound_volume(f32 *, void *, f32, f32, f32);
typedef struct { s32 pad; f32 *q; } S_39EB38;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_39EB98;
typedef struct { u8 pad[0x50]; f32 f50; } O_39EB98;
extern u8 D_00222800[];
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(V4_39EB98 *, V4_39EB98 *, V4_39EB98 *);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
typedef struct { u8 p[0xC]; s32 fC; s32 f10; } T;
extern T game_settings_b;
extern s32 sound_previous_group_volumes[];
extern void copy_qwords(void *, void *, s32);
extern s32 D_001685EC[];
extern s32 snd_queue_command_51(s32, s32);
extern u8 sound_slots_base_short[];
typedef struct { u8 pad[0x1200]; s32 x1200; u8 pad2[0x25C0 - 0x1204]; s32 x25C0; } HeroSoundOwners;
typedef struct { u8 pad[0x50]; u8 b50; u8 pad2[0x2F]; } SoundSlotState;
extern HeroSoundOwners hero[];
extern SoundSlotState sound_slots_base[];
typedef int u128_39FBD8 __attribute__((mode(TI)));
extern s32 sound_volume_at(void *, void *, void *, void *);
typedef struct 
{
  u8 p0[0xC4];
  u8 *c4;
  u8 pC8[0x18];
  u128_39FBD8 qE0;
  u128_39FBD8 qF0;
} SoundSlotStartView;
typedef struct { u8 b[0x80]; } R_39FBD8;
extern s32 D_001D5B98_003A4FF8;
extern u8 sound_start_serial;
extern u8 front_camera_views[];
extern s32 rand_below(s32);
typedef struct { u8 pad[0xD]; u8 bD; u8 pad2[0x1A]; s32 f28; } MobyClassSounds;
typedef struct { u8 pad[0x24]; MobyClassSounds *o; } SoundMoby;
extern u8 sound_slots_base_short[];
extern s32 sound_start();

/* localdecomp:start func_003A5348 */
extern s32 sound_def_table;
extern s32 level_sound_count;
extern u8 sound_slots_base_short[];
extern s32 sound_start();
/* Plays entry sound_index of the level's sound table on moby (which may be 0). Returns the slot
   index, or -1. */
s32 level_sound_play(s32 sound_index, s32 flags, s32 moby) {
    s32 slot_index;
    u8 *slot_base;
    if (sound_def_table == 0) return -1;
    if (sound_index >= level_sound_count) return -1;
    slot_index = sound_start(sound_def_table + sound_index * 32, flags, moby, 0, 0x400);
    if (slot_index >= 0) {
        slot_base = sound_slots_base_short + slot_index * 128;
        *(s32 *)(slot_base + 0xDC) = moby;
        *(s16 *)(slot_base + 0xCA) = sound_index;
    }
    return slot_index;
}
/* localdecomp:end func_003A5348 */

LINKER_REMNANT("asm/remnants", func_003A53D8);
