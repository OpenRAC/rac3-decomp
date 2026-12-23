#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00390358 (src/levels/shared/L01_0038EB80.c). */
#include "common.h"

/* localdecomp:start func_L01_0038EF90 */
typedef int s128 __attribute__((mode(TI)));
#include "vu0.h"
typedef struct { f32 f[4]; } __attribute__((aligned(16))) Vec_00390358;
__asm__(".extern D_L01_001D7BE0, 4");
extern s32 challenge_current_index_us;
extern s32 level_current_us;
__asm__(".extern D_001D545C, 4");
extern s32 D_001D545C_0038EF90;
__asm__(".extern D_001D545C_0038EF90, 16");
__asm__(".extern D_L01_001DAA74, 4");
extern f32 challenge_mode_bolt_scale_alt_us;
extern u8 hero_us[];
extern u8 item_weapon_rows_us[];
extern u8 weapon_table_l01_us[];
typedef struct { u8 pad[0x6C]; f32 gun; u8 rest[240 - 0x70]; } WeaponTableRow;

extern u8 *ball_touched_mobys_us[];
extern u8 item_xp_us[0x100];
extern u8 player_bolts_us[0x80];
extern u8 story_flags_us[];
extern u8 moby_kill_counts_us[];
extern u8 kill_bolt_pct_table_flagged_us[] __attribute__((section(".sdata")));
extern u8 kill_bolt_pct_table_us[] __attribute__((section(".sdata")));
extern f32 challenge_mode_bolt_scale_by_level_us[];
extern s32 level_custom_gravity_us;
__asm__(".extern D_L01_001D673C, 16");
extern s32 hero_ground_carry_check(void);
void infecto_burst_update_us(u8 *obj) {
    extern void gravity_up(void *, void *);
    extern void vec_reflect(void *, void *, void *);
    extern void func_00388830(void *, void *, f32);
    extern void infecto_burst_start_fx(u8 *obj, f32 *dir1, f32 *dir2);
    extern s32 func_003CF790(void *, s32, f32, void *, void *);
    extern u8 *func_0037E0B8(void *);
    extern s32 func_003BF5E0(void *);
    extern s32 challenge_kill_bolts(void);
    extern s32 moby_bolt_pct(u8 *, s32, s32);
    extern s32 challenge_mode_active(void);
    extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern void moby_set_state(void *, s32, s32);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern s32 func_0037E208(s32, s32);
    extern s32 func_0037E1D8(s32);
    extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern u8 *particle_spawn_bubble_us(void *, void *, f32, f32, s32);
    extern u8 *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern s32 func_00388398(void *);
    extern void func_003BD360(u8 *);
    Vec_00390358 a, c, b;
    u8 *vars = *(u8 **)(obj + 0x68);
    s32 i;
    u8 *p;
    switch (obj[0x20]) {
    case 0: {
        s32 n;
        gravity_up(obj + 0x10, &a);
        vec_reflect(&c, vars, &a);
        func_00388830(&c, &c, 0.033333335f);
        infecto_burst_start_fx(obj, (f32 *)&c, (f32 *)&a);
        n = func_003CF790(obj + 0x10, 0, 5.0f, obj, 0);
        {
            s32 j;
            for (j = 0; j < n; j++) {
                u8 *t;
                u8 *info = func_0037E0B8(ball_touched_mobys_us[j]);
                u8 *hero = hero_us;
                u8 *w = item_weapon_rows_us;
                u8 *stats = item_xp_us;
                f32 k600 = 600.0f;
                s32 h;
                if (info == 0) continue;
                if (ball_touched_mobys_us[j] == 0) continue;
                if (*(u8 **)(ball_touched_mobys_us[j] + 0x24) == 0) continue;
                if ((*(u8 **)(ball_touched_mobys_us[j] + 0x24))[0x46] != 5) continue;
                if (ball_touched_mobys_us[j] == *(u8 **)(hero + 0x25C0)) continue;
                h = *(s16 *)(ball_touched_mobys_us[j] + 0xAA);
                if (h == 0x188A) continue;
                if (h == 0x1886) continue;
                if (func_003BF5E0(ball_touched_mobys_us[j]) != 0) continue;
                t = ball_touched_mobys_us[j];
                info[0x2F] = 1;
                {
                    f32 gun = ((WeaponTableRow *)(w[0x37] * 0xF0 + (s32)weapon_table_l01_us))->gun;
                    *(s32 *)(info + 0x38) = (s32)(gun / *(f32 *)info * k600);
                }
                if (info[0x35] != 0) continue;
                h = *(s16 *)(t + 0xAA);
                if (h == 0x19DF || h == 0x19F1 || h == 0x1BC5 || h == 0x1A18 || h == 0x1A1C ||
                    h == 0x1A1F || h == 0x1A13 || h == 0x1666 || h == 0x1AFD || h == 0x1A0A ||
                    h == 0x16CB || h == 0x1BD9) continue;
                if ((u32)challenge_current_index_us < 0x29) {
                    if (challenge_current_index_us == 9) continue;
                    *(s32 *)(stats + 0xDC) += challenge_kill_bolts();
                } else {
                    s32 q, idx2, r, bt;
                    u8 *t2;
                    if (challenge_current_index_us == 9) continue;
                    { u8 *g = player_bolts_us; q = (*(s32 *)(g + 0x38) + 0x31) / 0x32; }
                    t2 = ball_touched_mobys_us[j];
                    idx2 = (((s32)(*(u16 *)(t2 + 0xB2) << 16)) >> 17) + (D_001D545C_0038EF90 << 10);
                    bt = moby_kill_counts_us[idx2];
                    if ((*(u16 *)(t2 + 0xB2) & 1) ? ((bt >> 4) & 8) : (bt & 8)) {
                        s32 y = *(s16 *)(t2 + 0xB2);
                        r = moby_bolt_pct(kill_bolt_pct_table_flagged_us, *(u16 *)(t2 + 0xB6), y);
                    } else {
                        s32 y = *(s16 *)(t2 + 0xB2);
                        r = moby_bolt_pct(kill_bolt_pct_table_us, *(u16 *)(t2 + 0xB6), y);
                    }
                    r <<= hero[0x28C8];
                    if (challenge_mode_active() != 0) {
                        s32 mm = level_current_us;
                        s32 t = (s32)((f32)r * ((mm == 7 && story_flags_us[0x7B] != 0) ? challenge_mode_bolt_scale_alt_us : challenge_mode_bolt_scale_by_level_us[mm]));
                        r = t;
                    }
                    *(s32 *)(stats + 0xDC) += r + q;
                }
            }
        }
        ball_damage_pushed(obj, obj + 0x10, 0x8000000, 0, 1, 0, 2.5f, 1.0f, 1.0f);
        moby_set_state(obj, 1, -1);
        break;
    }
    case 1: {
        s32 k;
        s32 type = *(s32 *)(vars + 0x18);
        if (type == 69 || type == 65 || type == 60) {
            f32 r = func_0037E250(3.5f, 4.5f);
            u8 *q = fx_ring_spawn_level(obj + 0x10, 5, r, 1.05f);
            if (q != 0) moby_set_colour(q, 0x52, 0xD1, 5);
        }
        for (k = 0; k < 2; k++) {
            f32 sp;
            u8 *hero = hero_us;
            gravity_up(obj + 0x10, &a);
            func_00388830(&a, &a, -1.0f);
            vec_add_ba(&a, obj + 0x10, &a);
            *(s128 *)&b = 0;
            b.f[0] = func_0037E250(-1.1f, 1.1f);
            b.f[1] = func_0037E250(-1.1f, 1.1f);
            b.f[2] = func_0037E250(0.5f, 1.0f);
            c = b;
            func_00388830(&c, &c, func_0037E250(0.00333333365f, 0.010000001f));
            sp = func_0037E250(0.05f, 0.15f);
            p = particle_spawn_bubble_us(&a, &c, sp * 210000.0f, *(f32 *)(hero + 0x88) + 1.0f, (s32)0x8810D162);
            if (p != 0) p[3] = func_0037E1D8(3) ? 0x48 : 0x44;
        }
        if (level_custom_gravity_us == 0 && hero_ground_carry_check() == 0) {
            /* The original branches back on i >= 0 after decrementing from zero.
               RAC2 uses the same one-pass particle loop in src/pal/levels/shared/L00_00390F48.c. */
            i = 0;
            do {
                f32 angle = func_0037E2A8();
                f32 radius = func_0037E250(0.0f, 2.5f);
                f32 size = func_0037E250(0.0f, 1.5f);
                f32 life = func_0037E250(3.0f, 5.0f);
                s32 alpha = func_0037E208(100, 160);
                a.f[0] = func_00388960(angle) * radius;
                a.f[1] = func_00388978(angle) * radius;
                a.f[2] = 0.0f;
                vec_add_ba(&a, &a, obj + 0x10);
                p = particle_spawn_gas_cloud(&a, 0x5005D152, 0x5D152, size, life, alpha);
                if (p != 0) p[3] = func_0037E1D8(3) ? 0x48 : 0x44;
                i--;
            } while (i >= 0);
        }
        if (func_00388398(vars + 0x18) != 0) func_003BD360(obj);
        break;
    }
    }
}
/* localdecomp:end func_L01_0038EF90 */
