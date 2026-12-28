#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "vu0.h"

/* localdecomp:start func_L39_006355C8 */
extern void hero_turn_towards_mp_us(void *, s32, f32, f32, f32);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x50];
    /* 0x0050 */ u8 *unk_50;
    /* 0x0054 */ u8 pad_54[0x32];
    /* 0x0086 */ s16 unk_86;
    /* 0x0088 */ u8 pad_88[0x24A8];
    /* 0x2530 */ u8 *own_camera;
} HeroFaceCameraMpData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u8 *unk_50;
} HeroFaceCameraMpDataUnk2530;

typedef struct {
    /* 0x00 */ u8 pad_00[0x86];
    /* 0x86 */ s16 unk_86;
} HeroFaceCameraMpDataUnk2530Unk50;




/* Runs camera angle smoothing for a view: copies the current angle and a vector into its work
 * fields, calls `hero_turn_towards_mp_us` with 0.09, 0.25 and 0.378, stores the result back and counts
 * frames while it is zero. */
void hero_face_camera_mp_us(struct HeroFaceCameraHeroPtr *a) {
    f32 f1;
    f32 f0;
    f32 f2;
    f32 g1;
    vu0_q q;

    if (a->is_local != 0) {
        if (((HeroFaceCameraMpDataUnk2530Unk50 *)((HeroFaceCameraMpDataUnk2530 *)((HeroFaceCameraMpData *)a)->own_camera)->unk_50)->unk_86 == 0x21) {
            return;
        }
    }
    f1 = a->unk_23B8;
    f0 = a->lockon_strafe_turn_rate;
    q = *(vu0_q *)&a->forward;
    a->move_yaw = f1;
    a->yaw_rate = f0;
    *(vu0_q *)&a->move_dir = q;
    hero_turn_towards_mp_us(a, 0, 0.09f, 0.25f, DEG_TO_RAD(1300.0f) * NTSC_FRAME_TIME);
    g1 = a->yaw_error;
    f2 = a->yaw_rate;
    a->turn_error = g1;
    a->lockon_strafe_turn_rate = f2;
    if (g1 == 0.0f) {
        a->unk_3FC = a->unk_3FC + 1;
    } else {
        a->unk_3FC = 0;
    }
}
/* localdecomp:end func_L39_006355C8 */
