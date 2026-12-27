#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/effects_types.h"
#include "structs/globals_vehicles.h"

/*
 * NTSC-U version of `spawn_ship_engine_glows` in
 * src/boot_elf/text/effects/update_attached_glow_particle.c: (boot_elf): 0.02 -> 0.0166667.
 */


u8 scene_advance_frame_us(void);
extern void ship_engine_glows_create_us(struct Moby *p);
/* localdecomp:start func_U_003C0010 */
__asm__(".extern D_U_001D8E94, 4");
__asm__(".extern D_U_001D8E98, 4");
__asm__(".extern D_U_001D8E9C, 4");
__asm__(".extern D_U_001D8EA0, 4");
extern u8 *D_U_001DA39C_003C0118[2];
extern u8 ship_glow_offsets_us[];
extern u8 ship_engine_state_us[8];
extern f32 ship_flame_set_strength_us;
extern s32 ship_glow_color_us;
extern f32 ship_glow_size_us;
extern f32 D_U_001D8EA0;
extern u8 *spawn_attached_glow_particle(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/*
 * Gives the ship its six engine glow particles, where they do not exist yet, and sets the flame
 * strength's step for each frame.
 */
void ship_engine_glows_create_us(struct Moby *a) {
    s32 i;
    u8 **p = D_U_001DA39C_003C0118;
    u8 *e = ship_glow_offsets_us;
    u8 *r;
    for (i = 5; i >= 0; i--) {
        if (*p == 0) {
            r = spawn_attached_glow_particle(e, (s32)a, ship_glow_color_us, 0, 0, -1, 0, -1, 0, 0, ship_glow_size_us * 210000.0f, D_U_001D8EA0, 1.0f);
            *p = r;
            if (r != 0) r[3] = 0x44;
        }
        e += 0x10;
        p++;
    }
    { struct ShipEngineState *q = (struct ShipEngineState *)ship_engine_state_us; q->unk_1C = ship_flame_set_strength_us * 0.0166666675f; }
}
/* localdecomp:end func_U_003C0010 */
