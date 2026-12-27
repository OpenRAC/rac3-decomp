#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_004EC500 */
#include "vu0.h"
extern struct Hero D_001A4BE0_004F0558;
extern f32 hero_position_z_us[];


/* Eases the hero's position onto the ground point while he counts as standing: a vector spring
   toward the point in the other gravity modes, otherwise a spring on z alone. Clears the spring's
   rate when he is not on the ground or above it. */
void hero_ease_to_ground_us(void) {
    extern f32 hero_up_component(void *);
    extern f32 vec_distance_xy_us(void *, void *);
    extern void func_L01_00445208_004EC500(void *, void *, void *, f32, f32, f32);
    extern void game_spring(void *, f32, void *, f32, f32, f32);
    struct Hero *h = &D_001A4BE0_004F0558;
    if (h->gravity_mode) {
        if (D_001A4BE0_004F0558.air_frames != 0) goto clear;
        if (h->ground_clearance < 0.0f) {
            if (fabs_asm(h->ground_clearance) < fabs_asm(hero_up_component(&h->intended_vel)) + 0.01f) {
                if (!h->wall_hit || vec_distance_xy_us(&h->wall_contact_point, &h->pos) > h->radius * 0.5f) {
                    h->pos = h->ground_point;
                } else {
                    func_L01_00445208_004EC500(&h->pos, &h->ground_point, &h->ground_spring_velocity, 0.05f, 0.21f, 0.083333336f);
                }
            } else {
                func_L01_00445208_004EC500(&h->pos, &h->ground_point, &h->ground_spring_velocity, 0.05f, 0.21f, 0.083333336f);
            }
        } else {
            goto clear;
        }
    } else {
        if (D_001A4BE0_004F0558.air_frames != 0) goto clear;
        if (h->pos.z < h->ground_z) {
            if (fabs_asm(h->pos.z - h->ground_z) < fabs_asm(h->intended_vel.z) + 0.01f) {
                if (!h->wall_hit || vec_distance_xy_us(&h->wall_contact_point, &h->pos) > h->radius * 0.5f) {
                    h->pos.z = h->ground_z;
                } else {
                    game_spring(&h->pos.z, D_001A4BE0_004F0558.ground_z, &h->ground_spring_velocity, 0.05f, 0.17f, 0.083333336f);
                }
            } else {
                if (h->resolved_velocity.z < 0.0f) {
                    h->pos.z -= h->resolved_velocity.z;
                    if (h->pos.z > h->ground_z) h->pos.z = h->ground_z;
                }
                game_spring(hero_position_z_us, ((HeroPositionZData *)hero_position_z_us)->rate, (u8 *)hero_position_z_us + 0x2DC, 0.05f, 0.17f, 0.083333336f);
            }
        } else {
            goto clear;
        }
    }
    return;
clear:
    D_001A4BE0_004F0558.ground_spring_velocity = 0;
}
/* localdecomp:end func_L01_004EC500 */
