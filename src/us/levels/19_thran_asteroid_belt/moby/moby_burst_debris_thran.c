#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/moby_types.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x7C];
    /* 0x7C */ s16 unk_7C;
    /* 0x7E */ u8 unk_7E[0x1A];
    /* 0x98 */ s32 unk_98;
} S_44BFC8_O;
extern void bolts_drop_level(void *, s32, f32);
extern void moby_class_bangles(void *, u16 *, s32 *);
extern void moby_play_sound_us(s32, s32, void *);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern void vec_rotate_by_matrix_us(float *, float *, void *);
extern MobyBurstDebrisThranView *debris_moby_spawn_us(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);

/* localdecomp:start func_L19_004485D0 */
extern s32 D_001D7BF4_sda_004485D0;
__asm__(".extern D_001D7BF4_sda_004485D0, 4");
extern s32 D_001DF918_sda_004485D0;
__asm__(".extern D_001DF918_sda_004485D0, 4");
extern s32 D_L19_001DF240_004485D0;
__asm__(".extern D_L19_001DF240_004485D0, 16");
extern s32 D_L19_001DF918_004485D0;

typedef struct {
    /* 0x00 */ u8 pad_00[0xAA];
    /* 0xAA */ s16 unk_AA;
} MobyBurstDebrisThranObj;

__asm__(".extern D_L19_001DF918_004485D0, 16");

/* Throws the pieces (bangles) of a moby apart: clears its bangle mask and spawns a debris drop
   for each piece set in piece_mask except skip_piece, with a random velocity, spin and gravity
   taken from the given ranges. It first drops the level's bolts unless flags bit 0 is set (more
   of them with 0x10 or 0x20), plays sound_id unless it is -1, and counts its calls in the current
   frame. */
void moby_burst_debris_thran_us(S_44BFC8_O *obj, struct MobyBurstDebrisVelocityRange *a1, f32 *a2, f32 *a3, s32 mask1, s32 t1, s32 skip, s32 flags, s32 mask2, u8 b, s32 extra) {
    f32 vec[4];
    u16 n0;
    s32 count;
    s32 i;
    f32 sa;
    f32 sb;
    MobyBurstDebrisThranView *r;

    if (D_001D7BF4_sda_004485D0 != D_L19_001DF240_004485D0) {
        D_001D7BF4_sda_004485D0 = D_L19_001DF240_004485D0;
        D_L19_001DF918_004485D0 = 0;
    }
    D_001DF918_sda_004485D0 = D_L19_001DF918_004485D0 + 1;
    if (obj == 0) {
        return;
    }
    obj->unk_7C = 0;
    obj->unk_98 = 0;
    if ((flags ^ 1) & 1) {
        bolts_drop_level(obj, 1, 0.0f);
    }
    if (flags & 0x10) {
        bolts_drop_level(obj, 9, 0.0f);
    } else if (flags & 0x20) {
        bolts_drop_level(obj, 2, 0.0f);
    }
    moby_class_bangles(obj, &n0, &count);
    if (t1 != -1) {
        moby_play_sound_us(t1, 0, obj);
    }
    for (i = 0; i < count; i++) {
        if (skip == i) {
            continue;
        }
        if (((mask2 >> i) ^ 1) & 1) {
            continue;
        }
        sa = rand_range_us(a3[0], a3[1]);
        sb = rand_range_us(a2[0], a2[1]);
        if (flags & 2) {
            vec[0] = rand_range_signed_us(a1->unk_00, a1->unk_10) * 0.0166666675f;
        } else {
            vec[0] = rand_range_us(a1->unk_00, a1->unk_10) * 0.0166666675f;
        }
        if (flags & 4) {
            vec[1] = rand_range_signed_us(a1->unk_04, a1->unk_14) * 0.0166666675f;
        } else {
            vec[1] = rand_range_us(a1->unk_04, a1->unk_14) * 0.0166666675f;
        }
        vec[2] = rand_range_us(a1->unk_08, a1->unk_18) * 0.0166666675f;
        if (!(flags & 8)) {
            vec_rotate_by_matrix_us(vec, vec, (u8 *)obj + 0xC0);
        }
        if ((mask1 >> i) & 1) {
            r = debris_moby_spawn_us(obj, 2, ((MobyBurstDebrisThranObj *)obj)->unk_AA, i, (u8 *)obj + 0x10, (u8 *)obj + 0xF0, vec, b, sb, sa, 0xB4, 0, 0x80);
        } else {
            r = debris_moby_spawn_us(obj, 1, ((MobyBurstDebrisThranObj *)obj)->unk_AA, i, (u8 *)obj + 0x10, (u8 *)obj + 0xF0, vec, b, sb, sa, 0xB4, 0, 0x80);
        }
        if (r != 0) {
            if (extra != 0) {
                r->unk_64 = extra;
            }
        }
    }
}
/* localdecomp:end func_L19_004485D0 */
