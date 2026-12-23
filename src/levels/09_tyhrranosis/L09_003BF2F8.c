#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L09_003BF2F8 */
extern u8 *D_L09_001E009C;
__asm__(".extern D_L09_001E009C, 16");
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C6FE0(void *);
extern void func_003C7C38(void *);
extern void func_0038D590(void *, void *);
extern void func_L01_00448E10(void *);
extern void func_003C7DD8(void *);

/* Places the weapon moby on the boss's joint 1 with its first axis flipped, and hides it when
   the boss is hidden in sub-state 0. */
void func_L09_003BF2F8(u8 *boss) {
    u128_t joint_matrix[4];
    u8 *weapon = D_L09_001E009C + (*(s32 *)(*(u8 **)(boss + 0x68) + 0xCD0) << 8);
    u8 *weapon_matrix;
    func_003C2EC0(boss, 1, joint_matrix);
    *(u128_t *)(weapon + 0x10) = joint_matrix[3];
    func_0038CE20(joint_matrix, joint_matrix, -1.0f);
    func_003C6FE0(weapon);
    if (!(*(u16 *)(weapon + 0x34) & 4))
        func_003C7C38(weapon);
    weapon_matrix = weapon + 0xC0;
    func_0038D590(weapon_matrix, joint_matrix);
    func_L01_00448E10(weapon_matrix);
    func_003C7DD8(weapon);
    if ((*(u16 *)(boss + 0x34) & 1) && boss[0x95] == 0)
        *(u16 *)(weapon + 0x34) |= 0x41;
    else
        *(u16 *)(weapon + 0x34) &= 0xFFBE;
    *(u16 *)(weapon + 0x34) |= 4;
}
/* localdecomp:end func_L09_003BF2F8 */
