#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/hero.h"
#include "common.h"
extern u8 weapon_table_l01_us[];
extern struct Hero hero_us;
extern u8 item_weapon_rows_us[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"


/* localdecomp:start func_L01_003907A0 */
#include "vu0.h"
typedef struct {
    vu0_q pos, vel;
    f32 unk_20, unk_24, unk_28, angle;
    s32 kind, unk_34, color, life, start;
    u8 *owner;
    s32 unk_48, unk_4C;
} WeaponUpgradeGlow;
extern WeaponUpgradeGlow weapon_upgrade_fx_glows_us[];
/* Adds a glow at pos in the first free of 128 slots, with starting opacity kind, a color from the
   weapon's type, random sizes, spin and lifetime, and counts it in the moby's vars. */
void weapon_upgrade_fx_glow_spawn_us(struct Moby *obj, vu0_q *pos, s32 kind)
{
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern f32 rand_angle_us(void);
    extern f32 rand_range_signed_us(f32, f32);
    struct WeaponUpgradeFxVars *vars = obj->pvar;
    u8 *base = (u8 *)weapon_upgrade_fx_glows_us;
    struct Hero *hero = &hero_us;
    u8 *map = item_weapon_rows_us;
    u8 *weapons = weapon_table_l01_us;
    s32 i;
    WeaponUpgradeGlow *p;
    for (i = 0; i < 128; ++i) {
        p = (WeaponUpgradeGlow *)(i * 80 + base);
        if (p->owner == 0) {
            p->owner = obj;
            p->kind = kind;
            p->pos = *pos;
            qzero(&p->vel);
            {
                u8 type = weapons[*(u8 *)(hero->item_slots[0].item + (s32)map) * 240 + 1];
                if (type == 1) p->color = 0x601010;
                else if (type == 2) p->color = 0x204060;
                else if (type == 3) p->color = 0x101060;
                else p->color = 0x601010;
            }
            p->unk_20 = rand_range_us(0.1f, 0.2f);
            p->unk_24 = rand_range_us(0.3f, 0.4f);
            p->life = (rand_int_us(25, 40));
            p->start = p->life;
            p->angle = rand_angle_us();
            p->unk_28 = rand_range_signed_us(180.0f, 360.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
            ++vars->timer2;
            break;
        }
    }
}
/* localdecomp:end func_L01_003907A0 */
