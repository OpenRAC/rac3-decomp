#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_003E32F8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { f32 x, y, z, w; } W4;
typedef struct { char p0[0x10]; f32 x; f32 y; } H;
typedef struct { f32 x, y; char p[0x460 - 8]; } E;

extern s32 current_view_index;
__asm__(".extern D_001D52F0, 16");
extern E camera_views_debris[];
extern W4 debris_chunk_tint;
extern f32 frame_load_veldin_debris;
extern f32 D_001DF5F8_sda;
__asm__(".extern D_001DF5F8_sda, 4");
extern f32 D_001DF5FC_sda;
__asm__(".extern D_001DF5FC_sda, 4");
extern f32 D_001DF600_sda;
__asm__(".extern D_001DF600_sda, 4");

extern f32 func_0040E9C0(f32 a, f32 b);
extern f32 func_0040F3F8(f32 a, f32 b);
extern f32 func_004439C0(f32 a, f32 b);
extern f32 func_00443A18(f32 a, f32 b);
extern void func_00443E10(V4 *v, f32 a, f32 b, f32 c);
extern s32 func_00443948(s32 a);
extern s32 func_00443978(s32 a, s32 b);
extern void debris_spawn(V4 *a, V4 *b, s32 c, s32 d, s32 e, s32 f, W4 *g, s32 h, s32 i, s32 j, f32 k, f32 l);

/* Throws one chunk of debris from the given point with a random speed, pitch, color (one of two)
   and lifetime, its yaw within 90 degrees either side of the direction from the moby to the
   camera. */
void debris_throw_towards_camera(H *moby, V4 *point) {
    V4 velocity;
    V4 position;
    W4 v3;
    f32 camera_yaw, speed, pitch, yaw_spread;
    s32 color, variant, lifetime, t;

    E *camera;
    camera = &camera_views_debris[current_view_index];
    position = *point;
    camera_yaw = func_0040E9C0(camera->x - moby->x, camera->y - moby->y);
    speed = func_004439C0(D_001DF5F8_sda * 0.300000011921f, D_001DF5F8_sda);
    speed = speed * 0.0200000014156f;
    pitch = func_00443A18(0.0f, 1.39626336098f);
    yaw_spread = func_00443A18(0.0f, 1.57079637051f);
    func_00443E10(&velocity, speed, func_0040F3F8(camera_yaw, yaw_spread), pitch);
    color = 0x7F3F81A3;
    if (func_00443948(3)) color = 0x7F519DC5;
    v3 = debris_chunk_tint;
    if (frame_load_veldin_debris < 0.800000011920929f && func_00443948(4) == 0) {
        variant = 1;
    } else {
        variant = 0;
    }
    lifetime = (func_00443978(100, 250) * 5 + 2) / 6;
    t = (s16)func_00443978(250, 300);
    debris_spawn(&position, &velocity, lifetime, variant, 0, color, &v3, 0, t, 400, D_001DF600_sda, D_001DF5FC_sda);
}
/* localdecomp:end func_L01_003E32F8 */

/* localdecomp:start func_L01_003E34F0 */


extern f32 D_001DF620_sda;
__asm__(".extern D_001DF620_sda, 4");
extern f32 D_001DF628_sda;
__asm__(".extern D_001DF628_sda, 4");
extern f32 D_001DF62C_sda;
__asm__(".extern D_001DF62C_sda, 4");
extern s32 D_001DF630_sda;
__asm__(".extern D_001DF630_sda, 4");
extern f32 D_001DF634_sda;
__asm__(".extern D_001DF634_sda, 4");
extern s32 D_001DF638_sda;
__asm__(".extern D_001DF638_sda, 4");
extern s32 D_001DF63C_sda;
__asm__(".extern D_001DF63C_sda, 4");
typedef struct { char p0[0x10]; u8 *a; char p1[0x170]; u8 *b; } DebrisTextureLists;
extern DebrisTextureLists particle_type_textures_debris;

extern void func_00443C30(V4 *v, f32 a, f32 b);
extern s32 func_00443978(s32 a, s32 b);
extern s32 func_00443948(s32 a);
extern f32 func_004439C0(f32 a, f32 b);
extern u8 *particle_spawn_spinning_sprite(void *a0, V4 *v, s32 d, s32 e, s32 f, s32 g, s32 h, f32 a, f32 b, f32 c);

/* Spawns n spinning sprite particles at the position, each with a random velocity, spin,
   gravity, color pair and one of two textures; sc scales their start and end sizes. The last
   argument is unused. */
void spinning_sprite_burst(void *position, f32 scale, s32 count, s32 unused) {
    V4 velocity;
    s32 i;
    s32 lifetime;
    s32 spin;
    s32 start_color;
    s32 other_color;
    s32 end_color;
    f32 start_size;
    f32 end_size;
    f32 gravity;
    u8 *particle;
    u8 *textures;

    func_00443C30(&velocity, D_001DF620_sda * 0.5f * 0.0200000014156f, D_001DF620_sda * 0.0200000014156f);
    for (i = 0; i < count; i++) {
        func_00443C30(&velocity, D_001DF628_sda * 0.5f * 0.0200000014156f, D_001DF628_sda * 0.0200000014156f);
        lifetime = (D_001DF630_sda * 5 + 2) / 6;
        spin = func_00443978(-1, 1);
        if (func_00443948(2) != 0) {
            start_color = D_001DF638_sda;
            other_color = D_001DF63C_sda;
        } else {
            start_color = D_001DF63C_sda;
            other_color = start_color;
        }
        end_color = other_color & 0xFFFFFF;
        start_size = D_001DF62C_sda * scale;
        end_size = start_size * 0.34999999404f;
        start_size = start_size * 210000.0f;
        end_size = end_size * 210000.0f;
        gravity = func_004439C0(D_001DF634_sda * 0.600000023842f, D_001DF634_sda);
        particle = particle_spawn_spinning_sprite(position, &velocity, lifetime, spin, start_color, end_color, 0, start_size, end_size, gravity);
        if (particle != 0) {
            particle[9] = 0xF2;
            particle[3] = 0x44;
            if (func_00443948(6) != 0) {
                textures = particle_type_textures_debris.a;
                particle[2] = textures[0];
            } else {
                textures = particle_type_textures_debris.b;
                particle[2] = textures[3];
            }
        }
    }
}
/* localdecomp:end func_L01_003E34F0 */

/* localdecomp:start func_L01_003E36E8 */
typedef struct { char p[0x5F]; u8 cnt; } S68;
typedef struct { char p[0x68]; S68 *s; } Obj;

extern f32 D_001DF61C_sda;
__asm__(".extern D_001DF61C_sda, 4");
extern s32 D_001DF624_sda;
__asm__(".extern D_001DF624_sda, 4");
extern s32 D_001DF640_sda;
__asm__(".extern D_001DF640_sda, 4");

extern s32 moby_state_entered(void *);
extern void func_0043A778(Obj *o, s32 i, void *out);
extern void spinning_sprite_burst(void *a0, f32 sc, s32 n, s32 x);

/* Sprays sprite particles from each of the moby's points (the count is the byte at pvars+0x5F);
   on the first frame of a state it also throws several chunks of debris from each point. */
void moby_points_burst(void *arg) {
    Obj *moby = arg;
    S68 *pvars = moby->s;
    u8 points[pvars->cnt * 16];
    s32 first_frame;
    s32 i;
    s32 j;

    first_frame = moby_state_entered(moby) != 0;
    for (i = 0; i < pvars->cnt; i++) {
        func_0043A778(moby, i, points + i * 16);
        spinning_sprite_burst(points + i * 16, D_001DF61C_sda, D_001DF624_sda, 255);
        for (j = 0; first_frame && j < D_001DF640_sda; j++) {
            debris_throw_towards_camera((H *)moby, (V4 *)(points + i * 16));
        }
    }
}
/* localdecomp:end func_L01_003E36E8 */

/* localdecomp:start func_L01_003E37F0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3E37F0;
extern f32 frame_load_veldin_debris;
extern void func_00450F00(void *, void *);
extern void func_003F8550(void *);
extern void func_0040E800(void *, void *, void *);
extern s32 func_0040DFF0(void *);
extern s32 func_00443948(s32);
extern void moby_points_burst(void *);
extern void func_004450F0(void *, s32, s32);
extern void func_00439300(void *);

/* Update of a moby that sheds particles from its points. In state 0 it takes its parent's alpha
   and bursts until the timer at pvars+0x34 ends (or at random when `frame_load_veldin_debris` is above 0.95),
   then in state 1 fades its alpha by 2 a frame and calls func_00439300 (probably removal). */
void burst_l01_effect_update(u8 *moby) {
    V4_3E37F0 v0;
    V4_3E37F0 offset_position;
    u8 *pvars = *(u8 **)(moby + 0x68);
    func_00450F00(moby, &v0);
    func_003F8550(moby);
    func_0040E800(&offset_position, pvars + 0x20, moby + 0xC0);
    vec_add_ab(&offset_position, &offset_position, moby + 0x10);
    switch (moby[0x20]) {
    case 0:
        if (*(u8 **)(moby + 0xB8) != 0) {
            moby[0x23] = (*(u8 **)(moby + 0xB8))[0x23];
        }
        if (*(s16 *)(*(u8 **)(moby + 0xB8) + 0xAA) != 0x1A54 || func_00443948(4) == 0) {
            moby_points_burst(moby);
        }
        if (func_0040DFF0(pvars + 0x34) != 0 || (0.95f < frame_load_veldin_debris && func_00443948(10) == 0)) {
            func_004450F0(moby, 1, -1);
            *(u16 *)(moby + 0x34) |= 0x2800;
        }
        break;
    case 1:
        if (moby[0x23] < 2) {
            func_00439300(moby);
        } else {
            moby[0x23] = moby[0x23] - 2;
        }
        break;
    }
}
/* localdecomp:end func_L01_003E37F0 */
