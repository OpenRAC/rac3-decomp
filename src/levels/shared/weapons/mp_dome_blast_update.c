#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t v0, v1, v2;
    u128_t matrix[3];
} Local_51FC18;

typedef struct __attribute__((packed)) { s32 values[2]; } Pair;

/* localdecomp:start func_L39_0051F740 */
#include "vu0.h"
typedef struct {
    u8 pad[0x10];
    f32 f10;
    s32 i14;
    f32 f18;
    s32 i1C;
    s32 i20;
    s32 i24;
    s32 i28;
    s32 i2C;
    u8 *p30;
} Data_0051F740;
typedef struct {
    vu0_v4 v;
    s32 x10, x14;
    u8 b18;
    u8 b19;
    u16 h1A;
    s32 x1C;
    s32 w20;
    s32 x24;
    s32 w28;
    s32 x2C;
} Dmg_0051F740;
typedef struct {
    u8 pad[0x20];
    f32 f20;
    s32 x24;
    s32 w28;
    s32 w2C;
    u8 pad2[0x460 - 0x30];
} Slot_0051F740;
typedef struct {
    u8 pad[0x21];
    s8 x21;
    u8 pad22[0x34 - 0x22];
    f32 f34;
    u8 pad2[0x80 - 0x38];
} Tab_0051F740;
extern Slot_0051F740 D_L39_0024DE80[];
extern u8 *D_L39_0024CE20[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");
extern u8 *D_L39_002637C0[];
extern Tab_0051F740 D_L39_0049C890[];
extern s32 func_L01_00457458(s32, s32);
extern void func_003C2880(char *);
extern s32 func_L01_004572B0(void *, s32, void *);
extern char *func_L01_00457480(s32, s32);
extern void func_L39_0051FD90(void *, void *);
extern s32 func_L39_005BE900(void *, s32, f32);
extern void func_L39_005FFDF8(s32);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern void func_L39_005FFE78(void);
extern u8 *func_00382348(void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L39_00648AE0(u8 *, s32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_00446978(void *, void *);
extern s32 func_0038CAD0(void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L39_00520350(char *);

/* Update of the second kind of multiplayer explosion (class 0x1091): as func_L39_0051E370, but
   with half the damage radius and no line-of-sight test, and it draws its shock dome. */
void func_L39_0051F740(char *moby)
{
    vu0_v4 center;
    vu0_v4 tmp;
    Dmg_0051F740 damage;
    u8 local[16];
    Data_0051F740 *pvars = *(Data_0051F740 **)(moby + 0x68);
    f32 fade;
    f32 radius;
    f32 time_left;
    s32 count;
    s32 player_id;
    s32 i;
    char *position;
    u8 *player;
    Tab_0051F740 *weapon;

    if (*(u8 *)(moby + 0x20) != 0 &&
        func_L01_00457458(*(s16 *)(moby + 0xAA), pvars->i28) == 0) {
        func_003C2880(moby);
        return;
    }
    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        *(u8 *)(moby + 0x20) = 1;
        pvars->f10 = 0.0f;
        pvars->i14 = 0x11;
        pvars->f18 = 0.80000007f;
        pvars->i1C = 0x7F;
        pvars->i24 = 0x6F;
        pvars->i28 = func_L01_004572B0(moby, 0, local);
        func_L01_00457480(*(s16 *)(moby + 0xAA), pvars->i28);
        center = *(vu0_v4 *)(moby + 0x10);
        center.z += 1.0f;
        func_L39_0051FD90(moby, moby + 0x10);
        if (pvars->p30 != 0) {
            tmp = center;
            tmp.w = 2.0f;
            if (func_L39_005BE900(&tmp, 0, 100.0f) != -1) {
                (D_L39_0024DE80 + (pvars->p30)[0x24C9])->f20 = 0.45f;
                (D_L39_0024DE80 + (pvars->p30)[0x24C9])->w28 = 0x21;
                (D_L39_0024DE80 + (pvars->p30)[0x24C9])->w2C = 0;
            }
        }
    case 1:
        pvars->i24 -= 5;
        if (pvars->i24 < 0)
            pvars->i24 = 0;
        position = moby + 0x10;
        time_left = (f32)pvars->i14 / 17.0f;
        pvars->f10 += pvars->f18;
        radius = (1.0f - time_left) * 6.0f + 0.001f;
        player_id = *(s32 *)(pvars->p30 + 0x2544);
        player = D_L39_0024CE20[player_id];
        player_id = player != 0 ? *(s32 *)(player + 0x2548) : -1;
        func_L39_005FFDF8(player_id);
        count = func_003D4D00(position, 0, moby, 0, radius);
        func_L39_005FFE78();
        for (i = 0; i < count; i++) {
            Tab_0051F740 *tab = D_L39_0049C890;
            Tab_0051F740 *def = &D_L39_0049C890[5];

            if (func_00382348(D_L39_002637C0[i]) == 0 && (*(u16 *)(D_L39_002637C0[i] + 0x34) & 0x4000) == 0)
                continue;
            if (pvars->p30 == 0 || D_L39_002637C0[i] == *(u8 **)(pvars->p30 + 0x2524)) {
                if (*(s16 *)(D_L39_002637C0[i] + 0xAA) != 0x1068)
                    continue;
            }
            if (*(s16 *)(D_L39_002637C0[i] + 0xAA) == 0xA5A)
                continue;
            vec_sub_ba(&tmp, D_L39_002637C0[i] + 0x10, moby + 0x10);
            func_0038CF68(&tmp, &tmp, 1.0f);
            func_0038CF68(&damage, &damage, 1.0f);
            if (func_L39_00648AE0(pvars->p30, 5) != 0)
                weapon = &D_L39_0049C890[def->x21];
            else
                weapon = &tab[5];
            func_L01_00446760(&damage, moby, 0x1030001, weapon->f34, &tmp);
            damage.v = tmp;
            damage.w20 = 1;
            damage.v.w = 5627.925f;
            damage.b18 = 5;
            damage.b19 = 3;
            damage.h1A = *(u16 *)(D_L39_002637C0[i] + 0xAA);
            damage.w28 = pvars->i2C;
            func_L01_00446978(D_L39_002637C0[i], &damage);
        }
        if (func_0038CAD0(&pvars->i14) != 0) {
            *(u8 *)(moby + 0x20) = 2;
            pvars->i14 = 0x21;
        }
        break;
    case 2:
        pvars->f10 += pvars->f18;
        fade = (f32)pvars->i14 / 40.0f;
        if (func_0038CAD0(&pvars->i14) != 0) {
            if (pvars->i1C != 0) {
                pvars->i1C -= 1;
            } else {
                pvars->i1C = 0;
                *(u8 *)(moby + 0x20) = 6;
            }
        } else {
            pvars->i1C = (s32)(fade * 127.0f);
        }
        break;
    case 6:
        pvars->f10 += pvars->f18;
        func_003C2880(moby);
        return;
    }
    func_L01_00404A10(func_L39_00520350, moby);
}
/* localdecomp:end func_L39_0051F740 */
