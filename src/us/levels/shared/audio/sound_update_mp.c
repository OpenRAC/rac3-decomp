#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/audio_types.h"
#include "structs/moby.h"

/* declared by functions of L39_005F1470.c, which this file was cut from */
extern u8 mp_sound_state_us[];

/* localdecomp:start func_L39_005EF018 */

typedef struct {
    u32 handle;                 /* 0x00 */
    SoundDefinitionMp *info;        /* 0x04 */
    s32 pad08;                  /* 0x08 */
    s16 vol;                    /* 0x0C */
    u16 cnt;                    /* 0x0E */
    u8 state;                   /* 0x10 */
    u8 pad11[2];
    u8 unk_13;                     /* 0x13 */
    s32 unk_14;                    /* 0x14 */
    s32 unk_18;                    /* 0x18 */
    SoundSourceMobyMp *moby;        /* 0x1C */
    vu0_v4 pos;            /* 0x20 */
    vu0_v4 offs;           /* 0x30 */
    s32 unk_40;                    /* 0x40 */
    u8 pad44[8];
    s32 unk_4C;                    /* 0x4C */
    u8 pad50[4];
    u8 unk_54[4];                  /* 0x54 */
    s32 flags;                  /* 0x58 */
    u8 unk_5C[36];                 /* 0x5C */
} SoundSlotMp;
typedef struct {
    s32 vol[8];                 /* 0x00 */
    s32 prev[8];                /* 0x20 */
    u8 unk_40, unk_41, unk_42, unk_43;      /* 0x40 */
    s32 unk_44;                    /* 0x44 */
    s32 ring_i;                 /* 0x48 */
    s32 pad4C;
    vu0_v4 ring[4];        /* 0x50 */
    s32 tbl90[6];               /* 0x90 */
    s32 frame_count;                    /* 0xA8 */
    s16 state;                    /* 0xAC */
    s16 timer;                    /* 0xAE */
    s32 padB0;
    s32 unk_B4;                    /* 0xB4 */
    u8 padB8[8];
    SoundSlotMp slots[52];    /* 0xC0 */
    vu0_v4 vecs[6];        /* 0x1AC0 */
    s32 unk_1B20;                  /* 0x1B20 */
} SoundStateMp;

extern s32 D_L39_0024E3D0[];
extern vu0_v4 view_camera_mp_us;
extern s32 D_L39_002412A8;
extern s32 frame_count_mp_us;
extern u8 D_L39_00242B2C;
extern s32 D_L39_00242A70;
extern s16 D_L39_001FC4E0 __attribute__((section(".data")));

extern s32 sound_pump_us(void);
typedef void (*AudioCallback_005EF018)(s32, long);

extern void sound_set_master_volume_us(s32, s32);
extern void sound_play_with_callback_us(s32, s32, s32, s32, s32, s32, AudioCallback_005EF018, void *);
extern void sound_stop_handle_us(s32);
extern void sound_query_playing_us(s32, AudioCallback_005EF018, void *);
extern void sound_set_parameters_async_us(s32, s32, s32, s32, s32, s32, AudioCallback_005EF018, void *);
extern void sound_after_pump_stub_us(void);
extern void sound_before_pump_stub_us(void);
extern void sound_set_reverb_us(s32, s32, s32, s32, s32);
extern void sound_auto_reverb_us(s32, s32, s32, s32);
extern s32 sound_scale_pitch_modifier_us(s32);
extern s32 mp_level_has_class_106a(void);
extern s32 timer_tick_us(void *);
extern void fill_words_us(void *, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 FastCountChars(u8 *, s32);
extern void stream_update_mp_us(void);
extern void sound_random_probe_point(void *, void *);
extern s32 sound_occlusion_test(u8 *, void *, void *);
extern s32 sound_volume_at_us(void *, void *, void *, void *);
extern s32 sound_pan_us(void *, void *);
extern void func_003A00E8(s32, long);
extern void voice_update_callback_us(s32, long);
extern struct MpHero *hero_local_get_us(s32);
extern void sound_update_volumes_us(void);

/* Copies a quadword vector. */
static __inline__ void copy_005F1718(vu0_v4 *d, vu0_v4 *s) {
    *d = *s;
}

/* Per-frame sound update: applies reverb and master volume changes and fades, tracks the
   listener's velocity, then for each of the 52 slots updates position, distance volume, occlusion
   and pitch, and sends the result (start, update or stop) to the sound driver. Returns 0. */
s32 sound_update_mp_us(void) {
    vu0_v4 pos;
    vu0_v4 acc;
    vu0_v4 d;
    vu0_v4 t;
    s32 i;
    s32 snd = D_L39_0024E3D0[0];
    f32 zero;
    s32 *flags;
    s32 *vols;
    f32 *dists;
    SoundSlotMp *sl = ((SoundStateMp *)mp_sound_state_us)->slots;

    sound_pump_us();
    zero = 0.0f;
    sound_update_volumes_us();
    {
        u8 fl = ((SoundStateMp *)mp_sound_state_us)->unk_43;
        if (fl & 8) {
            sound_set_reverb_us(2, 0, 0, 0, 0);
        } else if (fl & 0x13) {
            sound_set_reverb_us(2, ((SoundStateMp *)mp_sound_state_us)->unk_40, ((SoundStateMp *)mp_sound_state_us)->unk_B4,
                          ((SoundStateMp *)mp_sound_state_us)->unk_41, ((SoundStateMp *)mp_sound_state_us)->unk_42);
        } else if (fl & 4) {
            sound_auto_reverb_us(2, ((SoundStateMp *)mp_sound_state_us)->unk_B4, 0xC, 3);
        }
    }
    ((SoundStateMp *)mp_sound_state_us)->unk_43 = 0;
    if (mp_level_has_class_106a() == 0 && (D_L39_002412A8 == 0 || D_L39_002412A8 == 2) && D_L39_00242B2C == 0) {
        sound_random_probe_point(&pos, 0);
    }
    {
        s32 j, k, n, h;
        f32 base;
        struct MpHero *p;
        n = 0;
        qzero(&acc);
        h = ((SoundStateMp *)mp_sound_state_us)->ring_i + 1;
        h %= 4;
        ((SoundStateMp *)mp_sound_state_us)->ring_i = h;
        copy_005F1718(&((SoundStateMp *)mp_sound_state_us)->ring[h], &view_camera_mp_us);
        base = 0.0f;
        p = hero_local_get_us(0);
        if (p != 0) {
            base = vec_length_us(&p->carried);
        }
        j = ((SoundStateMp *)mp_sound_state_us)->ring_i;
        k = (j + 3) % 4;
        if (k != j) {
            do {
                vec_sub_ab(&d, &((SoundStateMp *)mp_sound_state_us)->ring[j], &((SoundStateMp *)mp_sound_state_us)->ring[k]);
                if (((vec_length_us(&d) < base + 1.0f) == 0)) {
                    break;
                }
                j = k;
                vec_add_ab(&acc, &acc, &d);
                k = (j + 3) % 4;
                n++;
            } while (k != ((SoundStateMp *)mp_sound_state_us)->ring_i);
        }
        if (n >= 2) {
            vec_scale_us(&acc, &acc, 1.0f / n);
        }
    }
    if (D_L39_00242A70 != 0 || ((SoundStateMp *)mp_sound_state_us)->state > 0) {
        f32 div = 1.0f;
        f32 v = ((SoundStateMp *)mp_sound_state_us)->vol[0];
        s32 r;
        if (D_L39_00242A70 == 0) {
            if (((SoundStateMp *)mp_sound_state_us)->state == 2) {
                ((SoundStateMp *)mp_sound_state_us)->state = 3;
                ((SoundStateMp *)mp_sound_state_us)->timer = 30;
            }
        } else if (((SoundStateMp *)mp_sound_state_us)->state == 0) {
            if (D_L39_00242A70 == 2) {
                ((SoundStateMp *)mp_sound_state_us)->state = 2;
            } else {
                ((SoundStateMp *)mp_sound_state_us)->state = 1;
                ((SoundStateMp *)mp_sound_state_us)->timer = 30;
            }
        }
        ((SoundStateMp *)mp_sound_state_us)->timer--;
        switch (((SoundStateMp *)mp_sound_state_us)->state) {
        case 3:
            div = ((SoundStateMp *)mp_sound_state_us)->timer / 30.0f * 3.0f + 1.0f;
            if (((SoundStateMp *)mp_sound_state_us)->timer <= 0) {
                ((SoundStateMp *)mp_sound_state_us)->state = 0;
            }
            break;
        case 1:
            div = (1.0f - ((SoundStateMp *)mp_sound_state_us)->timer / 30.0f) * 3.0f + 1.0f;
            if (((SoundStateMp *)mp_sound_state_us)->timer <= 0) {
                ((SoundStateMp *)mp_sound_state_us)->state = 2;
            }
            break;
        case 2:
            div = 4.0f;
            break;
        }
        v /= div;
        r = v;
        sound_set_master_volume_us(0, r);
        sound_set_master_volume_us(3, r);
    } else if (D_L39_002412A8 == 2 || (D_L39_002412A8 == 6 && (D_L39_001FC4E0 == 3 || D_L39_001FC4E0 == 0))) {
        ((SoundStateMp *)mp_sound_state_us)->vol[1] = 0;
        sound_set_master_volume_us(1, 0);
        ((SoundStateMp *)mp_sound_state_us)->vol[0] >>= 1;
        sound_set_master_volume_us(0, ((SoundStateMp *)mp_sound_state_us)->vol[0]);
        ((SoundStateMp *)mp_sound_state_us)->vol[3] >>= 1;
        sound_set_master_volume_us(3, ((SoundStateMp *)mp_sound_state_us)->vol[3]);
    } else {
        if (((SoundStateMp *)mp_sound_state_us)->unk_1B20 & 2) {
            s32 v = ((SoundStateMp *)mp_sound_state_us)->vol[1];
            if (snd != 0) {
                v = v * 3 / 5;
            }
            ((SoundStateMp *)mp_sound_state_us)->vol[1] = v;
            sound_set_master_volume_us(1, v);
        }
        if (((SoundStateMp *)mp_sound_state_us)->unk_1B20 & 1) {
            sound_set_master_volume_us(0, ((SoundStateMp *)mp_sound_state_us)->vol[0]);
        }
        if (((SoundStateMp *)mp_sound_state_us)->unk_1B20 & 8) {
            sound_set_master_volume_us(3, ((SoundStateMp *)mp_sound_state_us)->vol[3]);
        }
    }
    if (((SoundStateMp *)mp_sound_state_us)->unk_1B20 & 0x10) {
        sound_set_master_volume_us(4, ((SoundStateMp *)mp_sound_state_us)->vol[4]);
    }
    if (((SoundStateMp *)mp_sound_state_us)->unk_1B20 & 4) {
        sound_set_master_volume_us(2, ((SoundStateMp *)mp_sound_state_us)->vol[2]);
        sound_set_master_volume_us(6, ((SoundStateMp *)mp_sound_state_us)->vol[2]);
    }
    if (((SoundStateMp *)mp_sound_state_us)->unk_1B20 & 0x20) {
        sound_set_master_volume_us(5, ((SoundStateMp *)mp_sound_state_us)->vol[5]);
    }

    flags = (s32 *)0x70000000;
    fill_words_us(flags, 0, 0xD0);
    vols = flags + 52;
    fill_words_us(vols, 0, 0xD0);
    dists = (f32 *)(vols + 52);
    fill_words_us(dists, 0, 0xD0);

    for (i = 0; i < 52; i++) {
        struct Moby *m;
        s32 dead;
        if (sl[i].state != 7 && (sl[i].handle == 0 || sl[i].handle == 0xFFFFFFFF)) {
            continue;
        }
        m = sl[i].moby;
        dead = 0;
        if (m != 0 && (m->state == 0xFE || sl[i].moby->unk_20 == 0xFD)) {
            dead = 1;
        }
        if (dead) {
            sl[i].moby = 0;
        }
        if (timer_tick_us(sl[i].unk_54) == 0) {
            continue;
        }
        if (sl[i].state == 4 || (sl[i].state != 6 && dead && sl[i].info->unk_18 != 0)) {
            flags[i] = 0x20;
            continue;
        }
        if (D_L39_002412A8 == 0 || D_L39_002412A8 == 2 || D_L39_002412A8 == 6 || sl[i].state == 7) {
            s32 r;
            if (sl[i].flags & 0x100) {
                copy_005F1718(&sl[i].pos, &view_camera_mp_us);
            }
            if (sl[i].moby != 0 && !(sl[i].flags & 8)) {
                if (sl[i].flags & 0x40) {
                    vec_rotate_by_matrix_us(&t, &sl[i].offs, &m->matrix[0]);
                    vec_add_ba(&t, &t, &m->position);
                    vec_sub_ba(&d, &t, &sl[i].pos);
                    copy_005F1718(&sl[i].pos, &t);
                } else {
                    sl[i].pos.z -= 1.0f;
                    vec_sub_ab(&d, &sl[i].moby->pos, &sl[i].pos);
                    copy_005F1718(&sl[i].pos, &sl[i].moby->pos);
                    sl[i].pos.z += 1.0f;
                }
            } else {
                qzero(&d);
            }
            vec_sub_ab(&d, &d, &acc);
            vec_sub_ab(&t, &view_camera_mp_us, &sl[i].pos);
            vec_set_length_us(&t, &t, 1.0f);
            dists[i] = vec3_dot_us(&t, &d);
            if (!(sl[i].flags & 0x10)) {
                r = sound_volume_at_us(&sl[i], &sl[i].pos, 0, 0);
                vols[i] = r * sl[i].vol / 1024;
                if (!(sl[i].info->unk_19 & 2)) {
                    flags[i] |= 8;
                }
            } else {
                vols[i] = sl[i].vol;
                r = 0x400;
                if (sl[i].flags & 0x200) {
                    flags[i] |= 8;
                }
            }
            if (snd != 0 && !(sl[i].info->unk_19 & 4) && zero < sl[i].pos.z) {
                vols[i] /= 2;
            }
            flags[i] |= 1;
            if (r < 0x20 && vols[i] < 0x20 && (sl[i].flags & 4)) {
                flags[i] = 0x20;
                continue;
            }
            if (((u8)sl[i].flags ^ 1) & 1) {
                flags[i] |= 2;
                if (!(sl[i].flags & 0x20) && !(sl[i].info->unk_19 & 0x10)) {
                    flags[i] |= 4;
                }
            }
        } else {
            flags[i] = 0x10;
        }
    }

    for (i = 0; i < 52; i++) {
        s32 n;
        if (!(flags[i] & 8) || mp_level_has_class_106a() != 0) {
            continue;
        }
        if (sl[i].state == 7) {
            s32 j, k, m;
            if ((D_L39_002412A8 != 0 && D_L39_002412A8 != 2) || D_L39_00242B2C != 0) {
                continue;
            }
            n = 0;
            if (frame_count_mp_us != ((SoundStateMp *)mp_sound_state_us)->frame_count) {
                for (j = 0; j < 6; j++) {
                    sound_random_probe_point(&((SoundStateMp *)mp_sound_state_us)->vecs[j], 0);
                }
                ((SoundStateMp *)mp_sound_state_us)->frame_count = frame_count_mp_us;
            }
            for (k = 0, j = 0; k < 36; j++, k += 6) {
                sl[i].unk_5C[k] = sound_occlusion_test((u8 *)&sl[i], &((SoundStateMp *)mp_sound_state_us)->vecs[j], 0);
                for (m = 1; m < 6; m++) {
                    sl[i].unk_5C[k + m] = sl[i].unk_5C[k];
                }
                if (sl[i].unk_5C[k] != 0) {
                    n += 6;
                }
            }
            if (n >= 36) {
                vols[i] = 0;
            } else if (n >= 19) {
                vols[i] = (36 - n) * vols[i] / 18;
            }
        } else {
            s32 c;
            if ((D_L39_002412A8 == 0 || D_L39_002412A8 == 2) && D_L39_00242B2C == 0) {
                s32 t2;
                sl[i].cnt = (sl[i].cnt + 1) % 36;
                t2 = (i ^ frame_count_mp_us) & 1;
                if (!(sl[i].flags & 4)) {
                    t2 = (i & 3) == (frame_count_mp_us & 3);
                }
                if (t2) {
                    sl[i].unk_5C[sl[i].cnt] = sound_occlusion_test((u8 *)&sl[i], &pos, 0);
                } else {
                    sl[i].unk_5C[sl[i].cnt] = sl[i].unk_5C[(sl[i].cnt + 35) % 36];
                }
            }
            c = FastCountChars(sl[i].unk_5C, 36);
            if (c >= 36) {
                vols[i] = 0;
            } else if (c >= 19) {
                vols[i] = (36 - c) * vols[i] / 18;
            }
        }
    }

    for (i = 0; i < 52; i++) {
        s32 h;
        if (flags[i] == 0) {
            continue;
        }
        h = sl[i].handle;
        sl[i].handle = 0xFFFFFFFF;
        if (flags[i] & 0x20) {
            if (sl[i].state == 7) {
                sl[i].moby = 0;
                sl[i].unk_40 = 0;
                sl[i].state = 0;
                continue;
            }
            sound_stop_handle_us(h);
            sl[i].state = 6;
            sound_query_playing_us(h, voice_update_callback_us, &((SoundStateMp *)mp_sound_state_us)->slots[i]);
            ((SoundStateMp *)mp_sound_state_us)->slots[i].unk_4C = ((SoundStateMp *)mp_sound_state_us)->slots[i].unk_13;
        } else if (flags[i] & 0x10) {
            sound_query_playing_us(h, voice_update_callback_us, &((SoundStateMp *)mp_sound_state_us)->slots[i]);
            ((SoundStateMp *)mp_sound_state_us)->slots[i].unk_4C = ((SoundStateMp *)mp_sound_state_us)->slots[i].unk_13;
        } else {
            s32 a7 = 0;
            s32 a8 = 0;
            s32 a9 = sl[i].unk_14;
            s32 mode = 1;
            if ((flags[i] & 2) && !(sl[i].flags & 0x100)) {
                a7 = sound_pan_us(&sl[i], &sl[i].pos);
                mode = 7;
            }
            if (flags[i] & 4) {
                mode |= 8;
                {
                    f32 dd = dists[i];
                    if (sl[i].flags & 2) {
                        dd *= 500.0f;
                    } else {
                        dd *= 300.0f;
                    }
                    a8 = sound_scale_pitch_modifier_us(dd);
                }
            }
            if (a9 != 0) {
                mode |= 0x10;
            }
            if (sl[i].unk_18 != 0) {
                a8 += sl[i].unk_18;
                mode |= 8;
            }
            if (snd != 0 && !(sl[i].info->unk_19 & 8)) {
                mode |= 8;
                a8 -= 0x5F4;
            }
            if (sl[i].state != 7) {
                sound_set_parameters_async_us(h, mode, vols[i] > 0x400 ? 0x400 : vols[i], a7, a8, a9, voice_update_callback_us, &((SoundStateMp *)mp_sound_state_us)->slots[i]);
                ((SoundStateMp *)mp_sound_state_us)->slots[i].unk_4C = ((SoundStateMp *)mp_sound_state_us)->slots[i].unk_13;
            } else {
                SoundDefinitionMp *inf = sl[i].info;
                s32 c;
                if (inf == 0 || (c = ((SoundStateMp *)mp_sound_state_us)->tbl90[inf->bank_handle_index]) == -1 || c == 0) {
                    sl[i].moby = 0;
                    sl[i].unk_40 = 0;
                    sl[i].state = 0;
                } else {
                    sl[i].state = 1;
                    sound_play_with_callback_us(((SoundStateMp *)mp_sound_state_us)->tbl90[inf->bank_handle_index], inf->sound,
                                  vols[i] > 0x400 ? 0x400 : vols[i], a7, a8, a9, func_003A00E8, &((SoundStateMp *)mp_sound_state_us)->slots[i]);
                }
            }
        }
    }

    stream_update_mp_us();
    sound_before_pump_stub_us();
    sound_pump_us();
    sound_after_pump_stub_us();
    ((SoundStateMp *)mp_sound_state_us)->unk_44 = 0;
    ((SoundStateMp *)mp_sound_state_us)->unk_1B20 = 0;
    return 0;
}
/* localdecomp:end func_L39_005EF018 */
