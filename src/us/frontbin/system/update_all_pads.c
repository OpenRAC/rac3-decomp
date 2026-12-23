#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U counterpart of func_003A4288 (src/frontbin/3A3B70.c), the sound manager's voice update
 * at 60 Hz: the counter at 0xAE runs over 30 frames where PAL's runs over 25 (its reset and both
 * divisions), and the distance test adds 1.0 to its base where PAL's adds 1.2; boot_elf's copy is
 * src/us/boot_elf/003A4548.c. The notes in the body are PAL's. */
/* localdecomp:start func_U_0039EE68 */
/* The sound manager's per-frame voice update; the same routine as level 39's func_L39_005F1718
 * (src/levels/shared/L39_005F1718.c) without its occlusion pass, and the frontbin twin of boot_elf's
 * func_003A4688. func_13BF30 is declared void here (it returns s32): retail compiled its calls as void
 * calls (v0 free for the vol[0] >>= 1 load), as src/levels/shared/L01_004A9E58.c declares it. */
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

extern s32 camera_underwater_flag_us[];
extern f32 D_1A4F30[];
extern u8 front_end_active_us;
extern s32 sound_duck_request_us;
extern s32 game_mode_us;
extern s16 D_16C5A0 __attribute__((section(".data")));
extern V4_3A D_1A4D30;
extern V4_3A D_U_00222480_0039EE68;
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
static __inline__ void copy_3A(V4_3A *d, V4_3A *s) {
    *d = *s;
}

s32 front_sound_update_us(void) {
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
    Slot_3A *sl = ((G_3A *)D_1A30B0_0039EE68)->slots;

    snd = camera_underwater_flag_us[0];
    cut = 0.0f;
    if (snd != 0) {
        cut = D_1A4F30[0];
    }
    func_13B620();
    sound_group_volumes_rebuild();
    {
        u8 fl = ((G_3A *)D_1A30B0_0039EE68)->b43;
        if (fl & 8) {
            func_13CF80(2, 0, 0, 0, 0);
        } else if (fl & 0x13) {
            func_13CF80(2, ((G_3A *)D_1A30B0_0039EE68)->b40, ((G_3A *)D_1A30B0_0039EE68)->sB4,
                          ((G_3A *)D_1A30B0_0039EE68)->b41, ((G_3A *)D_1A30B0_0039EE68)->b42);
        } else if (fl & 4) {
            func_13CFF8(2, ((G_3A *)D_1A30B0_0039EE68)->sB4, 0xC, 3);
        }
    }
    ((G_3A *)D_1A30B0_0039EE68)->b43 = 0;
    if ((game_mode_us == 0 || game_mode_us == 2) && front_end_active_us == 0) {
        random_point_near(&pos, 0);
    }
    {
        s32 j, k, n, h;
        f32 base;
        n = 0;
        qzero(&acc);
        h = ((G_3A *)D_1A30B0_0039EE68)->ring_i + 1;
        h %= 4;
        ((G_3A *)D_1A30B0_0039EE68)->ring_i = h;
        copy_3A(&((G_3A *)D_1A30B0_0039EE68)->ring[h], &D_U_00222480_0039EE68);
        base = vec_length(&D_1A4D30);
        j = ((G_3A *)D_1A30B0_0039EE68)->ring_i;
        k = (j + 3) % 4;
        if (k != j) {
            do {
                vec_sub_ab(&d, &((G_3A *)D_1A30B0_0039EE68)->ring[j], &((G_3A *)D_1A30B0_0039EE68)->ring[k]);
                if (!(vec_length(&d) < base + 1.0f)) {
                    break;
                }
                j = k;
                vec_add_ab(&acc, &acc, &d);
                k = (j + 3) % 4;
                n++;
            } while (k != ((G_3A *)D_1A30B0_0039EE68)->ring_i);
        }
        if (n >= 2) {
            vec_scale(&acc, &acc, 1.0f / n);
        }
    }
    if (sound_duck_request_us != 0 || ((G_3A *)D_1A30B0_0039EE68)->sAC > 0) {
        f32 div = 1.0f;
        f32 v = ((G_3A *)D_1A30B0_0039EE68)->vol[0];
        s32 r;
        if (sound_duck_request_us == 0) {
            if (((G_3A *)D_1A30B0_0039EE68)->sAC == 2) {
                ((G_3A *)D_1A30B0_0039EE68)->sAC = 3;
                ((G_3A *)D_1A30B0_0039EE68)->sAE = 30;
            }
        } else if (((G_3A *)D_1A30B0_0039EE68)->sAC == 0) {
            if (sound_duck_request_us == 2) {
                ((G_3A *)D_1A30B0_0039EE68)->sAC = 2;
            } else {
                ((G_3A *)D_1A30B0_0039EE68)->sAC = 1;
                ((G_3A *)D_1A30B0_0039EE68)->sAE = 30;
            }
        }
        ((G_3A *)D_1A30B0_0039EE68)->sAE--;
        switch (((G_3A *)D_1A30B0_0039EE68)->sAC) {
        case 3:
            div = ((G_3A *)D_1A30B0_0039EE68)->sAE / 30.0f * 3.0f + 1.0f;
            if (((G_3A *)D_1A30B0_0039EE68)->sAE <= 0) {
                ((G_3A *)D_1A30B0_0039EE68)->sAC = 0;
            }
            break;
        case 1:
            div = (1.0f - ((G_3A *)D_1A30B0_0039EE68)->sAE / 30.0f) * 3.0f + 1.0f;
            if (((G_3A *)D_1A30B0_0039EE68)->sAE <= 0) {
                ((G_3A *)D_1A30B0_0039EE68)->sAC = 2;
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
        ((G_3A *)D_1A30B0_0039EE68)->vol[1] = 0;
        func_13BF30(1, 0);
        ((G_3A *)D_1A30B0_0039EE68)->vol[0] >>= 1;
        func_13BF30(0, ((G_3A *)D_1A30B0_0039EE68)->vol[0]);
        ((G_3A *)D_1A30B0_0039EE68)->vol[3] >>= 1;
        func_13BF30(3, ((G_3A *)D_1A30B0_0039EE68)->vol[3]);
    } else {
        if (((G_3A *)D_1A30B0_0039EE68)->f1B20 & 2) {
            s32 v = ((G_3A *)D_1A30B0_0039EE68)->vol[1];
            if (snd != 0) {
                v = v * 3 / 5;
            }
            ((G_3A *)D_1A30B0_0039EE68)->vol[1] = v;
            func_13BF30(1, v);
        }
        if (((G_3A *)D_1A30B0_0039EE68)->f1B20 & 1) {
            func_13BF30(0, ((G_3A *)D_1A30B0_0039EE68)->vol[0]);
        }
        if (((G_3A *)D_1A30B0_0039EE68)->f1B20 & 8) {
            func_13BF30(3, ((G_3A *)D_1A30B0_0039EE68)->vol[3]);
        }
    }
    if (((G_3A *)D_1A30B0_0039EE68)->f1B20 & 0x10) {
        func_13BF30(4, ((G_3A *)D_1A30B0_0039EE68)->vol[4]);
    }
    if (((G_3A *)D_1A30B0_0039EE68)->f1B20 & 4) {
        func_13BF30(2, ((G_3A *)D_1A30B0_0039EE68)->vol[2]);
        func_13BF30(6, ((G_3A *)D_1A30B0_0039EE68)->vol[2]);
    }
    if (((G_3A *)D_1A30B0_0039EE68)->f1B20 & 0x20) {
        func_13BF30(5, ((G_3A *)D_1A30B0_0039EE68)->vol[5]);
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
            func_13C118(h);
            sl[i].state = 6;
            func_13C200(h, voice_update_callback, &((G_3A *)D_1A30B0_0039EE68)->slots[i]);
            ((G_3A *)D_1A30B0_0039EE68)->slots[i].s4C = ((G_3A *)D_1A30B0_0039EE68)->slots[i].b13;
        } else if (flags[i] & 0x10) {
            func_13C200(h, voice_update_callback, &((G_3A *)D_1A30B0_0039EE68)->slots[i]);
            ((G_3A *)D_1A30B0_0039EE68)->slots[i].s4C = ((G_3A *)D_1A30B0_0039EE68)->slots[i].b13;
        } else {
            s32 a7 = 0;
            s32 a8 = 0;
            s32 a9 = sl[i].s14;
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
            if (sl[i].s18 != 0) {
                a8 += sl[i].s18;
                mode |= 8;
            }
            if (snd != 0 && !(sl[i].info->b19 & 8)) {
                mode |= 8;
                a8 -= 0x5F4;
            }
            if (sl[i].state != 7) {
                func_13C2C0(h, mode, vols[i] > 0x400 ? 0x400 : vols[i], a7, a8, a9, voice_update_callback, &((G_3A *)D_1A30B0_0039EE68)->slots[i]);
                ((G_3A *)D_1A30B0_0039EE68)->slots[i].s4C = ((G_3A *)D_1A30B0_0039EE68)->slots[i].b13;
            } else {
                Info_3A *inf = sl[i].info;
                s32 c;
                if (inf == 0 || (c = ((G_3A *)D_1A30B0_0039EE68)->tbl90[inf->s1C]) == -1 || c == 0) {
                    sl[i].moby = 0;
                    sl[i].s40 = 0;
                    sl[i].state = 0;
                } else {
                    sl[i].state = 1;
                    func_13C0B8(((G_3A *)D_1A30B0_0039EE68)->tbl90[inf->s1C], inf->s1A,
                                  vols[i] > 0x400 ? 0x400 : vols[i], a7, a8, a9, sound_slot_start_callback, &((G_3A *)D_1A30B0_0039EE68)->slots[i]);
                }
            }
        }
    }

    stream_update();
    func_13CA28();
    func_13B620();
    func_13CA20();
    ((G_3A *)D_1A30B0_0039EE68)->s44 = 0;
    ((G_3A *)D_1A30B0_0039EE68)->f1B20 = 0;
    return 0;
}
/* localdecomp:end func_U_0039EE68 */
