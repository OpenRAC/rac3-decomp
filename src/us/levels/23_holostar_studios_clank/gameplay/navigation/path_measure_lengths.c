#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ u8 unk_30[0x3C];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 pad7C[4];
    /* 0x80 */ PathMeasureLengthsView pos80;
} BobbingPlatformVars;
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ PathMeasureLengthsView pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 pad21[3];
    /* 0x24 */ BobbingPlatformClass *pclass;
    /* 0x28 */ u8 pad28[0xC];
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 pad36[0x68 - 0x36];
    /* 0x68 */ BobbingPlatformVars *vars;
    /* 0x6C */ u8 pad6C[0x98 - 0x6C];
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 pad9C[0xF0 - 0x9C];
    /* 0xF0 */ u8 rotation[0x10];
} BobbingPlatformMoby;

/* localdecomp:start func_L23_003B5BB8 */
#include "vu0.h"
extern s32 D_L23_001D6694_003B5BB8;
__asm__(".extern D_L23_001D6694_003B5BB8, 16");
extern s32 frame_counter_holostar;
extern void moby_sounds_stop(void *, s32);
extern f32 angle_wrap_us(f32);
extern f32 fast_sin_us(f32);
extern void moby_record_motion_us(void *, void *, void *, void *);

/* Updates a bobbing moby: syncs its flags with its parent, on first call stores its base position,
 * then moves it up and down along a sine with its stored period and amplitude and applies the delta
 * to its attached list. */
void bobbing_platform_update_holostar_us(BobbingPlatformMoby *m)
{
    BobbingPlatformVars *v = m->vars;
    PathMeasureLengthsView a;
    PathMeasureLengthsView b;
    PathMeasureLengthsView c;

    if (D_L23_001D6694_003B5BB8 == 2) {
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop(m, 1);
    } else {
        m->mode_flags &= ~0x41;
        m->mode_flags |= m->pclass->unk_44 & 0x1000;
        m->collision = m->pclass->collision;
    }
    if (m->state == 0) {
        if (v->unk_74 < 10) {
            v->unk_74 = v->unk_74 * 60.0f;
        }
        if (v->unk_78 < 10) {
            v->unk_78 = v->unk_78 * 60.0f;
        }
        v->pos80 = m->pos;
        v->unk_6C |= 1;
        m->state = 1;
    }
    a = m->pos;
    b = v->pos80;
    b.z += fast_sin_us(angle_wrap_us((f32)((frame_counter_holostar + v->unk_78) % v->unk_74) / (f32)v->unk_74 * DEG_TO_RAD(360.0f))) * v->unk_70;
    m->pos = b;
    vec_sub_ab(&c, &b, &a);
    moby_record_motion_us(v->unk_30, &c, m->rotation, m->rotation);
}
/* localdecomp:end func_L23_003B5BB8 */
