#include "common.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L18_003545D0 (src/levels/shared/L18_003537D8.c): 60 Hz rate 0.05f and timers 420/360 */
/* localdecomp:start func_L18_003539B0 */
typedef int Quad_3543C8 __attribute__((mode(TI)));
typedef struct VehicleMoby {
    u8 pad0[0x10];
    Quad_3543C8 pos;
    u8 pad20[4];
    u8 *def;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x32];
    u8 *vars;
    u8 pad6C[0x2A];
    u16 timer;
    s32 w98;
    u8 pad9C[0xC];
    u8 alpha;
    u8 padA9[0x13];
    u8 state;
    u8 padBD[0x33];
    Quad_3543C8 pos2;
} VehicleMoby;

typedef struct {
    char pad0[0x30];
    f32 unk30;
    char pad34[0x80 - 0x34];
    s32 unk80;
} Vars;

typedef struct {
    char pad0[0x68];
    Vars *vars;
    char pad6C[0x96 - 0x6C];
    s16 unk96;
} Moby;

extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern void vehicle_hero_dismount_us(Moby *);
extern void hero_death_done_us(void);
extern void moby_set_state(void *, s32, s32);
extern void hero_change_state_us(s32, s32);
extern void vehicle_damage_update(VehicleMoby *);
typedef struct VehicleUpdateLinkedMoby {
    u8 pad0[0x34];
    u16 flags;
    u8 pad36[0x62];
    s32 w98;
    u8 pad9C[0x64];
} VehicleUpdateLinkedMoby;

typedef struct VehicleUpdateHeroView {
    u8 pad0[0x360];
    s32 x360;
    u8 pad364[0x19E0 - 0x364];
    void *x19E0;
    u8 pad19E4[0x25C0 - 0x19E4];
    u8 *x25C0;
    s32 x25C4;
    u8 pad25C8[4];
    s32 x25CC;
    u8 pad25D0[0x14];
    u8 x25E4;
    u8 pad25E5[0x280C - 0x25E5];
    s32 x280C;
    u8 pad2810[0x288C - 0x2810];
    s16 x288C;
} VehicleUpdateHeroView;

typedef struct VehicleUpdatePvars {
    u8 pad0[0x30];
    f32 x30;
    u8 pad34[0x2E];
    u8 x62;
    u8 pad63[0x1D];
    s32 x80;
    u8 pad84[0x284];
    s32 list[18];
    u8 pad350[0x20];
    s32 x370;
    u8 pad374[0xE];
    u8 x382;
    u8 pad383;
    s32 x384;
    u8 pad388[0x78];
    vu0_q x400;
    vu0_q x410;
    u8 pad420[0x10];
    s8 x430;
    s8 x431;
    s8 x432;
    s8 x433;
    s32 x434;
    s32 x438;
    u8 pad43C[4];
    u8 x440;
    u8 pad441[3];
    f32 x444;
    s32 x448;
} VehicleUpdatePvars;

extern VehicleUpdateLinkedMoby *vehicle_moby_instances_us;
extern s32 level_custom_gravity_vehicle_us;
extern u8 progress_flags_us[];
extern s32 hero_moby[];
extern s32 hero_state_us[];
extern u8 D_00142703[];
extern u8 *hero_pad_us;
extern u16 D_001A8B50[];
extern s32 D_L18_001DFCC0;
extern s32 D_L18_001DFCC8;
extern s32 D_L18_001DFD10;
extern u8 game_camera_block_l18_us[];
extern VehicleUpdateHeroView hero_us;

extern void func_003BD360(void *);
extern void func_00388B40(void *);
extern void func_003BFC18(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern f32 jet_distance(void *, void *);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void help_queue_add(s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 func_00388398(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void vehicle_state_init_us(void *);
extern void vehicle_hero_dismount_second_us(void *);
extern void vehicle_update_riding_hero(void *);
extern void vehicle_drive_update(void *);
extern void vehicle_weapon_update(void *);
extern void vehicle_hover_bob(void *);
extern void vehicle_animate_parts(void *);
extern void vehicle_sound_update(void *);
extern void vehicle_drift_update(void *);

void vehicle_update(u8 *obj) {
    VehicleUpdatePvars *v = *(VehicleUpdatePvars **)(obj + 0x68);
    vu0_v4 a;
    vu0_v4 b[3];
    s32 i;
    s32 r;

    if (v->x62 == 1) {
        func_003BD360(obj);
        return;
    }
    switch (obj[0x95]) {
    case 0:
        for (i = 0; i < 18; i++) {
            s32 k = v->list[i];
            if (k != -1) {
                VehicleUpdateLinkedMoby *m = &vehicle_moby_instances_us[k];
                m->w98 = 0;
                m->flags |= 0x41;
            }
        }
        obj[0x30] = 0xFF;
        *(s16 *)(obj + 0x32) = 0x1FF;
        if (level_custom_gravity_vehicle_us != 0) {
            *(u16 *)(obj + 0x34) |= 0x100;
            func_00388B40(obj + 0xC0);
        }
        if (progress_flags_us[obj[0xB0] + level_current_us * 16] & 0x80) {
            if (level_current_us == 11) {
                *(f32 *)(obj + 0x10) = 502.78f;
                *(f32 *)(obj + 0x14) = 201.07f;
                *(f32 *)(obj + 0x18) = 802.0f;
                func_003BFC18(obj + 0x10, &a, 0);
                matrix_align_to_down(obj + 0xC0, &a, b);
            }
        }
        v->x384 = 0;
        vehicle_state_init_us(obj);
        v->x400 = *(vu0_q *)(obj + 0x10);
        v->x410 = *(vu0_q *)(obj + 0xF0);
        v->x448 = 0;
        v->x432 = -1;
        v->x430 = -1;
        v->x431 = -1;
        v->x433 = -1;
        v->x434 = 2;
        v->x438 = 0;
        v->x382 = 0;
        break;
    case 1:
        if (v->x440 == 0) {
            s32 done = ((s32 (*)(void *))vehicle_drift_update)(obj);
            *(f32 *)(obj + 0x2C) += (*(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * 0.8f - *(f32 *)(obj + 0x2C)) * 0.05f;
            if (*(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * 0.8f * 0.98f < *(f32 *)(obj + 0x2C) && done != 0) {
                *(f32 *)(obj + 0x2C) = *(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * 0.8f;
                moby_set_state(obj, 0, 3);
            }
            break;
        }
        *(f32 *)(obj + 0x2C) = *(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * 0.8f;
        moby_set_state(obj, 0, 3);
        /* fallthrough */
    case 3:
        if (v->x440 == 0) {
            ((s32 (*)(void *))vehicle_drift_update)(obj);
        }
        if ((v->x440 != 0 && v->x444 == 3.0f) ||
            jet_distance(obj, (void *)hero_moby[0]) < v->x444) {
            if (D_L18_001DFCC0 >= 4 && D_L18_001DFCC8 >= 4 && hero_us.x25E4 == 0 &&
                hero_us.x25C4 != 0x31 && v->x30 > 0.0f &&
                hero_us.x288C == 0) {
                if (v->x440 == 0) {
                    r = message_slot_show(0, 8, 0x855, 1, 0, 0, 0) != 0;
                }
                if (v->x440 != 0 || ((*(s32 *)(hero_pad_us + 0x1A4) & 0x10) && r)) {
                    hero_change_state_us(0x31, 0);
                    hero_anim_set(0xD, 0, 15.0f);
                    vehicle_update_riding_hero(obj);
                    hero_us.x19E0 = obj;
                    *(s32 *)(hero_us.x25C0 + 0x9C) = -1;
                    hero_us.x280C = 0x1D;
                    moby_set_state(obj, 0, 4);
                    if (D_001A8B50[0] == 0) {
                        if (level_current_us == 0x12 || level_current_us == 0x1A) {
                            v->x448 = 420;
                        } else if (level_current_us == 0x1D) {
                            v->x448 = 360;
                        } else {
                            help_queue_add(0x14D0, 0x11A);
                        }
                    }
                    D_L18_001DFD10 = 2;
                }
            }
        }
        break;
    case 4:
        ((s32 (*)(void *))vehicle_drift_update)(obj);
        vehicle_update_riding_hero(obj);
        moby_set_state(obj, 0, 5);
        break;
    case 5:
        vehicle_drive_update(obj);
        vehicle_update_riding_hero(obj);
        if ((*(s32 *)(hero_pad_us + 0x1A4) & 0x10) && level_current_us != 11 && level_current_us != 20 &&
            v->x80 == 0) {
            moby_set_state(obj, 0, 6);
        } else if (v->x370 != -1) {
            moby_group_count(v->x370, -1, 0);
            D_00142703[0] = 1;
            moby_set_state(obj, 0, 7);
        } else {
            vehicle_weapon_update(obj);
        }
        D_L18_001DFD10 = 2;
        break;
    case 6:
        vehicle_hero_dismount_us((Moby *)obj);
        ((s32 (*)(void *))vehicle_drift_update)(obj);
        moby_set_state(obj, 0, 3);
        break;
    case 7:
        vehicle_hero_dismount_second_us(obj);
        ((s32 (*)(void *))vehicle_drift_update)(obj);
        moby_set_state(obj, 0, 3);
        break;
    case 8:
        if (v->x80 != 0) {
            D_L18_001DFD10 = 2;
        }
        if (obj[0xBC] == 0) {
            if (hero_state_us[0] == 0x31) {
                vehicle_hero_dismount_us((Moby *)obj);
                hero_death_done_us();
            }
            moby_set_state(obj, 0, 3);
        }
        break;
    }
    vehicle_damage_update((VehicleMoby *)obj);
    if (obj[0xBC] != 10) {
        vehicle_hover_bob(obj);
        vehicle_animate_parts(obj);
    }
    (*(u16 *)(obj + 0x96))++;
    if (v->x448 != 0 && func_00388398(&v->x448) != 0) {
        help_queue_add(0x14D0, 0x11A);
    }
    vehicle_sound_update(obj);
    if (obj[0xBC] != 10 && obj[0x31] != 0) {
        if (vec_distance_squared(game_camera_block_l18_us, obj + 0x10) < 484.0f) {
            moby_ground_probe(obj);
            obj[0x6F] = 20;
        }
    }
    if (v->x382 != 0) {
        if (hero_us.x360 != 0 && hero_us.x25CC != 20) {
            v->x382 = 0;
            D_L18_001DFD10 = 0;
        } else {
            D_L18_001DFD10 = 2;
        }
    }
}
/* localdecomp:end func_L18_003539B0 */
