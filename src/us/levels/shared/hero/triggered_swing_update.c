#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L31_003AA030 */
typedef struct {
    f32 f00;
    s32 f04;
    s32 f08;
    f32 f0C;
    s32 f10;
    s32 f14;
} State_3AA030;

typedef struct {
    u8 pad_0[0xD0];
    u8 flag;
    u8 pad_D1[0xB];
    u8 *owner;
} Slot_3AA030;

extern u8 sound_slots_base_us[];

extern f32 func_00389380(f32, f32);
extern f32 func_00389410(f32);
extern s32 func_00388398(void *);
extern s32 moby_state_entered(void *);
extern s32 moby_is_triggered(void *);
extern void moby_set_state(void *, s32, s32);
extern void func_0039FB08(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 angle_lerp(f32, f32, f32);

/* Updates a swinging or rotating moby through states 0-4: converts its start angle, plays and stops
 * a looping sound, and eases the angle at +0xF4 between two values over a timer, switching states
 * with moby_set_state. */
void triggered_swing_update(u8 *obj) {
    State_3AA030 *s = *(State_3AA030 **)(obj + 0x68);
    s32 h;
    s32 h2;
    s32 h4;
    Slot_3AA030 *e;

    switch (obj[0x20]) {
    case 0:
        s->f00 = s->f00 * 3.1415927f / 180.0f;
        s->f0C = *(f32 *)(obj + 0xF4);
        s->f00 = func_00389380(s->f00, s->f0C);
        s->f10 = -1;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (moby_state_entered(obj) != 0) {
            h = s->f10;
            if (h != -1 && (e = (Slot_3AA030 *)(sound_slots_base_us + (h << 7)))->owner == obj && e->flag != 0) {
                func_0039FB08(h);
            }
            s->f10 = -1;
            *(f32 *)(obj + 0xF4) = s->f0C;
            *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
        }
        if (moby_is_triggered(obj) != 0) {
            moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(obj) != 0) {
            s->f08 = s->f04;
            if (s->f14 == 0) {
                *(s32 *)(obj + 0x98) = 0;
            }
        }
        h2 = s->f10;
        if (h2 == -1 || (e = (Slot_3AA030 *)(sound_slots_base_us + (h2 << 7)))->owner != obj || e->flag == 0) {
            s->f10 = func_0039FE80(0, 4, obj);
        }
        *(f32 *)(obj + 0xF4) = angle_lerp(s->f0C, s->f00, progress_ease_in(s->f08, s->f04, 0.0f));
        if (func_00388398(&s->f08) != 0) {
            moby_set_state(obj, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(obj) != 0) {
            h = s->f10;
            if (h != -1 && (e = (Slot_3AA030 *)(sound_slots_base_us + (h << 7)))->owner == obj && e->flag != 0) {
                func_0039FB08(h);
            }
            s->f10 = -1;
            *(f32 *)(obj + 0xF4) = s->f00;
            *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
        }
        if (moby_is_triggered(obj) == 0) {
            moby_set_state(obj, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(obj) != 0) {
            s->f08 = s->f04;
            if (s->f14 == 0) {
                *(s32 *)(obj + 0x98) = 0;
            }
        }
        h4 = s->f10;
        if (h4 == -1 || (e = (Slot_3AA030 *)(sound_slots_base_us + (h4 << 7)))->owner != obj || e->flag == 0) {
            s->f10 = func_0039FE80(0, 4, obj);
        }
        *(f32 *)(obj + 0xF4) = func_00389410(s->f00 * (1.0f - progress_ease_in(s->f08, s->f04, 0.0f)));
        if (func_00388398(&s->f08) != 0) {
            moby_set_state(obj, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L31_003AA030 */
