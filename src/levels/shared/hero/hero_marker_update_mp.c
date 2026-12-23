#include "common.h"

/* localdecomp:start func_L39_0055D6B0 */
#include "vu0.h"
typedef struct S_0055D6B0Inner { u8 pad0[0x40]; u8 b40[0x10]; u8 pad50[0x50]; vu0_q vA0; u8 pad_b0[0x24A8]; s32 f2558; } S_0055D6B0Inner;
typedef struct S_0055D6B0Self { u8 pad0[0x10]; vu0_q v10; u8 pad20[0x48]; S_0055D6B0Inner **f68; } S_0055D6B0Self;
extern void func_003C2880(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00404AD8(void *, void *);
extern void func_L01_004048D0(void *, void *);
extern void func_L39_0055D790(u8 *);
extern void func_L01_0034C4E0_0055D6B0(void *);

/* Update of the hero marker: removes it when its hero's +0x2558 is 0, otherwise keeps it 2 units
   above him, registers its draw callbacks and runs the per-frame one. */
void func_L39_0055D6B0(u8 *marker_bytes) {
    S_0055D6B0Self *marker = (S_0055D6B0Self *)marker_bytes;
    S_0055D6B0Inner **owner_slot = marker->f68;
    vu0_v4 v[2];
    if (*owner_slot != 0 && (*owner_slot)->f2558 == 0) {
        func_003C2880(marker_bytes);
        return;
    }
    *(vu0_q *)&v[0] = (*owner_slot)->vA0;
    func_0038CE20(&v[1], (*owner_slot)->b40, 0.8f);
    vec_add_ab(&v[0], &v[0], &v[1]);
    if (marker_bytes[0x20] == 0) {
        func_L01_00404AD8(func_L39_0055D790, marker);
        marker_bytes[0x20] = 1;
    }
    marker->v10 = (*owner_slot)->vA0;
    *(f32 *)(marker_bytes + 0x18) += 2.0f;
    func_L01_004048D0(func_L01_0034C4E0_0055D6B0, marker);
}
/* localdecomp:end func_L39_0055D6B0 */
