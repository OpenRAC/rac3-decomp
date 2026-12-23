#include "common.h"

/* localdecomp:start func_L20_00402308 */
extern s32 D_L20_001D6694;
__asm__(".extern D_L20_001D6694, 16");
extern void func_L01_004AA7E8(void *, s32);

/* While the word at D_L20_001D6694 is 2, shows the moby again and restores its collision and
   class mode bit; otherwise hides it, drops its collision and stops its sounds. */
void func_L20_00402308(u8 *moby) {
    if (D_L20_001D6694 == 2) {
        u8 *moby_class = *(u8 **)(moby + 0x24);
        u16 mode_bits = *(u16 *)(moby + 0x34);

        mode_bits &= 0xFFBE;
        *(u16 *)(moby + 0x34) = mode_bits;
        mode_bits |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(u16 *)(moby + 0x34) = mode_bits;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
    } else {
        u16 mode_bits = *(u16 *)(moby + 0x34);

        *(s32 *)(moby + 0x98) = 0;
        mode_bits = (mode_bits | 0x41) & 0xEFFF;
        *(u16 *)(moby + 0x34) = mode_bits;
        func_L01_004AA7E8(moby, 1);
    }
}
/* localdecomp:end func_L20_00402308 */

/* localdecomp:start func_L20_00402380 */
extern s32 D_L20_001D6694;
__asm__(".extern D_L20_001D6694, 16");
void func_L01_004AA7E8(void *, s32);

/* Same as func_L20_00402308: restores the moby while D_L20_001D6694 is 2, else hides it and
   stops its sounds. */
void func_L20_00402380(void *moby) {
    if (D_L20_001D6694 == 2) {
        void *moby_class = *(void **)((u8 *)moby + 0x24);
        u16 mode_bits = *(u16 *)((u8 *)moby + 0x34);
        mode_bits = mode_bits & 0xFFBE;
        *(u16 *)((u8 *)moby + 0x34) = mode_bits;
        mode_bits = mode_bits | (*(u16 *)((u8 *)moby_class + 0x44) & 0x1000);
        *(u16 *)((u8 *)moby + 0x34) = mode_bits;
        *(s32 *)((u8 *)moby + 0x98) = *(s32 *)((u8 *)moby_class + 0x10);
    } else {
        u16 mode_bits = *(u16 *)((u8 *)moby + 0x34);
        *(s32 *)((u8 *)moby + 0x98) = 0;
        mode_bits = (mode_bits | 0x41) & 0xEFFF;
        *(u16 *)((u8 *)moby + 0x34) = mode_bits;
        func_L01_004AA7E8(moby, 1);
    }
}
/* localdecomp:end func_L20_00402380 */

/* localdecomp:start func_L20_004023F8 */
extern s32 D_L20_001D6694;
extern void func_L01_004AA7E8(void *, s32);
__asm__(".extern D_L20_001D6694, 16");

/* Same as func_L20_00402308: restores the moby while D_L20_001D6694 is 2, else hides it and
   stops its sounds. */
void func_L20_004023F8(u8 *moby) {
    if (D_L20_001D6694 == 2) {
        u8 *moby_class = *(u8 **)(moby + 0x24);
        u16 mode_bits = *(u16 *)(moby + 0x34);
        mode_bits &= 0xFFBE;
        *(u16 *)(moby + 0x34) = mode_bits;
        mode_bits |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(u16 *)(moby + 0x34) = mode_bits;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
    } else {
        u16 mode_bits = *(u16 *)(moby + 0x34);
        *(s32 *)(moby + 0x98) = 0;
        mode_bits = (mode_bits | 0x41) & 0xEFFF;
        *(u16 *)(moby + 0x34) = mode_bits;
        func_L01_004AA7E8(moby, 1);
    }
}
/* localdecomp:end func_L20_004023F8 */

/* localdecomp:start func_L20_00402470 */
extern s32 D_L20_001D6694;
__asm__(".extern D_L20_001D6694, 16");
extern void func_L01_004AA7E8(void *, s32);
extern s32 D_L20_001D6694;
__asm__(".extern D_L20_001D6694, 16");
void func_L01_004AA7E8(void *, s32);
extern s32 D_L20_001D6694;
extern void func_L01_004AA7E8(void *, s32);
__asm__(".extern D_L20_001D6694, 16");

/* Same as func_L20_00402308: restores the moby while D_L20_001D6694 is 2, else hides it and
   stops its sounds. */
void func_L20_00402470(u8 *moby) {
    if (D_L20_001D6694 == 2) {
        u8 *moby_class = *(u8 **)(moby + 0x24);
        u16 mode_bits = *(u16 *)(moby + 0x34);
        mode_bits &= 0xFFBE;
        *(u16 *)(moby + 0x34) = mode_bits;
        mode_bits |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(u16 *)(moby + 0x34) = mode_bits;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
    } else {
        u16 mode_bits = *(u16 *)(moby + 0x34);
        *(s32 *)(moby + 0x98) = 0;
        mode_bits = (mode_bits | 0x41) & 0xEFFF;
        *(u16 *)(moby + 0x34) = mode_bits;
        func_L01_004AA7E8(moby, 1);
    }
}
/* localdecomp:end func_L20_00402470 */

/* localdecomp:start func_L20_004024E8 */
typedef int Q_004024E8 __attribute__((mode(TI)));
typedef struct { f32 vec[4]; void *owner; s32 id; u8 kind; u8 mode; u16 classid; f32 value; s32 enabled; } __attribute__((aligned(16))) Packet_004024E8;
extern Q_004024E8 D_L20_001D66B0 __attribute__((section(".sdata")));
/* Damages whatever is within the radius at params +0x38 of the moby, using the damage at +0x34
   and the source id at +0x3C. */
void func_L20_004024E8(u8 *moby, u8 *params) {
    extern void func_0038CF68(void *,void *,f32);
    extern void func_003D4D00(void *,s32,s32,void *,f32);
    Packet_004024E8 damage;
    Q_004024E8 zero_vector=D_L20_001D66B0;
    damage.id=*(s32 *)(params+0x3c);
    damage.value=*(f32 *)(params+0x34);
    damage.enabled=1;
    *(Q_004024E8 *)damage.vec=zero_vector;
    damage.owner=moby;
    func_0038CF68(&damage,&damage,1.0f);
    {
    s32 mode=2;
    damage.vec[3]=5627.9248046875f;
    damage.kind=3;
    damage.mode=mode;
    }
    damage.classid=*(u16 *)(moby+0xaa);
    func_003D4D00(moby+0x10,0,0,&damage,*(f32 *)(params+0x38));
}
/* localdecomp:end func_L20_004024E8 */

/* localdecomp:start func_L20_00402598 */
typedef int u128_t __attribute__((mode(TI)));
void func_L01_00456160(void *, s32);
void func_0038CF68(void *, void *, f32);
f32 func_0038CEA8(void *);
f32 func_003824E0(f32, f32);
/* Initializes a newly spawned moby from a parameter block: position, velocity (direction at
   +0x10, speed at +0x20), sprite, scale and chance, plus a random travel range. */
void func_L20_00402598(void *moby_arg, void *params_arg) {
    u8 *moby = (u8 *)moby_arg;
    u8 *params = (u8 *)params_arg;
    u8 *pvars;
    func_L01_00456160(moby, 0);
    *(u128_t *)(moby + 0x10) = *(u128_t *)params;
    pvars = *(u8 **)(moby + 0x68);
    *(u16 *)(pvars + 0x18) = *(u16 *)(params + 0x4C);
    *(u16 *)(pvars + 0x1A) = *(u16 *)(params + 0x4E);
    *(f32 *)(pvars + 0x14) = *(f32 *)(params + 0x24);
    *(s32 *)(pvars + 0x10) = *(s32 *)(params + 0x48);
    func_0038CF68(pvars, params + 0x10, *(f32 *)(params + 0x20));
    *(s32 *)(pvars + 0x1C) = 0;
    *(f32 *)(pvars + 0x20) = func_0038CEA8(pvars);
    *(f32 *)(pvars + 0x24) = *(f32 *)(pvars + 0x14) * func_003824E0(6.0f, 8.0f);
    if (-1.0f == *(f32 *)(params + 0x54)) {
        *(f32 *)(pvars + 0x2C) = *(f32 *)(params + 0x20) * 1.6f;
    } else {
        *(f32 *)(pvars + 0x2C) = *(f32 *)(params + 0x54);
    }
    *(s32 *)(moby + 0x98) = 0;
}
/* localdecomp:end func_L20_00402598 */
