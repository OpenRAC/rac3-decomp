#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/update_all_pads.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void update_all_pads(void);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 pad_button_for(s32, s32);
extern void func_003A4260(void);
extern s32 sound_find_free_slot(s32);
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

/* localdecomp:start func_003A3B70 */
typedef struct { u8 pad[0x5C0]; } S_39E8E0;
extern S_39E8E0 D_001CD0C0[];
void pad_device_update(S_39E8E0 *);
/* Polls all eight pad records at D_001CD0C0. */
void update_all_pads(void) {
    s32 i;
    for (i = 0; i < 8; i++) pad_device_update(&D_001CD0C0[i]);
}
/* localdecomp:end func_003A3B70 */

/* localdecomp:start func_003A3BB8 */
typedef struct { u8 pad[0xA4]; u8 arr[1]; } PadButtonOptions;
extern PadButtonOptions game_settings;
extern u8 hero_body_kind[];
/* Returns the button mask to use in place of the default mask `buttons`. When the option byte
   for `option_index` is set (and `hero_body_kind` is zero), 0x40 becomes 0x44, 4 becomes 1 and 8
   becomes 2; otherwise the mask is unchanged. */
s32 pad_button_for(s32 buttons, s32 option_index) {
    if (game_settings.arr[option_index] != 0 && hero_body_kind[0] == 0) {
        switch (buttons) {
        case 0x40: return 0x44;
        case 4: return 1;
        case 8: return 2;
        }
    }
    return buttons;
}
/* localdecomp:end func_003A3BB8 */

/* localdecomp:start func_003A3C30 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_39E9A0;
extern s32 front_published_camera[];
extern V4_39E9A0 front_line_hit_point[];
extern s32 D_001A30F4[];
extern void rand_direction(s32, f32, f32);
extern s32 coll_line();
extern void vec_scale(void *, void *, f32);

/* Writes to out a random point 0.5 to 6 units from center (`front_published_camera`, probably the camera
   position, when center is 0). If the line from center to that point is blocked, the point is
   pulled back to three quarters of the way to the hit. */
void random_point_near(void *out, void *center) {
    if (center == 0) {
        center = front_published_camera;
    }
    rand_direction((s32)out, 0.5f, 6.0f);
    vec_add_ab(out, out, center);
    if (coll_line(center, out, 0x82, D_001A30F4[0], 0) != 0) {
        vec_sub_ba(out, &front_line_hit_point, center);
        vec_scale(out, out, 0.75f);
        vec_add_ba(out, out, center);
    }
}
/* localdecomp:end func_003A3C30 */

extern V4_39E9A0 front_published_camera_0039E9A0[];
extern s32 D_001A30F4[];
extern s32 coll_line();
extern void vec_scale_0039E9A0(void *, void *, f32);

LINKER_REMNANT("asm/remnants", func_003A3CE8);

/* localdecomp:start func_003A3CF0 */
typedef struct { u8 pad[8]; s32 far_volume; s32 near_volume; u8 pad2[9]; u8 f19; } SoundEntry;
/* Returns a sound entry's volume at distance: the near volume up to `near`, the far volume from
   `far` on, and in between a linear blend, or a squared falloff if the entry's flag bit 0 or
   use_squared is set. */
s32 sound_volume(f32 *entry_data, void *use_squared, f32 distance, f32 near, f32 far) {
    SoundEntry *entry = (SoundEntry *)entry_data;
    s32 far_volume = entry->far_volume;
    f32 remaining;
    if ((entry->f19 & 1) || use_squared != 0) {
        if (distance <= near) return entry->near_volume;
        if (far <= distance) return far_volume;
        remaining = far - distance;
        return far_volume + (s32)((remaining * remaining * (f32)(entry->near_volume - far_volume)) / ((far - near) * (far - near)));
    }
    if (distance <= near) return entry->near_volume;
    if (!(far <= distance)) return far_volume + (s32)(((far - distance) * (f32)(entry->near_volume - far_volume)) / (far - near));
    return far_volume;
}
/* localdecomp:end func_003A3CF0 */

/* localdecomp:start func_003A3DC8 */
extern s32 front_published_camera[];
extern f32 vec_distance(void *, void *);
extern s32 sound_volume(f32 *, void *, f32, f32, f32);
typedef struct { s32 pad; f32 *entry; } S_39EB38;
/* Returns the volume of the slot's sound entry as heard at listener (`front_published_camera` when 0) from
   position, using the entry's first two floats as the near and far distances. */
s32 sound_volume_at(S_39EB38 *slot, void *position, void *listener, void *use_squared) {
    f32 distance;
    if (listener == 0) listener = front_published_camera;
    distance = vec_distance(position, listener);
    return sound_volume(slot->entry, use_squared, distance, slot->entry[0], slot->entry[1]);
}
/* localdecomp:end func_003A3DC8 */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_39EB98;
typedef struct { u8 pad[0x50]; f32 f50; } O_39EB98;
extern u8 D_00222800[];
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(V4_39EB98 *, V4_39EB98 *, V4_39EB98 *);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
/* localdecomp:start func_003A3E28 */
typedef struct { u8 pad[0x50]; f32 pan_angle; } SoundSlotPan;
typedef int u128_t __attribute__((mode(TI)));
/* Returns the direction of position around the camera in degrees, for stereo panning. When a
   horizontal length check on the vector w is under 2 (probably meant for sources very close by),
   the angle moves at most 0.2 radians per call from the slot's previous one. Same code as
   boot_elf's func_003A4228. */
s32 sound_pan(SoundSlotPan *slot, u128_t *position) {
    V4_39EB98 view[4];
    V4_39EB98 v[1];
    V4_39EB98 w[1];
    V4_39EB98 p[1];
    f32 angle, delta;
    matrix_transpose_rotation(view, D_00222800);
    *(u128_t *)v = *(u128_t *)(D_00222800 - 0x380);
    {
        u128_t x;
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(v[0]));
        __asm__("vsub.xyz %0, $vf0, %1" : "=j"(x) : "j"(x));
        __asm__("sqc2 %1, %0" : "=m"(v[0]) : "j"(x));
    }
    v[0].w = 1.0f;
    vec4_transform(&view[3], v, view);
    *(u128_t *)p = *position;
    p[0].w = 1.0f;
    vec4_transform(p, p, view);
    angle = -fast_atan2(p[0].x, p[0].y);
    if (angle < 0.0f) angle += 6.2831855f;
    if (vec_length_xy((f32 *)w) < 2.0f) {
        if (slot->pan_angle >= 0.0f) {
            delta = angle_sub(angle, slot->pan_angle);
            if (delta > 0.2f) angle = angle_add(slot->pan_angle, 0.2f);
            else if (delta < -0.2f) angle = angle_sub(slot->pan_angle, 0.2f);
        }
        slot->pan_angle = angle;
    } else {
        slot->pan_angle = -1.0f;
    }
    return angle * 180.0f * 0.31830987f;
}
/* localdecomp:end func_003A3E28 */

/* localdecomp:start func_003A3FE0 */
typedef struct { u8 p[0xC]; s32 fC; s32 f10; } T;
extern T game_settings_b;
extern s32 sound_previous_group_volumes[];
extern void copy_qwords(void *, void *, s32);
/* Rebuilds the sound group volumes from the two volume settings in `game_settings`, keeping the old
   ones, and sets a dirty bit for each of the first six groups that changed. */
void sound_group_volumes_rebuild(void) {
    s32 *previous = sound_previous_group_volumes;
    s32 *volumes = previous - 8;
    s32 *old_volume, *new_volume, *q;
    s32 i, level, scaled, changed;
    copy_qwords(previous, volumes, 0x20);
    level = game_settings_b.f10;
    volumes[1] = game_settings_b.fC;
    volumes[2] = level;
    volumes[5] = level * 25 / 32;
    previous[-8] = level * 7 / 10;
    scaled = level * 6 / 10;
    volumes[3] = scaled;
    volumes[4] = scaled;
    old_volume = previous;
    new_volume = volumes;
    q = new_volume;
    for (i = 0; i < 6; i++) {
        changed = (*old_volume != *new_volume);
        q[0x6C8] |= changed << i;
        old_volume++;
        new_volume++;
    }
}
/* localdecomp:end func_003A3FE0 */

/* localdecomp:start func_003A40D0 */
typedef struct { s32 a, b, c, d, e; } SoundReverbParams;
typedef struct { u8 p0[8]; s32 f8; } SoundModeSettings;
extern SoundModeSettings game_settings_b_003A40D0;
extern u8 front_sound_listener_history[];
extern u8 sound_slots_base_f[];
extern void func_13B3F8(s32);
extern void snd_queue_command_0b(s32);
extern s32 snd_queue_command_64(s32);
extern s32 snd_queue_command_4e(s32, s32, s32);
extern void snd_queue_command_09(s32, s32); /* returns s32; retail calls it as void (`front_sound_update`) */
extern void snd_queue_command_60(s32, SoundReverbParams *);
extern void sound_group_volumes_rebuild_f(void);
extern void sound_records_reset_front(void);
typedef int Q_3A4390 __attribute__((mode(TI)));
/* Initializes the sound system: clears the listener history and the 52 slots, configures the IOP
   sound library, then computes the group volumes and sends them. */
void sound_init(void) {
    s32 i;
    u8 *manager, *slot_base;
    s32 *volumes;
    SoundReverbParams params;
    for (i = 0; i < 4; i++) {
        qzero(front_sound_listener_history + i * 0x10);
    }
    manager = sound_slots_base_f;
    *(s32 *)(manager + 0x48) = 0;
    *(s32 *)(manager + 0x4C) = 0;
    slot_base = manager;
    for (i = 0x33; i >= 0; i--) {
        *(s32 *)(slot_base + 0xC0) = 0;
        *(u8 *)(slot_base + 0xD0) = 0;
        slot_base += 0x80;
    }
    func_13B3F8(2);
    snd_queue_command_0b(game_settings_b_003A40D0.f8 == 0);
    snd_queue_command_64(1);
    snd_queue_command_4e(1, 0x18, 0x2F);
    snd_queue_command_4e(2, 0x18, 0x2F);
    snd_queue_command_4e(4, 0x18, 0x2F);
    snd_queue_command_4e(5, 0x18, 0x2F);
    snd_queue_command_4e(6, 0x18, 0x2F);
    sound_group_volumes_rebuild_f();
    volumes = (s32 *)sound_slots_base_f;
    snd_queue_command_09(0, volumes[0]);
    snd_queue_command_09(1, volumes[1]);
    snd_queue_command_09(2, volumes[2]);
    snd_queue_command_09(3, volumes[3]);
    snd_queue_command_09(4, volumes[4]);
    snd_queue_command_09(5, volumes[5]);
    snd_queue_command_09(6, volumes[2]);
    params.a = 6;
    params.b = 0x3B;
    params.c = 0x6666;
    params.d = 0x8000;
    params.e = 0x8000;
    snd_queue_command_60(0, &params);
    sound_records_reset_front();
}
/* localdecomp:end func_003A40D0 */

/* localdecomp:start func_003A4260 */
extern s32 D_001685EC[];
extern void snd_queue_command_51(s32, s32);
/* Calls `snd_queue_command_51` with 2 and the word at D_001685EC. */
void func_003A4260(void) {
    snd_queue_command_51(2, D_001685EC[0]);
}
/* localdecomp:end func_003A4260 */

/* localdecomp:start func_003A4288 */
/* The sound manager's per-frame voice update; the same routine as level 39's func_L39_005F1718
 * (src/levels/shared/L39_005F1718.c) without its occlusion pass, and the frontbin twin of boot_elf's
 * func_003A4688. `snd_queue_command_09` is declared void here (it returns s32): retail compiled its calls as void
 * calls (v0 free for the vol[0] >>= 1 load), as src/levels/shared/L01_004A9E58.c declares it. */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A;
typedef struct { u8 pad0[0x18]; u8 b18; u8 b19; s16 sound_id; s32 bank_index; } Info_3A;
typedef struct { u8 pad0[0x10]; V4_3A pos; u8 b20; u8 pad21[0xC0 - 0x21]; u8 mtx[0x40]; } Moby_3A;
typedef struct {
    u32 handle;                 /* 0x00 */
    Info_3A *info;        /* 0x04 */
    s32 pad08;                  /* 0x08 */
    s16 vol;                    /* 0x0C */
    u16 cnt;                    /* 0x0E */
    u8 state;                   /* 0x10 */
    u8 pad11[2];
    u8 serial;            /* 0x13 */
    s32 pitch_bend;       /* 0x14 */
    s32 pitch_mod;        /* 0x18 */
    Moby_3A *moby;        /* 0x1C */
    V4_3A pos;            /* 0x20 */
    V4_3A offset;         /* 0x30 */
    s32 s40;              /* 0x40 */
    u8 pad44[8];
    s32 sent_serial;                    /* 0x4C */
    u8 pad50[4];
    u8 b54[4];                  /* 0x54 */
    s32 flags;                  /* 0x58 */
    u8 b5C[36];                 /* 0x5C */
} Slot_3A;
typedef struct {
    s32 vol[8];                 /* 0x00 */
    s32 prev[8];                /* 0x20 */
    u8 b40, b41, b42, b43;      /* 0x40 */
    s32 s44;                    /* 0x44 */
    s32 history_index;          /* 0x48 */
    s32 pad4C;
    V4_3A listener_history[4]; /* 0x50 */
    s32 bank_handles[6];       /* 0x90 */
    s32 sA8;                   /* 0xA8 */
    s16 duck_state;            /* 0xAC */
    s16 duck_frames;           /* 0xAE */
    s32 padB0;
    s32 sB4;                    /* 0xB4 */
    u8 padB8[8];
    Slot_3A slots[52];    /* 0xC0 */
    V4_3A vecs[6];        /* 0x1AC0 */
    s32 dirty_volumes;    /* 0x1B20 */
} G_3A;

extern s32 camera_underwater[];
extern f32 camera_water_height[];
extern u8 front_end_active;
extern s32 sound_duck_request;
extern s32 game_mode;
extern s16 ship_sequence_mode __attribute__((section(".data")));
extern V4_3A hero_carried;
extern V4_3A front_published_camera_003A4288;
extern void snd_Pump(void);
extern void sound_group_volumes_rebuild(void);
extern void random_point_near(void *, void *);
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void snd_queue_command_10(s32, s32, s32, s32);
extern void snd_queue_command_09(s32, s32);
extern void snd_queue_command_15(s32);
extern void snd_queue_command_19(s32, void *, void *);
extern void snd_queue_command_21(s32, s32, s32, s32, s32, s32, void *, void *);
extern void snd_queue_command_11(s32, s32, s32, s32, s32, s32, void *, void *);
extern s32 sound_doppler_pitch_mod(s32);
extern void func_13CA28(void);
extern void func_13CA20(void);
extern void stream_update(void);
extern void voice_update_callback();
extern void sound_slot_start_callback();
extern s32 timer_tick(void *);
extern void fill_words(void *, s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern s32 sound_volume_at_003A4288(void *, void *, void *, void *);
extern s32 sound_pan_003A4288(void *, void *);
extern u8 sound_slots_base_003A4288[];
static __inline__ void copy_3A(V4_3A *d, V4_3A *s) {
    *d = *s;
}

s32 front_sound_update(void) {
    V4_3A pos;
    V4_3A listener_velocity;
    V4_3A velocity;
    s32 actions[52];
    s32 volumes[52];
    f32 approach_speeds[52];
    V4_3A t;
    s32 i;
    s32 underwater;
    f32 water_height;
    Slot_3A *slots = ((G_3A *)sound_slots_base_003A4288)->slots;

    underwater = camera_underwater[0];
    water_height = 0.0f;
    if (underwater != 0) {
        water_height = camera_water_height[0];
    }
    snd_Pump();
    sound_group_volumes_rebuild();
    {
        u8 stream_flags = ((G_3A *)sound_slots_base_003A4288)->b43;
        if (stream_flags & 8) {
            snd_queue_command_50(2, 0, 0, 0, 0);
        } else if (stream_flags & 0x13) {
            snd_queue_command_50(2, ((G_3A *)sound_slots_base_003A4288)->b40, ((G_3A *)sound_slots_base_003A4288)->sB4,
                          ((G_3A *)sound_slots_base_003A4288)->b41, ((G_3A *)sound_slots_base_003A4288)->b42);
        } else if (stream_flags & 4) {
            snd_queue_command_10(2, ((G_3A *)sound_slots_base_003A4288)->sB4, 0xC, 3);
        }
    }
    ((G_3A *)sound_slots_base_003A4288)->b43 = 0;
    if ((game_mode == 0 || game_mode == 2) && front_end_active == 0) {
        random_point_near(&pos, 0);
    }
    {
        s32 j, k, n, h;
        f32 base;
        n = 0;
        qzero(&listener_velocity);
        h = ((G_3A *)sound_slots_base_003A4288)->history_index + 1;
        h %= 4;
        ((G_3A *)sound_slots_base_003A4288)->history_index = h;
        copy_3A(&((G_3A *)sound_slots_base_003A4288)->listener_history[h], &front_published_camera_003A4288);
        base = vec_length(&hero_carried);
        j = ((G_3A *)sound_slots_base_003A4288)->history_index;
        k = (j + 3) % 4;
        if (k != j) {
            do {
                vec_sub_ab(&velocity, &((G_3A *)sound_slots_base_003A4288)->listener_history[j], &((G_3A *)sound_slots_base_003A4288)->listener_history[k]);
                if (!(vec_length(&velocity) < base + 1.2f)) {
                    break;
                }
                j = k;
                vec_add_ab(&listener_velocity, &listener_velocity, &velocity);
                k = (j + 3) % 4;
                n++;
            } while (k != ((G_3A *)sound_slots_base_003A4288)->history_index);
        }
        if (n >= 2) {
            vec_scale(&listener_velocity, &listener_velocity, 1.0f / n);
        }
    }
    if (sound_duck_request != 0 || ((G_3A *)sound_slots_base_003A4288)->duck_state > 0) {
        f32 duck_divisor = 1.0f;
        f32 v = ((G_3A *)sound_slots_base_003A4288)->vol[0];
        s32 r;
        if (sound_duck_request == 0) {
            if (((G_3A *)sound_slots_base_003A4288)->duck_state == 2) {
                ((G_3A *)sound_slots_base_003A4288)->duck_state = 3;
                ((G_3A *)sound_slots_base_003A4288)->duck_frames = 25;
            }
        } else if (((G_3A *)sound_slots_base_003A4288)->duck_state == 0) {
            if (sound_duck_request == 2) {
                ((G_3A *)sound_slots_base_003A4288)->duck_state = 2;
            } else {
                ((G_3A *)sound_slots_base_003A4288)->duck_state = 1;
                ((G_3A *)sound_slots_base_003A4288)->duck_frames = 25;
            }
        }
        ((G_3A *)sound_slots_base_003A4288)->duck_frames--;
        switch (((G_3A *)sound_slots_base_003A4288)->duck_state) {
        case 3:
            duck_divisor = ((G_3A *)sound_slots_base_003A4288)->duck_frames / 25.0f * 3.0f + 1.0f;
            if (((G_3A *)sound_slots_base_003A4288)->duck_frames <= 0) {
                ((G_3A *)sound_slots_base_003A4288)->duck_state = 0;
            }
            break;
        case 1:
            duck_divisor = (1.0f - ((G_3A *)sound_slots_base_003A4288)->duck_frames / 25.0f) * 3.0f + 1.0f;
            if (((G_3A *)sound_slots_base_003A4288)->duck_frames <= 0) {
                ((G_3A *)sound_slots_base_003A4288)->duck_state = 2;
            }
            break;
        case 2:
            duck_divisor = 4.0f;
            break;
        }
        v /= duck_divisor;
        r = v;
        snd_queue_command_09(0, r);
        snd_queue_command_09(3, r);
    } else if (game_mode == 2 || (game_mode == 6 && (ship_sequence_mode == 3 || ship_sequence_mode == 0))) {
        ((G_3A *)sound_slots_base_003A4288)->vol[1] = 0;
        snd_queue_command_09(1, 0);
        ((G_3A *)sound_slots_base_003A4288)->vol[0] >>= 1;
        snd_queue_command_09(0, ((G_3A *)sound_slots_base_003A4288)->vol[0]);
        ((G_3A *)sound_slots_base_003A4288)->vol[3] >>= 1;
        snd_queue_command_09(3, ((G_3A *)sound_slots_base_003A4288)->vol[3]);
    } else {
        if (((G_3A *)sound_slots_base_003A4288)->dirty_volumes & 2) {
            s32 v = ((G_3A *)sound_slots_base_003A4288)->vol[1];
            if (underwater != 0) {
                v = v * 3 / 5;
            }
            ((G_3A *)sound_slots_base_003A4288)->vol[1] = v;
            snd_queue_command_09(1, v);
        }
        if (((G_3A *)sound_slots_base_003A4288)->dirty_volumes & 1) {
            snd_queue_command_09(0, ((G_3A *)sound_slots_base_003A4288)->vol[0]);
        }
        if (((G_3A *)sound_slots_base_003A4288)->dirty_volumes & 8) {
            snd_queue_command_09(3, ((G_3A *)sound_slots_base_003A4288)->vol[3]);
        }
    }
    if (((G_3A *)sound_slots_base_003A4288)->dirty_volumes & 0x10) {
        snd_queue_command_09(4, ((G_3A *)sound_slots_base_003A4288)->vol[4]);
    }
    if (((G_3A *)sound_slots_base_003A4288)->dirty_volumes & 4) {
        snd_queue_command_09(2, ((G_3A *)sound_slots_base_003A4288)->vol[2]);
        snd_queue_command_09(6, ((G_3A *)sound_slots_base_003A4288)->vol[2]);
    }
    if (((G_3A *)sound_slots_base_003A4288)->dirty_volumes & 0x20) {
        snd_queue_command_09(5, ((G_3A *)sound_slots_base_003A4288)->vol[5]);
    }

    fill_words(actions, 0, 0xD0);
    fill_words(volumes, 0, 0xD0);
    fill_words(approach_speeds, 0, 0xD0);

    for (i = 0; i < 52; i++) {
        Moby_3A *m;
        s32 moby_gone;
        if (slots[i].state != 7 && (slots[i].handle == 0 || slots[i].handle == 0xFFFFFFFF)) {
            continue;
        }
        m = slots[i].moby;
        moby_gone = 0;
        if (m != 0 && (m->b20 == 0xFE || slots[i].moby->b20 == 0xFD)) {
            moby_gone = 1;
        }
        if (moby_gone) {
            slots[i].moby = 0;
        }
        if (timer_tick(slots[i].b54) == 0) {
            continue;
        }
        if (slots[i].state == 4 || (slots[i].state != 6 && moby_gone && slots[i].info->b18 != 0)) {
            actions[i] = 0x20;
            continue;
        }
        if (game_mode == 0 || game_mode == 2 || game_mode == 6 || slots[i].state == 7) {
            s32 r;
            if (slots[i].flags & 0x100) {
                copy_3A(&slots[i].pos, &front_published_camera_003A4288);
            }
            if (slots[i].moby != 0 && !(slots[i].flags & 8)) {
                if (slots[i].flags & 0x40) {
                    vec_rotate_by_matrix(&t, &slots[i].offset, m->mtx);
                    vec_add_ba(&t, &t, &m->pos);
                    vec_sub_ba(&velocity, &t, &slots[i].pos);
                    copy_3A(&slots[i].pos, &t);
                } else {
                    slots[i].pos.z -= 1.0f;
                    vec_sub_ab(&velocity, &slots[i].moby->pos, &slots[i].pos);
                    copy_3A(&slots[i].pos, &slots[i].moby->pos);
                    slots[i].pos.z += 1.0f;
                }
            } else {
                qzero(&velocity);
            }
            vec_sub_ab(&velocity, &velocity, &listener_velocity);
            vec_sub_ab(&t, &front_published_camera_003A4288, &slots[i].pos);
            vec_set_length(&t, &t, 1.0f);
            approach_speeds[i] = vec3_dot(&t, &velocity);
            if (!(slots[i].flags & 0x10)) {
                r = sound_volume_at_003A4288(&slots[i], &slots[i].pos, 0, 0);
                volumes[i] = r * slots[i].vol / 1024;
                if (!(slots[i].info->b19 & 2)) {
                    actions[i] |= 8;
                }
            } else {
                volumes[i] = slots[i].vol;
                r = 0x400;
                if (slots[i].flags & 0x200) {
                    actions[i] |= 8;
                }
            }
            if (underwater != 0 && !(slots[i].info->b19 & 4) && water_height < slots[i].pos.z) {
                volumes[i] /= 2;
            }
            actions[i] |= 1;
            if (r < 0x20 && volumes[i] < 0x20 && (slots[i].flags & 4)) {
                actions[i] = 0x20;
                continue;
            }
            if (((u8)slots[i].flags ^ 1) & 1) {
                actions[i] |= 2;
                if (!(slots[i].flags & 0x20) && !(slots[i].info->b19 & 0x10)) {
                    actions[i] |= 4;
                }
            }
        } else {
            actions[i] = 0x10;
        }
    }

    for (i = 0; i < 52; i++) {
        s32 h;
        if (actions[i] == 0) {
            continue;
        }
        h = slots[i].handle;
        slots[i].handle = 0xFFFFFFFF;
        if (actions[i] & 0x20) {
            if (slots[i].state == 7) {
                slots[i].moby = 0;
                slots[i].s40 = 0;
                slots[i].state = 0;
                continue;
            }
            snd_queue_command_15(h);
            slots[i].state = 6;
            snd_queue_command_19(h, voice_update_callback, &((G_3A *)sound_slots_base_003A4288)->slots[i]);
            ((G_3A *)sound_slots_base_003A4288)->slots[i].sent_serial = ((G_3A *)sound_slots_base_003A4288)->slots[i].serial;
        } else if (actions[i] & 0x10) {
            snd_queue_command_19(h, voice_update_callback, &((G_3A *)sound_slots_base_003A4288)->slots[i]);
            ((G_3A *)sound_slots_base_003A4288)->slots[i].sent_serial = ((G_3A *)sound_slots_base_003A4288)->slots[i].serial;
        } else {
            s32 pan = 0;
            s32 pitch_mod = 0;
            s32 pitch_bend = slots[i].pitch_bend;
            s32 update_mask = 1;
            if ((actions[i] & 2) && !(slots[i].flags & 0x100)) {
                pan = sound_pan_003A4288(&slots[i], &slots[i].pos);
                update_mask = 7;
            }
            if (actions[i] & 4) {
                update_mask |= 8;
                {
                    f32 dd = approach_speeds[i];
                    if (slots[i].flags & 2) {
                        dd *= 500.0f;
                    } else {
                        dd *= 300.0f;
                    }
                    pitch_mod = sound_doppler_pitch_mod(dd);
                }
            }
            if (pitch_bend != 0) {
                update_mask |= 0x10;
            }
            if (slots[i].pitch_mod != 0) {
                pitch_mod += slots[i].pitch_mod;
                update_mask |= 8;
            }
            if (underwater != 0 && !(slots[i].info->b19 & 8)) {
                update_mask |= 8;
                pitch_mod -= 0x5F4;
            }
            if (slots[i].state != 7) {
                snd_queue_command_21(h, update_mask, volumes[i] > 0x400 ? 0x400 : volumes[i], pan, pitch_mod, pitch_bend, voice_update_callback, &((G_3A *)sound_slots_base_003A4288)->slots[i]);
                ((G_3A *)sound_slots_base_003A4288)->slots[i].sent_serial = ((G_3A *)sound_slots_base_003A4288)->slots[i].serial;
            } else {
                Info_3A *info = slots[i].info;
                s32 c;
                if (info == 0 || (c = ((G_3A *)sound_slots_base_003A4288)->bank_handles[info->bank_index]) == -1 || c == 0) {
                    slots[i].moby = 0;
                    slots[i].s40 = 0;
                    slots[i].state = 0;
                } else {
                    slots[i].state = 1;
                    snd_queue_command_11(((G_3A *)sound_slots_base_003A4288)->bank_handles[info->bank_index], info->sound_id,
                                  volumes[i] > 0x400 ? 0x400 : volumes[i], pan, pitch_mod, pitch_bend, sound_slot_start_callback, &((G_3A *)sound_slots_base_003A4288)->slots[i]);
                }
            }
        }
    }

    stream_update();
    func_13CA28();
    snd_Pump();
    func_13CA20();
    ((G_3A *)sound_slots_base_003A4288)->s44 = 0;
    ((G_3A *)sound_slots_base_003A4288)->dirty_volumes = 0;
    return 0;
}
/* localdecomp:end func_003A4288 */

LINKER_REMNANT("asm/remnants", func_003A4F18);

/* localdecomp:start func_003A4F28 */
extern u8 sound_slots_base_short[];
/* Stops the sound in slot i: a slot that has not started yet is freed at once, any other active
   one is marked to be stopped by the next update. */
void sound_stop(u32 slot_index) {
    if (slot_index < 52) {
        u8 *slot_base = sound_slots_base_short + slot_index * 128;
        u8 state = slot_base[0xD0];
        if (state == 7) {
            *(s32 *)(slot_base + 0xDC) = 0;
            *(s32 *)(slot_base + 0x100) = 0;
            slot_base[0xD0] = 0;
            return;
        }
        if (state != 0 && state != 6) slot_base[0xD0] = 4;
    }
}
/* localdecomp:end func_003A4F28 */

/* localdecomp:start func_003A4F80 */
typedef struct { u8 pad[0x1200]; s32 x1200; u8 pad2[0x25C0 - 0x1204]; s32 x25C0; } HeroSoundOwners;
typedef struct { u8 pad[0x50]; u8 b50; u8 pad2[0x2F]; } SoundSlotState;
extern HeroSoundOwners hero[];
extern SoundSlotState sound_slots_base[];
/* Returns the index of the first free sound slot, or -1. Only the hero's mobys (the two at
   `hero` +0x1200 and +0x25C0) may use all 52; anything else is limited to the first 42. */
s32 sound_find_free_slot(s32 owner) {
    s32 slot_limit = 0x34;
    s32 i;
    if (owner == 0 || (hero[0].x25C0 != owner && hero[0].x1200 != owner)) slot_limit = 0x2A;
    for (i = 0; i < slot_limit; i++) {
        if (sound_slots_base[i + 1].b50 == 0) break;
    }
    if (i == slot_limit) return -1;
    return i;
}
/* localdecomp:end func_003A4F80 */

typedef int u128_39FBD8 __attribute__((mode(TI)));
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
/* localdecomp:start func_003A4FF8 */
#include "vu0.h"
__asm__(".extern D_001D6E14, 1");
extern u8 sound_slots_base_short[];
extern s32 sound_volume_headroom;
extern void sound_volume_at(S_39EB38 *, void *, void *, void *);
/* Takes a free slot for the sound entry and queues it to start, at moby's position (one unit
   up), at position, or without a position. Returns the slot index, or -1 if the entry's byte
   0x18 (probably its loop flag) disagrees with flag 4, no slot is free, or it would be too quiet
   to hear. */
s32 sound_start(u8 *entry, u32 flags, u8 *moby, u8 *position, s32 volume)
{
  s32 slot_index;
  s32 off;
  s32 audible_volume = 0;
  s32 is_one_shot = entry[0x18] == 0;
  s32 bend_max;
  s32 bend_min;
  s32 pitch_bend;
  if (!(flags & 4) ? (is_one_shot ^ 1) != 0 : is_one_shot)
    return -1;
  slot_index = sound_find_free_slot(moby);
  if (slot_index >= 0)
  {
    {
      u8 *slot_base;
      off = slot_index * 128;
      slot_base = (u8 *) (off + ((s32) sound_slots_base_short));
      *((s32 *) (slot_base + 0x114)) = 0;
      *((u8 **) (slot_base + 0xC4)) = entry;
      *((s16 *) (slot_base + 0xC8)) = *((s16 *) (entry + 0x1A));
      *((s16 *) (slot_base + 0xCA)) = -1;
      *((f32 *) (slot_base + 0x110)) = -1.0f;
      *((s16 *) (slot_base + 0xCC)) = volume;
      *((s32 *) (slot_base + 0xDC)) = 0;
      *((s32 *) (slot_base + 0x100)) = 0;
      qzero(off + (sound_slots_base_short + 0xF0));
      if ((position != 0) || (moby != 0))
      {
        if (moby != 0)
        {
          ((u128_39FBD8 (*)[8]) sound_slots_base_short)[slot_index][14] = *((u128_39FBD8 *) (moby + 0x10));
          *((f32 *) (slot_base + 0xE8)) += 1.0f;
        }
        else
        {
          ((u128_39FBD8 (*)[8]) sound_slots_base_short)[slot_index][14] = *(u128_39FBD8 *) position;
        }
      }
      else
      {
        flags |= 0x11;
        qzero((slot_index * 128) + (sound_slots_base_short + 0xE0));
      }
    }
    /* Flag 0x10 skips distance attenuation; with several views the volumes of all of them are
       added and capped. */
    if (!(flags & 0x10))
    {
    if (D_001D5B98_003A4FF8 != 0)
    {
      s32 i;
      for (i = 0; i < (D_001D5B98_003A4FF8 + 1); i++)
      {
        f32 *o;
        f32 f = vec_distance((slot_index * 128) + (sound_slots_base_short + 0xE0), front_camera_views + i * 0x460);
        o = (f32 *)((SoundSlotStartView *)(sound_slots_base_short + (slot_index * 128)))->c4;
        audible_volume += sound_volume(o, (void *) 1, f, o[0], o[1]);
      }

      {
        s32 lim = 0x400 - sound_volume_headroom;
        if (audible_volume >= lim)
        {
          audible_volume = lim;
        }
      }
    }
    else
    {
      audible_volume = ((s32 (*)(void *, void *, void *, void *)) sound_volume_at)((slot_index * 128) + (sound_slots_base_short + 0xC0), (slot_index * 128) + (sound_slots_base_short + 0xE0), 0, 0);
    }
    }
    else
    {
      audible_volume = volume;
    }
    if (audible_volume < 0x20)
    {
      return -1;
    }
    else
    {
      {
        u8 *slot_base = (u8 *) ((slot_index * 128) + ((s32) sound_slots_base_short));
        *((u32 *) (slot_base + 0x118)) = flags;
        slot_base[0xD0] = 7;
        *((s16 *) (slot_base + 0xCE)) = 0;
      }
      bend_max = *((s32 *) (entry + 0x14));
      bend_min = *((s32 *) (entry + 0x10));
      if (bend_max != bend_min)
      {
        pitch_bend = rand_below(bend_max - bend_min) + (*((s32 *) (entry + 0x10)));
      }
      else
      {
        pitch_bend = bend_max;
      }
      {
        u8 *slot_base = (u8 *) ((slot_index * 128) + ((s32) sound_slots_base_short));
        u8 serial = sound_start_serial;
        u8 next_serial = serial + 1;
        *((s32 *) (0xD4 + slot_base)) = pitch_bend;
        *((u32 *) (slot_base + 0xC0)) = 0xFFFFFFFF;
        sound_start_serial = next_serial;
        *((s32 *) (slot_base + 0xD8)) = 0;
        slot_base[0xD3] = serial;
      }
    }
  }
  else
  {
    slot_index = -1;
  }
  return slot_index;
}
/* localdecomp:end func_003A4FF8 */

/* localdecomp:start func_003A52A0 */
typedef struct { u8 pad[0xD]; u8 sound_count; u8 pad2[0x1A]; s32 sounds; } MobyClassSounds;
typedef struct { u8 pad[0x24]; MobyClassSounds *moby_class; } SoundMoby;
extern u8 sound_slots_base_short[];
extern s32 sound_start();
/* Plays sound sound_index of the moby's class on that moby at full scale. Returns the slot
   index, or -1. */
s32 moby_play_sound(s32 sound_index, s32 flags, SoundMoby *moby) {
    MobyClassSounds *moby_class;
    s32 slot_index;
    u8 *slot_base;
    if (moby == 0) return -1;
    moby_class = moby->moby_class;
    if (moby_class == 0) return -1;
    if (moby_class->sounds == 0) return -1;
    if (sound_index >= moby_class->sound_count) return -1;
    slot_index = sound_start(moby_class->sounds + sound_index * 32, flags, moby, 0, 0x400);
    if (slot_index >= 0) {
        slot_base = sound_slots_base_short + slot_index * 128;
        *(s32 *)(slot_base + 0xDC) = (s32)moby;
        *(s16 *)(slot_base + 0xCA) = sound_index;
        *(s32 *)(slot_base + 0x108) = -1;
    }
    return slot_index;
}
/* localdecomp:end func_003A52A0 */
