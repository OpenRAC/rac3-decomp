#include "common.h"

/* declared by functions of L39_005F1470.c, which this file was cut from */
extern u8 D_001FE020[];
extern void func_00193BB0(s32, s32);
extern void func_L39_005F1470(void);

/* localdecomp:start func_L39_005F1718 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_005F1718;
typedef struct { u8 pad0[0x18]; u8 b18; u8 b19; s16 s1A; s32 s1C; } Info_005F1718;
typedef struct { u8 pad0[0x10]; V4_005F1718 pos; u8 b20; u8 pad21[0xC0 - 0x21]; u8 mtx[0x40]; } Moby_005F1718;
typedef struct {
    u32 handle;                 /* 0x00 */
    Info_005F1718 *info;        /* 0x04 */
    s32 pad08;                  /* 0x08 */
    s16 vol;                    /* 0x0C */
    u16 occlusion_index;        /* 0x0E */
    u8 state;                   /* 0x10 */
    u8 pad11[2];
    u8 b13;                     /* 0x13 */
    s32 s14;                    /* 0x14 */
    s32 s18;                    /* 0x18 */
    Moby_005F1718 *moby;        /* 0x1C */
    V4_005F1718 pos;            /* 0x20 */
    V4_005F1718 offs;           /* 0x30 */
    s32 s40;                    /* 0x40 */
    u8 pad44[8];
    s32 s4C;                    /* 0x4C */
    u8 pad50[4];
    u8 b54[4];                  /* 0x54 */
    s32 flags;                  /* 0x58 */
    u8 occlusion_history[36];   /* 0x5C */
} Slot_005F1718;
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
    Slot_005F1718 slots[52];    /* 0xC0 */
    V4_005F1718 vecs[6];        /* 0x1AC0 */
    s32 f1B20;                  /* 0x1B20 */
} G_005F1718;

extern s32 D_L39_0024E2D0[];
extern V4_005F1718 D_L39_0024DE00;
extern s32 D_L39_00241128;
extern s32 D_L39_0024112C;
extern u8 D_L39_002429AC;
extern s32 D_L39_002428F0;
extern s16 D_001FC360 __attribute__((section(".data")));

extern s32 func_00193590(void);
extern void func_00193BB0(s32, s32);
extern void func_00193D38(s32, s32, s32, s32, s32, s32, void *, void *);
extern void func_00193D98(s32);
extern void func_00193E80(s32, void *, void *);
extern void func_00193F08(s32, s32, s32, s32, s32, s32, void *, void *);
extern void func_00194668(void);
extern void func_00194670(void);
extern void func_00194BC8(s32, s32, s32, s32, s32);
extern void func_00194C40(s32, s32, s32, s32);
extern s32 func_00194E30(s32);
extern s32 func_L39_00577818(void);
extern s32 func_0038CAD0(void *);
extern void func_0038CB78(void *, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern s32 func_L39_00590A38(u8 *, s32);
extern void func_L39_005C2148(void);
extern void func_L39_005F0FA0(void *, void *);
extern u8 func_L39_005F1058(void *, void *, s32);
extern s32 func_003A3DC8(void *, void *, void *, void *);
extern s32 func_003A3E28(void *, void *);
extern void func_003A5508(s32, long);
extern void func_003A5550(s32, long);
extern u8 *func_L39_0061BF38(s32);
extern void func_L39_005F1470(void);

/* Copies a quadword vector. */
static __inline__ void copy_005F1718(V4_005F1718 *dest, V4_005F1718 *src) {
    *dest = *src;
}

/* Per-frame sound update: applies reverb and master volume changes and fades, tracks the
   listener's velocity, then for each of the 52 slots updates position, distance volume,
   occlusion and pitch, and sends the result (start, update or stop) to the sound driver. Returns
   0. */
s32 func_L39_005F1718(void) {
    V4_005F1718 probe_point;
    V4_005F1718 listener_velocity;
    V4_005F1718 delta;
    V4_005F1718 temp;
    s32 i;
    s32 dampened = D_L39_0024E2D0[0];
    f32 zero;
    s32 *slot_flags;
    s32 *slot_volumes;
    f32 *approach_speeds;
    Slot_005F1718 *slots = ((G_005F1718 *)D_001FE020)->slots;

    func_00193590();
    zero = 0.0f;
    func_L39_005F1470();
    {
        u8 reverb_flags = ((G_005F1718 *)D_001FE020)->b43;
        if (reverb_flags & 8) {
            func_00194BC8(2, 0, 0, 0, 0);
        } else if (reverb_flags & 0x13) {
            func_00194BC8(2, ((G_005F1718 *)D_001FE020)->b40, ((G_005F1718 *)D_001FE020)->sB4,
                          ((G_005F1718 *)D_001FE020)->b41, ((G_005F1718 *)D_001FE020)->b42);
        } else if (reverb_flags & 4) {
            func_00194C40(2, ((G_005F1718 *)D_001FE020)->sB4, 0xC, 3);
        }
    }
    ((G_005F1718 *)D_001FE020)->b43 = 0;
    if (func_L39_00577818() == 0 && (D_L39_00241128 == 0 || D_L39_00241128 == 2) && D_L39_002429AC == 0) {
        func_L39_005F0FA0(&probe_point, 0);
    }
    {
        s32 j, k, n, h;
        f32 base;
        u8 *p;
        n = 0;
        qzero(&listener_velocity);
        h = ((G_005F1718 *)D_001FE020)->ring_i + 1;
        h %= 4;
        ((G_005F1718 *)D_001FE020)->ring_i = h;
        copy_005F1718(&((G_005F1718 *)D_001FE020)->ring[h], &D_L39_0024DE00);
        base = 0.0f;
        p = func_L39_0061BF38(0);
        if (p != 0) {
            base = func_0038CEA8(p + 0x180);
        }
        j = ((G_005F1718 *)D_001FE020)->ring_i;
        k = (j + 3) % 4;
        if (k != j) {
            do {
                vec_sub_ab(&delta, &((G_005F1718 *)D_001FE020)->ring[j], &((G_005F1718 *)D_001FE020)->ring[k]);
                if (!(func_0038CEA8(&delta) < base + 1.2f)) {
                    break;
                }
                j = k;
                vec_add_ab(&listener_velocity, &listener_velocity, &delta);
                k = (j + 3) % 4;
                n++;
            } while (k != ((G_005F1718 *)D_001FE020)->ring_i);
        }
        if (n >= 2) {
            func_0038CE20(&listener_velocity, &listener_velocity, 1.0f / n);
        }
    }
    if (D_L39_002428F0 != 0 || ((G_005F1718 *)D_001FE020)->sAC > 0) {
        f32 div = 1.0f;
        f32 v = ((G_005F1718 *)D_001FE020)->vol[0];
        s32 r;
        if (D_L39_002428F0 == 0) {
            if (((G_005F1718 *)D_001FE020)->sAC == 2) {
                ((G_005F1718 *)D_001FE020)->sAC = 3;
                ((G_005F1718 *)D_001FE020)->sAE = 25;
            }
        } else if (((G_005F1718 *)D_001FE020)->sAC == 0) {
            if (D_L39_002428F0 == 2) {
                ((G_005F1718 *)D_001FE020)->sAC = 2;
            } else {
                ((G_005F1718 *)D_001FE020)->sAC = 1;
                ((G_005F1718 *)D_001FE020)->sAE = 25;
            }
        }
        ((G_005F1718 *)D_001FE020)->sAE--;
        switch (((G_005F1718 *)D_001FE020)->sAC) {
        case 3:
            div = ((G_005F1718 *)D_001FE020)->sAE / 25.0f * 3.0f + 1.0f;
            if (((G_005F1718 *)D_001FE020)->sAE <= 0) {
                ((G_005F1718 *)D_001FE020)->sAC = 0;
            }
            break;
        case 1:
            div = (1.0f - ((G_005F1718 *)D_001FE020)->sAE / 25.0f) * 3.0f + 1.0f;
            if (((G_005F1718 *)D_001FE020)->sAE <= 0) {
                ((G_005F1718 *)D_001FE020)->sAC = 2;
            }
            break;
        case 2:
            div = 4.0f;
            break;
        }
        v /= div;
        r = v;
        func_00193BB0(0, r);
        func_00193BB0(3, r);
    } else if (D_L39_00241128 == 2 || (D_L39_00241128 == 6 && (D_001FC360 == 3 || D_001FC360 == 0))) {
        ((G_005F1718 *)D_001FE020)->vol[1] = 0;
        func_00193BB0(1, 0);
        ((G_005F1718 *)D_001FE020)->vol[0] >>= 1;
        func_00193BB0(0, ((G_005F1718 *)D_001FE020)->vol[0]);
        ((G_005F1718 *)D_001FE020)->vol[3] >>= 1;
        func_00193BB0(3, ((G_005F1718 *)D_001FE020)->vol[3]);
    } else {
        if (((G_005F1718 *)D_001FE020)->f1B20 & 2) {
            s32 v = ((G_005F1718 *)D_001FE020)->vol[1];
            if (dampened != 0) {
                v = v * 3 / 5;
            }
            ((G_005F1718 *)D_001FE020)->vol[1] = v;
            func_00193BB0(1, v);
        }
        if (((G_005F1718 *)D_001FE020)->f1B20 & 1) {
            func_00193BB0(0, ((G_005F1718 *)D_001FE020)->vol[0]);
        }
        if (((G_005F1718 *)D_001FE020)->f1B20 & 8) {
            func_00193BB0(3, ((G_005F1718 *)D_001FE020)->vol[3]);
        }
    }
    if (((G_005F1718 *)D_001FE020)->f1B20 & 0x10) {
        func_00193BB0(4, ((G_005F1718 *)D_001FE020)->vol[4]);
    }
    if (((G_005F1718 *)D_001FE020)->f1B20 & 4) {
        func_00193BB0(2, ((G_005F1718 *)D_001FE020)->vol[2]);
        func_00193BB0(6, ((G_005F1718 *)D_001FE020)->vol[2]);
    }
    if (((G_005F1718 *)D_001FE020)->f1B20 & 0x20) {
        func_00193BB0(5, ((G_005F1718 *)D_001FE020)->vol[5]);
    }

    slot_flags = (s32 *)0x70000000;
    func_0038CB78(slot_flags, 0, 0xD0);
    slot_volumes = slot_flags + 52;
    func_0038CB78(slot_volumes, 0, 0xD0);
    approach_speeds = (f32 *)(slot_volumes + 52);
    func_0038CB78(approach_speeds, 0, 0xD0);

    for (i = 0; i < 52; i++) {
        Moby_005F1718 *m;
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
        if (func_0038CAD0(slots[i].b54) == 0) {
            continue;
        }
        if (slots[i].state == 4 || (slots[i].state != 6 && moby_gone && slots[i].info->b18 != 0)) {
            slot_flags[i] = 0x20;
            continue;
        }
        if (D_L39_00241128 == 0 || D_L39_00241128 == 2 || D_L39_00241128 == 6 || slots[i].state == 7) {
            s32 r;
            if (slots[i].flags & 0x100) {
                copy_005F1718(&slots[i].pos, &D_L39_0024DE00);
            }
            if (slots[i].moby != 0 && !(slots[i].flags & 8)) {
                if (slots[i].flags & 0x40) {
                    func_0038D000(&temp, &slots[i].offs, m->mtx);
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
            vec_sub_ab(&temp, &D_L39_0024DE00, &slots[i].pos);
            func_0038CF68(&temp, &temp, 1.0f);
            approach_speeds[i] = func_0038CE68(&temp, &delta);
            if (!(slots[i].flags & 0x10)) {
                r = func_003A3DC8(&slots[i], &slots[i].pos, 0, 0);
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
            if ((D_L39_00241128 != 0 && D_L39_00241128 != 2) || D_L39_002429AC != 0) {
                continue;
            }
            n = 0;
            if (D_L39_0024112C != ((G_005F1718 *)D_001FE020)->sA8) {
                for (j = 0; j < 6; j++) {
                    func_L39_005F0FA0(&((G_005F1718 *)D_001FE020)->vecs[j], 0);
                }
                ((G_005F1718 *)D_001FE020)->sA8 = D_L39_0024112C;
            }
            for (k = 0, j = 0; k < 36; j++, k += 6) {
                slots[i].occlusion_history[k] = func_L39_005F1058(&slots[i], &((G_005F1718 *)D_001FE020)->vecs[j], 0);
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
            if ((D_L39_00241128 == 0 || D_L39_00241128 == 2) && D_L39_002429AC == 0) {
                s32 t2;
                slots[i].occlusion_index = (slots[i].occlusion_index + 1) % 36;
                t2 = (i ^ D_L39_0024112C) & 1;
                if (!(slots[i].flags & 4)) {
                    t2 = (i & 3) == (D_L39_0024112C & 3);
                }
                if (t2) {
                    slots[i].occlusion_history[slots[i].occlusion_index] = func_L39_005F1058(&slots[i], &probe_point, 0);
                } else {
                    slots[i].occlusion_history[slots[i].occlusion_index] = slots[i].occlusion_history[(slots[i].occlusion_index + 35) % 36];
                }
            }
            c = func_L39_00590A38(slots[i].occlusion_history, 36);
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
            func_00193D98(h);
            slots[i].state = 6;
            func_00193E80(h, func_003A5550, &((G_005F1718 *)D_001FE020)->slots[i]);
            ((G_005F1718 *)D_001FE020)->slots[i].s4C = ((G_005F1718 *)D_001FE020)->slots[i].b13;
        } else if (slot_flags[i] & 0x10) {
            func_00193E80(h, func_003A5550, &((G_005F1718 *)D_001FE020)->slots[i]);
            ((G_005F1718 *)D_001FE020)->slots[i].s4C = ((G_005F1718 *)D_001FE020)->slots[i].b13;
        } else {
            s32 a7 = 0;
            s32 a8 = 0;
            s32 a9 = slots[i].s14;
            s32 mode = 1;
            if ((slot_flags[i] & 2) && !(slots[i].flags & 0x100)) {
                a7 = func_003A3E28(&slots[i], &slots[i].pos);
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
                    a8 = func_00194E30(dd);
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
                func_00193F08(h, mode, slot_volumes[i] > 0x400 ? 0x400 : slot_volumes[i], a7, a8, a9, func_003A5550, &((G_005F1718 *)D_001FE020)->slots[i]);
                ((G_005F1718 *)D_001FE020)->slots[i].s4C = ((G_005F1718 *)D_001FE020)->slots[i].b13;
            } else {
                Info_005F1718 *inf = slots[i].info;
                s32 c;
                if (inf == 0 || (c = ((G_005F1718 *)D_001FE020)->tbl90[inf->s1C]) == -1 || c == 0) {
                    slots[i].moby = 0;
                    slots[i].s40 = 0;
                    slots[i].state = 0;
                } else {
                    slots[i].state = 1;
                    func_00193D38(((G_005F1718 *)D_001FE020)->tbl90[inf->s1C], inf->s1A,
                                  slot_volumes[i] > 0x400 ? 0x400 : slot_volumes[i], a7, a8, a9, func_003A5508, &((G_005F1718 *)D_001FE020)->slots[i]);
                }
            }
        }
    }

    func_L39_005C2148();
    func_00194670();
    func_00193590();
    func_00194668();
    ((G_005F1718 *)D_001FE020)->s44 = 0;
    ((G_005F1718 *)D_001FE020)->f1B20 = 0;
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
} Obj_005F26E8;
typedef struct {
    u8 pad00[0x18];
    u8 f18;
    u8 f19;
    s16 f1A;
    s32 f1C;
} Info_005F26E8;
typedef struct {
    u32 handle;
    Info_005F26E8 *info;
    u8 pad08[4];
    s16 vol;
    u8 pad0E[2];
    u8 state;
    u8 pad11[2];
    u8 f13;
    s32 f14;
    s32 f18;
    Obj_005F26E8 *obj;
    vu0_v4 pos;
    vu0_v4 v30;
    s32 f40;
    u8 pad44[8];
    s32 f4C;
    u8 pad50[8];
    u32 flags;
    u8 pad5C[0x24];
} Ent_005F26E8;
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
    Ent_005F26E8 ent[52];
    u8 pad1AC0[0x60];
    s32 f1B20;
} S_005F26E8;
extern u8 D_001FE020[];
extern s32 D_L39_00242914;
__asm__(".extern D_L39_00242914, 16");
extern s32 D_L39_0024E2D0[];
extern u8 D_L39_0024DE80[];
extern s32 D_L39_002410E8;
__asm__(".extern D_L39_002410E8, 16");
extern s32 D_L39_00241128;
__asm__(".extern D_L39_00241128, 16");
extern s32 func_00193590(void);
extern void func_L39_005F1470(void);
extern void func_00194BC8(s32, s32, s32, s32, s32);
extern void func_00194C40(s32, s32, s32, s32);
extern void func_00193BB0(s32, s32);
extern void func_0038CB78(void *, s32, s32);
extern void func_0038D000(void *, void *, void *);
extern s32 func_003A3DC8(void *, void *, void *, void *);
extern s32 func_003A3E28(void *, void *);
extern void func_00193D98(s32);
extern void func_00193E80(s32, void *, void *);
extern void func_00193F08(s32, s32, s32, s32, s32, s32, void *, void *);
extern void func_00193D38(s32, s32, s32, s32, s32, s32, void *, void *);
extern void func_003A5550(s32, long);
extern void func_003A5508(s32, long);
extern void func_L39_005C2148(void);
extern void func_00194670(void);
extern void func_00194668(void);

/* Stores cur minus prev in vel, then copies cur to prev. */
static __inline__ void track_005F26E8(vu0_v4 *velocity, vu0_v4 *position, vu0_v4 *previous) {
    vec_sub_ab(velocity, position, previous);
    *previous = *position;
}

/* Split-screen version of the sound update: computes each slot's volume for every local listener
   and sends the sum, capped, to the sound driver; applies reverb and master volume changes
   first. Returns 0. */
s32 func_L39_005F26E8(void) {
    s32 *volumes_by_listener[4];
    vu0_v4 velocity;
    f32 zero;
    s32 listener_count;
    s32 dampened;
    s32 i;
    s32 ja, jb, jc, jd, je;
    u8 *p;
    u32 *slot_flags;

    listener_count = D_L39_00242914 + 1;
    dampened = D_L39_0024E2D0[0];
    func_00193590();
    zero = 0.0f;
    func_L39_005F1470();
    if (((S_005F26E8 *)D_001FE020)->f43 & 8) {
        func_00194BC8(2, 0, 0, 0, 0);
    } else if (((S_005F26E8 *)D_001FE020)->f43 & 0x13) {
        func_00194BC8(2, ((S_005F26E8 *)D_001FE020)->f40, ((S_005F26E8 *)D_001FE020)->fB4, ((S_005F26E8 *)D_001FE020)->f41, ((S_005F26E8 *)D_001FE020)->f42);
    } else if (((S_005F26E8 *)D_001FE020)->f43 & 4) {
        func_00194C40(2, ((S_005F26E8 *)D_001FE020)->fB4, 0xC, 3);
    }
    ((S_005F26E8 *)D_001FE020)->f43 = 0;
    if (((S_005F26E8 *)D_001FE020)->f1B20 & 2) {
        s32 v = ((S_005F26E8 *)D_001FE020)->vol[1];
        if (dampened) {
            v = v * 3 / 5;
        }
        ((S_005F26E8 *)D_001FE020)->vol[1] = v;
        func_00193BB0(1, v);
    }
    if (((S_005F26E8 *)D_001FE020)->f1B20 & 1) {
        func_00193BB0(0, ((S_005F26E8 *)D_001FE020)->vol[0]);
    }
    if (((S_005F26E8 *)D_001FE020)->f1B20 & 8) {
        func_00193BB0(3, ((S_005F26E8 *)D_001FE020)->vol[3]);
    }
    if (((S_005F26E8 *)D_001FE020)->f1B20 & 0x10) {
        func_00193BB0(4, ((S_005F26E8 *)D_001FE020)->vol[4]);
    }
    if (((S_005F26E8 *)D_001FE020)->f1B20 & 4) {
        func_00193BB0(2, ((S_005F26E8 *)D_001FE020)->vol[2]);
        func_00193BB0(6, ((S_005F26E8 *)D_001FE020)->vol[2]);
    }
    if (((S_005F26E8 *)D_001FE020)->f1B20 & 0x20) {
        func_00193BB0(5, ((S_005F26E8 *)D_001FE020)->vol[5]);
    }

    slot_flags = (u32 *)0x70000000;
    p = (u8 *)0x70000000 + 0xD0;
    for (ja = 0; ja < listener_count; ja++) {
        volumes_by_listener[ja] = (s32 *)p;
        p += 0xD0;
    }
    func_0038CB78((void *)0x70000000, 0, p - (u8 *)0x70000000);

    for (i = 0; i < 52; i++) {
        Obj_005F26E8 *obj;
        s32 dead;
        s32 mode;

        if (((S_005F26E8 *)D_001FE020)->ent[i].state != 7) {
            if (((S_005F26E8 *)D_001FE020)->ent[i].handle == 0) {
                continue;
            }
            if (((S_005F26E8 *)D_001FE020)->ent[i].handle == 0xFFFFFFFF) {
                continue;
            }
        }
        obj = ((S_005F26E8 *)D_001FE020)->ent[i].obj;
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
            ((S_005F26E8 *)D_001FE020)->ent[i].obj = 0;
        }
        if (((S_005F26E8 *)D_001FE020)->ent[i].state == 4 || (((S_005F26E8 *)D_001FE020)->ent[i].state != 6 && dead && ((S_005F26E8 *)D_001FE020)->ent[i].info->f18 != 0)) {
            slot_flags[i] = 0x20;
            continue;
        }
        mode = D_L39_00241128;
        if (mode != 0 && mode != 2 && mode != 6 && ((S_005F26E8 *)D_001FE020)->ent[i].state != 7) {
            slot_flags[i] = 0x10;
            continue;
        }
        {
            if (((S_005F26E8 *)D_001FE020)->ent[i].obj != 0 && !(((S_005F26E8 *)D_001FE020)->ent[i].flags & 8)) {
                if (((S_005F26E8 *)D_001FE020)->ent[i].flags & 0x40) {
                    vu0_v4 tmp;
                    func_0038D000(&tmp, &((S_005F26E8 *)D_001FE020)->ent[i].v30, obj->mC0);
                    vec_add_ba(&tmp, &tmp, &obj->v10);
                    track_005F26E8(&velocity, &tmp, &((S_005F26E8 *)D_001FE020)->ent[i].pos);
                } else {
                    ((S_005F26E8 *)D_001FE020)->ent[i].pos.z -= 1.0f;
                    track_005F26E8(&velocity, &((S_005F26E8 *)D_001FE020)->ent[i].obj->v10, &((S_005F26E8 *)D_001FE020)->ent[i].pos);
                    ((S_005F26E8 *)D_001FE020)->ent[i].pos.z += 1.0f;
                }
            } else {
                qzero(&velocity);
            }
        }
        {
            s32 listener_shares[4];
            if (!(((S_005F26E8 *)D_001FE020)->ent[i].flags & 0x10)) {
                for (jb = 0; jb < listener_count; jb++) {
                    listener_shares[jb] = func_003A3DC8(&((S_005F26E8 *)D_001FE020)->ent[i], &((S_005F26E8 *)D_001FE020)->ent[i].pos, D_L39_0024DE80 + jb * 0x460, (void *)1);
                    volumes_by_listener[jb][i] = listener_shares[jb] * ((S_005F26E8 *)D_001FE020)->ent[i].vol / 1024;
                }
                if (!(((S_005F26E8 *)D_001FE020)->ent[i].info->f19 & 2)) {
                    slot_flags[i] |= 8;
                }
            } else {
                for (jc = 0; jc < listener_count; jc++) {
                    listener_shares[jc] = 0x400;
                    volumes_by_listener[jc][i] = ((S_005F26E8 *)D_001FE020)->ent[i].vol;
                }
            }
            if (dampened && !(((S_005F26E8 *)D_001FE020)->ent[i].info->f19 & 4) && zero < ((S_005F26E8 *)D_001FE020)->ent[i].pos.z) {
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
                s1 = s1 < 0x400 - D_L39_002410E8 ? s1 : 0x400 - D_L39_002410E8;
                s2 = s2 < 0x400 - D_L39_002410E8 ? s2 : 0x400 - D_L39_002410E8;
                if (s1 < 0x20 && s2 < 0x20 && (((S_005F26E8 *)D_001FE020)->ent[i].flags & 4)) {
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
        h = ((S_005F26E8 *)D_001FE020)->ent[i].handle;
        ((S_005F26E8 *)D_001FE020)->ent[i].handle = 0xFFFFFFFF;
        f = slot_flags[i];
        if (f & 0x20) {
            if (((S_005F26E8 *)D_001FE020)->ent[i].state == 7) {
                ((S_005F26E8 *)D_001FE020)->ent[i].obj = 0;
                ((S_005F26E8 *)D_001FE020)->ent[i].f40 = 0;
                ((S_005F26E8 *)D_001FE020)->ent[i].state = 0;
                continue;
            }
            func_00193D98(h);
            ((S_005F26E8 *)D_001FE020)->ent[i].state = 6;
            func_00193E80(h, func_003A5550, &((S_005F26E8 *)D_001FE020)->ent[i]);
            ((S_005F26E8 *)D_001FE020)->ent[i].f4C = ((S_005F26E8 *)D_001FE020)->ent[i].f13;
        } else if (f & 0x10) {
            func_00193E80(h, func_003A5550, &((S_005F26E8 *)D_001FE020)->ent[i]);
            ((S_005F26E8 *)D_001FE020)->ent[i].f4C = ((S_005F26E8 *)D_001FE020)->ent[i].f13;
        } else {
            s32 f14 = ((S_005F26E8 *)D_001FE020)->ent[i].f14;
            s32 mode = f14 ? 0x11 : 1;
            s32 f18 = ((S_005F26E8 *)D_001FE020)->ent[i].f18;
            s32 pan = 0;
            s32 aux = 0;
            s32 sum;
            s32 k;
            Info_005F26E8 *info;
            if (f18) {
                aux = f18;
                mode |= 8;
            }
            if (f & 2) {
                mode |= 6;
                pan = func_003A3E28(&((S_005F26E8 *)D_001FE020)->ent[i], &((S_005F26E8 *)D_001FE020)->ent[i].pos);
            }
            sum = 0;
            for (k = 0; k < listener_count; k++) {
                sum += volumes_by_listener[k][i];
            }
            sum = sum < 0x400 - D_L39_002410E8 ? sum : 0x400 - D_L39_002410E8;
            if (((S_005F26E8 *)D_001FE020)->ent[i].state != 7) {
                func_00193F08(h, mode, sum, pan, aux, f14, func_003A5550, &((S_005F26E8 *)D_001FE020)->ent[i]);
                ((S_005F26E8 *)D_001FE020)->ent[i].f4C = ((S_005F26E8 *)D_001FE020)->ent[i].f13;
            } else {
                info = ((S_005F26E8 *)D_001FE020)->ent[i].info;
                if (info == 0 || ((S_005F26E8 *)D_001FE020)->f90[info->f1C] == -1 || ((S_005F26E8 *)D_001FE020)->f90[info->f1C] == 0) {
                    ((S_005F26E8 *)D_001FE020)->ent[i].obj = 0;
                    ((S_005F26E8 *)D_001FE020)->ent[i].f40 = 0;
                    ((S_005F26E8 *)D_001FE020)->ent[i].state = 0;
                } else {
                    ((S_005F26E8 *)D_001FE020)->ent[i].state = 1;
                    func_00193D38(((S_005F26E8 *)D_001FE020)->f90[info->f1C], info->f1A, sum, pan, aux, f14, func_003A5508, &((S_005F26E8 *)D_001FE020)->ent[i]);
                }
            }
        }
    }
    func_L39_005C2148();
    func_00194670();
    func_00193590();
    func_00194668();
    ((S_005F26E8 *)D_001FE020)->f44 = 0;
    return 0;
}
/* localdecomp:end func_L39_005F26E8 */
