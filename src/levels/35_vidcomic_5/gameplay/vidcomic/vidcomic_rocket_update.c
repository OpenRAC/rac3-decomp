#include "common.h"

/* localdecomp:start func_L35_003A53F8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003A53F8;
typedef struct {
    u8 pad00[0x18];
    u8 *f18;
} G_003A53F8;
typedef struct {
    u8 pad00[0xF0];
    f32 fF0;
    f32 fF4;
} O_003A53F8;
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C2880(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CEA8(void *);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern void func_L35_003BC828(void *, V_003A53F8 *, s32, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L30_0034CC28(void *, void *, void *, s32, s32, f32);
extern void func_L01_00446978(void *, void *);
extern void func_L30_0034CB68(void *, void *, s32, s32, void *, s32, f32, f32);
extern void func_L04_00325460(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_L35_003A53C0(s32);
extern u8 D_001A30B0[];
extern u8 D_001A4BE0[];
extern u8 D_L35_001D66B0[] __attribute__((section(".sdata")));
extern G_003A53F8 D_L35_001E92C0;
extern u8 D_L35_001E92E0[];
__asm__(".extern D_L35_001DEA78, 4");
extern f32 D_L35_001DEA78;
__asm__(".extern D_L35_001DEA7C, 4");
extern f32 D_L35_001DEA7C;
__asm__(".extern D_L35_001DEA80_003A53F8, 4");
extern f32 D_L35_001DEA80_003A53F8;
__asm__(".extern D_L35_001DEA88, 4");
extern f32 D_L35_001DEA88;
__asm__(".extern D_L35_001DEA8C_003A53F8, 4");
extern f32 D_L35_001DEA8C_003A53F8;
__asm__(".extern D_L35_001DEA90, 4");
extern f32 D_L35_001DEA90;
__asm__(".extern D_L35_001DEA94, 4");
extern f32 D_L35_001DEA94;

/* Rocket update. In flight it accelerates, rolls, keeps its engine sound and trail going, and
   blows up on hitting something, damaging what it touched; it is removed far from the hero or
   when its lifetime runs out. State 1 stops the sound and removes it. */
void func_L35_003A53F8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 state = moby[0x20];
    s32 hit;
    u8 *sound_slot;
    V_003A53F8 piece_velocity;
    u8 hit_record[0x30];

    if (state != 0) {
        if (state == 1) {
            if (*(s32 *)(pvars + 0x28) != -1) {
                sound_slot = D_001A30B0 + *(s32 *)(pvars + 0x28) * 0x80;
                if (*(void **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    func_003A4F28(*(s32 *)(pvars + 0x28));
                }
            }
            *(s32 *)(pvars + 0x28) = -1;
            func_003A52A0(1, 0, moby);
            func_003C2880(moby);
        }
    } else {
        ((O_003A53F8 *)moby)->fF4 = -*(f32 *)(pvars + 0x20);
        ((O_003A53F8 *)moby)->fF0 = func_0038DAB8(((O_003A53F8 *)moby)->fF0, D_L35_001DEA90);
        if (func_0038CEA8(pvars + 0x10) < D_L35_001DEA94) {
            vec_add_ab(pvars + 0x10, pvars + 0x10, pvars);
        }
        vec_add_ab(moby + 0x10, moby + 0x10, pvars + 0x10);
        hit = func_L01_003FB640(moby + 0x10, 0, 0, D_L35_001DEA80_003A53F8) != 0;
        if (*(s32 *)(pvars + 0x28) == -1
            || (sound_slot = D_001A30B0 + (*(s32 *)(pvars + 0x28) << 7), *(void **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
            *(s32 *)(pvars + 0x28) = func_003A52A0(0, 4, moby);
        }
        func_L35_003A53C0((s32)moby);
        /* Hit level geometry while climbing: drop a falling piece (func_L35_003BC828) instead of
           exploding. */
        if (hit && D_L35_001E92C0.f18 == 0 && 0.0f < *(f32 *)(pvars + 0x18)) {
            qzero(&piece_velocity);
            piece_velocity.z += D_L35_001DEA88;
            func_L35_003BC828(moby + 0x10, &piece_velocity, 1, 1.0f, D_L35_001DEA8C_003A53F8);
            func_L01_004450F0(moby, 1, -1);
            return;
        }
        if (hit) {
            u8 *hit_moby = D_L35_001E92C0.f18;
            if (hit_moby != 0) {
                /* Rockets fly through other rockets (class 0x19FB) and class 0x19EC. */
                if (*(s16 *)(hit_moby + 0xAA) == 0x19FB || *(s16 *)(hit_moby + 0xAA) == 0x19EC) {
                    goto far;
                }
                if (*(u16 *)(hit_moby + 0xAA) == 0x1D67 || *(u16 *)(hit_moby + 0xAA) == 0x1D68) {
                    func_L30_0034CC28(hit_record, moby, D_L35_001D66B0, 0, 0, D_L35_001DEA78);
                    func_L01_00446978(D_L35_001E92C0.f18, hit_record);
                }
            }
            func_L30_0034CB68(moby, pvars + 0x10, 1, -1, D_L35_001E92E0, 1, D_L35_001DEA7C, D_L35_001DEA80_003A53F8);
            func_L30_0034CB68(moby, pvars + 0x10, 0, -1, D_L35_001E92E0, 0, D_L35_001DEA78, D_L35_001DEA80_003A53F8);
            func_L04_00325460(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, D_L35_001DEA80_003A53F8, 20.0f, 1, 0, 0, 0);
            func_003C2880(moby);
        } else {
            u8 *hero;

        far:
            hero = D_001A4BE0;

            if (fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(hero + 0x88)) > 64.0f
                || fabs_asm(*(f32 *)(moby + 0x10) - *(f32 *)(hero + 0x80)) > 64.0f) {
                func_003C2880(moby);
            }
        }
        if (func_0038CAD0(pvars + 0x24) != 0) {
            func_003C2880(moby);
        }
    }
}
/* localdecomp:end func_L35_003A53F8 */
