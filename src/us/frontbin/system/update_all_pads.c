#include "common.h"
#include "names/us/frontbin.h"
#include "structs/system_types.h"

/*
 * NTSC-U version of `front_sound_update`, the sound manager's voice update at 60 Hz: the counter
 * at 0xAE runs over 30 frames where PAL's runs over 25 (its reset and both divisions), and the
 * distance test adds 1.0 to its base where PAL's adds 1.2; boot_elf's copy is
 * src/us/boot_elf/003A4548.c. The notes in the body are PAL's.
 */
/* localdecomp:start func_U_0039EE68 */
/* The sound manager's per-frame voice update; the same routine as level 39's `sound_update_mp`
 * (src/levels/shared/audio/sound_update_mp.c) without its occlusion pass, and the frontbin twin of boot_elf's
 * `front_sound_update`. func_13BF30 is declared void here (it returns s32): retail compiled its calls as void
 * calls (v0 free for the vol[0] >>= 1 load), as src/levels/shared/audio/sound_update.c declares it. */
#include "vu0.h"


extern s32 camera_underwater_flag_us[];
extern f32 D_1A4F30[];
extern u8 front_end_active_us;
extern s32 sound_duck_request_us;
extern s32 game_mode_us;
extern s16 D_16C5A0 __attribute__((section(".data")));
extern vu0_v4 D_1A4D30;
extern vu0_v4 D_U_00222480_0039EE68;
extern void func_13B620(void);
extern void sound_group_volumes_rebuild(void);
extern void random_point_near(void *, void *);
extern void func_13CF80(s32, s32, s32, s32, s32);
extern void func_13CFF8(s32, s32, s32, s32);
extern void func_13BF30(s32, s32);
extern void func_13C118(s32);
extern void func_13C200(s32, void *, void *);
extern void func_13C2C0(s32, s32, s32, s32, s32, s32, void *, void *);
extern void func_13C0B8(s32, s32, s32, s32, s32, s32, void *, void *);
extern s32 func_13D1E8(s32);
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
extern s32 func_U_0039EB38_0039EE68(void *, void *, void *, void *);
extern s32 func_U_0039EB98_0039EE68(void *, void *);
extern u8 D_1A30B0_0039EE68[];
static __inline__ void copy_3A(vu0_v4 *d, vu0_v4 *s) {
    *d = *s;
}

/* Per-frame sound update of the front end: volumes, and the place and pitch of each playing
   sound. */
s32 front_sound_update_us(void) {
    vu0_v4 pos;
    vu0_v4 acc;
    vu0_v4 d;
    s32 flags[52];
    s32 vols[52];
    f32 dists[52];
    vu0_v4 t;
    s32 i;
    s32 snd;
    f32 cut;
    Slot_3A *sl = ((UpdateAllPadsView *)D_1A30B0_0039EE68)->slots;

    snd = camera_underwater_flag_us[0];
    cut = 0.0f;
    if (snd != 0) {
        cut = D_1A4F30[0];
    }
    func_13B620();
    sound_group_volumes_rebuild();
    {
        u8 fl = ((UpdateAllPadsView *)D_1A30B0_0039EE68)->unk_43;
        if (fl & 8) {
            func_13CF80(2, 0, 0, 0, 0);
        } else if (fl & 0x13) {
            func_13CF80(2, ((UpdateAllPadsView *)D_1A30B0_0039EE68)->unk_40, ((UpdateAllPadsView *)D_1A30B0_0039EE68)->unk_B4,
                          ((UpdateAllPadsView *)D_1A30B0_0039EE68)->unk_41, ((UpdateAllPadsView *)D_1A30B0_0039EE68)->unk_42);
        } else if (fl & 4) {
            func_13CFF8(2, ((UpdateAllPadsView *)D_1A30B0_0039EE68)->unk_B4, 0xC, 3);
        }
    }
    ((UpdateAllPadsView *)D_1A30B0_0039EE68)->unk_43 = 0;
    if ((game_mode_us == 0 || game_mode_us == 2) && front_end_active_us == 0) {
        random_point_near(&pos, 0);
    }
    {
        s32 j, k, n, h;
        f32 base;
        n = 0;
        qzero(&acc);
        h = ((UpdateAllPadsView *)D_1A30B0_0039EE68)->ring_i + 1;
        h %= 4;
        ((UpdateAllPadsView *)D_1A30B0_0039EE68)->ring_i = h;
        copy_3A(&((UpdateAllPadsView *)D_1A30B0_0039EE68)->ring[h], &D_U_00222480_0039EE68);
        base = vec_length(&D_1A4D30);
        j = ((UpdateAllPadsView *)D_1A30B0_0039EE68)->ring_i;
        k = (j + 3) % 4;
        if (k != j) {
            do {
                vec_sub_ab(&d, &((UpdateAllPadsView *)D_1A30B0_0039EE68)->ring[j], &((UpdateAllPadsView *)D_1A30B0_0039EE68)->ring[k]);
                if (!(vec_length(&d) < base + 1.0f)) {
                    break;
                }
                j = k;
                vec_add_ab(&acc, &acc, &d);
                k = (j + 3) % 4;
                n++;
            } while (k != ((UpdateAllPadsView *)D_1A30B0_0039EE68)->ring_i);
        }
        if (n >= 2) {
            vec_scale(&acc, &acc, 1.0f / n);
        }
    }
    if (sound_duck_request_us != 0 || ((UpdateAllPadsView *)D_1A30B0_0039EE68)->state > 0) {
        f32 div = 1.0f;
        f32 v = ((UpdateAllPadsView *)D_1A30B0_0039EE68)->vol[0];
        s32 r;
        if (sound_duck_request_us == 0) {
            if (((UpdateAllPadsView *)D_1A30B0_0039EE68)->state == 2) {
                ((UpdateAllPadsView *)D_1A30B0_0039EE68)->state = 3;
                ((UpdateAllPadsView *)D_1A30B0_0039EE68)->timer = 30;
            }
        } else if (((UpdateAllPadsView *)D_1A30B0_0039EE68)->state == 0) {
            if (sound_duck_request_us == 2) {
                ((UpdateAllPadsView *)D_1A30B0_0039EE68)->state = 2;
            } else {
                ((UpdateAllPadsView *)D_1A30B0_0039EE68)->state = 1;
                ((UpdateAllPadsView *)D_1A30B0_0039EE68)->timer = 30;
            }
        }
        ((UpdateAllPadsView *)D_1A30B0_0039EE68)->timer--;
        switch (((UpdateAllPadsView *)D_1A30B0_0039EE68)->state) {
        case 3:
            div = ((UpdateAllPadsView *)D_1A30B0_0039EE68)->timer / 30.0f * 3.0f + 1.0f;
            if (((UpdateAllPadsView *)D_1A30B0_0039EE68)->timer <= 0) {
                ((UpdateAllPadsView *)D_1A30B0_0039EE68)->state = 0;
            }
            break;
        case 1:
            div = (1.0f - ((UpdateAllPadsView *)D_1A30B0_0039EE68)->timer / 30.0f) * 3.0f + 1.0f;
            if (((UpdateAllPadsView *)D_1A30B0_0039EE68)->timer <= 0) {
                ((UpdateAllPadsView *)D_1A30B0_0039EE68)->state = 2;
            }
            break;
        case 2:
            div = 4.0f;
            break;
        }
        v /= div;
        r = v;
        func_13BF30(0, r);
        func_13BF30(3, r);
    } else if (game_mode_us == 2 || (game_mode_us == 6 && (D_16C5A0 == 3 || D_16C5A0 == 0))) {
        ((UpdateAllPadsView *)D_1A30B0_0039EE68)->vol[1] = 0;
        func_13BF30(1, 0);
        ((UpdateAllPadsView *)D_1A30B0_0039EE68)->vol[0] >>= 1;
        func_13BF30(0, ((UpdateAllPadsView *)D_1A30B0_0039EE68)->vol[0]);
        ((UpdateAllPadsView *)D_1A30B0_0039EE68)->vol[3] >>= 1;
        func_13BF30(3, ((UpdateAllPadsView *)D_1A30B0_0039EE68)->vol[3]);
    } else {
        if (((UpdateAllPadsView *)D_1A30B0_0039EE68)->unk_1B20 & 2) {
            s32 v = ((UpdateAllPadsView *)D_1A30B0_0039EE68)->vol[1];
            if (snd != 0) {
                v = v * 3 / 5;
            }
            ((UpdateAllPadsView *)D_1A30B0_0039EE68)->vol[1] = v;
            func_13BF30(1, v);
        }
        if (((UpdateAllPadsView *)D_1A30B0_0039EE68)->unk_1B20 & 1) {
            func_13BF30(0, ((UpdateAllPadsView *)D_1A30B0_0039EE68)->vol[0]);
        }
        if (((UpdateAllPadsView *)D_1A30B0_0039EE68)->unk_1B20 & 8) {
            func_13BF30(3, ((UpdateAllPadsView *)D_1A30B0_0039EE68)->vol[3]);
        }
    }
    if (((UpdateAllPadsView *)D_1A30B0_0039EE68)->unk_1B20 & 0x10) {
        func_13BF30(4, ((UpdateAllPadsView *)D_1A30B0_0039EE68)->vol[4]);
    }
    if (((UpdateAllPadsView *)D_1A30B0_0039EE68)->unk_1B20 & 4) {
        func_13BF30(2, ((UpdateAllPadsView *)D_1A30B0_0039EE68)->vol[2]);
        func_13BF30(6, ((UpdateAllPadsView *)D_1A30B0_0039EE68)->vol[2]);
    }
    if (((UpdateAllPadsView *)D_1A30B0_0039EE68)->unk_1B20 & 0x20) {
        func_13BF30(5, ((UpdateAllPadsView *)D_1A30B0_0039EE68)->vol[5]);
    }

    fill_words(flags, 0, 0xD0);
    fill_words(vols, 0, 0xD0);
    fill_words(dists, 0, 0xD0);

    for (i = 0; i < 52; i++) {
        Moby_3A *m;
        s32 dead;
        if (sl[i].state != 7 && (sl[i].handle == 0 || sl[i].handle == 0xFFFFFFFF)) {
            continue;
        }
        m = sl[i].moby;
        dead = 0;
        if (m != 0 && (m->unk_20 == 0xFE || sl[i].moby->unk_20 == 0xFD)) {
            dead = 1;
        }
        if (dead) {
            sl[i].moby = 0;
        }
        if (timer_tick(sl[i].unk_54) == 0) {
            continue;
        }
        if (sl[i].state == 4 || (sl[i].state != 6 && dead && sl[i].info->unk_18 != 0)) {
            flags[i] = 0x20;
            continue;
        }
        if (game_mode_us == 0 || game_mode_us == 2 || game_mode_us == 6 || sl[i].state == 7) {
            s32 r;
            if (sl[i].flags & 0x100) {
                copy_3A(&sl[i].pos, &D_U_00222480_0039EE68);
            }
            if (sl[i].moby != 0 && !(sl[i].flags & 8)) {
                if (sl[i].flags & 0x40) {
                    vec_rotate_by_matrix(&t, &sl[i].offs, m->mtx);
                    vec_add_ba(&t, &t, &m->pos);
                    vec_sub_ba(&d, &t, &sl[i].pos);
                    copy_3A(&sl[i].pos, &t);
                } else {
                    sl[i].pos.z -= 1.0f;
                    vec_sub_ab(&d, &sl[i].moby->pos, &sl[i].pos);
                    copy_3A(&sl[i].pos, &sl[i].moby->pos);
                    sl[i].pos.z += 1.0f;
                }
            } else {
                qzero(&d);
            }
            vec_sub_ab(&d, &d, &acc);
            vec_sub_ab(&t, &D_U_00222480_0039EE68, &sl[i].pos);
            vec_set_length(&t, &t, 1.0f);
            dists[i] = vec3_dot(&t, &d);
            if (!(sl[i].flags & 0x10)) {
                r = func_U_0039EB38_0039EE68(&sl[i], &sl[i].pos, 0, 0);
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
            if (snd != 0 && !(sl[i].info->unk_19 & 4) && cut < sl[i].pos.z) {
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
            func_13C118(h);
            sl[i].state = 6;
            func_13C200(h, voice_update_callback, &((UpdateAllPadsView *)D_1A30B0_0039EE68)->slots[i]);
            ((UpdateAllPadsView *)D_1A30B0_0039EE68)->slots[i].unk_4C = ((UpdateAllPadsView *)D_1A30B0_0039EE68)->slots[i].unk_13;
        } else if (flags[i] & 0x10) {
            func_13C200(h, voice_update_callback, &((UpdateAllPadsView *)D_1A30B0_0039EE68)->slots[i]);
            ((UpdateAllPadsView *)D_1A30B0_0039EE68)->slots[i].unk_4C = ((UpdateAllPadsView *)D_1A30B0_0039EE68)->slots[i].unk_13;
        } else {
            s32 a7 = 0;
            s32 a8 = 0;
            s32 a9 = sl[i].unk_14;
            s32 mode = 1;
            if ((flags[i] & 2) && !(sl[i].flags & 0x100)) {
                a7 = func_U_0039EB98_0039EE68(&sl[i], &sl[i].pos);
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
                    a8 = func_13D1E8(dd);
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
                func_13C2C0(h, mode, vols[i] > 0x400 ? 0x400 : vols[i], a7, a8, a9, voice_update_callback, &((UpdateAllPadsView *)D_1A30B0_0039EE68)->slots[i]);
                ((UpdateAllPadsView *)D_1A30B0_0039EE68)->slots[i].unk_4C = ((UpdateAllPadsView *)D_1A30B0_0039EE68)->slots[i].unk_13;
            } else {
                Info_3A *inf = sl[i].info;
                s32 c;
                if (inf == 0 || (c = ((UpdateAllPadsView *)D_1A30B0_0039EE68)->tbl90[inf->bank_index]) == -1 || c == 0) {
                    sl[i].moby = 0;
                    sl[i].unk_40 = 0;
                    sl[i].state = 0;
                } else {
                    sl[i].state = 1;
                    func_13C0B8(((UpdateAllPadsView *)D_1A30B0_0039EE68)->tbl90[inf->bank_index], inf->sound_id,
                                  vols[i] > 0x400 ? 0x400 : vols[i], a7, a8, a9, sound_slot_start_callback, &((UpdateAllPadsView *)D_1A30B0_0039EE68)->slots[i]);
                }
            }
        }
    }

    stream_update();
    func_13CA28();
    func_13B620();
    func_13CA20();
    ((UpdateAllPadsView *)D_1A30B0_0039EE68)->unk_44 = 0;
    ((UpdateAllPadsView *)D_1A30B0_0039EE68)->unk_1B20 = 0;
    return 0;
}
/* localdecomp:end func_U_0039EE68 */
