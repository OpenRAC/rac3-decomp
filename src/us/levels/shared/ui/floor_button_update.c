#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L05_003B30B0 (src/levels/shared/L05_003B30B0.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003B1190 */
typedef struct FloorButtonVars {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    vu0_q v10;
    s32 f20;
    s32 f24;
    s32 f28;
    f32 f2c;
} FloorButtonVars;
typedef struct FloorButtonClass {
    u8 pad0[0x24];
    f32 f24;
} FloorButtonClass;
typedef struct FloorButtonMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 b21;
    u8 pad22[2];
    FloorButtonClass *p24;
    u8 pad28[4];
    f32 f2c;
    u8 b30;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x32];
    FloorButtonVars *p68;
    u8 pad6C[0xC];
    s32 r78;
    u8 pad7C[0x1A];
    u16 h96;
    u8 pad98[0x12];
    s16 id;
    u8 padAC[0x10];
    u8 bBC;
} FloorButtonMoby;

extern s32 level_current_us;
extern f32 coll_hit_height_daxx_us[];
extern FloorButtonMoby *moby_array_base_daxx_us;
extern s16 *moby_groups_daxx_us[];

extern s32 level_chunk_is_current_at(void *);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void moby_set_triggered(void *, s32);
extern void alert_group_e81e0(s32, s32);
extern void moby_group_set_triggered(s32, s32);
extern s32 func_L05_003B0FD0_003B1190(void *);
extern void func_0039FE80(s32, s32, void *);
extern void func_003886E8(void *, void *, f32);
extern s32 func_00388398(void *);
extern f32 func_00388978(f32);
extern s32 func_003894A0(s32, s32, f32);
extern s32 color_modulate(s32, s32);

void floor_button_update(FloorButtonMoby *m) {
    FloorButtonVars *p;
    vu0_v4 a;
    vu0_v4 b;
    f32 f20;
    s32 c;
    s16 *l;
    FloorButtonMoby *o;
    s32 st;

    if (level_chunk_is_current_at(&m->pos) == 0) {
        return;
    }
    p = m->p68;
    switch (m->b20) {
    case 0:
        *(vu0_q *)&b = *(vu0_q *)&a = *(vu0_q *)&m->pos;
        a.z = a.z - 1.0f;
        b.z = b.z + 1.0f;
        if (func_003CE740(&b, &a, 2, m, 0) != 0) {
            m->pos.z = coll_hit_height_daxx_us[0];
        }
        if (p->f20 != 0) {
            m->b30 = 0xFF;
        }
        m->pos.z = m->pos.z + (m->f2c * -0.36f) / m->p24->f24;
        p->v10 = *(vu0_q *)&m->pos;
        m->flags |= 0x10;
        moby_set_state(m, 4, -1);
        break;
    case 1:
        moby_set_triggered(m, 1);
        *(vu0_q *)&a = p->v10;
        a.z = a.z - (m->f2c * 0.04f) / m->p24->f24;
        if (1.0f < (f32)m->h96++ / 15.0f) {
            f20 = 1.0f;
        } else {
            f20 = (f32)m->h96++ / 15.0f;
        }
        vec_sub_ba(&b, &a, &p->v10);
        func_003886E8(&b, &b, f20);
        vec_add_ab(&m->pos, &p->v10, &b);
        if (1.0f <= f20) {
            moby_set_state(m, 2, -1);
        }
        break;
    case 3:
        *(vu0_q *)&a = p->v10;
        a.z = a.z - (m->f2c * 0.04f) / m->p24->f24;
        if (1.0f < (f32)m->h96++ / 15.0f) {
            f20 = 0.0f;
        } else {
            f20 = 1.0f - (f32)m->h96++ / 15.0f;
        }
        vec_sub_ba(&b, &a, &p->v10);
        func_003886E8(&b, &b, f20);
        vec_add_ab(&m->pos, &p->v10, &b);
        if (f20 <= 0.0f) {
            moby_set_state(m, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            p->f28 = p->f8;
            p->f0 = 0;
            *(vu0_q *)&m->pos = p->v10;
            moby_set_triggered(m, 0);
            if (m->b21 != 0xFF) {
                alert_group_e81e0(m->b21, 0);
                moby_group_set_triggered(m->b21, 0);
            }
        }
        if (func_L05_003B0FD0_003B1190(m) != 0) {
            moby_set_state(m, 1, -1);
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
            *(vu0_q *)&m->pos = p->v10;
            m->pos.z = m->pos.z - (m->f2c * 0.04f) / m->p24->f24;
            p->f0 = 1;
            p->f28 = p->f4;
            func_0039FE80(0, 0, m);
            moby_set_triggered(m, 1);
            if (m->b21 != 0xFF) {
                if (m->bBC == 0) {
                    func_0039FE80(0, 0, m);
                }
                alert_group_e81e0(m->b21, 1);
                moby_group_set_triggered(m->b21, 1);
            }
        }
        if (p->fC == 0 && func_L05_003B0FD0_003B1190(m) == 0) {
            moby_set_state(m, 3, -1);
        }
        break;
    }
    if (level_current_us == 5 && m->b21 != 0xFF) {
        l = moby_groups_daxx_us[m->b21];
        do {
            o = (FloorButtonMoby *)((u8 *)moby_array_base_daxx_us + ((*(u16 *)l & 0x7FFF) << 8));
            if (o->id == 0x1618) {
                st = m->b20;
                if (st < 4) {
                    if (st != 0) {
                        o->h96 = 0;
                    }
                }
                if (o->b20 >= 2) {
                    p->f28 = p->f4;
                } else {
                    p->f28 = p->f8;
                }
            }
        } while (*l++ >= 0);
    }
    if (p->f28 == p->f4) {
        p->f2c = p->f2c + 0.03f;
        if (1.0f < p->f2c) {
            p->f2c = 1.0f;
        }
    } else {
        p->f2c = p->f2c - 0.03f;
        if (p->f2c < 0.0f) {
            p->f2c = 0.0f;
        }
    }
    c = func_003894A0(p->f8, p->f4, p->f2c);
    if (func_00388398(&p->f24) != 0) {
        p->f24 = 0x3c;
    }
    f20 = func_00388978((f32)p->f24 * 6.2831855f / 60.0f) * 0.5f;
    f20 = f20 + 0.5f;
    {
        s32 x = color_modulate(c, 0x80B0B0B0);
        m->r78 = func_003894A0(x, color_modulate(c, 0x80505050), f20);
    }
}
/* localdecomp:end func_L05_003B1190 */
