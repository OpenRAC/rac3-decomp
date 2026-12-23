#include "common.h"

/* localdecomp:start func_L39_0051C768 */
#include "vu0.h"
typedef int Q_0051C768 __attribute__((mode(TI)));
typedef struct { s32 a; f32 b; s32 c; } T_0051C768;
typedef struct {
    f32 x, y, z, w;
    void *f10;
    s32 f14;
    u8 f18;
    u8 f19;
    u16 f1A;
    f32 f1C;
    s32 f20;
    s32 pad24;
    s32 f28;
    s32 pad2C;
} __attribute__((aligned(16))) C_0051C768;
extern T_0051C768 D_L39_0024A850;
extern f32 D_L39_0024A848;
__asm__(".extern D_L39_0024A848, 4");
extern u8 *D_L39_0024CE1C;
extern Q_0051C768 D_L39_0025F760;
extern u8 D_L39_0024DE40[];
extern void func_0038CFB8(void *, void *, f32);
extern s32 func_0038CAD0(void *);
extern void func_L39_005FFDF8(s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern void func_L39_005FFE78(void);
extern s32 func_003D5630(void);
extern void func_003D4D00(void *, s32, void *, void *, f32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L39_0051CC68(u8 *, s32);
extern void func_003C2880(void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L39_005B4468(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L39_005B4398(s32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_L39_005B4410(f32, f32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_L39_005C9A00(void *, void *, s32, s32, f32);

/* Update of a projectile with a trail: moves it by its velocity, does a line test for damage and
   impact (with an explosion when it hits a surface), and removes it when it times out or leaves
   the world. Then turns it, drags the 16 trail particles behind it with jitter and sometimes
   throws off a spark. Carried over from rac2-decomp's func_PAL_L04_003FD8F0. */
void func_L39_0051C768(u8 *moby) {
    vu0_v4 prev_pos;
    T_0051C768 turn;
    C_0051C768 damage;
    vu0_v4 back_step;
    vu0_v4 trail_pos;
    vu0_v4 side;
    vu0_v4 spark_vel;
    u8 *position;
    vu0_v4 *prev;
    u8 *pvars;
    u8 *particle;
    s32 hit;
    s32 i;
    void *owner;
    s32 age;
    f32 spacing;
    f32 side_length;

    position = moby + 0x10;
    prev = &prev_pos;
    pvars = *(u8 **)(moby + 0x68);
    turn = D_L39_0024A850;
    *(Q_0051C768 *)prev = *(Q_0051C768 *)position;
    vec_add_ab(position, position, pvars);
    if (*(f32 *)(position) < 0.0f || *(f32 *)(moby + 0x14) < 0.0f || *(f32 *)(moby + 0x18) < 0.0f) {
        func_L39_0051CC68(moby, 0);
        func_003C2880(moby);
        return;
    }
    damage.f10 = *(void **)(pvars + 0x18);
    damage.f1C = D_L39_0024A848;
    damage.f14 = 0x10001;
    damage.f20 = 1;
    *(Q_0051C768 *)&damage = *(Q_0051C768 *)pvars;
    func_0038CFB8(&damage, &damage, 1.0f);
    damage.z = 1.0f;
    damage.w = 5627.9248f;
    damage.f18 = 1;
    damage.f19 = 1;
    damage.f1A = *(u16 *)(moby + 0xAA);
    damage.f28 = *(s32 *)(pvars + 0x60);
    if (func_0038CAD0(pvars + 0x10)) {
        func_L39_0051CC68(moby, 0);
        func_003C2880(moby);
        return;
    }
    owner = *(void **)(pvars + 0x18);
    func_L39_005FFDF8(D_L39_0024CE1C ? *(s32 *)(D_L39_0024CE1C + 0x2548) : -1);
    hit = func_003D3CB0(prev, position, 0, owner, &damage);
    func_L39_005FFE78();
    if (hit != 0) {
        if (func_003D5630()) {
            *(Q_0051C768 *)(position) = D_L39_0025F760;
            damage.f1C = D_L39_0024A848 * 0.5f;
            func_003D4D00(position, 0, *(void **)(pvars + 0x18), &damage, 2.0f);
            func_L01_003303B8(position, 0, 2, 3, 2, 4, 0, 0, 0.4f, 0.0f, 0.0f, 2.0f,
                0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L39_0051CC68(moby, 0);
            func_003C2880(moby);
            return;
        }
        if (*(s32 *)(pvars + 0x10) > 2) {
            *(s32 *)(pvars + 0x10) = 2;
        }
    }
    *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), turn.b);
    age = *(s32 *)(pvars + 0x14) - *(s32 *)(pvars + 0x10);
    if (age < 11) {
        spacing = (f32)age / 11.0f * 0.15f;
    } else {
        spacing = 0.15f;
    }
    vec_sub_ab(&back_step, &prev_pos, moby + 0x10);
    func_0038CF68(&back_step, &back_step, spacing);
    *(Q_0051C768 *)&trail_pos = *(Q_0051C768 *)(moby + 0x10);
    if (*(u8 **)(pvars + 0x1C)) {
        *(Q_0051C768 *)(*(u8 **)(pvars + 0x1C) + 0x10) = *(Q_0051C768 *)&trail_pos;
    }
    for (i = 0; i < 16; i++) {
        particle = ((u8 **)(pvars + 0x20))[i];
        if (particle) {
            vec_add_ab(particle + 0x10, &trail_pos, &back_step);
            *(Q_0051C768 *)&trail_pos = *(Q_0051C768 *)(particle + 0x10);
            *(f32 *)(particle + 0x10) += func_L39_005B4468(0.0f, 0.125f);
            *(f32 *)(particle + 0x14) += func_L39_005B4468(0.0f, 0.125f);
            *(f32 *)(particle + 0x18) += func_L39_005B4468(0.0f, 0.125f);
            func_0038CE20(&back_step, &back_step, 1.05f);
        }
    }
    if (func_L39_005B4398(5) == 0) {
        func_0038CE90(&side, &back_step, D_L39_0024DE40);
        func_0038D890(&side, &side, &back_step, func_L39_005B4468(0.0f, 3.1415927f));
        side_length = func_0038CEA8(&side);
        if (side_length != 0.0f) {
            func_0038CE20(&spark_vel, &side, func_L39_005B4410(0.010000001f, 0.040000003f) / side_length);
            func_L39_005C9A00(moby + 0x10, &spark_vel, 0x7F2F4F6F, func_L39_005B43C8(8, 12), 70000.0f);
        }
    }
}
/* localdecomp:end func_L39_0051C768 */
