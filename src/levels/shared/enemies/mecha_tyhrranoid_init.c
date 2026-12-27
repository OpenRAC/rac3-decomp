#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/enemies/mecha_tyhrranoid_init.h"
#include "vu0.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L01_003A39A0 */

typedef struct MechaTyhrranoidInitMoby MechaTyhrranoidInitMoby;
typedef struct MechaTyhrranoidInitVars MechaTyhrranoidInitVars;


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
    if (level_current == 1 && moby->mission != 0xFF && (u16)(moby->uid - 0x5E) < 2 &&
        (progress_flags[moby->mission + (level_current << 4)] & 0x80)) {
        moby_remove(moby);
        return 1;
    }
    skill_point_kill_count = 0;
    if (rand_below(2) != 0) {
        moby->mode_flags |= 0x8000;
    }
    moby->scale = moby->pTbl->scale;
    pvars->unk_3F = 0;
    if (pvars->unk_3C0 == 0) {
        moby->bangles = 0x7FF;
    } else {
        moby->bangles = 0;
    }
    pvars->unk_418 = 0;
    pvars->unk_2F0 = 0;
    pvars->unk_2F4 = 0;
    pvars->unk_3DC = 0;
    for (i = 0; i < 8; i++) {
        pvars->unk_3F0[i] = 0;
    }
    count = 0;
    other = moby_array;
    if (other < moby_array_end) {
        do {
            if (other->oclass == 0x1BAF || other->oclass == 0x1E8D) {
                pvars->unk_3F0[count] = other;
                other->collision = 0;
                other->mode_flags = (other->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(other, 1);
                count++;
                if (count >= 8) {
                    break;
                }
            }
            other++;
        } while (other < moby_array_end_3A39A0);
    }
    pvars->unk_380 = moby->position.q;
    pvars->unk_420 = moby->unk_F8;
    pvars->unk_190 = 0.5f;
    pvars->unk_194 = 0.5f;
    pvars->unk_1D7 = 1;
    pvars->unk_170 = 0xF;
    pvars->unk_1A8 = 4;
    pvars->unk_19C = 0.150000006f;
    pvars->unk_171 = 5;
    pvars->unk_172 = 5;
    if (rand_below(2) != 0) {
        pvars->unk_176 = 9;
    }
    pvars->unk_1A9 = 1;
    pvars->unk_1DB = 0xFF;
    pvars->unk_1D8 = 1;
    pvars->unk_1D9 = 1;
    pvars->unk_1DA = 0;
    pvars->unk_1A0 = moby->position.f.z - 10.0f;
    pvars->unk_1DC = pvars->unk_3D8;
    if (level_current == 0xC) {
        pvars->unk_1AA = 0x280B;
    }
    pvars->unk_210 = 1.0f;
    pvars->unk_74 = 0.5f;
    pvars->unk_BC = pvars->unk_300;
    pvars->unk_70 = 0.699999988f;
    pvars->unk_78 = 0.649999976f;
    pvars->unk_7C = 1.0f;
    pvars->unk_80 = 1.48352981f;
    pvars->unk_A0 = 0.34906584f;
    pvars->unk_9C = 0.00392000005f;
    walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.502654850f);
    pvars->unk_58 = 0x14;
    pvars->unk_5A = 0xE;
    if (pvars->unk_34 == 0) {
        pvars->unk_34 = 5;
        pvars->unk_30 = 5.0f;
    }
    pvars->unk_40 = 2.0f;
    pvars->unk_38 = 1;
    pvars->unk_39 = 1;
    pvars->unk_3E = 1;
    pvars->unk_5E = 0;
    pvars->unk_5F = 0;
    pvars->unk_2E0 = 0;
    pvars->unk_2E4 = 0;
    pvars->unk_2E6 = 0;
    pvars->unk_2E8 = 0;
    pvars->unk_3A4 = 0;
    if (pvars->unk_240 > 0) {
        void **vtable = class_vtable_get_kind0(0x19E1, 0x6C);

        pvars->unk_240 = -1;
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        pvars->unk_24E = 0x12;
        pvars->unk_24F = 8;
        ((void (*)(MechaTyhrranoidInitMoby *))*vtable)(moby);
    } else if (pvars->unk_3B4 != 0) {
        moby_set_state(moby, 0x10, 6);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    } else if (pvars->unk_41C != 0) {
        mecha_tyhrranoid_hide(moby);
    } else if (pvars->unk_3AC != -1 && pvars->unk_2F8 == 0) {
        moby_set_state(moby, 1, 5);
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
    } else {
        moby_set_state(moby, 2, 0);
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        if (pvars->unk_2F8 != -1) {
            moby_set_state(moby, 4, -1);
            if (moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, 0);
            }
        }
    }
    if (pvars->unk_3C0 != 0) {
        return 0;
    }
    if (pvars->unk_44 < 5) {
        pvars->unk_44 = 5;
    }
    return 0;
}
/* localdecomp:end func_L01_003A39A0 */
