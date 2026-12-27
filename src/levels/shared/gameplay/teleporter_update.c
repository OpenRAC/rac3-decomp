#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/pad.h"

/* localdecomp:start func_L03_00323C48 */


extern struct Hero hero;
extern s32 level_current;
extern u8 progress_flags[];
extern struct Pad *hero_pad;
extern s32 message_slot0_owner __attribute__((section(".data")));
extern u8 *moby_array;
extern u8 look_ready __attribute__((section(".data")));
extern u8 code_entry_accepted __attribute__((section(".data")));
extern f32 teleporter_ease_accel;
__asm__(".extern D_L03_001DCA68, 4");
extern f32 teleporter_ease_decel;
__asm__(".extern D_L03_001DCA6C, 4");
extern f32 teleporter_ease_max_speed;
__asm__(".extern D_L03_001DCA70, 4");
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void teleporter_l03_show_prompt(struct Moby *);
extern s32 moby_play_sound(s32, s32, void *);
extern void hero_move_to(void *, s32, f32);
extern void ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern s32 hero_move_to_status(void);
extern s32 timer_tick(void *);
extern void hero_state_stop_or_run(void);
extern void request_level_change(s32, s32);
extern void draw_callback2_add(void *, void *);
extern f32 approach_float(f32 *, f32, f32);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void hero_teleport(void *, void *, s32, s32);
extern void draw_moby_radius_ring();

/* Updates a teleporter pad. When the hero stands on it and presses Triangle he is walked to its
   center, a ring rises around him, and he is moved to the destination moby's position or sent to
   another level. */
void teleporter_update(struct Moby *moby) {
    struct TeleporterVars *pvars = moby->pvar;
    struct Moby *destination;
    struct Teleporter2Vars *destination_pvars;
    vu0_v4 position;
    s32 move_status;

    if (pvars->unk_38 == 0) {
        if (hero.ground_moby != moby) {
            return;
        }
        if (hero.air_frames != 0) {
            return;
        }
        message_slot_show(0, 0xC, 0x14D6, 1, 0, 0, 0);
        return;
    }
    switch (moby->state) {
    case 0:
        moby->state = 1;
        break;
    case 1:
        if (pvars->unlock_flag < 0 || (progress_flags[pvars->unlock_flag + (level_current << 4)] & 0x80)) {
            if (pvars->destination == -1 && pvars->unk_40 == 0 && pvars->unk_3C == 0 && pvars->unk_44 == 0) {
                return;
            }
            if (hero.ground_moby != moby) {
                return;
            }
            if (hero.air_frames != 0) {
                return;
            }
            teleporter_l03_show_prompt(moby);
            if ((hero_pad->pressed & 0x10) == 0) {
                return;
            }
            if (message_slot0_owner != 0xC) {
                return;
            }
            moby_play_sound(0, 0, moby);
            moby->state = 2;
            pvars->vel_x = 0.0f;
            pvars->vel2_x = 0.0f;
            hero_move_to(&moby->position, 0, moby->rotation.z);
            pvars->walk_timer = 150;
            ball_damage_pushed(moby, 1.5f, (s32)(&moby->position), 0x10000, 20.0f, 1.0f, 0, 1, 0);
        }
        break;
    case 2:
        move_status = hero_move_to_status();
        if (move_status == 2) {
            pvars->unk_34 = 1.95f;
            moby->state = 3;
        } else if (move_status == 0) {
            moby->state = 4;
        } else if (timer_tick(&pvars->walk_timer) != 0) {
            hero_state_stop_or_run();
            moby->state = 1;
        }
        break;
    case 3:
        if (pvars->unk_34 == 0.0f) {
            /* With neither level option set the hero stays in this level; w40 sends him to level
               16, w3C to level 24. */
            if (pvars->unk_3C == 0 && pvars->unk_40 == 0) {
                s32 destination_index = pvars->destination;
                destination = moby_array + (destination_index << 8);
                if (pvars->alt_destination != -1 && (progress_flags[pvars->alt_flag + (level_current << 4)] & 0x80)) {
                    destination = moby_array + (pvars->alt_destination << 8);
                }
                destination_pvars = destination->pvar;
                position = destination->position;
                position.z = position.z + 0.2f;
                hero_teleport(&position, &destination->rotation, 0, 1);
                look_ready = 1;
                destination->state = 4;
                destination_pvars->unk_34 = 0;
                destination_pvars->unk_28 = 0;
                destination_pvars->unk_2C = 0;
                destination_pvars->unk_20 = 1.0f;
                destination_pvars->unk_24 = 1.0f;
                moby_play_sound(1, 0, destination);
                moby->state = 1;
                pvars->pos_x = 0.0f;
                pvars->pos2_x = 0.0f;
                pvars->vel_x = 0.0f;
                pvars->vel2_x = 0.0f;
                pvars->unk_34 = 1.95f;
            } else {
                if (pvars->unk_40 != 0) {
                    code_entry_accepted = 0;
                    request_level_change(0x10, 1);
                } else {
                    code_entry_accepted = 0;
                    request_level_change(0x18, 1);
                }
            }
        } else {
            draw_callback2_add(draw_moby_radius_ring, moby);
            approach_float(&pvars->unk_34, 0.0f, 0.080000006f);
        }
        break;
    case 4:
        if (pvars->unk_34 < 1.95f) {
            draw_callback2_add(draw_moby_radius_ring, moby);
            approach_float(&pvars->unk_34, 1.95f, 0.080000006f);
        } else if (pvars->pos2_x > 0.0f) {
            approach_eased(&pvars->pos2_x, &pvars->vel_x, 0.0f, teleporter_ease_accel * 0.00040000002f, teleporter_ease_decel * 0.00040000002f, teleporter_ease_max_speed * 0.020000001f);
        } else if (pvars->pos_x > 0.0f) {
            approach_eased(&pvars->pos_x, &pvars->vel2_x, 0.0f, teleporter_ease_accel * 0.00040000002f, teleporter_ease_decel * 0.00040000002f, teleporter_ease_max_speed * 0.020000001f);
        } else {
            moby->state = 1;
        }
        break;
    }
}
/* localdecomp:end func_L03_00323C48 */

/* localdecomp:start func_L03_003240B8 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 state;
} TeleporterL03ShowPromptVars;


/* Shows the teleporter's prompt message, chosen by the number at pvars +0x10. */
void teleporter_l03_show_prompt(struct Moby *moby) {
    switch (((TeleporterL03ShowPromptVars *)moby->pvar)->state) {
    case 0: message_slot_show(0, 12, 0x8BD, 1, 0, 0, 0); break;
    case 1: message_slot_show(0, 12, 0x14D6, 1, 0, 0, 0); break;
    case 2: message_slot_show(0, 12, 0x16B6, 1, 0, 0, 0); break;
    case 3: message_slot_show(0, 12, 0x16B7, 1, 0, 0, 0); break;
    case 4: message_slot_show(0, 12, 0x16B8, 1, 0, 0, 0); break;
    case 5: message_slot_show(0, 12, 0x16C2, 1, 0, 0, 0); break;
    default: message_slot_show(0, 12, 0x850, 1, 0, 0, 0); break;
    }
}
/* localdecomp:end func_L03_003240B8 */

/* localdecomp:start func_L03_00324190 */
typedef struct {
    vu0_v4 v[4];
    s32 color[4];
    f32 uv[4][2];
    long unk_70, tex0, unk_80, unk_88;
} TeleporterRingQuad;
typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ f32 radius;
} V_00324190;

extern s32 teleporter_ring_blend_a;
__asm__(".extern D_L03_001DCA78, 4");
extern s32 teleporter_ring_blend_b;
__asm__(".extern D_L03_001DCA7C, 4");
extern s32 teleporter_ring_blend_c;
__asm__(".extern D_L03_001DCA80, 4");
extern s32 teleporter_ring_blend_d;
__asm__(".extern D_L03_001DCA84, 4");
extern s32 teleporter_ring_texture;
__asm__(".extern D_L03_001DCA88, 4");
extern s32 teleporter_ring_color;
__asm__(".extern D_L03_001DCA8C, 4");
extern f32 teleporter_ring_uvs[][2] __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DCA90, 8");
extern f32 teleporter_ring_z_offset;
__asm__(".extern D_L03_001DCAB0, 4");
extern void mat4_from_mat3(void *, void *);
extern long fx_tex0(s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback: draws a band of 32 quads in a circle around the moby, its radius taken from
   pvars +0x34. The band grows taller as the radius drops below 1.15. */
void draw_moby_radius_ring(struct Moby *moby) {
    V_00324190 *pvars = moby->pvar;
    TeleporterRingQuad quad;
    vu0_v4 matrix[4];
    f32 t;
    f32 half_height;
    f32 angle;
    s32 i;
    s32 j;
    s32 k;

    mat4_from_mat3(matrix, &moby->matrix[0]);
    matrix[3] = moby->position;
    quad.tex0 = fx_tex0(teleporter_ring_texture);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_88 = teleporter_ring_blend_a | ((long)teleporter_ring_blend_b << 2) | ((long)teleporter_ring_blend_c << 4) | ((long)teleporter_ring_blend_d << 6) | 0x8000000000L;
    quad.unk_70 = 0;
    for (i = 0; i < 4; i++) {
        quad.uv[i][0] = teleporter_ring_uvs[i][0];
        quad.uv[i][1] = teleporter_ring_uvs[i][1];
        quad.color[i] = teleporter_ring_color;
    }
    half_height = 0.1f;
    if (pvars->radius < 1.15f) {
        t = (1.15f - pvars->radius) * 2.0f;
        if (t > 1.0f) {
            t = 1.0f;
        } else if (t < 0.0f) {
            t = 0.0f;
        }
        half_height = t + 0.1f;
        if (pvars->radius < 0.65f) {
            look_ready = 1;
        } else {
            look_ready = 0;
        }
    }
    for (j = 0; j < 32; j++) {
        for (k = 0; k < 4; k++) {
            angle = (f32)(j + k / 2) * 6.2839208f * 0.03125f - 3.14159f;
            quad.v[k].x = fast_cos(angle) * pvars->radius;
            quad.v[k].y = fast_sin(angle) * pvars->radius;
            quad.v[k].z = 0.0f;
            if (k & 1) {
                quad.v[k].z = teleporter_ring_z_offset + half_height + 0.0f;
            } else {
                quad.v[k].z = teleporter_ring_z_offset - half_height + 0.0f;
            }
            quad.v[k].w = 1.0f;
        }
        fx_quad_draw(&quad, matrix, 0);
    }
}
/* localdecomp:end func_L03_00324190 */
