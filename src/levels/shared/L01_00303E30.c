#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00303E30 */
typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x50 - 0x1C];
    u8 *anchor;
    u8 pad54[0x190 - 0x54];
    vu0_v4 position;
    u8 pad1A0[8];
    f32 f1A8;
    u8 pad1AC[0x240 - 0x1AC];
    u8 *frame;
    u8 pad244[0x260 - 0x244];
    f32 speed;
    u8 pad264[0x460 - 0x264];
} S_00303E30;
extern S_00303E30 D_L01_001E2A40[];
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038DBA0(f32, f32);

/* Places the moby at the anchor of entry +0xBC in D_L01_001E2A40 (probably a per-view camera
   record), then either parks it at (15, 15, 15) or shifts it along that record's axis to the
   record's position; without an anchor it sits at (5, 5, 5). */
void func_L01_00303E30(u8 *moby) {
    vu0_v4 offset, along_vector;
    S_00303E30 *record = &D_L01_001E2A40[moby[0xBC]];
    f32 along;
    if (record->anchor) {
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)(record->anchor + 0x30);
        vec_sub_ba(&offset, moby + 0x10, &record->position);
        along = func_0038CE68(&offset, record->frame + 0xE0);
        func_0038CE20(&along_vector, record->frame + 0xE0, along);
        vec_sub_ab(&offset, &offset, &along_vector);
        if (fabs_asm(along) < 2.5f) {
            if (func_0038CEA8(&offset) < 0.1f || func_0038DBA0(record->f1A8, record->f18) < 2.3561945f || record->speed < 0.0020000001f) {
                *(f32 *)(moby + 0x18) = 15.0f;
                *(f32 *)(moby + 0x14) = 15.0f;
                *(f32 *)(moby + 0x10) = 15.0f;
            } else {
                along = func_0038CE68(moby + 0x10, record->frame + 0xE0);
                func_0038CE20(&along_vector, record->frame + 0xE0, along);
                vec_sub_ba(&offset, moby + 0x10, &along_vector);
                along = func_0038CE68(&record->position, record->frame + 0xE0);
                func_0038CE20(&along_vector, record->frame + 0xE0, along);
                vec_add_ab(moby + 0x10, &offset, &along_vector);
            }
        }
    } else {
        *(f32 *)(moby + 0x18) = 5.0f;
        *(f32 *)(moby + 0x14) = 5.0f;
        *(f32 *)(moby + 0x10) = 5.0f;
    }
}
/* localdecomp:end func_L01_00303E30 */
