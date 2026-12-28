#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "pvars/shared_gameplay.h"

#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_00357778 */
typedef union {
    f32 f[4];
    vu0_q q;
} WhipLinkVectorUs;
typedef union {
    WhipLinkVectorUs v[5];
    u8 b[0x50];
} WhipLinkJointFrameUs;
extern struct Hero hero_us;
extern s32 D_L01_001D673C_00357778;
extern s32 D_L01_001D6740_00357778;
extern s32 D_L01_001D6694_00357778;
extern s32 whip_link_hide_delay_us;
extern struct Moby *D_L01_001E1AA0_00357778;
extern void moby_joint_matrix_us(void *, s32, void *);
extern void moby_anim_advance_us(void *);
extern void moby_update_bounds_us(void *);
extern void gravity_up(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);
extern s32 ammo_get(s32);
extern s32 timer_tick_us(s32 *);

/* Places a rope link at target, at the previous link's joint, turning it to point away from that
   joint (or along a gravity-relative basis in some modes), and shows or hides it according to the
   hero's and whip's state. */
void whip_link_place_us(struct Moby *owner, struct Moby *m, s32 kind, WhipLinkVectorUs *pos, s32 count, struct Moby *other) {
    WhipLinkVectorUs newpos;
    WhipLinkJointFrameUs hit;
    WhipLinkVectorUs up, side, dir;
    struct WhipLinkVars *vars;
    f32 yaw, angle, weight;
    newpos.q = pos->q;
    vars = other->pvar;
    moby_joint_matrix_us(owner, kind, &hit);
    hit.v[4].q = *(vu0_q *)&m->position;
    *(vu0_q *)&m->position.x = newpos.q;
    moby_anim_advance_us(m);
    if (!(m->mode_flags & 4)) moby_update_bounds_us(m);
    if (D_L01_001D673C_00357778 || D_L01_001D6740_00357778 || hero_us.gravity_boots_on) {
        gravity_up(&*(vu0_q *)&m->position, &up);
        vec_sub_ba(&dir, &*(vu0_q *)&m->position, &hit.v[3]);
        vec_set_length_us(&dir, &dir, 1.0f);
        vec3_cross_us(&side, &dir, &up);
        vec_set_length_us(&side, &side, 1.0f);
        vec3_cross_us(&up, &side, &dir);
        vec_set_length_us(&up, &up, 1.0f);
        *(vu0_q *)&m->matrix[0].x = dir.q;
        *(vu0_q *)&m->matrix[1].x = side.q;
        *(vu0_q *)&m->matrix[2].x = up.q;
    } else {
        yaw = angle_add_us(fast_atan2_us(hit.v[3].f[0] - m->position.x, hit.v[3].f[1] - m->position.y), DEG_TO_RAD(180.0f));
        if (hero_us.state == 19) {
            weight = 2 / count;
            vec_sub_ab(&up, &*(vu0_q *)&D_L01_001E1AA0_00357778->position, &*(vu0_q *)&vars->unk_00);
            angle = fast_atan2_us(up.f[0], up.f[1]);
            if (count < 5) angle *= weight * 2.0f;
            else if (count > 5) angle = 0.0f;
            yaw = angle_add_us(angle, yaw);
        }
        m->rotation.z = yaw;
        m->rotation.y = fast_atan2_us(vec_distance_xy_us(&*(vu0_q *)&m->position, &hit.v[3]), hit.v[3].f[2] - m->position.z);
        if (hero_us.state == 19) *(s32 *)&m->rotation.y = 0;
        m->rotation.x = DEG_TO_RAD(90.0f);
        if (hero_us.state == 19) *(s32 *)&m->rotation.x = 0;
        mat3_from_euler_vu0_us(&*(vu0_q *)&m->matrix[0].x, &m->rotation.x);
    }
    refresh_moby_spatial_bounds_from_basis_us(m);
    if ((owner && (owner->mode_flags & 1)) || hero_us.no_firing || hero_us.state == 29 || hero_us.look_cam_mode == 2 || D_L01_001D6694_00357778 || hero_us.state == 116) {
        m->mode_flags |= 0x41;
    } else if (ammo_get(-1)) {
        m->mode_flags &= 0xFFBE;
    }
    if ((hero_us.look_cam_mode || hero_us.state == 29) && vars->unk_20) m->mode_flags &= 0xFFBE;
    if (!ammo_get(-1) && !vars->unk_20) {
        if (timer_tick_us(&vars->hide_timer)) m->mode_flags |= 0x41;
    } else vars->hide_timer = whip_link_hide_delay_us;
    m->mode_flags |= 6;
}
/* localdecomp:end func_L01_00357778 */
