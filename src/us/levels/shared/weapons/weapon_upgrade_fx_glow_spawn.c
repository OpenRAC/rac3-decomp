#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00391BD0 (src/levels/shared/L01_003916E8.c). */
#include "common.h"
extern u8 weapon_table_l01_us[];
extern u8 hero_us[];
extern u8 item_weapon_rows_us[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_003907A0 */
#include "vu0.h"
typedef int Q_00391BD0 __attribute__((mode(TI)));
typedef struct {
    Q_00391BD0 pos, vel;
    f32 f20, f24, f28, f2C;
    s32 f30, f34, color, life, start;
    u8 *owner;
    s32 f48, f4C;
} WeaponUpgradeGlow;
extern WeaponUpgradeGlow weapon_upgrade_fx_glows_us[];
extern u8 hero_us[];
extern u8 item_weapon_rows_us[];
extern u8 weapon_table_l01_us[];
void weapon_upgrade_fx_glow_spawn_us(u8 *obj, Q_00391BD0 *pos, s32 kind)
{
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern f32 func_0037E2A8(void);
    extern f32 rand_range_signed(f32, f32);
    s32 *vars = *(s32 **)(obj + 0x68);
    u8 *base = (u8 *)weapon_upgrade_fx_glows_us;
    u8 *hero = hero_us;
    u8 *map = item_weapon_rows_us;
    u8 *weapons = weapon_table_l01_us;
    s32 i;
    WeaponUpgradeGlow *p;
    for (i = 0; i < 128; ++i) {
        p = (WeaponUpgradeGlow *)(i * 80 + base);
        if (p->owner == 0) {
            p->owner = obj;
            p->f30 = kind;
            p->pos = *pos;
            qzero(&p->vel);
            {
                u8 type = weapons[*(u8 *)(*(s32 *)(hero + 0x1228) + (s32)map) * 240 + 1];
                if (type == 1) p->color = 0x601010;
                else if (type == 2) p->color = 0x204060;
                else if (type == 3) p->color = 0x101060;
                else p->color = 0x601010;
            }
            p->f20 = func_0037E250(0.1f, 0.2f);
            p->f24 = func_0037E250(0.3f, 0.4f);
            p->life = (func_0037E208(25, 40));
            p->start = p->life;
            p->f2C = func_0037E2A8();
            p->f28 = rand_range_signed(180.0f, 360.0f) * 0.017453292f * 0.0166666675f;
            ++*vars;
            break;
        }
    }
}
/* localdecomp:end func_L01_003907A0 */
