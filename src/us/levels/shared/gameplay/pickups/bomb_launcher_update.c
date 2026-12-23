#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_002FCDC0 (src/levels/shared/L01_002F7800.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef int Q_002F98F8 __attribute__((mode(TI)));
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
extern u8 *hero_pad_us;

/* localdecomp:start func_L01_002FCD98 */
typedef struct { s32 a, b, c; } BombLauncherAimParams;
typedef struct {
    u8 pad0[0x1210];
    s32 buttons;        /* 0x1210 */
    u8 pad1214[0xC];
    s32 health;         /* 0x1220 */
    u8 pad1224[0x25C4 - 0x1224];
    s32 state;          /* 0x25C4 */
    u8 pad25C8[0x25ED - 0x25C8];
    u8 busy;            /* 0x25ED */
    u8 pad25EE[0x28BC - 0x25EE];
    s32 timer;          /* 0x28BC */
} BombLauncherHeroView;
extern BombLauncherAimParams D_L01_001DC460_002FCD98;
extern BombLauncherHeroView hero_us;
extern void func_003BDA38(void *, s32, void *);
extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
extern void lob_velocity(void *, void *, void *, f32, f32, f32, f32, s32);
extern s32 throw_landing_find_us(f32, void *, void *, void *, void *, void *, s32, s32);
extern s32 ammo_use(s32, s32);
extern void hero_fire_anim_us(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void hero_fire_stop(void);
extern void draw_callback_add(void (*)(u8 *), u8 *);
extern void bomb_launcher_marker_draw(u8 *);
extern u8 *bomb_spawn_us(Q_002F98F8 *, Q_002F98F8 *);
extern s32 func_00388398(s32 *);
void bomb_launcher_update_us(u8 *self) {
    Q_002F98F8 position[1];
    BombLauncherAimParams params;
    Q_002F98F8 origin[1];
    Q_002F98F8 *origin_ptr;
    Q_002F98F8 hit[1];
    u8 *vars = *(u8 **)(self + 0x68);
    u8 *ref;
    BombLauncherHeroView *hero;
    u8 *target;
    f32 distance;
    s32 allowed;

    func_003BDA38(self, 0, position);
    ref = (u8 *)&hero_us + 0x6F0;
    params = D_L01_001DC460_002FCD98;
    target = gun_aim_target(self + 0x10, ref, 0.39269909262657166f, 0.7853981852531433f, 11.100000381469727f,
                               hit, 0, 0, 0, 0.0f, 0.0f, 0, &params, 1, -1, 0);
    hero = &hero_us;
    origin_ptr = origin;
    distance = 10.0f;
    if (hero->state == 29) distance = 11.0f;
    allowed = 1;
    lob_velocity(origin_ptr, position, target, 1.5f, distance, 0.166666672f, 0.00305555575f, 0);
    *(s32 *)(vars + 0x24) = throw_landing_find_us(0.00305555575f, position, origin_ptr, vars, vars + 0x10, self, 0, 0);
    if (hero->state == 29) {
        if (func_00388398(&hero->timer) == 0) allowed = 0;
    } else {
        hero->timer = 40;
    }
    switch (self[0x20]) {
    case 0:
        self[0x20] = 1;
        *(s32 *)(vars + 0x24) = 0;
    case 1:
        if ((*(s32 *)(hero_pad_us + 0x1A0) & hero_us.buttons) && hero_us.busy == 0
            && hero_us.health >= 23 && allowed) {
            if (ammo_use(-1, 1)) {
                hero_fire_anim_us(-1);
                self[0x20] = 2;
                *(s32 *)(vars + 0x20) = 20;
            } else if (*(s32 *)(hero_pad_us + 0x1A4) & hero_us.buttons) {
                func_0039FE80(2, 0, self);
            }
        }
        break;
    case 2:
        if (func_00388398((s32 *)(vars + 0x20))) {
            u8 *m = bomb_spawn_us(position, origin_ptr);
            *(u8 **)(m + 0xB8) = self;
            hero_fire_stop();
            self[0x20] = 3;
            *(s32 *)(vars + 0x20) = 10;
        }
        break;
    case 3:
        if (func_00388398((s32 *)(vars + 0x20)) != 0) self[0x20] = 1;
        break;
    }
    draw_callback_add(bomb_launcher_marker_draw, self);
}
/* localdecomp:end func_L01_002FCD98 */
