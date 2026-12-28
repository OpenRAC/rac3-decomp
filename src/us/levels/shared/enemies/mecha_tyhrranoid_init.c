#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/enemies_types.h"

/*
 * NTSC-U version of `mecha_tyhrranoid_init`. Constants changed from PAL to NTSC-U: 0.00392 ->
 * 0.00272222; 0.0112 -> 0.00777778; 0.12 -> 0.1; 0.0201062 -> 0.0139626; 0.502655 -> 0.418879.
 */
/* localdecomp:start func_L01_003A2258 */

typedef struct MechaTyhrranoidInitMoby MechaTyhrranoidInitMoby;
typedef struct MechaTyhrranoidInitVars MechaTyhrranoidInitVars;


extern s32 level_current_us;
extern s32 D_L01_001D67AC_003A2258;
extern u8 progress_flags_us[];
extern MechaTyhrranoidInitMoby *moby_array_base_veldin_us;
extern MechaTyhrranoidInitMoby *moby_array_end_veldin_us;
extern MechaTyhrranoidInitMoby *D_L01_001E00A0_3A39A0;
__asm__(".extern D_L01_001E00A0_3A39A0, 4");
extern s32 rand_below_us(s32);
extern void moby_remove_us(MechaTyhrranoidInitMoby *);
extern void moby_sounds_stop(MechaTyhrranoidInitMoby *, s32);
extern void walker_set_params(MechaTyhrranoidInitMoby *, f32, f32, f32, f32);
extern void *class_vtable_get_kind0(s32, s32);
extern void moby_set_state(MechaTyhrranoidInitMoby *, s32, s32);
extern void moby_anim_blend_us(MechaTyhrranoidInitMoby *, s32, s32, s32);
extern void mecha_tyhrranoid_hide(MechaTyhrranoidInitMoby *);

/* Moby init: resets the state block, picks up to 8 nearby objects and chooses the first animation. */
/* Float literals carry 9 significant digits: this gcc rounds shorter decimals one ulp off. */
s32 mecha_tyhrranoid_init_us(MechaTyhrranoidInitMoby *self) {
    MechaTyhrranoidInitVars *s;
    MechaTyhrranoidInitMoby *o;
    s32 n;
    s32 i;

    s = self->pCtx;
    if (level_current_us == 1 && self->mission != 0xFF && (u16)(self->uid - 0x5E) < 2 &&
        (progress_flags_us[self->mission + (level_current_us << 4)] & 0x80)) {
        moby_remove_us(self);
        return 1;
    }
    D_L01_001D67AC_003A2258 = 0;
    if (rand_below_us(2) != 0) {
        self->mode_flags |= 0x8000;
    }
    self->scale = self->pTbl->scale;
    s->unk_3F = 0;
    if (s->unk_3C0 == 0) {
        self->bangles = 0x7FF;
    } else {
        self->bangles = 0;
    }
    s->unk_418 = 0;
    s->unk_2F0 = 0;
    s->unk_2F4 = 0;
    s->unk_3DC = 0;
    for (i = 0; i < 8; i++) {
        s->unk_3F0[i] = 0;
    }
    n = 0;
    o = moby_array_base_veldin_us;
    if (o < moby_array_end_veldin_us) {
        do {
            if (o->oclass == 0x1BAF || o->oclass == 0x1E8D) {
                s->unk_3F0[n] = o;
                o->collision = 0;
                o->mode_flags = (o->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(o, 1);
                n++;
                if (n >= 8) {
                    break;
                }
            }
            o++;
        } while (o < D_L01_001E00A0_3A39A0);
    }
    s->unk_380 = self->position.q;
    s->unk_420 = self->unk_F8;
    s->unk_190 = 0.5f;
    s->unk_194 = 0.5f;
    s->unk_1D7 = 1;
    s->unk_170 = 0xF;
    s->unk_1A8 = 4;
    s->unk_19C = 0.150000006f;
    s->unk_171 = 5;
    s->unk_172 = 5;
    if (rand_below_us(2) != 0) {
        s->unk_176 = 9;
    }
    s->unk_1A9 = 1;
    s->unk_1DB = 0xFF;
    s->unk_1D8 = 1;
    s->unk_1D9 = 1;
    s->unk_1DA = 0;
    s->unk_1A0 = self->position.f.z - 10.0f;
    s->unk_1DC = s->unk_3D8;
    if (level_current_us == 0xC) {
        s->unk_1AA = 0x280B;
    }
    s->unk_210 = 1.0f;
    s->unk_74 = 0.5f;
    s->unk_BC = s->unk_300;
    s->unk_70 = 0.699999988f;
    s->unk_78 = 0.649999976f;
    s->unk_7C = 1.0f;
    s->unk_80 = DEG_TO_RAD(85.0f);
    s->unk_A0 = DEG_TO_RAD(20.0f);
    s->unk_9C = 0.00272222236f;
    walker_set_params(self, 0.00777777797f, 0.100000009f, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
    s->unk_58 = 0x14;
    s->unk_5A = 0xE;
    if (s->unk_34 == 0) {
        s->unk_34 = 5;
        s->unk_30 = 5.0f;
    }
    s->unk_40 = 2.0f;
    s->unk_38 = 1;
    s->unk_39 = 1;
    s->unk_3E = 1;
    s->unk_5E = 0;
    s->unk_5F = 0;
    s->unk_2E0 = 0;
    s->unk_2E4 = 0;
    s->unk_2E6 = 0;
    s->unk_2E8 = 0;
    s->unk_3A4 = 0;
    if (s->unk_240 > 0) {
        void **p = class_vtable_get_kind0(0x19E1, 0x6C);

        s->unk_240 = -1;
        if (self->cur_seq != 0) {
            moby_anim_blend_us(self, 0, 0, 0);
        }
        s->unk_24E = 0x12;
        s->unk_24F = 8;
        ((void (*)(MechaTyhrranoidInitMoby *))*p)(self);
    } else if (s->unk_3B4 != 0) {
        moby_set_state(self, 0x10, 6);
        self->collision = 0;
        self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(self, 1);
    } else if (s->unk_41C != 0) {
        mecha_tyhrranoid_hide(self);
    } else if (s->unk_3AC != -1 && s->unk_2F8 == 0) {
        moby_set_state(self, 1, 5);
        if (self->cur_seq != 0) {
            moby_anim_blend_us(self, 0, 0, 0);
        }
    } else {
        moby_set_state(self, 2, 0);
        if (self->cur_seq != 0) {
            moby_anim_blend_us(self, 0, 0, 0);
        }
        if (s->unk_2F8 != -1) {
            moby_set_state(self, 4, -1);
            if (self->cur_seq != 8) {
                moby_anim_blend_us(self, 8, 0, 0);
            }
        }
    }
    if (s->unk_3C0 != 0) {
        return 0;
    }
    if (s->unk_44 < 5) {
        s->unk_44 = 5;
    }
    return 0;
}
/* localdecomp:end func_L01_003A2258 */
