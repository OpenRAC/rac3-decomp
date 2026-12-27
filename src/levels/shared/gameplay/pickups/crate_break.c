#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_camera.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_0033C520 */
#include "vu0.h"
typedef struct CrateBreakVars CrateBreakVars;
struct CrateBreakVars {
    u8 pad0[0xD0];
    struct Moby *above;
    struct Moby *below;
    u8 padd8[4];
    s32 flags;
    u8 pade0[0x1A];
    u8 bfa;
    u8 padfb[0x25];
    void *platform;
};
extern struct Hero hero;
extern vu0_v4 camera_position;
extern struct CameraTransform camera_transform;
extern CrateBreakView player_bolts;
extern struct Moby *hero_moby[];
extern u16 inferno_crate_help_count[];
extern s32 carry_platform;
extern s32 frame_counter;
extern s32 free_moby_count;
extern s32 crate_break_sound_frame;
extern s32 D_L01_001E1898;
extern s32 crate_debris_frame;
__asm__(".extern D_L01_001DCFAC, 4");
extern s32 crate_debris_count;
__asm__(".extern D_L01_001DCFB0, 4");
extern void crate_skill_point_12_count(void *);
extern void class_sound_play(s32, s32, struct Moby *, s32);
extern s32 moby_play_sound(s32, s32, struct Moby *);
extern s32 moby_is_class_500_to_540(void *);
extern u8 *particle_spawn_dust(void *, s32, s32, f32, f32, f32, f32, f32);
extern f32 int_approach(s32 *, s32, s32);
extern void moby_carry_delta(struct Moby *, void *, void *, void *);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void *explosion_spawn(void *pos, s32 notify, s32 w20, s32 w24, s32 w28, s32 w2C, s16 h32, s16 h30,
                        f32 scale, f32 last, f32 f6C, f32 f68,
                        s16 h18, s16 h1C, s16 h1A, s16 h1E, s16 h16, s16 h3C, s32 w64, s32 owner,
                        s32 u0, s32 u1, s32 u2, s32 u3, s32 u4, s32 u5,
                        s32 w58, s32 w5C, s32 w60, s16 h36);
extern u8 *big_blast_spawn(s32, void *, void *, f32, s32);
extern void hero_mesh_swap(s32);
extern void message_show(s32, s32, s32);
extern void help_show(s32, s32);

/* Breaks a crate: plays its sound, unlinks it from its stack, throws dust and pieces, then hides
   it. If explode is set it also explodes, and class 0x1F8 starts Inferno Mode. breaker, when
   given, is the object that broke it. */
void crate_break(struct Moby *crate, s32 explode, struct Moby *breaker) {
    vu0_v4 center;
    vu0_v4 away_dir;
    vu0_v4 offset;
    vu0_v4 to_camera;
    CrateBreakVars *vars;
    struct Moby *stacked;
    vu0_v4 *dust_pos;
    s32 frames_since_break;
    s32 debris_level;
    s32 piece_mask;
    s32 i;

    vars = crate->pvar;
    crate_skill_point_12_count(crate);
    if (abs_asm(frame_counter - crate_break_sound_frame) >= 2) {
        switch (crate->oclass) {
        case 0x1FA:
            class_sound_play(0, 0, crate, 0x1F4);
            break;
        case 0x1FF:
            class_sound_play(1, 0, crate, 0x1FF);
            break;
        default:
            moby_play_sound(0, 0, crate);
            break;
        }
        crate_break_sound_frame = frame_counter;
    }
    if (abs_asm(frame_counter - D_L01_001E1898) >= 2) {
        D_L01_001E1898 = frame_counter;
    }
    if (vars->above != 0) {
        ((struct CrateBreakVars *)vars->above->pvar)->below = vars->below;
        ((struct CrateBreakVars *)vars->above->pvar)->flags |= 0x24;
    }
    if (vars->below != 0) {
        moby_is_class_500_to_540(((struct CrateBreakVars *)vars->below->pvar)->above);
        ((struct CrateBreakVars *)vars->below->pvar)->above = vars->above;
        ((struct CrateBreakVars *)vars->below->pvar)->flags |= 0x24;
    }
    stacked = crate;
    dust_pos = &center;
    do {
        CrateBreakVars *v = stacked->pvar;
        v->flags |= 0x20;
        stacked = v->above;
    } while (stacked != 0);
    center = crate->position;
    center.z += 0.3f;
    particle_spawn_dust(dust_pos, 1, 0x40808080, 0.3f, 1.01f, 1.075f, 0.05f, 50000.0f);
    for (i = 0; i < 5; i++) {
        particle_spawn_dust(&center, 1, 0x40808080, 0.3f, 1.01f, 1.07f, 0.05f, 50000.0f);
    }
    if (breaker != 0) {
        away_dir = breaker->position;
    } else {
        vec_sub_ab(&away_dir, &crate->position, &hero_moby[0]->position);
    }
    frames_since_break = abs_asm(frame_counter - crate_debris_frame);
    if (frames_since_break >= 0xC9) {
        crate_debris_frame = frame_counter;
        crate_debris_count = 0;
    } else if (frame_counter != crate_debris_frame) {
        int_approach(&crate_debris_count, 0, frames_since_break >> 2);
        crate_debris_frame = frame_counter;
    }
    /* Fewer pieces the more have been thrown recently; `crate_debris_count` is that running count,
       decaying over time. */
    if (free_moby_count >= 0xFB && crate_debris_count < 5) {
        debris_level = 4;
    } else if (free_moby_count >= 0xC9 && crate_debris_count < 10) {
        debris_level = 3;
    } else if (free_moby_count >= 0x97 && crate_debris_count < 15) {
        debris_level = 2;
    } else {
        debris_level = 0;
        if (free_moby_count >= 0x65) {
            debris_level = crate_debris_count < 20;
        }
    }
    if (debris_level != 0) {
        piece_mask = 0;
        crate_debris_count = crate_debris_count + debris_level;
        switch (crate->oclass) {
        case 0x1F4:
        case 0x1FF:
            switch (debris_level) {
            case 1:
                piece_mask = 1;
                break;
            case 2:
                piece_mask = 5;
                break;
            case 3:
            default:
                piece_mask = 0x25;
                break;
            }
            break;
        case 0x1F5:
        case 0x200:
            piece_mask = (1 << (debris_level - 1)) - 1;
            if (piece_mask >= 0x10) {
                piece_mask = 15;
            }
            break;
        }
        if (piece_mask != 0) {
            qzero(&offset);
            if (vars->platform != 0 && carry_platform == 0) {
                moby_carry_delta(crate, vars->platform, &crate->position, &offset);
            }
            crate_debris_spawn(crate, piece_mask, &offset, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        }
    }
    crate->state = 3;
    crate->class_byte = 0xC;
    crate->mode_flags |= 1;
    crate->collision = 0;
    if (explode != 0) {
        vars->bfa = 1;
        vec_set_length(&offset, &crate->matrix[2], 0.5f);
        vec_add_ab(&offset, &offset, &crate->position);
        explosion_spawn(&offset, 0, 10, 10, 10, 10, 15, 0, 1.0f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x1010000, 0,
                          0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    }
    if (crate->oclass != 0x1F8) {
        return;
    }
    vec_sub_ba(&to_camera, &camera_position, &offset);
    vec_set_length(&to_camera, &to_camera, 1.0f);
    if (hero.giant_clank == 0) {
        player_bolts.unk_78 = player_bolts.unk_40;
        player_bolts.unk_40 = 4;
    }
    big_blast_spawn((s32)crate, &crate->position, &to_camera, 5.0f, 1);
    camera_transform.unk_40 = 0.2f;
    camera_transform.unk_48 = 0x4B;
    camera_transform.timer = 0x32;
    hero.giant_clank = 0x3E8;
    camera_transform.shake = 0.3f;
    camera_transform.timer_2C = 0;
    hero_mesh_swap(1);
    message_show(0x121A, -1, 0);
    if (inferno_crate_help_count[0] == 0) {
        help_show(0x1405, 0x107);
    }
}
/* localdecomp:end func_L01_0033C520 */

LINKER_REMNANT("asm/levels", func_L01_0033CBB8);
