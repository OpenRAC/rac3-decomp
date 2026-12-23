#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0033C520 (src/levels/shared/L01_0033C520.c). */
#include "common.h"

/* localdecomp:start func_L01_0033BE30 */
#include "vu0.h"
typedef struct CrateBreakMoby CrateBreakMoby;
typedef struct CrateBreakVars CrateBreakVars;
struct CrateBreakVars {
    u8 pad0[0xD0];
    CrateBreakMoby *wd0;
    CrateBreakMoby *wd4;
    u8 padd8[4];
    s32 wdc;
    u8 pade0[0x1A];
    u8 bfa;
    u8 padfb[0x25];
    void *w120;
};
struct CrateBreakMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 pad21[0x13];
    u16 h34;
    u8 pad36[0x32];
    CrateBreakVars *aux;
    u8 pad6C[0x2C];
    s32 w98;
    u8 pad9C[0xE];
    s16 haa;
    u8 padAC[0x10];
    u8 bbc;
    u8 padBD[0x23];
    vu0_v4 fwd;
};
typedef struct {
    u8 pad0[0x234];
    s32 w234;
} CrateBreakHero;
typedef struct {
    u8 pad0[0x40];
    s16 h40;
    u8 pad42[0x36];
    s32 w78;
} Cam_33C520;
typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 w28;
    s32 w2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 w48;
} CrateBreakCameraShake;
extern CrateBreakHero hero_us;
extern vu0_v4 D_L01_001E2A40_0033BE30;
extern CrateBreakCameraShake D_L01_001E2AC0_0033BE30;
extern Cam_33C520 player_bolts_us;
extern CrateBreakMoby *hero_moby[];
extern u16 inferno_crate_help_count_us[];
extern s32 D_L01_001DB02C_0033BE30;
extern s32 D_L01_001DFBC0_0033BE30;
extern s32 free_moby_count_us;
extern s32 crate_break_sound_frame_us;
extern s32 D_L01_001E1918;
extern s32 crate_debris_frame_us;
__asm__(".extern D_L01_001DCFEC, 4");
extern s32 crate_debris_count_us;
__asm__(".extern D_L01_001DCFF0, 4");
extern void crate_skill_point_12_count(void *);
extern void class_sound_play(s32, s32, CrateBreakMoby *, s32);
extern s32 func_0039FE80(s32, s32, CrateBreakMoby *);
extern s32 func_003BF5E0(void *);
extern u8 *particle_spawn_dust_us(void *, s32, s32, f32, f32, f32, f32, f32);
extern f32 int_approach(s32 *, s32, s32);
extern void moby_carry_delta(CrateBreakMoby *, void *, void *, void *);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_00388830(void *, void *, f32);
extern void *func_L01_0032FE90(void *pos, s32 notify, s32 w20, s32 w24, s32 w28, s32 w2C, s16 h32, s16 h30,
                        f32 scale, f32 last, f32 f6C, f32 f68,
                        s16 h18, s16 h1C, s16 h1A, s16 h1E, s16 h16, s16 h3C, s32 w64, s32 owner,
                        s32 u0, s32 u1, s32 u2, s32 u3, s32 u4, s32 u5,
                        s32 w58, s32 w5C, s32 w60, s16 h36);
extern u8 *big_blast_spawn(s32, void *, void *, f32, s32);
extern void hero_mesh_swap(s32);
extern void message_show(s32, s32, s32);
extern void help_show(s32, s32);

void func_L01_0033BE30(CrateBreakMoby *m, s32 a1, CrateBreakMoby *a2) {
    vu0_v4 pos;
    vu0_v4 dir;
    vu0_v4 spot;
    vu0_v4 aim;
    CrateBreakVars *p;
    CrateBreakMoby *q;
    vu0_v4 *pp;
    s32 d;
    s32 k;
    s32 n;
    s32 i;

    p = m->aux;
    crate_skill_point_12_count(m);
    if (abs_asm(D_L01_001DFBC0_0033BE30 - crate_break_sound_frame_us) >= 2) {
        switch (m->haa) {
        case 0x1FA:
            class_sound_play(0, 0, m, 0x1F4);
            break;
        case 0x1FF:
            class_sound_play(1, 0, m, 0x1FF);
            break;
        default:
            func_0039FE80(0, 0, m);
            break;
        }
        crate_break_sound_frame_us = D_L01_001DFBC0_0033BE30;
    }
    if (abs_asm(D_L01_001DFBC0_0033BE30 - D_L01_001E1918) >= 2) {
        D_L01_001E1918 = D_L01_001DFBC0_0033BE30;
    }
    if (p->wd0 != 0) {
        p->wd0->aux->wd4 = p->wd4;
        p->wd0->aux->wdc |= 0x24;
    }
    if (p->wd4 != 0) {
        func_003BF5E0(p->wd4->aux->wd0);
        p->wd4->aux->wd0 = p->wd0;
        p->wd4->aux->wdc |= 0x24;
    }
    q = m;
    pp = &pos;
    do {
        CrateBreakVars *v = q->aux;
        v->wdc |= 0x20;
        q = v->wd0;
    } while (q != 0);
    *(vu0_q *)&pos = *(vu0_q *)&m->pos;
    pos.z += 0.3f;
    particle_spawn_dust_us(pp, 1, 0x40808080, 0.3f, 1.01f, 1.075f, 0.05f, 50000.0f);
    for (i = 0; i < 5; i++) {
        particle_spawn_dust_us(&pos, 1, 0x40808080, 0.3f, 1.01f, 1.07f, 0.05f, 50000.0f);
    }
    if (a2 != 0) {
        *(vu0_q *)&dir = *(vu0_q *)&a2->pos;
    } else {
        vec_sub_ab(&dir, &m->pos, &hero_moby[0]->pos);
    }
    d = abs_asm(D_L01_001DFBC0_0033BE30 - crate_debris_frame_us);
    if (d >= 241) {
        crate_debris_frame_us = D_L01_001DFBC0_0033BE30;
        crate_debris_count_us = 0;
    } else if (D_L01_001DFBC0_0033BE30 != crate_debris_frame_us) {
        int_approach(&crate_debris_count_us, 0, d >> 2);
        crate_debris_frame_us = D_L01_001DFBC0_0033BE30;
    }
    if (free_moby_count_us >= 0xFB && crate_debris_count_us < 5) {
        k = 4;
    } else if (free_moby_count_us >= 0xC9 && crate_debris_count_us < 10) {
        k = 3;
    } else if (free_moby_count_us >= 0x97 && crate_debris_count_us < 15) {
        k = 2;
    } else {
        k = 0;
        if (free_moby_count_us >= 0x65) {
            k = crate_debris_count_us < 20;
        }
    }
    if (k != 0) {
        n = 0;
        crate_debris_count_us = crate_debris_count_us + k;
        switch (m->haa) {
        case 0x1F4:
        case 0x1FF:
            switch (k) {
            case 1:
                n = 1;
                break;
            case 2:
                n = 5;
                break;
            case 3:
            default:
                n = 0x25;
                break;
            }
            break;
        case 0x1F5:
        case 0x200:
            n = (1 << (k - 1)) - 1;
            if (n >= 0x10) {
                n = 15;
            }
            break;
        }
        if (n != 0) {
            qzero(&spot);
            if (p->w120 != 0 && D_L01_001DB02C_0033BE30 == 0) {
                moby_carry_delta(m, p->w120, &m->pos, &spot);
            }
            func_L01_0044ED60(m, n, &spot, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        }
    }
    m->b20 = 3;
    m->bbc = 15;
    m->h34 |= 1;
    m->w98 = 0;
    if (a1 != 0) {
        p->bfa = 1;
        func_00388830(&spot, &m->fwd, 0.5f);
        vec_add_ab(&spot, &spot, &m->pos);
        func_L01_0032FE90(&spot, 0, 10, 10, 10, 10, 15, 0, 1.0f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x1010000, 0,
                          0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    }
    if (m->haa != 0x1F8) {
        return;
    }
    vec_sub_ba(&aim, &D_L01_001E2A40_0033BE30, &spot);
    func_00388830(&aim, &aim, 1.0f);
    if (hero_us.w234 == 0) {
        player_bolts_us.w78 = player_bolts_us.h40;
        player_bolts_us.h40 = 4;
    }
    big_blast_spawn((s32)m, &m->pos, &aim, 5.0f, 1);
    D_L01_001E2AC0_0033BE30.f40 = 0.2f;
    D_L01_001E2AC0_0033BE30.w48 = 90;
    D_L01_001E2AC0_0033BE30.w28 = 60;
    hero_us.w234 = 1200;
    D_L01_001E2AC0_0033BE30.f20 = 0.3f;
    D_L01_001E2AC0_0033BE30.w2C = 0;
    hero_mesh_swap(1);
    message_show(0x121A, -1, 0);
    if (inferno_crate_help_count_us[0] == 0) {
        help_show(0x1405, 0x107);
    }
}
/* localdecomp:end func_L01_0033BE30 */
