#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/audio_types.h"


/* localdecomp:start func_L39_005EFFE8 */
#include "vu0.h"
typedef struct {
    u32 handle;
    SoundDef *info;
    u8 pad08[4];
    s16 vol;
    u8 pad0E[2];
    u8 state;
    u8 pad11[2];
    u8 unk_13;
    s32 unk_14;
    s32 unk_18;
    SoundOwnerMoby *obj;
    vu0_v4 pos;
    vu0_v4 unk_30;
    s32 unk_40;
    u8 pad44[8];
    s32 unk_4C;
    u8 pad50[8];
    u32 flags;
    u8 pad5C[0x24];
} SoundSlot;
typedef struct {
    s32 vol[6];
    u8 pad18[0x28];
    u8 unk_40;
    u8 unk_41;
    u8 unk_42;
    u8 unk_43;
    s32 unk_44;
    u8 pad48[0x48];
    s32 unk_90[9];
    s32 unk_B4;
    u8 padB8[8];
    SoundSlot ent[52];
    u8 pad1AC0[0x60];
    s32 unk_1B20;
} SoundSystemState;
extern u8 mp_sound_state_us[];
extern s32 mp_last_local_player_index_us;
__asm__(".extern D_L39_00242A94, 16");
extern s32 D_L39_0024E3D0[];
extern u8 mp_game_cameras_us[];
extern s32 D_L39_00241268;
__asm__(".extern D_L39_00241268, 16");
extern s32 D_L39_002412A8;
extern s32 sound_pump_us(void);
extern void sound_update_volumes_us(void);
extern void sound_set_reverb_us(s32, s32, s32, s32, s32);
extern void sound_auto_reverb_us(s32, s32, s32, s32);
extern void sound_set_master_volume_us(s32, s32);
extern void fill_words_us(void *, s32, s32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 sound_volume_at_us(void *, void *, void *, void *);
extern s32 sound_pan_us(void *, void *);
extern void sound_stop_handle_us(s32);
extern void sound_query_playing_us(s32, void *, void *);
extern void sound_set_parameters_async_us(s32, s32, s32, s32, s32, s32, void *, void *);
extern void sound_play_with_callback_us(s32, s32, s32, s32, s32, s32, void *, void *);
extern void voice_update_callback_us(s32, long);
extern void func_003A00E8(s32, long);
extern void stream_update_mp_us(void);
extern void sound_before_pump_stub_us(void);
extern void sound_after_pump_stub_us(void);

static __inline__ void track_004A9E58(vu0_v4 *vel, vu0_v4 *cur, vu0_v4 *prev) {
    vec_sub_ab(vel, cur, prev);
    *prev = *cur;
}

/*
 * Split-screen version of the sound update: computes each slot's volume for every local listener
 * and sends the sum, capped, to the sound driver; applies reverb and master volume changes first.
 * Returns 0.
 */
s32 sound_update_splitscreen_mp_us(void) {
    s32 *arr[4];
    vu0_v4 delta;
    f32 zero;
    s32 n;
    s32 dim;
    s32 i;
    s32 ja, jb, jc, jd, je;
    u8 *p;
    u32 *fl;

    n = mp_last_local_player_index_us + 1;
    dim = D_L39_0024E3D0[0];
    sound_pump_us();
    zero = 0.0f;
    sound_update_volumes_us();
    if (((SoundSystemState *)mp_sound_state_us)->unk_43 & 8) {
        sound_set_reverb_us(2, 0, 0, 0, 0);
    } else if (((SoundSystemState *)mp_sound_state_us)->unk_43 & 0x13) {
        sound_set_reverb_us(2, ((SoundSystemState *)mp_sound_state_us)->unk_40, ((SoundSystemState *)mp_sound_state_us)->unk_B4, ((SoundSystemState *)mp_sound_state_us)->unk_41, ((SoundSystemState *)mp_sound_state_us)->unk_42);
    } else if (((SoundSystemState *)mp_sound_state_us)->unk_43 & 4) {
        sound_auto_reverb_us(2, ((SoundSystemState *)mp_sound_state_us)->unk_B4, 0xC, 3);
    }
    ((SoundSystemState *)mp_sound_state_us)->unk_43 = 0;
    if (((SoundSystemState *)mp_sound_state_us)->unk_1B20 & 2) {
        s32 v = ((SoundSystemState *)mp_sound_state_us)->vol[1];
        if (dim) {
            v = v * 3 / 5;
        }
        ((SoundSystemState *)mp_sound_state_us)->vol[1] = v;
        sound_set_master_volume_us(1, v);
    }
    if (((SoundSystemState *)mp_sound_state_us)->unk_1B20 & 1) {
        sound_set_master_volume_us(0, ((SoundSystemState *)mp_sound_state_us)->vol[0]);
    }
    if (((SoundSystemState *)mp_sound_state_us)->unk_1B20 & 8) {
        sound_set_master_volume_us(3, ((SoundSystemState *)mp_sound_state_us)->vol[3]);
    }
    if (((SoundSystemState *)mp_sound_state_us)->unk_1B20 & 0x10) {
        sound_set_master_volume_us(4, ((SoundSystemState *)mp_sound_state_us)->vol[4]);
    }
    if (((SoundSystemState *)mp_sound_state_us)->unk_1B20 & 4) {
        sound_set_master_volume_us(2, ((SoundSystemState *)mp_sound_state_us)->vol[2]);
        sound_set_master_volume_us(6, ((SoundSystemState *)mp_sound_state_us)->vol[2]);
    }
    if (((SoundSystemState *)mp_sound_state_us)->unk_1B20 & 0x20) {
        sound_set_master_volume_us(5, ((SoundSystemState *)mp_sound_state_us)->vol[5]);
    }

    fl = (u32 *)0x70000000;
    p = (u8 *)0x70000000 + 0xD0;
    for (ja = 0; ja < n; ja++) {
        arr[ja] = (s32 *)p;
        p += 0xD0;
    }
    fill_words_us((void *)0x70000000, 0, p - (u8 *)0x70000000);

    for (i = 0; i < 52; i++) {
        SoundOwnerMoby *obj;
        s32 dead;
        s32 mode;

        if (((SoundSystemState *)mp_sound_state_us)->ent[i].state != 7) {
            if (((SoundSystemState *)mp_sound_state_us)->ent[i].handle == 0) {
                continue;
            }
            if (((SoundSystemState *)mp_sound_state_us)->ent[i].handle == 0xFFFFFFFF) {
                continue;
            }
        }
        obj = ((SoundSystemState *)mp_sound_state_us)->ent[i].obj;
        dead = 0;
        if (obj != 0) {
            u8 st = obj->unk_20;
            if (st == 0xFE) {
                goto is_dead;
            }
            if (st == 0xFD) {
            is_dead:
                dead = 1;
            }
        }
        if (dead) {
            ((SoundSystemState *)mp_sound_state_us)->ent[i].obj = 0;
        }
        if (((SoundSystemState *)mp_sound_state_us)->ent[i].state == 4 || (((SoundSystemState *)mp_sound_state_us)->ent[i].state != 6 && dead && ((SoundSystemState *)mp_sound_state_us)->ent[i].info->unk_18 != 0)) {
            fl[i] = 0x20;
            continue;
        }
        mode = D_L39_002412A8;
        if (mode != 0 && mode != 2 && mode != 6 && ((SoundSystemState *)mp_sound_state_us)->ent[i].state != 7) {
            fl[i] = 0x10;
            continue;
        }
        {
            if (((SoundSystemState *)mp_sound_state_us)->ent[i].obj != 0 && !(((SoundSystemState *)mp_sound_state_us)->ent[i].flags & 8)) {
                if (((SoundSystemState *)mp_sound_state_us)->ent[i].flags & 0x40) {
                    vu0_v4 tmp;
                    vec_rotate_by_matrix_us(&tmp, &((SoundSystemState *)mp_sound_state_us)->ent[i].unk_30, obj->unk_C0);
                    vec_add_ba(&tmp, &tmp, &obj->position);
                    track_004A9E58(&delta, &tmp, &((SoundSystemState *)mp_sound_state_us)->ent[i].pos);
                } else {
                    ((SoundSystemState *)mp_sound_state_us)->ent[i].pos.z -= 1.0f;
                    track_004A9E58(&delta, &((SoundSystemState *)mp_sound_state_us)->ent[i].obj->position, &((SoundSystemState *)mp_sound_state_us)->ent[i].pos);
                    ((SoundSystemState *)mp_sound_state_us)->ent[i].pos.z += 1.0f;
                }
            } else {
                qzero(&delta);
            }
        }
        {
            s32 share[4];
            if (!(((SoundSystemState *)mp_sound_state_us)->ent[i].flags & 0x10)) {
                for (jb = 0; jb < n; jb++) {
                    share[jb] = sound_volume_at_us(&((SoundSystemState *)mp_sound_state_us)->ent[i], &((SoundSystemState *)mp_sound_state_us)->ent[i].pos, mp_game_cameras_us + jb * 0x460, (void *)1);
                    arr[jb][i] = share[jb] * ((SoundSystemState *)mp_sound_state_us)->ent[i].vol / 1024;
                }
                if (!(((SoundSystemState *)mp_sound_state_us)->ent[i].info->unk_19 & 2)) {
                    fl[i] |= 8;
                }
            } else {
                for (jc = 0; jc < n; jc++) {
                    share[jc] = 0x400;
                    arr[jc][i] = ((SoundSystemState *)mp_sound_state_us)->ent[i].vol;
                }
            }
            if (dim && !(((SoundSystemState *)mp_sound_state_us)->ent[i].info->unk_19 & 4) && zero < ((SoundSystemState *)mp_sound_state_us)->ent[i].pos.z) {
                for (jd = 0; jd < n; jd++) {
                    arr[jd][i] /= 2;
                }
            }
            fl[i] |= 1;
            {
                s32 s1 = 0;
                s32 s2 = 0;
                for (je = 0; je < n; je++) {
                    s1 += share[je];
                    s2 += arr[je][i];
                }
                s1 = s1 < 0x400 - D_L39_00241268 ? s1 : 0x400 - D_L39_00241268;
                s2 = s2 < 0x400 - D_L39_00241268 ? s2 : 0x400 - D_L39_00241268;
                if (s1 < 0x20 && s2 < 0x20 && (((SoundSystemState *)mp_sound_state_us)->ent[i].flags & 4)) {
                    fl[i] = 0x20;
                }
            }
        }
    }

    for (i = 0; i < 52; i++) {
        u32 f;
        u32 h;
        if (fl[i] == 0) {
            continue;
        }
        h = ((SoundSystemState *)mp_sound_state_us)->ent[i].handle;
        ((SoundSystemState *)mp_sound_state_us)->ent[i].handle = 0xFFFFFFFF;
        f = fl[i];
        if (f & 0x20) {
            if (((SoundSystemState *)mp_sound_state_us)->ent[i].state == 7) {
                ((SoundSystemState *)mp_sound_state_us)->ent[i].obj = 0;
                ((SoundSystemState *)mp_sound_state_us)->ent[i].unk_40 = 0;
                ((SoundSystemState *)mp_sound_state_us)->ent[i].state = 0;
                continue;
            }
            sound_stop_handle_us(h);
            ((SoundSystemState *)mp_sound_state_us)->ent[i].state = 6;
            sound_query_playing_us(h, voice_update_callback_us, &((SoundSystemState *)mp_sound_state_us)->ent[i]);
            ((SoundSystemState *)mp_sound_state_us)->ent[i].unk_4C = ((SoundSystemState *)mp_sound_state_us)->ent[i].unk_13;
        } else if (f & 0x10) {
            sound_query_playing_us(h, voice_update_callback_us, &((SoundSystemState *)mp_sound_state_us)->ent[i]);
            ((SoundSystemState *)mp_sound_state_us)->ent[i].unk_4C = ((SoundSystemState *)mp_sound_state_us)->ent[i].unk_13;
        } else {
            s32 f14 = ((SoundSystemState *)mp_sound_state_us)->ent[i].unk_14;
            s32 mode = f14 ? 0x11 : 1;
            s32 f18 = ((SoundSystemState *)mp_sound_state_us)->ent[i].unk_18;
            s32 pan = 0;
            s32 aux = 0;
            s32 sum;
            s32 k;
            SoundDef *info;
            if (f18) {
                aux = f18;
                mode |= 8;
            }
            if (f & 2) {
                mode |= 6;
                pan = sound_pan_us(&((SoundSystemState *)mp_sound_state_us)->ent[i], &((SoundSystemState *)mp_sound_state_us)->ent[i].pos);
            }
            sum = 0;
            for (k = 0; k < n; k++) {
                sum += arr[k][i];
            }
            sum = sum < 0x400 - D_L39_00241268 ? sum : 0x400 - D_L39_00241268;
            if (((SoundSystemState *)mp_sound_state_us)->ent[i].state != 7) {
                sound_set_parameters_async_us(h, mode, sum, pan, aux, f14, voice_update_callback_us, &((SoundSystemState *)mp_sound_state_us)->ent[i]);
                ((SoundSystemState *)mp_sound_state_us)->ent[i].unk_4C = ((SoundSystemState *)mp_sound_state_us)->ent[i].unk_13;
            } else {
                info = ((SoundSystemState *)mp_sound_state_us)->ent[i].info;
                if (info == 0 || ((SoundSystemState *)mp_sound_state_us)->unk_90[info->bank_handle_index] == -1 || ((SoundSystemState *)mp_sound_state_us)->unk_90[info->bank_handle_index] == 0) {
                    ((SoundSystemState *)mp_sound_state_us)->ent[i].obj = 0;
                    ((SoundSystemState *)mp_sound_state_us)->ent[i].unk_40 = 0;
                    ((SoundSystemState *)mp_sound_state_us)->ent[i].state = 0;
                } else {
                    ((SoundSystemState *)mp_sound_state_us)->ent[i].state = 1;
                    sound_play_with_callback_us(((SoundSystemState *)mp_sound_state_us)->unk_90[info->bank_handle_index], info->sound, sum, pan, aux, f14, func_003A00E8, &((SoundSystemState *)mp_sound_state_us)->ent[i]);
                }
            }
        }
    }
    stream_update_mp_us();
    sound_before_pump_stub_us();
    sound_pump_us();
    sound_after_pump_stub_us();
    ((SoundSystemState *)mp_sound_state_us)->unk_44 = 0;
    return 0;
}
/* localdecomp:end func_L39_005EFFE8 */
