#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"

/* declared by functions of L39_005F1470.c, which this file was cut from */
extern u8 mp_sound_state[];
extern void sound_set_master_volume(s32, s32);
extern void sound_update_volumes(void);

/* localdecomp:start func_L39_005F1718 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_005F1718;
typedef struct { u8 pad0[0x18]; u8 b18; u8 b19; s16 s1A; s32 s1C; } SoundDefinitionMp;
typedef struct { u8 pad0[0x10]; V4_005F1718 pos; u8 b20; u8 pad21[0xC0 - 0x21]; u8 mtx[0x40]; } SoundSourceMobyMp;
typedef struct {
    u32 handle;                 /* 0x00 */
    SoundDefinitionMp *info;        /* 0x04 */
    s32 pad08;                  /* 0x08 */
    s16 vol;                    /* 0x0C */
    u16 occlusion_index;        /* 0x0E */
    u8 state;                   /* 0x10 */
    u8 pad11[2];
    u8 b13;                     /* 0x13 */
    s32 s14;                    /* 0x14 */
    s32 s18;                    /* 0x18 */
    SoundSourceMobyMp *moby;        /* 0x1C */
    V4_005F1718 pos;            /* 0x20 */
    V4_005F1718 offs;           /* 0x30 */
    s32 s40;                    /* 0x40 */
    u8 pad44[8];
    s32 s4C;                    /* 0x4C */
    u8 pad50[4];
    u8 b54[4];                  /* 0x54 */
    s32 flags;                  /* 0x58 */
    u8 occlusion_history[36];   /* 0x5C */
} SoundSlotMp;
typedef struct {
    s32 vol[8];                 /* 0x00 */
    s32 prev[8];                /* 0x20 */
    u8 b40, b41, b42, b43;      /* 0x40 */
    s32 s44;                    /* 0x44 */
    s32 ring_i;                 /* 0x48 */
    s32 pad4C;
    V4_005F1718 ring[4];        /* 0x50 */
    s32 tbl90[6];               /* 0x90 */
    s32 sA8;                    /* 0xA8 */
    s16 sAC;                    /* 0xAC */
    s16 sAE;                    /* 0xAE */
    s32 padB0;
    s32 sB4;                    /* 0xB4 */
    u8 padB8[8];
    SoundSlotMp slots[52];    /* 0xC0 */
    V4_005F1718 vecs[6];        /* 0x1AC0 */
    s32 f1B20;                  /* 0x1B20 */
} SoundStateMp;

extern s32 camera_underwater_mp[];
extern V4_005F1718 view_camera_mp;
extern s32 mp_current_mode;
extern s32 frame_count_mp;
extern u8 D_L39_002429AC;
extern s32 sound_duck_request_mp;
extern s16 D_001FC360 __attribute__((section(".data")));

extern s32 sound_pump(void);
extern void sound_set_master_volume(s32, s32);
extern void sound_play_with_callback(s32, s32, s32, s32, s32, s32, void *, void *);
extern void sound_stop_handle(s32);
extern void sound_query_playing(s32, void *, void *);
extern void sound_set_parameters_async(s32, s32, s32, s32, s32, s32, void *, void *);
extern void sound_after_pump_stub(void);
extern void sound_before_pump_stub(void);
extern void sound_set_reverb(s32, s32, s32, s32, s32);
extern void sound_auto_reverb(s32, s32, s32, s32);
extern s32 sound_scale_pitch_modifier(s32);
extern s32 func_L39_00577818(void);
extern s32 timer_tick(void *);
extern void fill_words(void *, s32, s32);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 FastCountChars(u8 *, s32);
extern void stream_update_mp(void);
extern void sound_random_probe_point(void *, void *);
extern u8 sound_occlusion_test(void *, void *, s32);
extern s32 sound_volume_at(void *, void *, void *, void *);
extern s32 sound_pan(void *, void *);
extern void sound_slot_start_callback(s32, long);
extern void voice_update_callback(s32, long);
extern u8 *hero_local_get(s32);
extern void sound_update_volumes(void);

/* Copies a quadword vector. */
static __inline__ void copy_005F1718(V4_005F1718 *dest, V4_005F1718 *src) {
    *dest = *src;
}

/* Per-frame sound update: applies reverb and master volume changes and fades, tracks the
   listener's velocity, then for each of the 52 slots updates position, distance volume,
   occlusion and pitch, and sends the result (start, update or stop) to the sound driver. Returns
   0. */
s32 sound_update_mp(void) {
    V4_005F1718 probe_point;
    V4_005F1718 listener_velocity;
    V4_005F1718 delta;
    V4_005F1718 temp;
    s32 i;
    s32 dampened = camera_underwater_mp[0];
    f32 zero;
    s32 *slot_flags;
    s32 *slot_volumes;
    f32 *approach_speeds;
    SoundSlotMp *slots = ((SoundStateMp *)mp_sound_state)->slots;

    sound_pump();
    zero = 0.0f;
    sound_update_volumes();
    {
        u8 reverb_flags = ((SoundStateMp *)mp_sound_state)->b43;
        if (reverb_flags & 8) {
            sound_set_reverb(2, 0, 0, 0, 0);
        } else if (reverb_flags & 0x13) {
            sound_set_reverb(2, ((SoundStateMp *)mp_sound_state)->b40, ((SoundStateMp *)mp_sound_state)->sB4,
                          ((SoundStateMp *)mp_sound_state)->b41, ((SoundStateMp *)mp_sound_state)->b42);
        } else if (reverb_flags & 4) {
            sound_auto_reverb(2, ((SoundStateMp *)mp_sound_state)->sB4, 0xC, 3);
        }
    }
    ((SoundStateMp *)mp_sound_state)->b43 = 0;
    if (func_L39_00577818() == 0 && (mp_current_mode == 0 || mp_current_mode == 2) && D_L39_002429AC == 0) {
        sound_random_probe_point(&probe_point, 0);
    }
    {
        s32 j, k, n, h;
        f32 base;
        u8 *p;
        n = 0;
        qzero(&listener_velocity);
        h = ((SoundStateMp *)mp_sound_state)->ring_i + 1;
        h %= 4;
        ((SoundStateMp *)mp_sound_state)->ring_i = h;
        copy_005F1718(&((SoundStateMp *)mp_sound_state)->ring[h], &view_camera_mp);
        base = 0.0f;
        p = hero_local_get(0);
        if (p != 0) {
            base = vec_length(p + 0x180);
        }
        j = ((SoundStateMp *)mp_sound_state)->ring_i;
        k = (j + 3) % 4;
        if (k != j) {
            do {
                vec_sub_ab(&delta, &((SoundStateMp *)mp_sound_state)->ring[j], &((SoundStateMp *)mp_sound_state)->ring[k]);
                if (!(vec_length(&delta) < base + 1.2f)) {
                    break;
                }
                j = k;
                vec_add_ab(&listener_velocity, &listener_velocity, &delta);
                k = (j + 3) % 4;
                n++;
            } while (k != ((SoundStateMp *)mp_sound_state)->ring_i);
        }
        if (n >= 2) {
            vec_scale(&listener_velocity, &listener_velocity, 1.0f / n);
        }
    }
    if (sound_duck_request_mp != 0 || ((SoundStateMp *)mp_sound_state)->sAC > 0) {
        f32 div = 1.0f;
        f32 v = ((SoundStateMp *)mp_sound_state)->vol[0];
        s32 r;
        if (sound_duck_request_mp == 0) {
            if (((SoundStateMp *)mp_sound_state)->sAC == 2) {
                ((SoundStateMp *)mp_sound_state)->sAC = 3;
                ((SoundStateMp *)mp_sound_state)->sAE = 25;
            }
        } else if (((SoundStateMp *)mp_sound_state)->sAC == 0) {
            if (sound_duck_request_mp == 2) {
                ((SoundStateMp *)mp_sound_state)->sAC = 2;
            } else {
                ((SoundStateMp *)mp_sound_state)->sAC = 1;
                ((SoundStateMp *)mp_sound_state)->sAE = 25;
            }
        }
        ((SoundStateMp *)mp_sound_state)->sAE--;
        switch (((SoundStateMp *)mp_sound_state)->sAC) {
        case 3:
            div = ((SoundStateMp *)mp_sound_state)->sAE / 25.0f * 3.0f + 1.0f;
            if (((SoundStateMp *)mp_sound_state)->sAE <= 0) {
                ((SoundStateMp *)mp_sound_state)->sAC = 0;
            }
            break;
        case 1:
            div = (1.0f - ((SoundStateMp *)mp_sound_state)->sAE / 25.0f) * 3.0f + 1.0f;
            if (((SoundStateMp *)mp_sound_state)->sAE <= 0) {
                ((SoundStateMp *)mp_sound_state)->sAC = 2;
            }
            break;
        case 2:
            div = 4.0f;
            break;
        }
        v /= div;
        r = v;
        sound_set_master_volume(0, r);
        sound_set_master_volume(3, r);
    } else if (mp_current_mode == 2 || (mp_current_mode == 6 && (D_001FC360 == 3 || D_001FC360 == 0))) {
        ((SoundStateMp *)mp_sound_state)->vol[1] = 0;
        sound_set_master_volume(1, 0);
        ((SoundStateMp *)mp_sound_state)->vol[0] >>= 1;
        sound_set_master_volume(0, ((SoundStateMp *)mp_sound_state)->vol[0]);
        ((SoundStateMp *)mp_sound_state)->vol[3] >>= 1;
        sound_set_master_volume(3, ((SoundStateMp *)mp_sound_state)->vol[3]);
    } else {
        if (((SoundStateMp *)mp_sound_state)->f1B20 & 2) {
            s32 v = ((SoundStateMp *)mp_sound_state)->vol[1];
            if (dampened != 0) {
                v = v * 3 / 5;
            }
            ((SoundStateMp *)mp_sound_state)->vol[1] = v;
            sound_set_master_volume(1, v);
        }
        if (((SoundStateMp *)mp_sound_state)->f1B20 & 1) {
            sound_set_master_volume(0, ((SoundStateMp *)mp_sound_state)->vol[0]);
        }
        if (((SoundStateMp *)mp_sound_state)->f1B20 & 8) {
            sound_set_master_volume(3, ((SoundStateMp *)mp_sound_state)->vol[3]);
        }
    }
    if (((SoundStateMp *)mp_sound_state)->f1B20 & 0x10) {
        sound_set_master_volume(4, ((SoundStateMp *)mp_sound_state)->vol[4]);
    }
    if (((SoundStateMp *)mp_sound_state)->f1B20 & 4) {
        sound_set_master_volume(2, ((SoundStateMp *)mp_sound_state)->vol[2]);
        sound_set_master_volume(6, ((SoundStateMp *)mp_sound_state)->vol[2]);
    }
    if (((SoundStateMp *)mp_sound_state)->f1B20 & 0x20) {
        sound_set_master_volume(5, ((SoundStateMp *)mp_sound_state)->vol[5]);
    }

    slot_flags = (s32 *)0x70000000;
    fill_words(slot_flags, 0, 0xD0);
    slot_volumes = slot_flags + 52;
    fill_words(slot_volumes, 0, 0xD0);
    approach_speeds = (f32 *)(slot_volumes + 52);
    fill_words(approach_speeds, 0, 0xD0);

    for (i = 0; i < 52; i++) {
        SoundSourceMobyMp *m;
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
            slot_flags[i] = 0x20;
            continue;
        }
        if (mp_current_mode == 0 || mp_current_mode == 2 || mp_current_mode == 6 || slots[i].state == 7) {
            s32 r;
            if (slots[i].flags & 0x100) {
                copy_005F1718(&slots[i].pos, &view_camera_mp);
            }
            if (slots[i].moby != 0 && !(slots[i].flags & 8)) {
                if (slots[i].flags & 0x40) {
                    vec_rotate_by_matrix(&temp, &slots[i].offs, m->mtx);
                    vec_add_ba(&temp, &temp, &m->pos);
                    vec_sub_ba(&delta, &temp, &slots[i].pos);
                    copy_005F1718(&slots[i].pos, &temp);
                } else {
                    slots[i].pos.z -= 1.0f;
                    vec_sub_ab(&delta, &slots[i].moby->pos, &slots[i].pos);
                    copy_005F1718(&slots[i].pos, &slots[i].moby->pos);
                    slots[i].pos.z += 1.0f;
                }
            } else {
                qzero(&delta);
            }
            vec_sub_ab(&delta, &delta, &listener_velocity);
            vec_sub_ab(&temp, &view_camera_mp, &slots[i].pos);
            vec_set_length(&temp, &temp, 1.0f);
            approach_speeds[i] = vec3_dot(&temp, &delta);
            if (!(slots[i].flags & 0x10)) {
                r = sound_volume_at(&slots[i], &slots[i].pos, 0, 0);
                slot_volumes[i] = r * slots[i].vol / 1024;
                if (!(slots[i].info->b19 & 2)) {
                    slot_flags[i] |= 8;
                }
            } else {
                slot_volumes[i] = slots[i].vol;
                r = 0x400;
                if (slots[i].flags & 0x200) {
                    slot_flags[i] |= 8;
                }
            }
            if (dampened != 0 && !(slots[i].info->b19 & 4) && zero < slots[i].pos.z) {
                slot_volumes[i] /= 2;
            }
            slot_flags[i] |= 1;
            if (r < 0x20 && slot_volumes[i] < 0x20 && (slots[i].flags & 4)) {
                slot_flags[i] = 0x20;
                continue;
            }
            if (((u8)slots[i].flags ^ 1) & 1) {
                slot_flags[i] |= 2;
                if (!(slots[i].flags & 0x20) && !(slots[i].info->b19 & 0x10)) {
                    slot_flags[i] |= 4;
                }
            }
        } else {
            slot_flags[i] = 0x10;
        }
    }

    for (i = 0; i < 52; i++) {
        s32 n;
        if (!(slot_flags[i] & 8) || func_L39_00577818() != 0) {
            continue;
        }
        if (slots[i].state == 7) {
            s32 j, k, m;
            if ((mp_current_mode != 0 && mp_current_mode != 2) || D_L39_002429AC != 0) {
                continue;
            }
            n = 0;
            if (frame_count_mp != ((SoundStateMp *)mp_sound_state)->sA8) {
                for (j = 0; j < 6; j++) {
                    sound_random_probe_point(&((SoundStateMp *)mp_sound_state)->vecs[j], 0);
                }
                ((SoundStateMp *)mp_sound_state)->sA8 = frame_count_mp;
            }
            for (k = 0, j = 0; k < 36; j++, k += 6) {
                slots[i].occlusion_history[k] = sound_occlusion_test(&slots[i], &((SoundStateMp *)mp_sound_state)->vecs[j], 0);
                for (m = 1; m < 6; m++) {
                    slots[i].occlusion_history[k + m] = slots[i].occlusion_history[k];
                }
                if (slots[i].occlusion_history[k] != 0) {
                    n += 6;
                }
            }
            if (n >= 36) {
                slot_volumes[i] = 0;
            } else if (n >= 19) {
                slot_volumes[i] = (36 - n) * slot_volumes[i] / 18;
            }
        } else {
            s32 c;
            if ((mp_current_mode == 0 || mp_current_mode == 2) && D_L39_002429AC == 0) {
                s32 t2;
                slots[i].occlusion_index = (slots[i].occlusion_index + 1) % 36;
                t2 = (i ^ frame_count_mp) & 1;
                if (!(slots[i].flags & 4)) {
                    t2 = (i & 3) == (frame_count_mp & 3);
                }
                if (t2) {
                    slots[i].occlusion_history[slots[i].occlusion_index] = sound_occlusion_test(&slots[i], &probe_point, 0);
                } else {
                    slots[i].occlusion_history[slots[i].occlusion_index] = slots[i].occlusion_history[(slots[i].occlusion_index + 35) % 36];
                }
            }
            c = FastCountChars(slots[i].occlusion_history, 36);
            if (c >= 36) {
                slot_volumes[i] = 0;
            } else if (c >= 19) {
                slot_volumes[i] = (36 - c) * slot_volumes[i] / 18;
            }
        }
    }

    for (i = 0; i < 52; i++) {
        s32 h;
        if (slot_flags[i] == 0) {
            continue;
        }
        h = slots[i].handle;
        slots[i].handle = 0xFFFFFFFF;
        if (slot_flags[i] & 0x20) {
            if (slots[i].state == 7) {
                slots[i].moby = 0;
                slots[i].s40 = 0;
                slots[i].state = 0;
                continue;
            }
            sound_stop_handle(h);
            slots[i].state = 6;
            sound_query_playing(h, voice_update_callback, &((SoundStateMp *)mp_sound_state)->slots[i]);
            ((SoundStateMp *)mp_sound_state)->slots[i].s4C = ((SoundStateMp *)mp_sound_state)->slots[i].b13;
        } else if (slot_flags[i] & 0x10) {
            sound_query_playing(h, voice_update_callback, &((SoundStateMp *)mp_sound_state)->slots[i]);
            ((SoundStateMp *)mp_sound_state)->slots[i].s4C = ((SoundStateMp *)mp_sound_state)->slots[i].b13;
        } else {
            s32 a7 = 0;
            s32 a8 = 0;
            s32 a9 = slots[i].s14;
            s32 mode = 1;
            if ((slot_flags[i] & 2) && !(slots[i].flags & 0x100)) {
                a7 = sound_pan(&slots[i], &slots[i].pos);
                mode = 7;
            }
            if (slot_flags[i] & 4) {
                mode |= 8;
                {
                    f32 dd = approach_speeds[i];
                    if (slots[i].flags & 2) {
                        dd *= 500.0f;
                    } else {
                        dd *= 300.0f;
                    }
                    a8 = sound_scale_pitch_modifier(dd);
                }
            }
            if (a9 != 0) {
                mode |= 0x10;
            }
            if (slots[i].s18 != 0) {
                a8 += slots[i].s18;
                mode |= 8;
            }
            if (dampened != 0 && !(slots[i].info->b19 & 8)) {
                mode |= 8;
                a8 -= 0x5F4;
            }
            if (slots[i].state != 7) {
                sound_set_parameters_async(h, mode, slot_volumes[i] > 0x400 ? 0x400 : slot_volumes[i], a7, a8, a9, voice_update_callback, &((SoundStateMp *)mp_sound_state)->slots[i]);
                ((SoundStateMp *)mp_sound_state)->slots[i].s4C = ((SoundStateMp *)mp_sound_state)->slots[i].b13;
            } else {
                SoundDefinitionMp *inf = slots[i].info;
                s32 c;
                if (inf == 0 || (c = ((SoundStateMp *)mp_sound_state)->tbl90[inf->s1C]) == -1 || c == 0) {
                    slots[i].moby = 0;
                    slots[i].s40 = 0;
                    slots[i].state = 0;
                } else {
                    slots[i].state = 1;
                    sound_play_with_callback(((SoundStateMp *)mp_sound_state)->tbl90[inf->s1C], inf->s1A,
                                  slot_volumes[i] > 0x400 ? 0x400 : slot_volumes[i], a7, a8, a9, sound_slot_start_callback, &((SoundStateMp *)mp_sound_state)->slots[i]);
                }
            }
        }
    }

    stream_update_mp();
    sound_before_pump_stub();
    sound_pump();
    sound_after_pump_stub();
    ((SoundStateMp *)mp_sound_state)->s44 = 0;
    ((SoundStateMp *)mp_sound_state)->f1B20 = 0;
    return 0;
}
/* localdecomp:end func_L39_005F1718 */

/* localdecomp:start func_L39_005F26E8 */
#include "vu0.h"
typedef struct {
    u8 pad00[0x10];
    vu0_v4 v10;
    u8 f20;
    u8 pad21[0x9F];
    u8 mC0[0x40];
} SoundSourceMobySplitMp;
typedef struct {
    u8 pad00[0x18];
    u8 f18;
    u8 f19;
    s16 f1A;
    s32 f1C;
} SoundDefinitionSplitMp;
typedef struct {
    u32 handle;
    SoundDefinitionSplitMp *info;
    u8 pad08[4];
    s16 vol;
    u8 pad0E[2];
    u8 state;
    u8 pad11[2];
    u8 f13;
    s32 f14;
    s32 f18;
    SoundSourceMobySplitMp *obj;
    vu0_v4 pos;
    vu0_v4 v30;
    s32 f40;
    u8 pad44[8];
    s32 f4C;
    u8 pad50[8];
    u32 flags;
    u8 pad5C[0x24];
} SoundSlotSplitMp;
typedef struct {
    s32 vol[6];
    u8 pad18[0x28];
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;
    s32 f44;
    u8 pad48[0x48];
    s32 f90[9];
    s32 fB4;
    u8 padB8[8];
    SoundSlotSplitMp ent[52];
    u8 pad1AC0[0x60];
    s32 f1B20;
} SoundStateSplitMp;
extern u8 mp_sound_state[];
extern s32 mp_last_local_player_index;
__asm__(".extern D_L39_00242914, 16");
extern s32 camera_underwater_mp[];
extern u8 mp_game_cameras[];
extern s32 mp_sound_volume_reduction;
__asm__(".extern D_L39_002410E8, 16");
extern s32 mp_current_mode;
__asm__(".extern D_L39_00241128, 16");
extern s32 sound_pump(void);
extern void sound_update_volumes(void);
extern void sound_set_reverb(s32, s32, s32, s32, s32);
extern void sound_auto_reverb(s32, s32, s32, s32);
extern void sound_set_master_volume(s32, s32);
extern void fill_words(void *, s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 sound_volume_at(void *, void *, void *, void *);
extern s32 sound_pan(void *, void *);
extern void sound_stop_handle(s32);
extern void sound_query_playing(s32, void *, void *);
extern void sound_set_parameters_async(s32, s32, s32, s32, s32, s32, void *, void *);
extern void sound_play_with_callback(s32, s32, s32, s32, s32, s32, void *, void *);
extern void voice_update_callback(s32, long);
extern void sound_slot_start_callback(s32, long);
extern void stream_update_mp(void);
extern void sound_before_pump_stub(void);
extern void sound_after_pump_stub(void);

/* Stores cur minus prev in vel, then copies cur to prev. */
static __inline__ void track_005F26E8(vu0_v4 *velocity, vu0_v4 *position, vu0_v4 *previous) {
    vec_sub_ab(velocity, position, previous);
    *previous = *position;
}

/* Split-screen version of the sound update: computes each slot's volume for every local listener
   and sends the sum, capped, to the sound driver; applies reverb and master volume changes
   first. Returns 0. */
s32 sound_update_splitscreen_mp(void) {
    s32 *volumes_by_listener[4];
    vu0_v4 velocity;
    f32 zero;
    s32 listener_count;
    s32 dampened;
    s32 i;
    s32 ja, jb, jc, jd, je;
    u8 *p;
    u32 *slot_flags;

    listener_count = mp_last_local_player_index + 1;
    dampened = camera_underwater_mp[0];
    sound_pump();
    zero = 0.0f;
    sound_update_volumes();
    if (((SoundStateSplitMp *)mp_sound_state)->f43 & 8) {
        sound_set_reverb(2, 0, 0, 0, 0);
    } else if (((SoundStateSplitMp *)mp_sound_state)->f43 & 0x13) {
        sound_set_reverb(2, ((SoundStateSplitMp *)mp_sound_state)->f40, ((SoundStateSplitMp *)mp_sound_state)->fB4, ((SoundStateSplitMp *)mp_sound_state)->f41, ((SoundStateSplitMp *)mp_sound_state)->f42);
    } else if (((SoundStateSplitMp *)mp_sound_state)->f43 & 4) {
        sound_auto_reverb(2, ((SoundStateSplitMp *)mp_sound_state)->fB4, 0xC, 3);
    }
    ((SoundStateSplitMp *)mp_sound_state)->f43 = 0;
    if (((SoundStateSplitMp *)mp_sound_state)->f1B20 & 2) {
        s32 v = ((SoundStateSplitMp *)mp_sound_state)->vol[1];
        if (dampened) {
            v = v * 3 / 5;
        }
        ((SoundStateSplitMp *)mp_sound_state)->vol[1] = v;
        sound_set_master_volume(1, v);
    }
    if (((SoundStateSplitMp *)mp_sound_state)->f1B20 & 1) {
        sound_set_master_volume(0, ((SoundStateSplitMp *)mp_sound_state)->vol[0]);
    }
    if (((SoundStateSplitMp *)mp_sound_state)->f1B20 & 8) {
        sound_set_master_volume(3, ((SoundStateSplitMp *)mp_sound_state)->vol[3]);
    }
    if (((SoundStateSplitMp *)mp_sound_state)->f1B20 & 0x10) {
        sound_set_master_volume(4, ((SoundStateSplitMp *)mp_sound_state)->vol[4]);
    }
    if (((SoundStateSplitMp *)mp_sound_state)->f1B20 & 4) {
        sound_set_master_volume(2, ((SoundStateSplitMp *)mp_sound_state)->vol[2]);
        sound_set_master_volume(6, ((SoundStateSplitMp *)mp_sound_state)->vol[2]);
    }
    if (((SoundStateSplitMp *)mp_sound_state)->f1B20 & 0x20) {
        sound_set_master_volume(5, ((SoundStateSplitMp *)mp_sound_state)->vol[5]);
    }

    slot_flags = (u32 *)0x70000000;
    p = (u8 *)0x70000000 + 0xD0;
    for (ja = 0; ja < listener_count; ja++) {
        volumes_by_listener[ja] = (s32 *)p;
        p += 0xD0;
    }
    fill_words((void *)0x70000000, 0, p - (u8 *)0x70000000);

    for (i = 0; i < 52; i++) {
        SoundSourceMobySplitMp *obj;
        s32 dead;
        s32 mode;

        if (((SoundStateSplitMp *)mp_sound_state)->ent[i].state != 7) {
            if (((SoundStateSplitMp *)mp_sound_state)->ent[i].handle == 0) {
                continue;
            }
            if (((SoundStateSplitMp *)mp_sound_state)->ent[i].handle == 0xFFFFFFFF) {
                continue;
            }
        }
        obj = ((SoundStateSplitMp *)mp_sound_state)->ent[i].obj;
        dead = 0;
        if (obj != 0) {
            u8 st = obj->f20;
            if (st == 0xFE) {
                goto is_dead;
            }
            if (st == 0xFD) {
            is_dead:
                dead = 1;
            }
        }
        if (dead) {
            ((SoundStateSplitMp *)mp_sound_state)->ent[i].obj = 0;
        }
        if (((SoundStateSplitMp *)mp_sound_state)->ent[i].state == 4 || (((SoundStateSplitMp *)mp_sound_state)->ent[i].state != 6 && dead && ((SoundStateSplitMp *)mp_sound_state)->ent[i].info->f18 != 0)) {
            slot_flags[i] = 0x20;
            continue;
        }
        mode = mp_current_mode;
        if (mode != 0 && mode != 2 && mode != 6 && ((SoundStateSplitMp *)mp_sound_state)->ent[i].state != 7) {
            slot_flags[i] = 0x10;
            continue;
        }
        {
            if (((SoundStateSplitMp *)mp_sound_state)->ent[i].obj != 0 && !(((SoundStateSplitMp *)mp_sound_state)->ent[i].flags & 8)) {
                if (((SoundStateSplitMp *)mp_sound_state)->ent[i].flags & 0x40) {
                    vu0_v4 tmp;
                    vec_rotate_by_matrix(&tmp, &((SoundStateSplitMp *)mp_sound_state)->ent[i].v30, obj->mC0);
                    vec_add_ba(&tmp, &tmp, &obj->v10);
                    track_005F26E8(&velocity, &tmp, &((SoundStateSplitMp *)mp_sound_state)->ent[i].pos);
                } else {
                    ((SoundStateSplitMp *)mp_sound_state)->ent[i].pos.z -= 1.0f;
                    track_005F26E8(&velocity, &((SoundStateSplitMp *)mp_sound_state)->ent[i].obj->v10, &((SoundStateSplitMp *)mp_sound_state)->ent[i].pos);
                    ((SoundStateSplitMp *)mp_sound_state)->ent[i].pos.z += 1.0f;
                }
            } else {
                qzero(&velocity);
            }
        }
        {
            s32 listener_shares[4];
            if (!(((SoundStateSplitMp *)mp_sound_state)->ent[i].flags & 0x10)) {
                for (jb = 0; jb < listener_count; jb++) {
                    listener_shares[jb] = sound_volume_at(&((SoundStateSplitMp *)mp_sound_state)->ent[i], &((SoundStateSplitMp *)mp_sound_state)->ent[i].pos, mp_game_cameras + jb * 0x460, (void *)1);
                    volumes_by_listener[jb][i] = listener_shares[jb] * ((SoundStateSplitMp *)mp_sound_state)->ent[i].vol / 1024;
                }
                if (!(((SoundStateSplitMp *)mp_sound_state)->ent[i].info->f19 & 2)) {
                    slot_flags[i] |= 8;
                }
            } else {
                for (jc = 0; jc < listener_count; jc++) {
                    listener_shares[jc] = 0x400;
                    volumes_by_listener[jc][i] = ((SoundStateSplitMp *)mp_sound_state)->ent[i].vol;
                }
            }
            if (dampened && !(((SoundStateSplitMp *)mp_sound_state)->ent[i].info->f19 & 4) && zero < ((SoundStateSplitMp *)mp_sound_state)->ent[i].pos.z) {
                for (jd = 0; jd < listener_count; jd++) {
                    volumes_by_listener[jd][i] /= 2;
                }
            }
            slot_flags[i] |= 1;
            {
                s32 s1 = 0;
                s32 s2 = 0;
                for (je = 0; je < listener_count; je++) {
                    s1 += listener_shares[je];
                    s2 += volumes_by_listener[je][i];
                }
                s1 = s1 < 0x400 - mp_sound_volume_reduction ? s1 : 0x400 - mp_sound_volume_reduction;
                s2 = s2 < 0x400 - mp_sound_volume_reduction ? s2 : 0x400 - mp_sound_volume_reduction;
                if (s1 < 0x20 && s2 < 0x20 && (((SoundStateSplitMp *)mp_sound_state)->ent[i].flags & 4)) {
                    slot_flags[i] = 0x20;
                }
            }
        }
    }

    for (i = 0; i < 52; i++) {
        u32 f;
        u32 h;
        if (slot_flags[i] == 0) {
            continue;
        }
        h = ((SoundStateSplitMp *)mp_sound_state)->ent[i].handle;
        ((SoundStateSplitMp *)mp_sound_state)->ent[i].handle = 0xFFFFFFFF;
        f = slot_flags[i];
        if (f & 0x20) {
            if (((SoundStateSplitMp *)mp_sound_state)->ent[i].state == 7) {
                ((SoundStateSplitMp *)mp_sound_state)->ent[i].obj = 0;
                ((SoundStateSplitMp *)mp_sound_state)->ent[i].f40 = 0;
                ((SoundStateSplitMp *)mp_sound_state)->ent[i].state = 0;
                continue;
            }
            sound_stop_handle(h);
            ((SoundStateSplitMp *)mp_sound_state)->ent[i].state = 6;
            sound_query_playing(h, voice_update_callback, &((SoundStateSplitMp *)mp_sound_state)->ent[i]);
            ((SoundStateSplitMp *)mp_sound_state)->ent[i].f4C = ((SoundStateSplitMp *)mp_sound_state)->ent[i].f13;
        } else if (f & 0x10) {
            sound_query_playing(h, voice_update_callback, &((SoundStateSplitMp *)mp_sound_state)->ent[i]);
            ((SoundStateSplitMp *)mp_sound_state)->ent[i].f4C = ((SoundStateSplitMp *)mp_sound_state)->ent[i].f13;
        } else {
            s32 f14 = ((SoundStateSplitMp *)mp_sound_state)->ent[i].f14;
            s32 mode = f14 ? 0x11 : 1;
            s32 f18 = ((SoundStateSplitMp *)mp_sound_state)->ent[i].f18;
            s32 pan = 0;
            s32 aux = 0;
            s32 sum;
            s32 k;
            SoundDefinitionSplitMp *info;
            if (f18) {
                aux = f18;
                mode |= 8;
            }
            if (f & 2) {
                mode |= 6;
                pan = sound_pan(&((SoundStateSplitMp *)mp_sound_state)->ent[i], &((SoundStateSplitMp *)mp_sound_state)->ent[i].pos);
            }
            sum = 0;
            for (k = 0; k < listener_count; k++) {
                sum += volumes_by_listener[k][i];
            }
            sum = sum < 0x400 - mp_sound_volume_reduction ? sum : 0x400 - mp_sound_volume_reduction;
            if (((SoundStateSplitMp *)mp_sound_state)->ent[i].state != 7) {
                sound_set_parameters_async(h, mode, sum, pan, aux, f14, voice_update_callback, &((SoundStateSplitMp *)mp_sound_state)->ent[i]);
                ((SoundStateSplitMp *)mp_sound_state)->ent[i].f4C = ((SoundStateSplitMp *)mp_sound_state)->ent[i].f13;
            } else {
                info = ((SoundStateSplitMp *)mp_sound_state)->ent[i].info;
                if (info == 0 || ((SoundStateSplitMp *)mp_sound_state)->f90[info->f1C] == -1 || ((SoundStateSplitMp *)mp_sound_state)->f90[info->f1C] == 0) {
                    ((SoundStateSplitMp *)mp_sound_state)->ent[i].obj = 0;
                    ((SoundStateSplitMp *)mp_sound_state)->ent[i].f40 = 0;
                    ((SoundStateSplitMp *)mp_sound_state)->ent[i].state = 0;
                } else {
                    ((SoundStateSplitMp *)mp_sound_state)->ent[i].state = 1;
                    sound_play_with_callback(((SoundStateSplitMp *)mp_sound_state)->f90[info->f1C], info->f1A, sum, pan, aux, f14, sound_slot_start_callback, &((SoundStateSplitMp *)mp_sound_state)->ent[i]);
                }
            }
        }
    }
    stream_update_mp();
    sound_before_pump_stub();
    sound_pump();
    sound_after_pump_stub();
    ((SoundStateSplitMp *)mp_sound_state)->f44 = 0;
    return 0;
}
/* localdecomp:end func_L39_005F26E8 */
