#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L04_003F56F8 (src/levels/shared/L04_003F56F8.c). */
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L04_003F3410 */
typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x24 - 0x21];
    u8 *pclass;
    u8 pad28[0x2C - 0x28];
    f32 scale;
    u8 pad30;
    u8 f31;
    u8 pad32[0x34 - 0x32];
    u16 flags;
    u8 pad36[0x42 - 0x36];
    u8 f42;
    u8 f43;
    u8 pad44[0x48 - 0x44];
    f32 f48;
    u8 pad4C[0x60 - 0x4C];
    u8 f60;
    u8 pad61[0x68 - 0x61];
    void *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 oClass;
    u8 padAC[0xB0 - 0xAC];
    u8 fB0;
    u8 padB1[0xF0 - 0xB1];
    vu0_q rot;
} ItemPickupMoby;

typedef struct {
    vu0_q pos;
    f32 f10;
    u8 pad14[0x1C - 0x14];
    s16 timer;
    u8 item;
    u8 f1F;
} ItemPickupVars;

typedef struct {
    u8 pad0[0x76];
    s16 f76;
    u8 pad78[0x98 - 0x78];
    s16 f98;
    u8 pad9A[0x9E - 0x9A];
    s16 f9E;
} ItemPickupStreamStatus;

extern u8 hero_us[];
extern u8 hero_position_us[];
extern u8 item_owned_flags_us[];
extern u8 progress_flags_us[][16];
extern s32 level_current_us;
extern ItemPickupStreamStatus sound_stream_state_us;
typedef struct {
    s32 f0;
    s32 f4;
} ItemPickupSceneFlags;
__asm__(".extern D_L04_001DFBB4, 16");
extern ItemPickupSceneFlags D_L04_001DFBB4;
extern s32 D_L04_001DF7DC;
extern void moby_set_class(void *, s32);
extern s32 moby_class_change(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_is_triggered(void *);
extern void progress_flag_set(s32);
extern void func_003BD360(void *);
extern f32 func_00389380(f32, f32);
extern u8 item_pickup_hero_in_range(u8 *);
extern void item_pickup_start(u8 *);
extern void func_0039C710(void);
extern void item_pickup_camera_update(u8 *);
extern void hero_anim_set(s32, s32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_003883C8(void *);
extern void hero_item_grant(s32);
extern void func_00399F90(void);
extern void message_show_from_table_us(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern void func_00399C90(s32, s32);

void item_pickup_update(ItemPickupMoby *m) {
    ItemPickupVars *v = m->vars;
    s32 cls;
    u8 *h;

    if (m->state == 0) {
        switch (m->oClass) {
        case 0x1F4B:
            v->item = 0x21;
            break;
        case 0x1F4C:
            v->item = 0x1F;
            break;
        case 0x1F4D:
            v->item = 0x22;
            break;
        case 0x1F4E:
            v->item = 0x20;
            break;
        case 0x1F4F:
            v->item = 0x23;
            break;
        default:
            v->item = 0xFF;
            break;
        }
        if (v->item == 0xFF || *(item_owned_flags_us + v->item) != 0) {
            func_003BD360(m);
            return;
        }
        cls = m->oClass;
        if (cls != 0x1F4B) {
            moby_set_class(m, 0x1F4B);
            moby_class_change(m, cls, 0x1F4B);
            m->flags &= ~0x40;
            m->f48 = 1.0f;
        }
        v->pos = m->pos;
        v->f10 = ((f32 *)&m->rot)[2];
        ((f32 *)&m->rot)[1] = -1.5707964f;
        ((f32 *)&m->pos)[2] += 1.0f;
        m->scale = *(f32 *)(m->pclass + 0x24) * 3.0f;
        if (v->f1F != 0) {
            m->f31 = 0;
            m->flags |= 1;
            moby_set_state(m, 1, -1);
        } else {
            moby_set_state(m, 2, -1);
        }
    }
    switch (m->state) {
    case 1:
        if (moby_is_triggered(m) == 0) {
            if (m->fB0 == 0xFF) {
                return;
            }
            if (!(progress_flags_us[level_current_us][m->fB0] & 0x80)) {
                return;
            }
        }
        if (m->fB0 != 0xFF) {
            progress_flag_set(m->fB0);
        }
        m->f31 = 1;
        m->flags &= ~1;
        moby_set_state(m, 2, -1);
        break;
    case 2:
        if (item_owned_flags_us[v->item] != 0) {
            func_003BD360(m);
            return;
        }
        ((f32 *)&m->rot)[0] = func_00389380(((f32 *)&m->rot)[0], 0.069813177f);
        if (item_pickup_hero_in_range((u8 *)m)) {
            item_pickup_start((u8 *)m);
        }
        break;
    case 3:
        if (sound_stream_state_us.f76 == 0 && sound_stream_state_us.f9E == 3 && sound_stream_state_us.f98 < 7000) {
            func_0039C710();
        }
        h = hero_us;
        *(s16 *)(h + 0x1DC) = 3;
        D_L04_001DFBB4.f4 = 1;
        item_pickup_camera_update((u8 *)m);
        m->pos = *(vu0_q *)(h + 0x80);
        m->rot = *(vu0_q *)(h + 0x90);
        if (*(s32 *)(h + 0xC08) & 2) {
            hero_anim_set(0, 0, 30.0f);
        }
        if (m->f42 != 1) {
            return;
        }
        if (!(m->f60 & 2)) {
            return;
        }
        if (m->f43 != 0) {
            func_003BE4F0(m, 0, 0, 0);
        }
        m->f31 = 0;
        m->flags |= 1;
        moby_set_state(m, 4, -1);
        break;
    case 4:
        if (func_003883C8(&v->timer) == 0) {
            return;
        }
        if (v->item != 0xFF) {
            hero_item_grant(v->item);
            func_00399F90();
            message_show_from_table_us(v->item, 0);
        }
        D_L04_001DF7DC = 0;
        hero_teleport(hero_position_us, hero_position_us + 0x10, 0, 0);
        camera_end_current(0, 0);
        func_00399C90(0, -1);
        func_003BD360(m);
        break;
    }
}
/* localdecomp:end func_L04_003F3410 */
