#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/enemies/mecha_tyhrranoid_init.h"

/* localdecomp:start func_L01_003A39A0 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct MechaTyhrranoidInitMoby MechaTyhrranoidInitMoby;
typedef struct MechaTyhrranoidInitVars MechaTyhrranoidInitVars;
typedef struct { u8 p[0x24]; f32 f24; } MechaTyhrranoidClass;

struct MechaTyhrranoidInitMoby {
    u8 pad0[0x10];
    union { u128_t q; struct { f32 x, y, z, w; } f; } v10;
    u8 pad20[0x4];
    MechaTyhrranoidClass *pTbl;
    u8 pad28[0x4];
    f32 f2C;
    u8 pad30[0x4];
    u16 h34;
    u8 pad36[0xD];
    u8 b43;
    u8 pad44[0x24];
    MechaTyhrranoidInitVars *pCtx;
    u8 pad6C[0x10];
    s16 h7C;
    u8 pad7E[0x1A];
    s32 w98;
    u8 pad9C[0xE];
    s16 hAA;
    u8 padAC[0x4];
    u8 bB0;
    u8 padB1[0x1];
    u16 hB2;
    u8 padB4[0x44];
    f32 fF8;
    u8 padFC[0x4];
};
struct MechaTyhrranoidInitVars {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x2];
    u8 b38;
    u8 b39;
    u8 pad3A[0x4];
    u8 b3E;
    u8 b3F;
    f32 f40;
    u8 b44;
    u8 pad45[0x13];
    u8 b58;
    u8 pad59[0x1];
    u8 b5A;
    u8 pad5B[0x3];
    u8 b5E;
    u8 b5F;
    u8 pad60[0x10];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    u8 pad84[0x18];
    f32 f9C;
    f32 fA0;
    u8 padA4[0x18];
    u8 *pBC;
    u8 padC0[0xB0];
    u8 b170;
    u8 b171;
    u8 b172;
    u8 pad173[0x3];
    u8 b176;
    u8 pad177[0x19];
    f32 f190;
    f32 f194;
    u8 pad198[0x4];
    f32 f19C;
    f32 f1A0;
    u8 pad1A4[0x4];
    u8 b1A8;
    u8 b1A9;
    s16 h1AA;
    u8 pad1AC[0x2B];
    u8 b1D7;
    u8 b1D8;
    u8 b1D9;
    u8 b1DA;
    u8 b1DB;
    s32 w1DC;
    u8 pad1E0[0x30];
    f32 f210;
    u8 pad214[0x2C];
    s32 w240;
    u8 pad244[0xA];
    u8 b24E;
    u8 b24F;
    u8 pad250[0x90];
    s32 w2E0;
    s16 h2E4;
    s16 h2E6;
    s32 w2E8;
    u8 pad2EC[0x4];
    s32 w2F0;
    s32 w2F4;
    s32 w2F8;
    u8 pad2FC[0x4];
    u8 b300[0x80];
    u128_t q380;
    u8 pad390[0x14];
    s32 w3A4;
    u8 pad3A8[0x4];
    s32 w3AC;
    u8 pad3B0[0x4];
    s32 w3B4;
    u8 pad3B8[0x8];
    s32 w3C0;
    u8 pad3C4[0x14];
    s32 w3D8;
    s32 w3DC;
    u8 pad3E0[0x10];
    MechaTyhrranoidInitMoby *a3F0[8];
    u8 pad410[0x8];
    s32 w418;
    s32 w41C;
    f32 f420;
    u8 pad424[0xC];
};

extern s32 level_current;
extern s32 skill_point_kill_count;
extern u8 progress_flags[];
extern MechaTyhrranoidInitMoby *moby_array;
extern MechaTyhrranoidInitMoby *moby_array_end;
extern MechaTyhrranoidInitMoby *moby_array_end_3A39A0;
__asm__(".extern D_L01_001E0020_3A39A0, 4");
extern s32 rand_below(s32);
extern void moby_remove(MechaTyhrranoidInitMoby *);
extern void moby_sounds_stop(MechaTyhrranoidInitMoby *, s32);
extern void walker_set_params(MechaTyhrranoidInitMoby *, f32, f32, f32, f32);
extern void *class_vtable_get_kind0(s32, s32);
extern void moby_set_state(MechaTyhrranoidInitMoby *, s32, s32);
extern void moby_anim_blend(MechaTyhrranoidInitMoby *, s32, s32, s32);
extern void mecha_tyhrranoid_hide(MechaTyhrranoidInitMoby *);

/* Moby init: resets the state block, picks up to 8 nearby objects and chooses the first animation. */
/* Float literals carry 9 significant digits: this gcc rounds shorter decimals one ulp off. */
s32 mecha_tyhrranoid_init(MechaTyhrranoidInitMoby *moby) {
    MechaTyhrranoidInitVars *pvars;
    MechaTyhrranoidInitMoby *other;
    s32 count;
    s32 i;

    pvars = moby->pCtx;
    if (level_current == 1 && moby->bB0 != 0xFF && (u16)(moby->hB2 - 0x5E) < 2 &&
        (progress_flags[moby->bB0 + (level_current << 4)] & 0x80)) {
        moby_remove(moby);
        return 1;
    }
    skill_point_kill_count = 0;
    if (rand_below(2) != 0) {
        moby->h34 |= 0x8000;
    }
    moby->f2C = moby->pTbl->f24;
    pvars->b3F = 0;
    if (pvars->w3C0 == 0) {
        moby->h7C = 0x7FF;
    } else {
        moby->h7C = 0;
    }
    pvars->w418 = 0;
    pvars->w2F0 = 0;
    pvars->w2F4 = 0;
    pvars->w3DC = 0;
    for (i = 0; i < 8; i++) {
        pvars->a3F0[i] = 0;
    }
    count = 0;
    other = moby_array;
    if (other < moby_array_end) {
        do {
            if (other->hAA == 0x1BAF || other->hAA == 0x1E8D) {
                pvars->a3F0[count] = other;
                other->w98 = 0;
                other->h34 = (other->h34 | 0x41) & 0xEFFF;
                moby_sounds_stop(other, 1);
                count++;
                if (count >= 8) {
                    break;
                }
            }
            other++;
        } while (other < moby_array_end_3A39A0);
    }
    pvars->q380 = moby->v10.q;
    pvars->f420 = moby->fF8;
    pvars->f190 = 0.5f;
    pvars->f194 = 0.5f;
    pvars->b1D7 = 1;
    pvars->b170 = 0xF;
    pvars->b1A8 = 4;
    pvars->f19C = 0.150000006f;
    pvars->b171 = 5;
    pvars->b172 = 5;
    if (rand_below(2) != 0) {
        pvars->b176 = 9;
    }
    pvars->b1A9 = 1;
    pvars->b1DB = 0xFF;
    pvars->b1D8 = 1;
    pvars->b1D9 = 1;
    pvars->b1DA = 0;
    pvars->f1A0 = moby->v10.f.z - 10.0f;
    pvars->w1DC = pvars->w3D8;
    if (level_current == 0xC) {
        pvars->h1AA = 0x280B;
    }
    pvars->f210 = 1.0f;
    pvars->f74 = 0.5f;
    pvars->pBC = pvars->b300;
    pvars->f70 = 0.699999988f;
    pvars->f78 = 0.649999976f;
    pvars->f7C = 1.0f;
    pvars->f80 = 1.48352981f;
    pvars->fA0 = 0.34906584f;
    pvars->f9C = 0.00392000005f;
    walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.502654850f);
    pvars->b58 = 0x14;
    pvars->b5A = 0xE;
    if (pvars->h34 == 0) {
        pvars->h34 = 5;
        pvars->f30 = 5.0f;
    }
    pvars->f40 = 2.0f;
    pvars->b38 = 1;
    pvars->b39 = 1;
    pvars->b3E = 1;
    pvars->b5E = 0;
    pvars->b5F = 0;
    pvars->w2E0 = 0;
    pvars->h2E4 = 0;
    pvars->h2E6 = 0;
    pvars->w2E8 = 0;
    pvars->w3A4 = 0;
    if (pvars->w240 > 0) {
        void **vtable = (void **)class_vtable_get_kind0(0x19E1, 0x6C);

        pvars->w240 = -1;
        if (moby->b43 != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        pvars->b24E = 0x12;
        pvars->b24F = 8;
        ((void (*)(MechaTyhrranoidInitMoby *))*vtable)(moby);
    } else if (pvars->w3B4 != 0) {
        moby_set_state(moby, 0x10, 6);
        moby->w98 = 0;
        moby->h34 = (moby->h34 | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    } else if (pvars->w41C != 0) {
        mecha_tyhrranoid_hide(moby);
    } else if (pvars->w3AC != -1 && pvars->w2F8 == 0) {
        moby_set_state(moby, 1, 5);
        if (moby->b43 != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
    } else {
        moby_set_state(moby, 2, 0);
        if (moby->b43 != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        if (pvars->w2F8 != -1) {
            moby_set_state(moby, 4, -1);
            if (moby->b43 != 8) {
                moby_anim_blend(moby, 8, 0, 0);
            }
        }
    }
    if (pvars->w3C0 != 0) {
        return 0;
    }
    if (pvars->b44 < 5) {
        pvars->b44 = 5;
    }
    return 0;
}
/* localdecomp:end func_L01_003A39A0 */
