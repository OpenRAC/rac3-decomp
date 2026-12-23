#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L13_003C5838 */
typedef struct {
    u8 pad0[0x240];
    s32 prize;
    u8 pad244[0xC];
    s32 explode;
    u8 pad254[0xC];
    s32 jackpot_flash;
} S_003C5838;
extern void func_L01_00443B18(void *, f32);
extern void func_L01_00450DE8(void *, void *, f32, f32, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00443FB0(void *, void *);
extern u8 *func_L01_0030F288(void *, s32, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00459C50(s32);
extern void func_L01_0044D360(void *, s32, s32, s32, s32, s32, f32);
extern u8 D_001D54C0;
extern s32 D_L13_001E1B18;

/* Pays out the slot machine's prize: 0 gives nothing, 1 a small shower of bolts, 2 the jackpot
   (25000 bolts and a skill point the first time, 1500 afterwards), 3 marks the machine to blow
   up and 4 drops ammo. */
void func_L13_003C5838(u8 *moby) {
    S_003C5838 *pvars = *(S_003C5838 **)(moby + 0x68);
    vu0_v4 drop_pos;
    vu0_v4 up_offset;
    s32 ammo_class;
    u8 *pickup;

    func_L01_00443B18(&up_offset, 0.5f);
    func_L01_00450DE8(moby, &drop_pos, 0.0f, -1.5f, 1.0f);
    vec_add_ab(&drop_pos, &up_offset, &drop_pos);
    switch (pvars->prize) {
    case 0:
        func_003A52A0(3, 0, moby);
        break;
    case 1:
        func_003A52A0(2, 0, moby);
        func_L01_0044D360(moby, 0x32, 0xFA, 3, -1, 0, 0.0f);
        break;
    case 4:
        func_003A52A0(2, 0, moby);
        func_L01_00443FB0(moby, &ammo_class);
        pickup = func_L01_0030F288(&drop_pos, ammo_class, -1, 0);
        func_0038CE20(*(void **)(pickup + 0x68), *(void **)(pickup + 0x68), 0.35f);
        break;
    case 3:
        pvars->explode = 1;
        break;
    case 2:
        func_003A52A0(2, 0, moby);
        if (D_001D54C0 == 0) {
            func_L01_00459C50(0x10);
            func_L01_0044D360(moby, 0x61A8, 0x61A8, 3, -1, 0, 0.0f);
        } else {
            func_L01_0044D360(moby, 0x5DC, 0x5DC, 3, -1, 0, 0.0f);
        }
        break;
    }
    pvars->jackpot_flash = pvars->prize == 2;
    D_L13_001E1B18 = 0;
}
/* localdecomp:end func_L13_003C5838 */
