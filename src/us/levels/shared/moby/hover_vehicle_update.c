#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_003CB7B0 (src/levels/shared/L09_003CB6C0.c): h12E threshold 120 against PAL's 100 (60 Hz) */
/* localdecomp:start func_L09_003C9D18 */
#include "vu0.h"

typedef int Q_003C9D18 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x10];
    f32 f24;
    u8 pad28[0x1C];
    u16 h44;
    u8 b46;
} HoverVehicleMobyClass;
typedef struct {
    u8 pad0[0xC0];
    Q_003C9D18 qC0;
    u8 padD0[0x10];
    Q_003C9D18 qE0;
    Q_003C9D18 qF0;
    void *p100;
    u8 pad104[0x20];
    s16 h124;
    u8 pad126[4];
    s16 h12A;
    u8 pad12C[2];
    s16 h12E;
    u8 pad130[8];
    f32 f138;
} HoverVehicleMotion;
typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x3E];
} HoverVehicleJointLayer;
typedef struct HoverVehiclePvars {
    f32 *p0;
    u8 pad4[0x2C];
    f32 f30;
    s16 h34;
    u8 pad36[8];
    u8 b3E;
    u8 pad3F;
    f32 f40;
    u8 pad44[0x1E];
    u8 b62;
    u8 pad63[0x16D];
    s32 w1D0;
    u8 pad1D4[0xA];
    u8 b1DE;
    u8 b1DF;
    HoverVehicleJointLayer slots[17];
    u8 pad620[0x30];
    f32 f650;
    f32 f654;
    f32 f658;
    u8 pad65C[0x74];
    HoverVehicleMotion *p6D0;
    u8 pad6D4[8];
    f32 f6DC;
    u8 pad6E0[0x30];
    u16 h710;
    u8 pad712[3];
    u8 b715;
    u8 pad716[0xA];
    void *p720;
    u8 pad724[0x34];
    s32 w758;
    s32 w75C;
    s16 h760;
    s16 h762;
    s32 w764[5];
    s32 w778;
    s32 w77C;
    s32 w780;
    s32 w784;
    s32 w788;
    u8 pad78C[4];
    s32 w790[4];
    u8 pad7A0[0x14];
    s32 w7B4[7];
    s32 w7D0;
} HoverVehiclePvars;
typedef struct HoverVehicleMoby {
    u8 pad0[0x10];
    f32 pos[4] __attribute__((aligned(16)));
    u8 b20;
    u8 pad21[3];
    HoverVehicleMobyClass *p24;
    u8 pad28[4];
    f32 f2C;
    u8 b30;
    u8 b31;
    s16 h32;
    u16 h34;
    u8 pad36[0x32];
    HoverVehiclePvars *sub;
    u8 pad6C[3];
    u8 b6F;
    u8 pad70[0x26];
    s16 h96;
    s32 w98;
    u8 pad9C[0x20];
    u8 bBC;
    u8 padBD[0x33];
    Q_003C9D18 qF0;
} HoverVehicleMoby;

extern HoverVehicleMoby *moby_array_base_tyhrranosis_us;
extern s32 D_L09_001D6694;
extern u8 annihilation_alt_scale_flag_us __attribute__((section(".data")));
extern f32 annihilation_alt_health_scale_us;
extern f32 challenge_health_scale_by_level_us[];
extern f32 hover_vehicle_max_health_us;
extern f32 hover_vehicle_max_health_level18_us;
extern HoverVehicleMotion hover_vehicle_motion_low_us[];
extern HoverVehicleMotion hover_vehicle_motion_high_us[];
extern u8 D_L09_002BB3A0[];
extern u8 D_L09_002BB42C[];
extern s32 hero_state_us[];
extern u8 camera_transform_tyhrranosis_us[];
extern struct { u8 pad[0x1A4]; u32 w1A4; } *hero_pad_us;

extern s32 level_chunk_is_current_at(void *);
extern void func_003BD360(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 challenge_mode_active(void);
extern void moby_set_state(u8 *, s32, s32);
extern void func_00388440(void *, s32, s32);
extern void hover_vehicle_reset(u8 *);
extern void moby_align_to_ground(u8 *);
extern void joint_layer_hook(void *, s32, void *);
extern void (**class_vtable_get_kind0(s32, s32))(void *);
extern void hover_vehicle_gunner_anim_update_us(void *);
extern void hover_vehicle_seat_hero(u8 *);
extern void hover_vehicle_physics_update_us(void *);
extern void hover_vehicle_parts_update_us(void *);
extern void hover_vehicle_driver_fire_us(void *);
extern void hover_vehicle_dismount_hero_us(u8 *);
extern void hover_vehicle_try_mount(u8 *);
extern void hero_death_done_us(void);
extern void hover_vehicle_auto_turret_update_us(void *);
extern void hover_vehicle_damage_update_us(void *);
extern void skill_point_award(s32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);

extern s32 level_current_us;
extern void hover_vehicle_sounds(void *);

void hover_vehicle_update(HoverVehicleMoby *self) {
    HoverVehiclePvars *s;
    HoverVehicleMotion *o;
    HoverVehicleMoby *m;
    f32 k;
    s32 i;
    s32 j;
    s32 n;
    s32 v;
    void (**fp)(void *);

    if (level_chunk_is_current_at(self->pos) == 0) {
        return;
    }
    s = self->sub;
    if (s->b62 == 1) {
        func_003BD360(self);
        return;
    }
    if (D_L09_001D6694 == 2) {
        if ((*(u8 *)&self->h34 ^ 1) & 1) {
            self->w98 = 0;
            self->h34 = (self->h34 | 0x41) & ~0x1000;
            moby_sounds_stop(self, 1);
            s->w7D0 = 1;
        }
    } else if (s->w7D0 != 0) {
        self->h34 &= ~0x41;
        self->h34 |= self->p24->h44 & 0x1000;
        self->w98 = self->p24->w10;
        s->w7D0 = 0;
    }
    o = s->p6D0;
    switch (self->b20) {
    case 0:
        for (i = 0; i < 7; i++) {
            if (s->w7B4[i] != -1) {
                HoverVehicleMoby *q = &moby_array_base_tyhrranosis_us[s->w7B4[i]];
                q->w98 = 0;
                q->h34 |= 0x41;
            }
        }
        self->p24->b46 = 13;
        s->p0 = &self->sub->f30;
        self->h34 |= 0x5020;
        k = 1.0f;
        if (challenge_mode_active()) {
            v = level_current_us;
            if (v == 7 && annihilation_alt_scale_flag_us != 0) {
                k = annihilation_alt_health_scale_us;
            } else {
                k = challenge_health_scale_by_level_us[v];
            }
        }
        if (level_current_us == 0x12) {
            s->f30 = hover_vehicle_max_health_level18_us * k;
            s->h34 = s->f30;
        } else if (level_current_us == 0x14) {
            s->f30 = 200.0f * k;
            s->h34 = s->f30;
        } else {
            s->f30 = hover_vehicle_max_health_us * k;
            s->h34 = s->f30;
        }
        s->b3E = 3;
        s->f40 = 0.95f;
        self->h32 = 0x1FF;
        self->b30 = 0xFF;
        if (s->w758 != -1) {
            m = &moby_array_base_tyhrranosis_us[s->w758];
            moby_set_state((u8 *)m, 1, -1);
            m->h34 |= 0x100;
            m->f2C = m->p24->f24 * 0.78f;
        }
        if (self->pos[2] < 600.0f) {
            func_00388440(hover_vehicle_motion_low_us, 0, 0x140);
            s->p6D0 = hover_vehicle_motion_low_us;
        } else {
            func_00388440(hover_vehicle_motion_high_us, 0, 0x140);
            s->p6D0 = hover_vehicle_motion_high_us;
        }
        s->p6D0->h124 = 0;
        s->p6D0->p100 = self;
        s->h760 = 0;
        s->w764[0] = 0;
        s->w764[1] = 0;
        s->w764[2] = 0;
        s->w764[3] = 0;
        s->w764[4] = 0;
        s->h762 = 0;
        s->w778 = -1;
        s->w77C = -1;
        s->w780 = -1;
        s->w784 = -1;
        s->w788 = 2;
        for (n = 3; n >= 0; n--) {
            s->w790[n] = 0;
        }
        s->w75C = 0;
        s->f6DC = self->pos[2];
        if (level_current_us == 0x15CC || level_current_us == 0xBC2 || level_current_us == 0x18) {
            s->b715 = 0;
            s->p720 = D_L09_002BB3A0;
        } else {
            s->b715 = 1;
            s->p720 = D_L09_002BB42C;
        }
        hover_vehicle_reset((u8 *)self);
        moby_align_to_ground((u8 *)self);
        s->p6D0->qE0 = *(Q_003C9D18 *)self->pos;
        s->p6D0->qF0 = self->qF0;
        self->f2C = self->p24->f24 * 0.75f;
        for (j = 0; j < 17; j++) {
            if ((s->slots + j)->b1 == 0) {
                joint_layer_hook(self, j, s->slots + j);
            }
        }
        if (s->w1D0 > 0) {
            fp = class_vtable_get_kind0(0x19E1, 0x6C);
            s->w1D0 = -1;
            s->b1DE = 5;
            s->b1DF = 0;
            (*fp)(self);
        } else {
            if (s->w758 != -1) {
                hover_vehicle_gunner_anim_update_us(self);
            }
            moby_set_state((u8 *)self, 1, -1);
        }
        break;
    case 2:
        hover_vehicle_seat_hero((u8 *)self);
        hover_vehicle_physics_update_us(self);
        hover_vehicle_parts_update_us(self);
        if (s->w758 == -1) {
            hover_vehicle_driver_fire_us(self);
        }
        if (hero_pad_us->w1A4 & 0x10) {
            hover_vehicle_dismount_hero_us((u8 *)self);
        }
        break;
    case 3:
        if (__builtin_fabsf(s->p6D0->f138) < 0.001f && __builtin_fabsf(s->f650) < 0.001f
            && __builtin_fabsf(s->f654) < 0.001f && __builtin_fabsf(s->f658) < 0.001f) {
            o->f138 = 0.0f;
            qzero(&o->qC0);
            moby_set_state((u8 *)self, 1, -1);
        } else {
            hover_vehicle_physics_update_us(self);
            hover_vehicle_parts_update_us(self);
        }
    case 1:
        hover_vehicle_try_mount((u8 *)self);
        break;
    case 4:
        if (self->bBC == 0) {
            if (hero_state_us[0] == 0x31) {
                hover_vehicle_dismount_hero_us((u8 *)self);
                hero_death_done_us();
            }
            moby_set_state((u8 *)self, 1, -1);
            if (s->w758 != -1) {
                HoverVehicleMoby *q = &moby_array_base_tyhrranosis_us[s->w758];
                q->h34 &= ~0x41;
                q->h34 |= q->p24->h44 & 0x1000;
                q->w98 = q->p24->w10;
            }
        }
        break;
    }
    if (s->w758 != -1) {
        if (s->h710 & 4) {
            hover_vehicle_auto_turret_update_us(self);
        }
        hover_vehicle_gunner_anim_update_us(self);
    }
    hover_vehicle_damage_update_us(self);
    self->h96++;
    if (s->p6D0 != 0) {
        if (s->p6D0->h12A != 0) {
            s->p6D0->h12E = s->p6D0->h12A;
        }
        if (level_current_us == 0x12 && s->p6D0->h12A == 0 && s->p6D0->h12E > 120) {
            skill_point_award(0);
        }
    }
    if (self->b31 != 0) {
        if (vec_distance_squared(camera_transform_tyhrranosis_us, self->pos) < 484.0f) {
            moby_ground_probe(self);
            self->b6F = 20;
        }
    }
    hover_vehicle_sounds(self);
}
/* localdecomp:end func_L09_003C9D18 */
