#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00546B38 (src/levels/shared/L39_00546278.c) */
typedef struct HoverPlayer {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 w28;
    s32 w2C;
    f32 f30;
    u8 pad34[4];
    s32 w38;
    u8 pad3C[4];
    f32 f40;
    u8 pad44[4];
    s32 w48;
    u8 pad4C[0x460 - 0x4C];
} HoverPlayer;
extern HoverPlayer mp_game_cameras_us[];
#include "vu0.h"

/* localdecomp:start func_L39_005462A8 */
typedef struct Pl_00546B38 {
    u8 pad0[0x2D0];
    s32 f2D0;
    u8 pad1[0x19E6 - 0x2D4];
    u8 f19E6;
    u8 pad2[0x1A14 - 0x19E7];
    u8 f1A14;
} Pl_00546B38;
typedef struct HoverVehicleRecord {
    u8 pad0[0x2D8];
    Pl_00546B38 *f2D8;
    Pl_00546B38 *f2DC;
    u8 pad1[0x328 - 0x2E0];
    s32 f328;
} HoverVehicleRecord;
typedef struct HoverVehiclePvars {
    void *f0;
    u8 pad0[0x62 - 0x4];
    u8 f62;
    u8 pad1[0x308 - 0x63];
    s32 f308[18];
    u8 pad2[0x382 - 0x350];
    u8 f382;
    u8 pad3;
    HoverVehicleRecord *f384;
    u8 pad4[0x3AC - 0x388];
    s32 f3AC;
    u8 pad5[0x3D0 - 0x3B0];
    s32 f3D0;
    u8 pad6[0x430 - 0x3D4];
    s8 f430;
    s8 f431;
    s8 f432;
    s8 f433;
    s32 f434;
    s32 f438;
} HoverVehiclePvars;
typedef struct HoverMobyClass {
    u8 pad0[0x46];
    u8 f46;
} HoverMobyClass;
typedef struct HoverVehicleMoby {
    u8 pad0[0x10];
    u8 pos[8];
    f32 f18;
    u8 pad1[0x23 - 0x1C];
    u8 f23;
    HoverMobyClass *pclass;
    u8 pad2[0x30 - 0x28];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 flags;
    u8 pad3[0x68 - 0x36];
    HoverVehiclePvars *pv;
    u8 pad4[0x6F - 0x6C];
    u8 f6F;
    u8 pad5[0x90 - 0x70];
    HoverVehicleRecord *f90;
    u8 pad6[0x95 - 0x94];
    u8 state;
    u8 pad7[0x98 - 0x96];
    s32 f98;
    u8 pad8[0xBC - 0x9C];
    u8 fBC;
    u8 pad9;
    u8 fBE;
} HoverVehicleMoby;

extern u8 *mp_moby_instances_us;
extern HoverVehicleMoby *mp_hover_vehicle_mobys_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFD0, 4");
extern HoverVehicleMoby *D_L39_0024AFD0_005462A8[] __attribute__((section(".sdata")));
extern s32 local_hero_vehicle_view_mode_us;
extern u8 hero_value_decode_table_us[];
__asm__(".extern D_001D5F30_sda_005462A8, 4");
extern s8 *D_001D5F30_sda_005462A8;

extern void func_003BD360(void *);
extern void position_snap_to_ground(void *, void *, f32);
extern void vehicle_class_register(s32, void *, void *, void *, void *, void *, void *, void *);
extern HoverVehicleRecord *vehicle_create(s32, void *, u32, s32, s32, f32);
extern void func_L39_00619A68(void *, s32);
extern void hover_vehicle_init_pvars(void *);
extern void camera_end_current(s32, s32);
extern void hover_vehicle_sound_update(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern Pl_00546B38 *hero_local_get(s32);
extern void mp_hover_vehicle_reset();
extern void hover_vehicle_move();
extern void hover_vehicle_sync();
extern void func_L01_00420360_005462A8();
extern void hover_vehicle_animate();
extern void hover_vehicle_gunner_update();
extern void hover_vehicle_shake_occupants();

void hover_l39_vehicle_update(HoverVehicleMoby *self)
{
    HoverVehiclePvars *pv = self->pv;
    HoverVehicleRecord *obj;
    s32 v;

    if (pv->f62 == 1) {
        func_003BD360(self);
        return;
    }
    obj = pv->f384;
    switch (self->state) {
    case 0: {
        u8 *mobys = mp_moby_instances_us;
        s32 i;
        for (i = 0; i < 18; i++) {
            v = pv->f308[i];
            if (v != -1) {
                HoverVehicleMoby *m = (HoverVehicleMoby *)(mobys + (v << 8));
                m->f98 = 0;
                m->flags |= 0x41;
            }
        }
        self->f32 = 0x1FF;
        self->f30 = 0xFF;
        if (mp_hover_vehicle_mobys_us[0] == 0)
            mp_hover_vehicle_mobys_us[0] = self;
        else if (D_L39_0024AFD0_005462A8[1] == 0)
            D_L39_0024AFD0_005462A8[1] = self;
        position_snap_to_ground(self, self->pos, 2.5f);
        self->f18 += 1.0f;
        pv->f0 = (u8 *)pv + 0x30;
        self->flags |= 0x5820;
        self->pclass->f46 = 5;
        vehicle_class_register(1, mp_hover_vehicle_reset, hover_vehicle_move, hover_vehicle_sync, func_L01_00420360_005462A8, hover_vehicle_animate, hover_vehicle_gunner_update, hover_vehicle_shake_occupants);
        self->f90 = pv->f384 = vehicle_create(1, self, 0xFFFFFFFF, 3600, 0x8000000, 2.5f);
        self->fBE &= 0xE7;
        func_L39_00619A68(self, -1);
        hover_vehicle_init_pvars(self);
        if (pv->f3D0 != 0) {
            if (D_001D5F30_sda_005462A8[0x189] == 0)
                pv->f3D0 = 0;
        }
        if (pv->f3D0 == 0)
            self->fBC = 8;
        pv->f431 = pv->f430 = pv->f432 = -1;
        pv->f433 = -1;
        pv->f434 = 2;
        pv->f438 = 0;
        pv->f382 = 0;
        break;
    }
    case 2:
        if (obj->f2DC == 0 && pv->f3AC >= 0) {
            local_hero_vehicle_view_mode_us = 0;
            camera_end_current(pv->f3AC, 0);
            self->f23 = 0x80;
            self->flags &= 0xF7FF;
            pv->f3AC = -1;
        }
        break;
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        break;
    }
    hover_vehicle_sound_update(self);
    if (self->fBC != 10 && self->f31 != 0) {
        if (vec_distance_squared(mp_game_cameras_us, self->pos) < 484.0f) {
            moby_ground_probe(self);
            self->f6F = 20;
        }
    }
    if (obj != 0) {
        if (obj->f328 != 0) {
            pv->f382 = obj->f328;
            obj->f328 = 0;
        }
        if (obj->f2D8 != 0) {
            if (obj->f2D8->f1A14 != 0)
                local_hero_vehicle_view_mode_us = 2;
        }
        if (obj->f2DC != 0) {
            if (obj->f2DC->f1A14 != 0)
                local_hero_vehicle_view_mode_us = 2;
        }
    }
    if (pv->f382 != 0) {
        Pl_00546B38 *pl = hero_local_get(pv->f382 - 1);
        if (pl != 0 && pl->f2D0 != 0) {
            u32 w[2];
            u32 c;
            u8 *pp = &pl->f19E6;
            if (pl->f19E6 == 0) {
                c = 0;
            } else {
                s32 n = pl->f19E6;
                s32 k = ((u32)pp - n) & 7;
                s32 i;
                u8 *b = (u8 *)w;
                s32 m = n + 1;
                for (i = 0; i < 40; i += 5) {
                    *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
                }
                w[0] ^= (u32)pp;
                w[1] ^= w[0];
                c = w[1];
            }
            if ((c ^ 0x14) != 0) {
                pv->f382 = 0;
                local_hero_vehicle_view_mode_us = 0;
                return;
            }
        }
        local_hero_vehicle_view_mode_us = 2;
    }
}
/* localdecomp:end func_L39_005462A8 */
