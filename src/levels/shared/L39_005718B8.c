#include "common.h"

typedef struct {
    u8 pad0[0x460];
} Ent_005718B8;
typedef struct {
    u8 pad0[0x30];
    u8 pos[0x50];
} Pt_005718B8;
typedef struct {
    s32 x0;
    s32 x4;
    s32 sphere;
    s32 cuboid;
    s32 cylinder;
    u8 pad14[0x26 - 0x14];
    s16 x26;
    u8 pad28[0x34 - 0x28];
    s32 x34;
    u8 pad38[0x4A - 0x38];
    s16 x4A;
} Info_005718B8;
typedef struct {
    u8 pad0[0x1C];
    Info_005718B8 *info;
} Row_005718B8;

/* localdecomp:start func_L39_005718B8 */
extern Ent_005718B8 D_L39_0024DE80[];
extern Row_005718B8 *D_L39_0024B850;
extern Pt_005718B8 *D_L39_0024C000;
extern f32 func_0038CF38(void *, void *);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_0044BFC8(void *, s32);
extern s32 func_L01_0044C078(void *, s32);

/* Tests whether a volume camera should be active: returns 1 when the current camera is the
   follow camera and the hero is inside the cuboid, cylinder or sphere named in the camera's
   settings. In state 0x64 the hero also counts when within 3 units horizontally of it. */
s32 func_L39_005718B8(u8 *camera_object)
{
    Info_005718B8 *pvars = D_L39_0024B850[*(s16 *)(camera_object + 0x84)].info;
    u8 *camera = (u8 *)((s32)D_L39_0024DE80 + *(s32 *)(camera_object + 0x94) * 0x460);
    u8 *current = *(u8 **)(camera + 0x50);
    u8 *follow_data = *(u8 **)(current + 0x70);
    u8 *follow_move = follow_data + 0x180;
    u8 *follow_turn = follow_data + 0x1E0;
    u8 *hero_copy = camera + 0x150;
    s32 hero_state;

    if (*(s16 *)(current + 0x86) != 0) return 0;
    if (pvars->x4A != 0) return 0;
    if (pvars->x34 != 0) {
        if (__builtin_fabsf(*(f32 *)(follow_move + 0x34)) > 0.01f) return 0;
        if (__builtin_fabsf(*(f32 *)(follow_turn + 8)) > 0.01f) return 0;
    }
    hero_state = *(s32 *)(hero_copy + 0x100);
    if ((u32)(hero_state - 0x64) >= 2 && *(f32 *)(hero_copy + 0x110) > 0.020000001f) return 0;
    if (pvars->cuboid >= 0) {
        if (*(s32 *)(hero_copy + 0x100) == 0x64 && func_0038CF38(hero_copy + 0x40, &D_L39_0024C000[pvars->cuboid].pos) < 3.0f) return 1;
        if (func_00382380(hero_copy + 0x40, pvars->cuboid, 0)) return 1;
    }
    if (pvars->cylinder >= 0) {
        if (*(s32 *)(hero_copy + 0x100) == 0x64 && func_0038CF38(hero_copy + 0x40, &D_L39_0024C000[pvars->cylinder].pos) < 3.0f) return 1;
        if (func_L01_0044BFC8(hero_copy + 0x40, pvars->cylinder)) return 1;
    }
    if (pvars->sphere >= 0) {
        if (*(s32 *)(hero_copy + 0x100) == 0x64 && func_0038CF38(hero_copy + 0x40, &D_L39_0024C000[pvars->sphere].pos) < 3.0f) return 1;
        if (func_L01_0044C078(hero_copy + 0x40, pvars->sphere)) return 1;
    }
    pvars->x26 = 1;
    return 0;
}
/* localdecomp:end func_L39_005718B8 */
