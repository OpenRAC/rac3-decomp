#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003DF1B0 (src/levels/shared/L01_003D9510.c). */
#include "common.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad[0x6C]; f32 scale; u8 pad70[0x80]; } Row_003DD9C8;
extern u8 item_weapon_rows_us[];
extern s32 func_00388398(void *);
extern void func_003886E8(void *, void *, f32);
extern void draw_callback2_add(void (*)(u8 *), void *);
#include "vu0.h"
extern u8 item_weapon_rows_us[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
extern Row_003DD9C8 weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern void func_003886E8(void *, void *, f32);
extern void death_list_add(void *, s32, void *);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern void damage_queue(void *, void *);
extern void damage_record_state_set(void);
extern u8 *func_0037E0B8(void);
extern u8 *func_0037E0B8(void);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_003DD558 */
extern vu0_v4 camera_forward_us;
extern s32 D_L01_001DF58C;
__asm__(".extern D_L01_001DF58C, 4");
extern u8 item_weapon_rows_us[];
extern u8 ryno_sun_rays_us[];
typedef struct {
    u8 p0[0x25C0];
    u8 *camera;            /* 0x25C0 */
} Game_003DF1B0;
extern Game_003DF1B0 hero_us;
typedef struct {
    u128_t velocity;
    u8 pad[0x10];
    s32 flags;
    u8 rest[0xC];
} Damage_003DF1B0;
typedef struct { u8 p0[0x20]; s32 owner; u8 p24[0x2C]; } Spark_003DF1B0;
static __inline__ Row_003DD9C8 *row_003DF1B0(void) {
    return &weapon_table_l01_us[item_weapon_rows_us[0x97]];
}
void ryno_sun_update_us(u8 *obj) {
    extern void draw_callback2_add(void (*)(u8 *), void *);
    extern void ryno_sun_rays_draw(u8 *);
    extern s32 func_00388398(void *);
    extern void draw_callback_add(void (*)(u8 *), void *);
    extern void ryno_sun_flash_draw(u8 *);
    extern void func_00388468(void *, s32);
    extern void ReleaseDeadOrExpiredSlots(void *);
    extern u8 *gun_aim_target(void *, void *, s32 *, f32, f32, f32, f32, void *, s32, s32, f32, s32, void *, s32, s32, s32);
    extern u8 *func_0037E0B8(void);
    extern void func_003886E8(void *, void *, f32);
    extern void damage_info_fill_unpushed(void *, void *, s32, f32);
    extern void damage_queue(void *, void *);
    extern void class_sound_play(s32, s32, void *, s32);
    extern void death_list_add(void *, s32, void *);
    extern void damage_record_state_set(void);
    extern void func_003BD360(u8 *);
    u8 *vars = *(u8 **)(obj + 0x68);
    vu0_v4 direction;
    u8 *objects[32];
    Damage_003DF1B0 damage;
    s32 count;
    s32 i;
    s32 start;
    start = 0;
    if (obj[0x20] != 1) draw_callback2_add(ryno_sun_rays_draw, obj);
    if (obj[0x20] == 1) {
        if (func_00388398(vars + 0x10)) {
            obj[0x20] = 5;
            *(s32 *)(vars + 4) = (D_L01_001DF58C);
        }
    } else if (obj[0x20] == 5) {
        if (func_00388398(vars + 8)) {
            obj[0x20] = 3;
            *(s32 *)(vars + 8) = 64;
        } else draw_callback_add(ryno_sun_flash_draw, obj);
    } else if (obj[0x20] == 3) {
        {
            vu0_v4 *d = &direction;
            *d = camera_forward_us;
        }
        func_00388468(objects, 128);
        ReleaseDeadOrExpiredSlots(obj);
        gun_aim_target(obj + 0x10, &direction, &count, 4.71238899230957f, 1.3962633609771729f, 60.0f, 0.0f, objects, 32, 0, 0.0f, 0, 0, 1, -1, 0);
        for (i = 0; i < count; i++) {
            u8 *state = ((u8 *(*)(void *))func_0037E0B8)(objects[i]);
            if (objects[i] != 0 && *(u8 **)(objects[i] + 0x24) != 0
                && (*(u8 **)(objects[i] + 0x24))[0x46] == 5 && state != 0 && state[0xE] != 3) {
                if (*(f32 *)state > row_003DF1B0()->scale) {
                    damage.flags = 1;
                    func_003886E8(&damage.velocity, obj + 0xD0, -1.0f);
                    ((f32 *)&damage.velocity)[3] = 5627.925f;
                    damage_info_fill_unpushed(&damage, objects[i], 0x110000, row_003DF1B0()->scale);
                    damage_queue(objects[i], &damage);
                } else {
                    class_sound_play(2, 0, hero_us.camera, 500);
                    death_list_add(objects[i], 4, damage_record_state_set);
                }
            } else if (objects[i] != 0 && *(u8 **)(objects[i] + 0x24) != 0
                       && (*(u8 **)(objects[i] + 0x24))[0x46] == 5 && state != 0 && state[0xE] == 3) {
                damage.flags = 1;
                func_003886E8(&damage.velocity, obj + 0xD0, -1.0f);
                ((f32 *)&damage.velocity)[3] = 5627.925f;
                damage_info_fill_unpushed(&damage, objects[i], 0x110000, row_003DF1B0()->scale);
                damage_queue(objects[i], &damage);
            }
        }
        {
            s32 n;
            for (n = start; n < 24; n++) {
                ((Spark_003DF1B0 *)ryno_sun_rays_us)[n].owner = 0;
            }
        }
        func_003BD360(obj);
    }
}
/* localdecomp:end func_L01_003DD558 */
