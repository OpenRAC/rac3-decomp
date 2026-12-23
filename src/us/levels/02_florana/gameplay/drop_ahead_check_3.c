#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L02_0034F958 (src/levels/02_florana/L02_0034C9F0.c). */
#include "common.h"
#include "vu0.h"
extern u8 moby_kill_counts_us[];
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern s32 florana_thrower_init_us(void *);
extern void moby_attach_to_joint(void *, s32, s32, s32);

/* localdecomp:start func_L02_0034E8F8 */
extern void moby_follow_parent(s32, void *);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void florana_thrower_groups_hide(void *);
extern s32 func_003BCFB0(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);
typedef struct { u8 pad[0x464]; u8 spent[1]; } UidSpentTable;
extern UidSpentTable moby_spent_by_uid_florana_us;
__asm__(".extern D_L02_002348C0, 16");
__asm__(".extern D_001BBE90, 16");
extern s32 level_current_us;

s32 florana_thrower_init_us(void *self)
{
    u8 *a0 = self;
    u8 *p;
    s32 v;
    s32 id;
    s32 one;

    p = *(u8 **)(a0 + 0x68);
    *(vu0_q *)(p + 0x300) = *(vu0_q *)(a0 + 0x10);
    *(s32 *)(p + 0x920) = 0;
    a0[0x30] = 0xFF;
    if (*(s32 *)(p + 0x938) != 0) {
        moby_follow_parent(*(s32 *)(p + 0x938), a0);
        *(u16 *)(*(u8 **)(p + 0x938) + 0x32) = *(u16 *)(a0 + 0x32);
    }
    p[0x1DB] = 0xFF;
    p[0x1A8] = 3;
    p[0x176] = 0;
    p[0x1D8] = 0;
    p[0x1D9] = 0;
    p[0x1DA] = 0;
    p[0x171] = 1;
    p[0x172] = 1;
    *(f32 *)(p + 0x19C) = 0.15f;
    p[0x1D7] = 1;
    one = 1;
    *(s32 *)(p + 0x218) = one;
    *(s32 *)(p + 0x74) = 0;
    *(f32 *)(p + 0x1B8) = 0.01f;
    *(s32 *)(p + 0x1DC) = *(s32 *)(p + 0x924);
    *(f32 *)(p + 0x70) = 1.5f;
    p[0x170] = 0x17;
    *(f32 *)(p + 0x190) = 0.5f;
    *(f32 *)(p + 0x194) = 0.5f;
    *(f32 *)(p + 0x78) = 0.5f;
    *(f32 *)(p + 0x7C) = 1.0f;
    *(f32 *)(p + 0x80) = 1.4835298f;
    *(f32 *)(p + 0xA0) = 0.34906584f;
    *(f32 *)(p + 0x9C) = 0.00272222236f;
    walker_set_params(a0, 0.00222222228f, 0.0500000045f, 0.00698131742f, 0.209439531f);
    *(s32 *)(p + 0xAC) = *(s32 *)(p + 0x924);
    florana_thrower_groups_hide(a0);
    p[0x58] = 0x14;
    p[0x5A] = 0xE;
    if (*(s16 *)(p + 0x34) == 0) {
        *(s16 *)(p + 0x34) = 100;
        *(f32 *)(p + 0x30) = 100.0f;
    }
    p[0x39] = one;
    p[0x3E] = 3;
    p[0x3F] = 0;
    *(f32 *)(p + 0x40) = 2.0f;
    *(s32 *)(p + 0x2EC) = func_003BCFB0(0x1743, 0x80);
    moby_follow_parent(*(s32 *)(p + 0x2EC), a0);
    *(u8 **)(*(u8 **)(p + 0x2EC) + 0xB8) = a0;
    moby_attach_to_joint(a0, *(s32 *)(p + 0x2EC), 0, 0);
    moby_set_state(a0, 3, 0);
    if (a0[0x43] != 0xC) func_003BE4F0(a0, 0xC, 0, 0);
    if (*(s32 *)(p + 0x2C0) != -1) {
        moby_set_state(a0, 0x16, 7);
        *(s32 *)(a0 + 0x98) = 0;
        *(u16 *)(a0 + 0x34) = (*(u16 *)(a0 + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(a0, 1);
    }
    id = *(u16 *)(a0 + 0xB2);
    if (moby_spent_by_uid_florana_us.spent[(s16)id] == 0) {
        v = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)];
        if (id & 1) {
            if (((v >> 4) & 7) == 0) return 0;
        } else {
            if ((v & 7) == 0) goto fail;
        }
    }
    return 1;
fail:
    return 0;
}
/* localdecomp:end func_L02_0034E8F8 */
