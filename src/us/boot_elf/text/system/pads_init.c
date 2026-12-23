#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U counterpart of func_003A4688 (src/boot_elf/text/3A2FC0.c), the sound manager's voice
 * update at 60 Hz: the counter at 0xAE runs over 30 frames where PAL's runs over 25 (its reset and
 * both divisions), and the distance test adds 1.0 to its base where PAL's adds 1.2. The notes in
 * the body are PAL's. */
/* localdecomp:start func_U_003A4548 */
typedef struct { u8 pad[0x50]; f32 f50; } SoundSlotPan;
typedef int u128_t __attribute__((mode(TI)));
extern s32 sound_pan(SoundSlotPan *o, u128_t *pt);
/* The sound manager's per-frame voice update; the same routine as level 39's func_L39_005F1718
 * (src/levels/shared/L39_005F1718.c) without its occlusion pass; boot_elf's copy of the frontbin's
 * func_003A4288 (same C, callees renamed). `snd_queue_command_09` is declared void here (it returns s32):
 * retail compiled its calls as void calls (v0 free for the vol[0] >>= 1 load),
 * as src/levels/shared/L01_004A9E58.c declares it. */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A;
typedef struct { u8 pad0[0x18]; u8 b18; u8 b19; s16 s1A; s32 s1C; } Info_3A;
typedef struct { u8 pad0[0x10]; V4_3A pos; u8 b20; u8 pad21[0xC0 - 0x21]; u8 mtx[0x40]; } Moby_3A;
typedef struct {
    u32 handle;                 /* 0x00 */
    Info_3A *info;        /* 0x04 */
    s32 pad08;                  /* 0x08 */
    s16 vol;                    /* 0x0C */
    u16 cnt;                    /* 0x0E */
    u8 state;                   /* 0x10 */
    u8 pad11[2];
    u8 b13;                     /* 0x13 */
    s32 s14;                    /* 0x14 */
    s32 s18;                    /* 0x18 */
    Moby_3A *moby;        /* 0x1C */
    V4_3A pos;            /* 0x20 */
    V4_3A offs;           /* 0x30 */
    s32 s40;                    /* 0x40 */
    u8 pad44[8];
    s32 s4C;                    /* 0x4C */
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
    s32 ring_i;                 /* 0x48 */
    s32 pad4C;
    V4_3A ring[4];        /* 0x50 */
    s32 tbl90[6];               /* 0x90 */
    s32 sA8;                    /* 0xA8 */
    s16 sAC;                    /* 0xAC */
    s16 sAE;                    /* 0xAE */
    s32 padB0;
    s32 sB4;                    /* 0xB4 */
    u8 padB8[8];
    Slot_3A slots[52];    /* 0xC0 */
    V4_3A vecs[6];        /* 0x1AC0 */
    s32 f1B20;                  /* 0x1B20 */
} G_3A;

extern s32 D_U_00222950[];
extern f32 D_1A4F30[];
extern u8 front_end_active_us;
extern s32 D_U_001D5B70;
extern s32 game_mode_us;
extern s16 D_16C5A0 __attribute__((section(".data")));
extern V4_3A D_1A4D30;
extern V4_3A D_U_00222480_003A4548;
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
extern void func_0013CA28(void);
extern void func_0013CA20(void);
extern void stream_update_boot_us(void);
extern void voice_update_callback();
extern void sound_slot_start_callback();
extern s32 timer_tick(void *);
extern void fill_words(void *, s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void vec_scale(f32 *, void *, f32);
extern s32 func_U_003A4088_003A4548(void *, void *, void *, void *);
extern u8 D_1A30B0[];
static __inline__ void copy_3A(V4_3A *d, V4_3A *s) {
    *d = *s;
}

s32 sound_update_boot_us(void) {
    V4_3A pos;
    V4_3A acc;
    V4_3A d;
    s32 flags[52];
    s32 vols[52];
    f32 dists[52];
    V4_3A t;
    s32 i;
    s32 snd;
    f32 cut;
    Slot_3A *sl = ((G_3A *)D_1A30B0)->slots;

    snd = D_U_00222950[0];
    cut = 0.0f;
    if (snd != 0) {
        cut = D_1A4F30[0];
    }
    snd_Pump();
    sound_group_volumes_rebuild();
    {
        u8 fl = ((G_3A *)D_1A30B0)->b43;
        if (fl & 8) {
            snd_queue_command_50(2, 0, 0, 0, 0);
        } else if (fl & 0x13) {
            snd_queue_command_50(2, ((G_3A *)D_1A30B0)->b40, ((G_3A *)D_1A30B0)->sB4,
                          ((G_3A *)D_1A30B0)->b41, ((G_3A *)D_1A30B0)->b42);
        } else if (fl & 4) {
            snd_queue_command_10(2, ((G_3A *)D_1A30B0)->sB4, 0xC, 3);
        }
    }
    ((G_3A *)D_1A30B0)->b43 = 0;
    if ((game_mode_us == 0 || game_mode_us == 2) && front_end_active_us == 0) {
        random_point_near(&pos, 0);
    }
    {
        s32 j, k, n, h;
        f32 base;
        n = 0;
        qzero(&acc);
        h = ((G_3A *)D_1A30B0)->ring_i + 1;
        h %= 4;
        ((G_3A *)D_1A30B0)->ring_i = h;
        copy_3A(&((G_3A *)D_1A30B0)->ring[h], &D_U_00222480_003A4548);
        base = vec_length(&D_1A4D30);
        j = ((G_3A *)D_1A30B0)->ring_i;
        k = (j + 3) % 4;
        if (k != j) {
            do {
                vec_sub_ab(&d, &((G_3A *)D_1A30B0)->ring[j], &((G_3A *)D_1A30B0)->ring[k]);
                if (!(vec_length(&d) < base + 1.0f)) {
                    break;
                }
                j = k;
                vec_add_ab(&acc, &acc, &d);
                k = (j + 3) % 4;
                n++;
            } while (k != ((G_3A *)D_1A30B0)->ring_i);
        }
        if (n >= 2) {
            vec_scale((f32 *)&acc, &acc, 1.0f / n);
        }
    }
    if (D_U_001D5B70 != 0 || ((G_3A *)D_1A30B0)->sAC > 0) {
        f32 div = 1.0f;
        f32 v = ((G_3A *)D_1A30B0)->vol[0];
        s32 r;
        if (D_U_001D5B70 == 0) {
            if (((G_3A *)D_1A30B0)->sAC == 2) {
                ((G_3A *)D_1A30B0)->sAC = 3;
                ((G_3A *)D_1A30B0)->sAE = 30;
            }
        } else if (((G_3A *)D_1A30B0)->sAC == 0) {
            if (D_U_001D5B70 == 2) {
                ((G_3A *)D_1A30B0)->sAC = 2;
            } else {
                ((G_3A *)D_1A30B0)->sAC = 1;
                ((G_3A *)D_1A30B0)->sAE = 30;
            }
        }
        ((G_3A *)D_1A30B0)->sAE--;
        switch (((G_3A *)D_1A30B0)->sAC) {
        case 3:
            div = ((G_3A *)D_1A30B0)->sAE / 30.0f * 3.0f + 1.0f;
            if (((G_3A *)D_1A30B0)->sAE <= 0) {
                ((G_3A *)D_1A30B0)->sAC = 0;
            }
            break;
        case 1:
            div = (1.0f - ((G_3A *)D_1A30B0)->sAE / 30.0f) * 3.0f + 1.0f;
            if (((G_3A *)D_1A30B0)->sAE <= 0) {
                ((G_3A *)D_1A30B0)->sAC = 2;
            }
            break;
        case 2:
            div = 4.0f;
            break;
        }
        v /= div;
        r = v;
        snd_queue_command_09(0, r);
        snd_queue_command_09(3, r);
    } else if (game_mode_us == 2 || (game_mode_us == 6 && (D_16C5A0 == 3 || D_16C5A0 == 0))) {
        ((G_3A *)D_1A30B0)->vol[1] = 0;
        snd_queue_command_09(1, 0);
        ((G_3A *)D_1A30B0)->vol[0] >>= 1;
        snd_queue_command_09(0, ((G_3A *)D_1A30B0)->vol[0]);
        ((G_3A *)D_1A30B0)->vol[3] >>= 1;
        snd_queue_command_09(3, ((G_3A *)D_1A30B0)->vol[3]);
    } else {
        if (((G_3A *)D_1A30B0)->f1B20 & 2) {
            s32 v = ((G_3A *)D_1A30B0)->vol[1];
            if (snd != 0) {
                v = v * 3 / 5;
            }
            ((G_3A *)D_1A30B0)->vol[1] = v;
            snd_queue_command_09(1, v);
        }
        if (((G_3A *)D_1A30B0)->f1B20 & 1) {
            snd_queue_command_09(0, ((G_3A *)D_1A30B0)->vol[0]);
        }
        if (((G_3A *)D_1A30B0)->f1B20 & 8) {
            snd_queue_command_09(3, ((G_3A *)D_1A30B0)->vol[3]);
        }
    }
    if (((G_3A *)D_1A30B0)->f1B20 & 0x10) {
        snd_queue_command_09(4, ((G_3A *)D_1A30B0)->vol[4]);
    }
    if (((G_3A *)D_1A30B0)->f1B20 & 4) {
        snd_queue_command_09(2, ((G_3A *)D_1A30B0)->vol[2]);
        snd_queue_command_09(6, ((G_3A *)D_1A30B0)->vol[2]);
    }
    if (((G_3A *)D_1A30B0)->f1B20 & 0x20) {
        snd_queue_command_09(5, ((G_3A *)D_1A30B0)->vol[5]);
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
        if (m != 0 && (m->b20 == 0xFE || sl[i].moby->b20 == 0xFD)) {
            dead = 1;
        }
        if (dead) {
            sl[i].moby = 0;
        }
        if (timer_tick(sl[i].b54) == 0) {
            continue;
        }
        if (sl[i].state == 4 || (sl[i].state != 6 && dead && sl[i].info->b18 != 0)) {
            flags[i] = 0x20;
            continue;
        }
        if (game_mode_us == 0 || game_mode_us == 2 || game_mode_us == 6 || sl[i].state == 7) {
            s32 r;
            if (sl[i].flags & 0x100) {
                copy_3A(&sl[i].pos, &D_U_00222480_003A4548);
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
            vec_sub_ab(&t, &D_U_00222480_003A4548, &sl[i].pos);
            vec_set_length(&t, &t, 1.0f);
            dists[i] = vec3_dot(&t, &d);
            if (!(sl[i].flags & 0x10)) {
                r = func_U_003A4088_003A4548(&sl[i], &sl[i].pos, 0, 0);
                vols[i] = r * sl[i].vol / 1024;
                if (!(sl[i].info->b19 & 2)) {
                    flags[i] |= 8;
                }
            } else {
                vols[i] = sl[i].vol;
                r = 0x400;
                if (sl[i].flags & 0x200) {
                    flags[i] |= 8;
                }
            }
            if (snd != 0 && !(sl[i].info->b19 & 4) && cut < sl[i].pos.z) {
                vols[i] /= 2;
            }
            flags[i] |= 1;
            if (r < 0x20 && vols[i] < 0x20 && (sl[i].flags & 4)) {
                flags[i] = 0x20;
                continue;
            }
            if (((u8)sl[i].flags ^ 1) & 1) {
                flags[i] |= 2;
                if (!(sl[i].flags & 0x20) && !(sl[i].info->b19 & 0x10)) {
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
                sl[i].s40 = 0;
                sl[i].state = 0;
                continue;
            }
            snd_queue_command_15(h);
            sl[i].state = 6;
            snd_queue_command_19(h, voice_update_callback, &((G_3A *)D_1A30B0)->slots[i]);
            ((G_3A *)D_1A30B0)->slots[i].s4C = ((G_3A *)D_1A30B0)->slots[i].b13;
        } else if (flags[i] & 0x10) {
            snd_queue_command_19(h, voice_update_callback, &((G_3A *)D_1A30B0)->slots[i]);
            ((G_3A *)D_1A30B0)->slots[i].s4C = ((G_3A *)D_1A30B0)->slots[i].b13;
        } else {
            s32 a7 = 0;
            s32 a8 = 0;
            s32 a9 = sl[i].s14;
            s32 mode = 1;
            if ((flags[i] & 2) && !(sl[i].flags & 0x100)) {
                a7 = sound_pan((SoundSlotPan *)&sl[i], (u128_t *)&sl[i].pos);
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
                    a8 = sound_doppler_pitch_mod(dd);
                }
            }
            if (a9 != 0) {
                mode |= 0x10;
            }
            if (sl[i].s18 != 0) {
                a8 += sl[i].s18;
                mode |= 8;
            }
            if (snd != 0 && !(sl[i].info->b19 & 8)) {
                mode |= 8;
                a8 -= 0x5F4;
            }
            if (sl[i].state != 7) {
                snd_queue_command_21(h, mode, vols[i] > 0x400 ? 0x400 : vols[i], a7, a8, a9, voice_update_callback, &((G_3A *)D_1A30B0)->slots[i]);
                ((G_3A *)D_1A30B0)->slots[i].s4C = ((G_3A *)D_1A30B0)->slots[i].b13;
            } else {
                Info_3A *inf = sl[i].info;
                s32 c;
                if (inf == 0 || (c = ((G_3A *)D_1A30B0)->tbl90[inf->s1C]) == -1 || c == 0) {
                    sl[i].moby = 0;
                    sl[i].s40 = 0;
                    sl[i].state = 0;
                } else {
                    sl[i].state = 1;
                    snd_queue_command_11(((G_3A *)D_1A30B0)->tbl90[inf->s1C], inf->s1A,
                                  vols[i] > 0x400 ? 0x400 : vols[i], a7, a8, a9, sound_slot_start_callback, &((G_3A *)D_1A30B0)->slots[i]);
                }
            }
        }
    }

    stream_update_boot_us();
    func_0013CA28();
    snd_Pump();
    func_0013CA20();
    ((G_3A *)D_1A30B0)->s44 = 0;
    ((G_3A *)D_1A30B0)->f1B20 = 0;
    return 0;
}
/* localdecomp:end func_U_003A4548 */
