#include "common.h"

/* localdecomp:start func_L39_0051E370 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0051E370;

typedef struct {
    u8 pad0[0x2524];
    void *f2524;
    u8 pad2528[0x1C];
    s32 f2544;
} P_0051E370;

typedef struct {
    u8 pad0[0x10];
    f32 f10;
    s32 f14;
    f32 f18;
    s32 f1C;
    u8 pad20[4];
    s32 f24;
    s32 f28;
    s32 f2C;
    P_0051E370 *f30;
    u8 pad34[0xC];
    V_0051E370 f40;
} Vars_0051E370;

typedef struct {
    u8 pad0[0x10];
    V_0051E370 pos;
    u8 b20;
    u8 pad21[0x13];
    u16 f34;
    u8 pad36[0x32];
    Vars_0051E370 *vars;
    u8 pad6C[0x3E];
    s16 oclass;
} M_0051E370;

typedef struct {
    V_0051E370 v;
    u8 pad10[8];
    u8 b18;
    u8 b19;
    u16 s1A;
    u8 pad1C[4];
    s32 f20;
    u8 pad24[4];
    s32 f28;
    u8 pad2C[4];
} Hit_0051E370;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x430];
} Cam_0051E370;

typedef struct {
    u8 pad0[0x21];
    s8 b33;
    u8 pad22[0x12];
    f32 f34;
    u8 pad38[0x48];
} Ent_0051E370;

typedef struct {
    u8 pad0[0x2548];
    s32 f2548;
} Pl_0051E370;

extern s32 func_L01_00457458(s32, s32);
extern void func_003C2880(void *);
extern s32 func_L01_004572B0(void *, s32, void *);
extern char *func_L01_00457480(s32, s32);
extern void func_L39_0051EF98(void *, void *);
extern s32 func_L39_005BE900(void *, s32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L39_005FFDF8(s32);
extern s32 func_003D4D00(s32, s32, f32, s32, s32);
extern void func_L39_005FFE78(void);
extern u8 *func_00382348(void *);
extern s32 func_L01_00446720(char *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L39_00648AE0(u8 *, s32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_00446978(void *, void *);
extern s32 func_0038CAD0(void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L39_0051F6B8(void);

extern Cam_0051E370 D_L39_0024DE80[];
extern Pl_0051E370 *D_L39_0024CE20[8] __attribute__((section(".sdata")));
extern Ent_0051E370 D_L39_0049C890[];
extern M_0051E370 *D_L39_002637C0[];
extern f32 D_L39_0024A894;
__asm__(".extern D_L39_0024A894, 4");
extern f32 D_L39_0024A890;
__asm__(".extern D_L39_0024A890, 4");

/* Update of a multiplayer explosion (class 0x108F, probably). On the first tick it spawns the
   debris effects and shakes the owner's camera if in view; for the next 17 ticks it damages
   every moby inside a growing ball that the blast can reach; then it fades and removes itself. */
void func_L39_0051E370(M_0051E370 *moby) {
    Vars_0051E370 *pvars = moby->vars;
    V_0051E370 pos;
    V_0051E370 center;
    V_0051E370 push;
    V_0051E370 ray_start;
    V_0051E370 ray_end;
    Hit_0051E370 damage;
    u8 tmp[0x10];
    f32 fade;
    f32 radius;

    if (moby->b20 != 0 && func_L01_00457458(moby->oclass, pvars->f28) == 0) {
        func_003C2880(moby);
        return;
    }

    switch (moby->b20) {
    case 0:
        moby->b20 = 1;
        pvars->f14 = 0x11;
        pvars->f10 = 0.0f;
        pvars->f18 = 0.80000007f;
        pvars->f1C = 0x7F;
        pvars->f24 = 0x6F;
        pvars->f28 = func_L01_004572B0(moby, 0, tmp);
        func_L01_00457480(moby->oclass, pvars->f28);
        pos = moby->pos;
        pos.z += 1.0f;
        func_L39_0051EF98(moby, &moby->pos);
        if (pvars->f30 != 0) {
            center = pos;
            center.w = 2.0f;
            if (func_L39_005BE900(&center, 0, 100.0f) != -1) {
                (D_L39_0024DE80 + pvars->f30->pad0[0x24C9])->f20 = 0.45f;
                (D_L39_0024DE80 + pvars->f30->pad0[0x24C9])->f28 = 0x21;
                (D_L39_0024DE80 + pvars->f30->pad0[0x24C9])->f2C = 0;
            }
        }
    case 1: {
        s32 count;
        s32 i;
        Pl_0051E370 *player;
        s32 player_id;
        Ent_0051E370 *weapon;
        Ent_0051E370 *tab;
        Ent_0051E370 *q;

        pvars->f24 -= 5;
        if (pvars->f24 < 0) {
            pvars->f24 = 0;
        }
        pvars->f10 += pvars->f18;
        func_0038CF68(&center, &pvars->f40, (1.0f - (f32)pvars->f14 / 17.0f) * 10.0f);
        vec_add_ab(&center, &center, &moby->pos);
        radius = (1.0f - (f32)pvars->f14 / 17.0f) * 12.0f + 0.001f;
        player_id = pvars->f30->f2544;
        if (D_L39_0024CE20[player_id] != 0) {
            player_id = D_L39_0024CE20[player_id]->f2548;
        } else {
            player_id = -1;
        }
        func_L39_005FFDF8(player_id);
        count = func_003D4D00((s32)&center, 0, radius, (s32)moby, 0);
        func_L39_005FFE78();
        {
            for (i = 0; i < count; i++) {
                M_0051E370 *target;
                tab = D_L39_0049C890;
                q = &tab[5];
                if (func_00382348(D_L39_002637C0[i]) == 0 && !((D_L39_002637C0[i])->f34 & 0x4000)) {
                    goto next;
                }
                if (((pvars->f30 == 0 || D_L39_002637C0[i] == pvars->f30->f2524) && (D_L39_002637C0[i])->oclass != 0x1068) || (D_L39_002637C0[i])->oclass == 0xA5A) {
                    goto next;
                }
                func_0038CF68(&push, &pvars->f40, -1.0f);
                vec_add_ba(&ray_start, &push, &moby->pos);
                vec_add_ab(&ray_end, &push, &D_L39_002637C0[i]->pos);
                if (D_L39_002637C0[i]->oclass == 0x1C57 || D_L39_002637C0[i]->oclass == 0x1A63) {
                    vec_add_ab(&ray_end, &ray_end, &push);
                }
                if (func_L01_00446720((char *)D_L39_002637C0[i]) == 0 && func_003D3CB0(&ray_start, &ray_end, 2, D_L39_002637C0[i], 0) != 0) {
                    goto next;
                }
                target = D_L39_002637C0[i];
                if (target->oclass != 0x1E41 && fabs_asm(moby->pos.z - target->pos.z) > 4.0f) {
                    goto next;
                }
                vec_sub_ab(&push, &target->pos, &moby->pos);
                func_0038CF68(&push, &push, 1.0f);
                func_0038CF68(&damage, &damage, 1.0f);
                if (func_L39_00648AE0((u8 *)pvars->f30, 5) != 0) {
                    weapon = &D_L39_0049C890[q->b33];
                } else {
                    weapon = &tab[5];
                }
                func_L01_00446760(&damage, moby, 0x1030001, weapon->f34, &push);
                damage.v = push;
                damage.f20 = 1;
                damage.v.w = 5627.9248f;
                damage.b18 = 5;
                damage.b19 = 3;
                damage.s1A = (D_L39_002637C0[i])->oclass;
                damage.f28 = pvars->f2C;
                func_L01_00446978(D_L39_002637C0[i], &damage);
            next:;
            }
        }
        if (func_0038CAD0(&pvars->f14) != 0) {
            moby->b20 = 2;
            pvars->f14 = 0x21;
        }
        break;
    }
    case 2:
        pvars->f10 += pvars->f18;
        fade = (f32)pvars->f14 / 40.0f;
        if (func_0038CAD0(&pvars->f14) != 0) {
            if (pvars->f1C != 0) {
                pvars->f1C--;
            } else {
                pvars->f1C = 0;
                moby->b20 = 6;
            }
        } else {
            pvars->f1C = fade * 127.0f;
        }
        break;
    case 6:
        pvars->f10 += pvars->f18;
        func_003C2880(moby);
        return;
    }

    D_L39_0024A894 -= 0.04f;
    if (D_L39_0024A890 < -8.0f) {
        D_L39_0024A890 += 8.0f;
    }
    if (D_L39_0024A894 < -8.0f) {
        D_L39_0024A894 += 8.0f;
    }
    func_L01_00404A10(func_L39_0051F6B8, moby);
}
/* localdecomp:end func_L39_0051E370 */
