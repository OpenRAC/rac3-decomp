#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_00323000 (src/levels/19_thran_asteroid_belt/L19_00323000.c): 17 -> 20 */
#include "vu0.h"

/* localdecomp:start func_L19_003227E8 */
typedef struct { u8 pad[0x10]; vu0_v4 x10; u8 pad2[0xE0]; } LightningBarrierEndMoby;
typedef struct { u8 pad[0x30]; vu0_v4 v; u8 pad2[0x40]; } LightningBarrierCuboid;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    vu0_v4 x10;
    vu0_v4 x20;
    u8 x30, x31, x32, x33;
    u8 pad34[0x10];
    s32 x44;
    s32 x48;
    u8 pad4C[0x24];
    vu0_v4 x70;
    vu0_v4 x80;
    s32 x90;
    s32 x94;
    s32 x98;
    s32 x9C;
} LightningBarrier;
__asm__(".extern D_L19_001DF71C_003227E8, 4");
__asm__(".extern D_L19_001DF800_003227E8, 4");
extern LightningBarrierEndMoby *D_L19_001DF71C_003227E8;
extern LightningBarrierCuboid *D_L19_001DF800_003227E8;
extern s32 hero_max_health_us[];
extern u8 *D_L19_001E8E58_003227E8[];
extern u8 sound_slots_base_us[];
extern u8 D_L19_001D66F0_003227E8[8];
extern char D_L19_001D64E0_003227E8[] __attribute__((section(".sdata")));
extern void func_003BD360(void *);
extern void func_003886E8(void *, void *, f32);
extern void func_003C2868(void *);
extern void fx_curve_wobble_init_us(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0039FE80(s32, s32, u8 *);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void curve_handles_wobble(void *, void *);
extern void draw_callback_add(void *, void *);
extern int lightning_barrier_draw(char *a);
extern s32 func_00388398(void *);
extern s32 damage_scale_for_armor(s32 a);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);

/* Steps a beam moby between two endpoints taken from tables or the moby: on spawn it sets its
 * midpoint and colour, then keeps a looping sound and spawns sparkle particles at both ends. */
void lightning_barrier_update(u8 *obj) {
    LightningBarrier *v = *(LightningBarrier **)(obj + 0x68);
    vu0_v4 m;
    u8 *s;

    switch (obj[0x20]) {
    case 0:
        if (v->x0 != -1)
            v->x10 = D_L19_001DF71C_003227E8[v->x0].x10;
        else if (v->x8 != -1)
            v->x10 = D_L19_001DF800_003227E8[v->x8].v;
        else
            v->x10 = *(vu0_v4 *)(obj + 0x10);
        if (v->x4 != -1)
            v->x20 = D_L19_001DF71C_003227E8[v->x4].x10;
        else if (v->xC != -1)
            v->x20 = D_L19_001DF800_003227E8[v->xC].v;
        else {
            func_003BD360(obj);
            return;
        }
        vec_add_ba(&m, &v->x10, &v->x20);
        func_003886E8(&m, &m, 0.5f);
        *(vu0_v4 *)(obj + 0x10) = m;
        func_003C2868(obj);
        obj[0x31] = 0;
        *(u16 *)(obj + 0x34) |= 1;
        v->x90 = -1;
        v->x70 = v->x10;
        v->x80 = v->x20;
        v->x98 = (v->x33 << 24) | (v->x32 << 16) | (v->x31 << 8) | v->x30;
        v->x9C = (v->x33 << 24) | (v->x32 << 16) | (v->x31 << 8) | v->x30;
        v->x94 = -1;
        fx_curve_wobble_init_us(&v->x70, D_L19_001D64E0_003227E8);
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (v->x44 == -1 || (s = sound_slots_base_us + (v->x44 << 7), *(u8 **)(s + 0xDC) != obj) || s[0xD0] == 0)
            v->x44 = func_0039FE80(0, 4, obj);
        particle_spawn_sparkle((u8 *)&v->x10, 1, 1.0f, 1.0f, (v->x33 << 24) | (v->x32 << 16) | (v->x31 << 8) | v->x30,
                          0, 0, D_L19_001D66F0_003227E8, 0.0f, 0);
        particle_spawn_sparkle((u8 *)&v->x20, 1, 1.0f, 1.0f, (v->x33 << 24) | (v->x32 << 16) | (v->x31 << 8) | v->x30,
                          0, 0, D_L19_001D66F0_003227E8, 0.0f, 0);
        curve_handles_wobble(&v->x70, D_L19_001D64E0_003227E8);
        draw_callback_add(lightning_barrier_draw, obj);
        func_00388398(&v->x48);
        if (coll_line_damage(obj, &v->x10, &v->x20, 0x410001, 0, 1, 0,
                              (f32)damage_scale_for_armor(hero_max_health_us[0] / 5 + 1), 1.0f) != 0
            && D_L19_001E8E58_003227E8[0] != 0 && v->x48 <= 0) {
            func_0039FE80(1, 0, obj);
            v->x48 = 0x14;
        }
        break;
    }
}
/* localdecomp:end func_L19_003227E8 */
