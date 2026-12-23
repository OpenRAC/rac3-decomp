#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_003D98E0 (src/levels/19_thran_asteroid_belt/L19_003D98E0.c) */
#include "vu0.h"

/* localdecomp:start func_L19_003D73A8 */
typedef int u128_t_3D98E0 __attribute__((mode(TI)));
typedef struct GadgetPickupVarsUs {
    u8 pad0[0x10];
    f32 f10;
    s16 f14;
} GadgetPickupVarsUs;
typedef struct GadgetPickupMobyUs {
    u8 pad0[0x20];
    u8 f20;
    u8 pad1[0x3];
    u8 *f24;
    u8 pad2[0x4];
    f32 f2C;
    u8 pad3[0x1];
    u8 f31;
    u8 pad4[0x2];
    u16 f34;
    u8 pad5[0xC];
    u8 f42;
    u8 f43;
    u8 pad6[0x1C];
    u8 f60;
    u8 pad7[0x7];
    GadgetPickupVarsUs *f68;
    u8 pad8[0x8C];
    f32 fF8;
} GadgetPickupMobyUs;
extern u8 hero_us[];
typedef struct { u8 pad[0x24]; s32 i24; u8 pad28[0x6C - 0x28]; s32 i6C; u8 pad70[6]; s16 h76; u8 pad78[0x94 - 0x78]; s32 i94; s16 h98; u8 pad9A[4]; s16 h9E; } GadgetPickupStreamStateUs;
extern GadgetPickupStreamStateUs sound_stream_state_us;
extern u8 gadget_pickup_item_owned_us[];
extern u8 gadget_pickup_item_new_us[];
typedef struct T_3D98E0 { s16 f0; s16 f2; s32 f4; } T_3D98E0;
extern T_3D98E0 D_L19_001DF434_003D73A8;
__asm__(".extern D_L19_001DF434_003D73A8, 16");
extern s32 D_L19_001DF05C_003D73A8;

extern void func_003BD360(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_is_triggered(void *);
extern void gadget_pickup_start_us(u8 *);
extern s32 moby_state_entered(void *);
extern s32 func_0039C710(void);
extern void hero_orbit_camera_update(void *);
extern void hero_anim_set(s32, s32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void message_show(s32, s32, s32);
extern s32 func_003883C8(void *);
extern void func_00399F90(void);
extern void quick_select_add(s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern s32 func_00399C90(s32, s32);

/* Steps a pickup moby: removes itself if a global flag is already set, waits for the hero in state
 * 2, then in state 3 sets the flags, adds a quick-select entry (0x23), shows a message and removes
 * itself. */
void gadget_pickup_update_us(void *m) {
    GadgetPickupMobyUs *s = m;
    GadgetPickupVarsUs *p;
    u8 *c;
    u8 *g;

    p = s->f68;
    if (s->f20 == 0) {
        if (gadget_pickup_item_owned_us[0] != 0) {
            func_003BD360(s);
            return;
        }
        *(u128_t_3D98E0 *)p = *(u128_t_3D98E0 *)((u8 *)s + 0x10);
        p->f10 = s->fF8;
        s->f31 = 0;
        s->f34 = s->f34 | 1;
        moby_set_state(s, 1, -1);
    }

    switch (s->f20) {
    case 1:
        if (moby_is_triggered(s)) {
            gadget_pickup_start_us((u8 *)s);
        }
        break;
    case 2:
        c = (u8 *)&sound_stream_state_us;
        if (*(s16 *)(c + 0x76) == 0) {
            if (*(s16 *)(c + 0x9E) == 3 && *(s16 *)(c + 0x98) < 0x1B58) {
                if (moby_state_entered(s)) {
                    func_0039C710();
                }
            }
        }
        g = hero_us;
        *(s16 *)(g + 0x1DC) = 3;
        D_L19_001DF434_003D73A8.f4 = 1;
        hero_orbit_camera_update(s);
        *(u128_t_3D98E0 *)((u8 *)s + 0x10) = *(u128_t_3D98E0 *)(g + 0x80);
        *(u128_t_3D98E0 *)((u8 *)s + 0xF0) = *(u128_t_3D98E0 *)(g + 0x90);
        if (*(u32 *)(g + 0xC08) & 2) {
            hero_anim_set(0, 0, 30.0f);
        }
        if (s->f42 == 1 && (s->f60 & 2)) {
            if (s->f43 != 0) {
                func_003BE4F0(s, 0, 0, 0);
            }
            s->f31 = 0;
            s->f34 = s->f34 | 1;
            moby_set_state(s, 3, -1);
        }
        break;
    case 4:
        if (moby_state_entered(s)) {
            message_show(0xAF5, 0x78, 0);
        }
        func_003BD360(s);
        break;
    case 3:
        if (func_003883C8((u8 *)p + 0x14) != 0) {
            u8 *h;
            gadget_pickup_item_owned_us[0] = 1;
            gadget_pickup_item_new_us[0] = 1;
            func_00399F90();
            quick_select_add(0x23);
            h = hero_us;
            *(s32 *)(h + 0x25F8) = 0x23;
            D_L19_001DF05C_003D73A8 = 0;
            hero_teleport(h + 0x80, h + 0x90, 0, 0);
            camera_end_current(0, 0);
            func_00399C90(0, -1);
            moby_set_state(s, 4, -1);
        }
        break;
    }
}
/* localdecomp:end func_L19_003D73A8 */
