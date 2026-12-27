#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

extern struct GameCamera mp_game_cameras_us[];
#include "vu0.h"
#include "structs/camera.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_005462A8 */
typedef struct HoverVehicleMoby {
    u8 pad0[0x10];
    u8 pos[8];
    f32 unk_18;
    u8 pad1[0x23 - 0x1C];
    u8 opacity;
    struct MpHoverVehicleMobysPclass *pclass;
    u8 pad2[0x30 - 0x28];
    u8 update_dist;
    u8 in_view;
    s16 f32;
    u16 flags;
    u8 pad3[0x68 - 0x36];
    struct MpHoverVehicleMobysUnk68 *pv;
    u8 pad4[0x6F - 0x6C];
    u8 shadow_range;
    u8 pad5[0x90 - 0x70];
    HoverVehicleRecord *unk_90;
    u8 pad6[0x95 - 0x94];
    u8 state;
    u8 pad7[0x98 - 0x96];
    s32 collision;
    u8 pad8[0xBC - 0x9C];
    u8 unk_BC;
    u8 pad9;
    u8 pending_flags;
} HoverVehicleMoby;

extern u8 *mp_moby_instances_us;
extern HoverVehicleMoby *mp_hover_vehicle_mobys_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFD0, 4");
extern HoverVehicleMoby *D_L39_0024AFD0_005462A8[] __attribute__((section(".sdata")));
extern s32 local_hero_vehicle_view_mode_us;
extern u8 hero_value_decode_table_us[];
__asm__(".extern D_001D5F30_sda_005462A8, 4");
extern struct MpMatchSettings *D_001D5F30_sda_005462A8;

extern void moby_remove_us(void *);
extern void position_snap_to_ground(void *, void *, f32);
extern void vehicle_class_register(s32, void *, void *, void *, void *, void *, void *, void *);
extern HoverVehicleRecord *vehicle_create_us(s32, void *, u32, s32, s32, f32);
extern void autoaim_table_add(void *, s32);
extern void hover_vehicle_init_pvars_us(void *);
extern void camera_end_current(s32, s32);
extern void hover_vehicle_sound_update(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern HoverPlayer *hero_local_get_us(s32);
extern void mp_hover_vehicle_reset();
extern void hover_vehicle_move();
extern void hover_vehicle_sync_us();
extern void func_L01_00420360_005462A8();
extern void hover_vehicle_animate();
extern void hover_vehicle_gunner_update_us();
extern void hover_vehicle_shake_occupants_us();

/* Main update of a vehicle moby: on the first frame creates its vehicle record, registers the
   class callbacks and initializes the pvars; afterwards releases the gunner camera when the seat
   empties, updates the sounds and tracks its occupants. */
void hover_l39_vehicle_update_us(HoverVehicleMoby *self)
{
    struct MpHoverVehicleMobysUnk68 *pv = self->pv;
    HoverVehicleRecord *obj;
    s32 v;

    if (pv->unk_62 == 1) {
        moby_remove_us(self);
        return;
    }
    obj = (HoverVehicleRecord *)pv->unk_384;
    switch (self->state) {
    case 0: {
        u8 *mobys = mp_moby_instances_us;
        s32 i;
        for (i = 0; i < 18; i++) {
            v = pv->unk_308[i];
            if (v != -1) {
                HoverVehicleMoby *m = (HoverVehicleMoby *)(mobys + (v << 8));
                m->collision = 0;
                m->flags |= 0x41;
            }
        }
        self->f32 = 0x1FF;
        self->update_dist = 0xFF;
        if (mp_hover_vehicle_mobys_us[0] == 0)
            mp_hover_vehicle_mobys_us[0] = self;
        else if (D_L39_0024AFD0_005462A8[1] == 0)
            D_L39_0024AFD0_005462A8[1] = self;
        position_snap_to_ground(self, self->pos, 2.5f);
        self->unk_18 += 1.0f;
        pv->unk_00 = pv->unk_30;
        self->flags |= 0x5820;
        self->pclass->unk_46 = 5;
        vehicle_class_register(1, mp_hover_vehicle_reset, hover_vehicle_move, hover_vehicle_sync_us, func_L01_00420360_005462A8, hover_vehicle_animate, hover_vehicle_gunner_update_us, hover_vehicle_shake_occupants_us);
        self->unk_90 = *(HoverVehicleRecord **)&pv->unk_384 = vehicle_create_us(1, self, 0xFFFFFFFF, 3600, 0x8000000, 2.5f);
        self->pending_flags &= 0xE7;
        autoaim_table_add(self, -1);
        hover_vehicle_init_pvars_us(self);
        if (pv->unk_3D0 != 0) {
            if (D_001D5F30_sda_005462A8->options.vehicles[1] == 0)
                pv->unk_3D0 = 0;
        }
        if (pv->unk_3D0 == 0)
            self->unk_BC = 8;
        pv->unk_431 = pv->unk_430 = pv->unk_432 = -1;
        pv->unk_433 = -1;
        pv->unk_434 = 2;
        pv->unk_438 = 0;
        pv->unk_382 = 0;
        break;
    }
    case 2:
        if (obj->unk_2DC == 0 && pv->player >= 0) {
            local_hero_vehicle_view_mode_us = 0;
            camera_end_current(pv->player, 0);
            self->opacity = 0x80;
            self->flags &= 0xF7FF;
            pv->player = -1;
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
    if (self->unk_BC != 10 && self->in_view != 0) {
        if (vec_distance_squared(mp_game_cameras_us, self->pos) < 484.0f) {
            moby_ground_probe(self);
            self->shadow_range = 20;
        }
    }
    if (obj != 0) {
        if (obj->unk_328 != 0) {
            pv->unk_382 = obj->unk_328;
            obj->unk_328 = 0;
        }
        if (obj->unk_2D8 != 0) {
            if (obj->unk_2D8->unk_1A14 != 0)
                local_hero_vehicle_view_mode_us = 2;
        }
        if (obj->unk_2DC != 0) {
            if (obj->unk_2DC->unk_1A14 != 0)
                local_hero_vehicle_view_mode_us = 2;
        }
    }
    if (pv->unk_382 != 0) {
        HoverPlayer *pl = hero_local_get_us(pv->unk_382 - 1);
        if (pl != 0 && pl->unk_2D0 != 0) {
            u32 w[2];
            u32 c;
            u8 *pp = &pl->unk_19E6;
            if (pl->unk_19E6 == 0) {
                c = 0;
            } else {
                s32 n = pl->unk_19E6;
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
                pv->unk_382 = 0;
                local_hero_vehicle_view_mode_us = 0;
                return;
            }
        }
        local_hero_vehicle_view_mode_us = 2;
    }
}
/* localdecomp:end func_L39_005462A8 */
