#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_00307520 (src/levels/shared/L02_00307520.c) */
/* localdecomp:start func_L02_00307298 */
/* from the NTSC-U draft of `water_ambusher_update_us` (nonmatching/levels/`water_ambusher_update_us`.c) */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } WaterAmbusherVec4;
typedef struct {
    char pad0[0x58]; u8 a58, a59, a5a; char p5b[0x15];
    s32 path, instant, index, timer; f32 rate, base_z, speed; s32 wait;
    f32 start_z; s32 pad94; void *area; s32 short_wait, long_wait;
} WaterAmbusherVars;
typedef struct {
    char p0[0x10]; WaterAmbusherVec4 pos; u8 state; char p21[0xf];
    u8 opacity, p31; u16 p32, flags; char p36[0xd];
    u8 anim; char p44[0x1c]; u8 bits; char p61[7]; WaterAmbusherVars *data;
    char p6c[0x54]; WaterAmbusherVec4 matrix[3]; WaterAmbusherVec4 rotation;
} WaterAmbusherMoby;
typedef struct { s32 count; char pad4[0xc]; WaterAmbusherVec4 points[1]; } WaterAmbusherPath;
typedef struct {
    char p0[0x80]; WaterAmbusherVec4 pos, orientation; char pa0[0x50];
    WaterAmbusherVec4 velocity, extra, step, projected, flat; char p140[0xb0]; s16 locked;
    char p1f2[0x15e]; f32 ground; char p354[0xc]; s32 active;
    char p364[0x2260]; s32 state, p25c8, previous;
    char p25d0[0x15]; u8 lock;
} WaterAmbusherHeroView;
extern WaterAmbusherHeroView hero_us;
extern WaterAmbusherPath *map_path_table_florana_us[];
extern f32 water_ambusher_grab_offset_us;
__asm__(".extern D_L02_001DC534, 4");
typedef struct { char p[0x140]; WaterAmbusherVec4 pos140; WaterAmbusherVec4 pos150; } WaterAmbusherCameraView;
extern WaterAmbusherCameraView camera_view_florana_us;
extern u8 camera_setting_us[];
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern void func_003BD360(void *);
extern s32 func_0037E1D8(s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_00388A28(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void func_00388830(void *, void *, f32);
extern f32 func_003887C8(void *, void *);
extern s32 func_00388398(void *);
extern s32 func_0037E0F0(void *, s32, s32);
extern f32 func_00389380(f32, f32);
extern void func_00388BD0(void *, void *);
extern s32 func_0039FE80(s32, s32, void *);
extern void water_ambusher_splash_spawn_us(void *, void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern s32 point_in_polygon_xy(void *, void *, s32);
extern s32 moby_state_entered(void *);
extern void hero_death_done_us(void);

void water_ambusher_update_us(WaterAmbusherMoby *m) {
    WaterAmbusherVec4 v0, v1, v2;
    WaterAmbusherVars *p = m->data;
    switch (m->state) {
    case 0:
        if (p->instant) {
            p->a58 = 15;
            p->a5a = 12;
            m->state = 2;
            m->opacity = 255;
            m->flags |= 1;
            p->base_z = m->pos.z;
            p->wait = 30;
        } else {
            if (p->path == -1) { func_003BD360(m); break; }
            p->index = func_0037E1D8(map_path_table_florana_us[p->path]->count);
            p->timer = 600;
            if (m->anim != 1) func_003BE4F0(m, 1, 0, 10);
            m->pos.z = map_path_table_florana_us[p->path]->points[0].z - water_ambusher_grab_offset_us;
            p->start_z = m->pos.z;
            m->state = 1;
        }
        break;
    case 1:
        *(vu0_q *)&v0 = *(vu0_q *)&map_path_table_florana_us[p->path]->points[p->index];
        angle_approach(&m->rotation.z, func_00388A28(v0.x - m->pos.x, v0.y - m->pos.y), &p->rate, 0.0008726647f, 0.0008726647f, 0.052359883f, 0);
        func_00388830(&v1, &m->matrix[0], 0.050000004f);
        vec_add_ab(&m->pos, &m->pos, &v1);
        if (func_003887C8(&m->pos, &v0) < 3.0f || func_00388398(&p->timer)) {
            s32 k = func_0037E1D8(map_path_table_florana_us[p->path]->count);
            p->index = (p->index + k) % map_path_table_florana_us[p->path]->count;
            p->timer = 600;
        }
        break;
    case 2:
        func_00388398(&p->wait);
        if (fabs_asm(hero_us.ground - p->base_z) < 0.8f && hero_us.previous == 18 && !func_0037E0F0(&hero_us.pos, (s32)p->area, 0)) {
            if (p->wait) break;
            m->rotation.y = -1.5533430576324463f;
            m->rotation.z = func_00389380(camera_view_florana_us.pos150.z, 1.5707963705062866f);
            func_00388BD0(&m->matrix[0], &m->rotation);
            *(vu0_q *)&m->pos = *(vu0_q *)&hero_us.pos;
            func_00388830(&v0, &m->matrix[2], water_ambusher_grab_offset_us);
            vec_sub_ab(&m->pos, &m->pos, &v0);
            p->speed = 0.13333334f;
            m->flags &= 0xfffe;
            func_0039FE80(1, 0, m);
            if (m->anim != 2) func_003BE4F0(m, 2, 10, 5);
            m->state = 3;
            *(vu0_q *)&v1 = *(vu0_q *)&hero_us.pos;
            v1.z = hero_us.ground;
            water_ambusher_splash_spawn_us(m, &v1);
            hero_teleport(&hero_us.pos, &hero_us.orientation, 49, 0);
            hero_us.lock = 1;
            if (!camera_setting_us[0]) camera_scripted_set(0, &camera_view_florana_us.pos140, &camera_view_florana_us.pos150, 0, 0, 0);
        } else if (hero_us.state != 18 && hero_us.active) {
            if (p->path != -1 && point_in_polygon_xy(&hero_us.pos, &map_path_table_florana_us[p->path]->points[0], map_path_table_florana_us[p->path]->count)) p->wait = p->long_wait;
            else p->wait = p->short_wait;
        }
        break;
    case 3:
        if (moby_state_entered(m)) func_0039FE80(1, 0, m);
        qzero(&hero_us.velocity);
        qzero(&hero_us.step);
        qzero(&hero_us.projected);
        qzero(&hero_us.flat);
        hero_us.locked = 3;
        hero_us.lock = 1;
        m->pos.z += p->speed;
        if (level_current_us != 9) p->speed -= 0.0027777778f;
        else p->speed -= 0.0055555557f;
        if (p->speed < 0.033333335f) {
            func_00388830(&v0, &m->matrix[2], water_ambusher_grab_offset_us);
            angle_approach(&m->rotation.y, 1.5533430576324463f, &p->rate, 0.0034906587f, 0.0034906587f, 0.41887906f, 0);
            func_00388BD0(&m->matrix[0], &m->rotation);
            func_00388830(&v1, &m->matrix[2], water_ambusher_grab_offset_us);
            vec_sub_ba(&v2, &v1, &v0);
            vec_sub_ab(&m->pos, &m->pos, &v2);
        }
        if (p->speed < 0 && m->pos.z < hero_us.ground) {
            *(vu0_q *)&v0 = *(vu0_q *)&hero_us.pos;
            v0.z = hero_us.ground;
            water_ambusher_splash_spawn_us(m, &v0);
        }
        if (p->speed < 0 && m->pos.z < p->base_z) hero_death_done_us();
        if ((m->bits & 2) && m->anim != 1) func_003BE4F0(m, 1, 0, 10);
        break;
    }
}
/* localdecomp:end func_L02_00307298 */
