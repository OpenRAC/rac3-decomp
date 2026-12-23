#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L03_003C81D0 (src/levels/shared/L03_003C81D0.c). */
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L03_003C6338 */
typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;
    u8 pad90[0x98 - 0x90];
    f32 f98;
    u8 pad9C[0x238 - 0x9C];
    s32 f238;
    u8 pad23C[0x360 - 0x23C];
    s32 f360;
    u8 pad364[0x1228 - 0x364];
    s32 f1228;
    u8 pad122C[0x1318 - 0x122C];
    s32 f1318;
    u8 pad131C[0x25C0 - 0x131C];
    u8 *moby;
    s32 state;
    u8 pad25C8[0x25E4 - 0x25C8];
    u8 body_kind;
    u8 pad25E5[0x25F8 - 0x25E5];
    s32 f25F8;
    u8 pad25FC[0x2604 - 0x25FC];
    s32 f2604;
    u8 pad2608[0x288C - 0x2608];
    s16 f288C;
    u8 pad288E[0x2920 - 0x288E];
} PhoenixStationHero;
extern PhoenixStationHero hero_us;
extern u8 *hero_pad_us;
extern u8 sound_slots_base_us[];
extern u8 item_weapon_rows_us[];
extern s32 item_ammo_us[];
extern s16 armor_worn_us[];
extern s32 D_L03_00242940[];
extern s32 help_state_phoenix_us[];
extern f32 phoenix_station_stand_offset_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DEEE0, 4");
typedef struct {
    u8 pad0[0x8A];
    u16 max;
    u8 pad8C[0xF0 - 0x8C];
} __attribute__((aligned(16))) R_003C81D0;
extern R_003C81D0 weapon_table_l03_us[];
typedef struct {
    s32 list[4];
    s32 timer;
    s32 f14;
    u8 f18[4];
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
} PhoenixStationVars;

extern void moby_set_state(void *, s32, s32);
extern s32 hero_change_state_us(s32, s32);
extern s32 func_00388398(void *);
extern f32 dist2_xy(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern f32 shield_charger_points_get(void);
extern void shield_charger_clear(void);
extern s32 moby_state_entered(void *);
extern void phoenix_station_hold_hero(void);
extern void phoenix_station_ring_particles_us(u8 *m);
extern void func_003888C8(void *, void *, void *);
extern void hero_move_to(void *, s32, f32);
extern s32 hero_move_to_status(void);
extern void hero_change_to_idle(s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_0037DC58(void);
extern s32 skin_set(s32);
extern void armor_change(s32);
extern void func_0039BEC0_003C6338(s32, s32, s32, s32, s32);
extern void camera_flythrough_reset(s32);
extern void camera_flythrough_start(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

void phoenix_flythrough_station_update_us(u8 *a0) {
    PhoenixStationVars *m = *(PhoenixStationVars **)(a0 + 0x68);
    s32 r;
    s32 t;
    u8 *e;
    s32 idx;
    f32 f;

    switch (a0[0x20]) {
    case 0:
        *(f32 *)(a0 + 0x2C) = *(f32 *)(*(u8 **)(a0 + 0x24) + 0x24) * 1.65f;
        *(f32 *)(a0 + 0x48) = 0.5f;
        m->timer = 0;
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (m->f14 != 0 && hero_us.state != 0x74) {
            m->f14 = 0;
            hero_change_state_us(0, 0);
            hero_us.f25F8 = m->f1C;
            hero_us.f2604 = m->f20;
        }
        if (hero_us.body_kind == 0 && hero_us.f288C == 0 && func_00388398(&m->timer) &&
            help_state_phoenix_us[0] == 0 && help_state_phoenix_us[9] == -1 &&
            dist2_xy(a0 + 0x10, &hero_us.pos) < 1.5f && hero_us.f360 != 0) {
            f = hero_us.f98;
            if (-1.5707964f < f && f < 1.5707964f) {
                message_slot_show(0, 1, 0x8BB, 1, 0, 0, 0);
                if (*(s32 *)(hero_pad_us + 0x1A4) & 0x10) {
                    if (shield_charger_points_get() != 0.0f) {
                        R_003C81D0 t;
                        shield_charger_clear();
                        item_ammo_us[0x16]++;
                        t = weapon_table_l03_us[item_weapon_rows_us[0x16]];
                        if (t.max < item_ammo_us[0x16]) {
                            item_ammo_us[0x16] = t.max;
                        }
                    }
                    moby_set_state(a0, 3, -1);
                }
            }
        }
        break;
    case 2:
        if (moby_state_entered(a0)) {
            *(vu0_v4 *)(&hero_us.pos) = *(vu0_v4 *)(a0 + 0x10);
            hero_us.pos.z += 0.2f;
            hero_change_state_us(0x74, 1);
            m->timer = 0x32;
        }
        ((void (*)(u8 *))phoenix_station_hold_hero)(a0);
        if (func_00388398(&m->timer)) {
            moby_set_state(a0, 3, -1);
        }
        break;
    case 3:
        hero_us.f238 = 0x25;
        if (moby_state_entered(a0)) {
            vu0_v4 v;
            m->f1C = hero_us.f1228;
            m->f20 = hero_us.f1318;
            func_003888C8(&v, phoenix_station_stand_offset_us, a0 + 0xC0);
            vec_add_ab(&v, &v, a0 + 0x10);
            hero_move_to(&v, 0, *(f32 *)(a0 + 0xF8));
        }
        r = hero_move_to_status();
        if (r == 2 && hero_us.moby[0x42] == hero_us.moby[0x43]) {
            hero_us.f2604 = r;
            hero_us.f25F8 = 1;
            moby_set_state(a0, 4, -1);
            break;
        }
        if ((*(u16 *)(a0 + 0x96))++ >= 0x12D) {
            hero_change_to_idle(0);
            hero_us.f25F8 = m->f1C;
            hero_us.f2604 = m->f20;
            moby_set_state(a0, 1, -1);
        } else if (r == 0) {
            hero_us.f25F8 = m->f1C;
            hero_us.f2604 = m->f20;
            moby_set_state(a0, 1, -1);
        }
        break;
    case 4:
        if (moby_state_entered(a0)) {
            hero_change_state_us(0x74, 1);
            if (a0[0x43] != 1) {
                func_003BE4F0(a0, 1, 0, 0);
            }
            a0[0xBC] = 0;
        }
        ((void (*)(u8 *))phoenix_station_hold_hero)(a0);
        if (a0[0x60] & 2) {
            if (a0[0x43] != 2) {
                func_003BE4F0(a0, 2, 0, 0);
            }
            m->f28 = func_0037DC58();
            skin_set(0);
            if (func_0037DC58() != m->f28) {
                armor_change(armor_worn_us[0]);
            }
            ((s32 (*)(s32, s32, s32, s32, s32))func_0039BEC0_003C6338)(5, 1, 3, 0, 0);
            a0[0xBC] = 1;
        } else if ((t = a0[0xBC]) == 1) {
            hero_change_state_us(0x74, 1);
            if (D_L03_00242940[0x768 / 4] != 0) {
                camera_flythrough_reset(m->list[D_L03_00242940[0x768 / 4] - 1]);
                camera_flythrough_start(m->list[D_L03_00242940[0x768 / 4] - 1]);
                D_L03_00242940[0x768 / 4] = 0;
                m->f14 = t;
                if (m->f24 == -1 || *(u8 **)((e = sound_slots_base_us + (m->f24 << 7)) + 0xDC) != a0 || e[0xD0] == 0) {
                    m->f24 = func_0039FE80(4, 4, a0);
                }
                func_0039FE80(5, 0, a0);
                moby_set_state(a0, 5, -1);
            } else {
                if (a0[0x43] != 3) {
                    func_003BE4F0(a0, 3, 0, 0);
                }
                m->f14 = 0;
                if (func_0037DC58() != m->f28) {
                    skin_set(m->f28);
                    armor_change(armor_worn_us[0]);
                }
                moby_set_state(a0, 6, -1);
            }
        }
        break;
    case 5:
        if (moby_state_entered(a0)) {
            armor_change(armor_worn_us[0]);
            m->timer = 0xDC;
        }
        ((void (*)(u8 *))phoenix_station_hold_hero)(a0);
        phoenix_station_ring_particles_us(a0);
        if (func_00388398(&m->timer)) {
            idx = m->f24;
            if (idx != -1 && *(u8 **)((e = sound_slots_base_us + (idx << 7)) + 0xDC) == a0 && e[0xD0] != 0) {
                func_0039FB08(idx);
            }
            m->f24 = -1;
            if (a0[0x43] != 3) {
                func_003BE4F0(a0, 3, 0, 0);
            }
            moby_set_state(a0, 6, -1);
        }
        break;
    case 6:
        ((void (*)(u8 *))phoenix_station_hold_hero)(a0);
        if (a0[0x60] & 2) {
            if (a0[0x43] != 0) {
                func_003BE4F0(a0, 0, 0, 0);
            }
            m->timer = m->f14 ? 240 : 120;
            if (m->f14 == 0) {
                hero_change_state_us(0, 0);
                hero_us.f25F8 = m->f1C;
                hero_us.f2604 = m->f20;
            }
            moby_set_state(a0, 1, -1);
        }
        break;
    }
    if (a0[0x31] != 0) {
        moby_colour_pulse(a0, m->f18, 0x7FA0A0A0, 0x7F505050, 0.139626354f);
    }
}
/* localdecomp:end func_L03_003C6338 */
