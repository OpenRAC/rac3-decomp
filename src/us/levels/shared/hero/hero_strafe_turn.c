#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

typedef int u128_L01_004EA5B0 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x18];
    f32 position;
    u8 pad1[0x380 - 0x1C];
    u128_L01_004EA5B0 vector;
} HeroStateAndType;

typedef struct {
    u8 pad0[0x190];
    u128_L01_004EA5B0 vector;
    f32 position;
    f32 speed;
    u8 pad1[0x143C - 0x1A8];
    f32 previous_speed;
} HeroYawHistory;

/* localdecomp:start func_L01_004EA5B0 */
extern HeroStateAndType camera_transform_us;
extern HeroYawHistory hero_us;
extern void hero_turn_towards(s32, f32, f32, f32);

/* hero_strafe_turn: copies the position and vector from `camera_transform_us` into the hero, calls
 * hero_turn_towards with fixed turn constants, and stores back the resulting speed. */
void hero_strafe_turn_us(void) {
    hero_us.position = camera_transform_us.position;
    hero_us.vector = camera_transform_us.vector;
    hero_us.speed = hero_us.previous_speed;
    hero_turn_towards(0, 0.042f, 0.25f, 0.31997705f);
    hero_us.previous_speed = hero_us.speed;
}
/* localdecomp:end func_L01_004EA5B0 */
