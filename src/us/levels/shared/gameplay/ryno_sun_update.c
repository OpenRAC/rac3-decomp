#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
extern u8 item_weapon_rows_us[];
extern s32 timer_tick_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void draw_callback2_add(void (*)(u8 *), void *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
extern struct WeaponRow weapon_table_l01_us[];
extern void death_list_add(void *, s32, void *);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern void damage_queue(void *, void *);
extern void damage_record_state_set(void);
extern u8 *moby_damage_record_us(void);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L01_003DD558 */
extern vu0_v4 camera_forward_us;
extern s32 D_L01_001DF58C;
__asm__(".extern D_L01_001DF58C, 4");
extern u8 ryno_sun_rays_us[];
extern struct Hero hero_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ u8 *unk_24;
} RynoSunUpdateObjects;

/* Returns the weapon table row for the current level of weapon item 0x97. */
static __inline__ struct WeaponRow *row_003DF1B0(void) {
    return &weapon_table_l01_us[item_weapon_rows_us[0x97]];
}
/* Update of the RY3NO's sun: draws its rays, flashes the screen, then damages every enemy it can
   find within 60 units (those it would kill are marked rather than damaged), frees the rays and
   removes itself. */
void ryno_sun_update_us(struct Moby *obj) {
    extern void draw_callback2_add(void (*)(u8 *), void *);
    extern void ryno_sun_rays_draw(u8 *);
    extern s32 timer_tick_us(void *);
    extern void draw_callback_add(void (*)(u8 *), void *);
    extern void ryno_sun_flash_draw(u8 *);
    extern void zero_qwords_us(void *, s32);
    extern void ReleaseDeadOrExpiredSlots(void *);
    extern u8 *gun_aim_target(void *, void *, s32 *, f32, f32, f32, f32, void *, s32, s32, f32, s32, void *, s32, s32, s32);
    extern u8 *moby_damage_record_us(void);
    extern void vec_scale_us(void *, void *, f32);
    extern void damage_info_fill_unpushed(void *, void *, s32, f32);
    extern void damage_queue(void *, void *);
    extern void class_sound_play(s32, s32, void *, s32);
    extern void death_list_add(void *, s32, void *);
    extern void damage_record_state_set(void);
    extern void moby_remove_us(struct Moby *);
    struct RynoSunVars *vars = obj->pvar;
    vu0_v4 direction;
    u8 *objects[32];
    RynoSunUpdateDamage damage;
    s32 count;
    s32 i;
    s32 start;
    start = 0;
    if (obj->state != 1) draw_callback2_add(ryno_sun_rays_draw, obj);
    if (obj->state == 1) {
        if (timer_tick_us(&vars->timer_10)) {
            obj->state = 5;
            vars->unk_04 = (D_L01_001DF58C);
        }
    } else if (obj->state == 5) {
        if (timer_tick_us(&vars->timer_8)) {
            obj->state = 3;
            vars->timer_8 = 64;
        } else draw_callback_add(ryno_sun_flash_draw, obj);
    } else if (obj->state == 3) {
        {
            vu0_v4 *d = &direction;
            *d = camera_forward_us;
        }
        zero_qwords_us(objects, 128);
        ReleaseDeadOrExpiredSlots(obj);
        gun_aim_target(&obj->position, &direction, &count, 4.71238899230957f, 1.3962633609771729f, 60.0f, 0.0f, objects, 32, 0, 0.0f, 0, 0, 1, -1, 0);
        for (i = 0; i < count; i++) {
            u8 *state = ((u8 *(*)(void *))moby_damage_record_us)(objects[i]);
            if (objects[i] != 0 && ((RynoSunUpdateObjects *)objects[i])->unk_24 != 0
                && (((RynoSunUpdateObjects *)objects[i])->unk_24)[0x46] == 5 && state != 0 && state[0xE] != 3) {
                if (*(f32 *)state > row_003DF1B0()->damage) {
                    damage.flags = 1;
                    vec_scale_us(&damage.velocity, &obj->matrix[1], -1.0f);
                    ((vu0_v4 *) &damage.velocity)->w = 5627.925f;
                    damage_info_fill_unpushed(&damage, objects[i], 0x110000, row_003DF1B0()->damage);
                    damage_queue(objects[i], &damage);
                } else {
                    class_sound_play(2, 0, hero_us.body_moby, 500);
                    death_list_add(objects[i], 4, damage_record_state_set);
                }
            } else if (objects[i] != 0 && ((RynoSunUpdateObjects *)objects[i])->unk_24 != 0
                       && (((RynoSunUpdateObjects *)objects[i])->unk_24)[0x46] == 5 && state != 0 && state[0xE] == 3) {
                damage.flags = 1;
                vec_scale_us(&damage.velocity, &obj->matrix[1], -1.0f);
                ((vu0_v4 *) &damage.velocity)->w = 5627.925f;
                damage_info_fill_unpushed(&damage, objects[i], 0x110000, row_003DF1B0()->damage);
                damage_queue(objects[i], &damage);
            }
        }
        {
            s32 n;
            for (n = start; n < 24; n++) {
                ((Spark *)ryno_sun_rays_us)[n].owner = 0;
            }
        }
        moby_remove_us(obj);
    }
}
/* localdecomp:end func_L01_003DD558 */
