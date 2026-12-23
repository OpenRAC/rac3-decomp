#include "common.h"

/* declared by functions of L21_00336EF0.c, which this file was cut from */
extern s32 func_L01_0043B568(s32, s32, s32);
extern s32 func_00382468(s32);

/* localdecomp:start func_L21_003383A8 */
#include "vu0.h"
extern s32 func_L01_0043B568(s32, s32, s32);
extern s32 func_00382468(s32);
extern f32 func_0038D160(f32, f32);
extern void func_L21_00337BF0(void *arg0);
extern u8 *D_L21_001DED9C_003383A8;
extern u16 *D_L21_0021B860[];
extern s32 D_L21_001DEDD8;
extern vu0_v4 D_L21_001D66B0 __attribute__((section(".sdata")));
extern f32 D_L21_001DCF40;
__asm__(".extern D_L21_001DCF40, 4");
extern f32 D_L21_001DCF44;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 idx;
    u8 pad2C[4];
    s32 list;
    u8 pad34[0x60 - 0x34];
    u8 *slots[6];
    u8 pad78[5];
    u8 n7D;
} V_003383A8;

typedef s32 (*Fn1_003383A8)(u8 *);

/* Places inactive helpers, one at a time, into random free fight positions until count of them
   have been placed or no helper or position is left. */
void func_L21_003383A8(void *moby, s32 wanted) {
    V_003383A8 *pvars;
    u8 *helper_funcs;
    u8 *helper;
    u8 *spot;
    u16 *member_ref;
    u16 *spot_ref;
    s32 free_count;
    s32 i;
    s32 slot;
    s32 free_slots[6];
    vu0_v4 facing;

    pvars = *(V_003383A8 **)((u8 *)moby + 0x68);
    helper_funcs = (u8 *)func_L01_0043B568(0x1C18, 0, 0x44);
    if (helper_funcs == 0) {
        return;
    }
    for (;;) {
        if (wanted - pvars->n7D <= 0) {
            return;
        }
        free_count = 0;
        for (i = 0; i < 6; i++) {
            if (pvars->slots[i] == 0) {
                free_slots[free_count++] = i;
            }
        }
        if (free_count <= 0) {
            return;
        }
        slot = free_slots[func_00382468(free_count)];
        for (member_ref = D_L21_0021B860[pvars->idx];
             (pvars->idx & 0xFF) != 0xFF && pvars->idx <= D_L21_001DEDD8 && member_ref != 0 &&
             ((s16)member_ref[-1] >= 0 || member_ref == D_L21_0021B860[pvars->idx]);
             member_ref++) {
            helper = D_L21_001DED9C_003383A8 + ((*member_ref & 0x7FFF) << 8);
            if (helper == 0) {
                break;
            }
            if (((Fn1_003383A8)(*(void **)(helper_funcs + 0x1C)))(helper) == 0) {
                do {
                    pvars->slots[slot] = helper;
                    spot_ref = D_L21_0021B860[pvars->list] + slot;
                    spot = D_L21_001DED9C_003383A8 + ((*spot_ref & 0x7FFF) << 8);
                    facing = D_L21_001D66B0;
                    facing.z = func_0038D160(D_L21_001DCF40 - *(f32 *)(spot + 0x10), D_L21_001DCF44 - *(f32 *)(spot + 0x14));
                    ((void (*)(u8 *, s32, void *, void *))(*(void **)(helper_funcs + 0xC)))(helper, 2, spot + 0x10, &facing);
                    ((void (*)(u8 *, s32))(*(void **)(helper_funcs + 0x18)))(helper, 2);
                    ((void (*)(u8 *, s32))(*(void **)(helper_funcs + 0x28)))(helper, slot);
                    ((void (*)(u8 *, s32))(*(void **)(helper_funcs + 0x10)))(helper, 0);
                    pvars->n7D++;
                    func_L21_00337BF0(moby);
                } while (0);
                break;
            }
        }
    }
}
/* localdecomp:end func_L21_003383A8 */
