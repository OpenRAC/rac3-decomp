#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/hero/hero_reset.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/sound.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_hero.h"
#include "structs/globals_ui.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"

typedef struct {
    u8 pad0[0x10];
    u8 unk_10;
    u8 pad11[2];
    u8 unk_13;
    u8 pad14[8];
    HeroResetView *entries[1];
} S_4DBFE8_Hdr;
typedef struct {
    u8 pad0[8];
    u8 unk_08;
    u8 pad9[0x3F];
    S_4DBFE8_Hdr *hdrs[1];
} S_4DBFE8_Tbl;
typedef unsigned long u64l;


/* localdecomp:start func_L01_004DF428 */
#include "vu0.h"

extern struct Hero hero;
extern struct PlayerBolts player_bolts;
extern struct HeroGravityCenter hero_gravity_center;
extern vu0_q level_gravity_point[] __attribute__((section(".sdata")));
extern s32 level_custom_gravity;
extern u8 *moby_array, *moby_array_end;
extern struct HeroSpawnTransform hero_spawn_transform;
extern short coll_hit_point_l01[];
extern s32 equipped_gun;
extern struct HeroJointSpring hero_joint_springs[];
extern Flag item_new[], item_owned[];
/* Resets the hero: restores kept armor, clears the hero block, finds the moby of class 0 and
   drops it onto the ground, then restores defaults (wrench in hand, full health of at least 10,
   empty joint springs and sound slots) and copies him into camera 0. */
void hero_reset(void) {
    extern void armor_change(s32);
    extern void fill_words(void *, s32, s32);
    extern void mat3_from_euler_vu0(void *,void *);
    extern void vec_set_length(void *, void *, f32);
    extern int coll_line(char *, char *, int, int, int);
    extern void hero_ground_probe(void);
    extern void hero_body_moby_sync(void);
    extern void hero_anim_cut(s32,s32);
    extern void xp_level_check(void);
    extern s32 rand_int(s32,s32);
    extern void objectives_refresh_all(void);
    extern s32 hero_camera_allowed(void);
    extern void camera_hero_copy(s32);
    extern void camera_reset_follow(s32,s32);
    s32 saved_values[7];
    /* vu0_v4 structs: their stack slots are fixed at the declaration (v1 at 0x20, v2 at 0x30),
     * so &v2 is formed on its own and hoisted out of the moby loop first, as retail has it. */
    vu0_v4 line_top, line_bottom;
    s32 i;
    struct Moby *moby;

    if (player_bolts.worn_armor==4 && *(s32 *)&player_bolts.kept_armor!=4) {
        player_bolts.worn_armor=(s16)*(s32 *)&player_bolts.kept_armor;
        armor_change(*(s32 *)&player_bolts.kept_armor);
    }
    for(i=0;i<7;i++) saved_values[i]=((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->saved[i].value;
    fill_words(&(*(HeroResetHeroBlock *)&hero),0,0x28e0);
    for(i=0;i<7;i++) saved_values[i]=((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->saved[i].value;
    if(level_custom_gravity) {
        hero_gravity_center.pos=level_gravity_point[0];
        hero_gravity_center.unk_2544=2;
    }
    for(i=0;&((struct Moby *)moby_array)[i]<(struct Moby *)moby_array_end;i++) {
        moby=&((struct Moby *)moby_array)[i];
        if(moby->oclass==0) {
            struct Moby *ratchet_moby;
            ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->body_moby=moby;
            mat3_from_euler_vu0(&*(vu0_q *)&moby->matrix[0],&*(vu0_q *)&moby->rotation);
            ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->rot=((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->body_moby->rot[3];
            vec_set_length(&line_bottom,&((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->body_moby->rot[2],-3.0f);
            vec_set_length(&line_top,&((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->body_moby->rot[2],1.0f);
            ratchet_moby=((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->body_moby;
            vec_add_ab(&line_top, &line_top, &*(vu0_q *)&ratchet_moby->position);
            vec_add_ab(&line_bottom, &line_bottom, &*(vu0_q *)&ratchet_moby->position);
            if(coll_line((char *)&line_top,(char *)&line_bottom,2,(s32)ratchet_moby,0))
                ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->body_moby->pos=*(vu0_q *)coll_hit_point_l01;
            ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->body_moby->flags|=2;
            ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->own_moby=(u8 *)((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->body_moby;
            ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->pos=((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->body_moby->pos;
            hero_ground_probe();
            hero_body_moby_sync();
            hero_anim_cut(0,0);
            hero_spawn_transform.pos=((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->pos;
            hero_spawn_transform.rot=((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->rot;
            break;
        }
    }
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->body_moby->flag62=255;
    if(!equipped_gun) equipped_gun=9;
    for(i=0;i<43;i++) {
        HeroResetEffect *r=(HeroResetEffect *)&hero_joint_springs[i];
        ((HeroResetEffect *)hero_joint_springs)[i].active=0;
        qzero(&((HeroResetEffect *)hero_joint_springs)[i].unk_60);qzero(&((HeroResetEffect *)hero_joint_springs)[i].unk_40);qzero(&((HeroResetEffect *)hero_joint_springs)[i].unk_50);
        qzero(&((HeroResetEffect *)hero_joint_springs)[i].unk_90);qzero(&((HeroResetEffect *)hero_joint_springs)[i].unk_70);qzero(&((HeroResetEffect *)hero_joint_springs)[i].unk_80);
    }
    { s32 m1=-1; for(i=8;i>=0;i--) ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->reset[i]=m1; }
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->pickup_reach=2.125f;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->pickup_reach_up=1.25f;
    if(player_bolts.max_health<10) player_bolts.max_health=10;
    if(!player_bolts.max_health) xp_level_check();
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->count=player_bolts.max_health;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->health_clank=4;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->count2=(s16)((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->count;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->idle_timer=rand_int(150,250);
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->glance_gain=0.007f;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->glance_damping=0.3f;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->unk_E90=1.15f;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->unk_E94=(&(*(HeroResetHeroBlock *)&hero))->unk_88;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->unk_E98=0.12f;
    item_owned[0].enabled=1;
    item_new[0].enabled=1;
    objectives_refresh_all();
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->pack_moves_locked=0;
    if(hero_camera_allowed() && ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->camera_request!=4 && ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->camera_request!=81)
        ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->camera_request=32;
    else if(((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->camera_request==32) ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero))->camera_request=0;
    camera_hero_copy(0);
    camera_reset_follow(0,1);
}
/* localdecomp:end func_L01_004DF428 */

/* localdecomp:start func_L01_004DF840 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 value;
    /* 0x04 */ u8 pad[28];
} CameraOptionRow;
extern struct Hero hero_004DF840;
extern s32 D_001D4C40_sda;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01_004DF840[];
extern u8 display_is_50hz[];
extern CameraOptionRow camera_invert_v_options[], camera_invert_h_options[], camera_speed_options[];
extern u8 *swing_node_mobys[32], *swing_node_alt_mobys[32], *swing_target_mobys[32], *lock_candidate_mobys[32];
extern u8 *moby_array;
extern u8 *moby_list_last;
/* Sets the hero up at level start: eye height and first-person camera, the camera for the saved
   camera setting, copies of the camera option rows, and tables of up to 32 mobys each of classes
   0x323, 0x2F6 and 0x99D and of those whose class byte +0x46 is 23. */
void hero_level_start(void) {
    extern s32 item_quick_select_listed(s32);
    extern void recent_guns_push(s32);
    extern void hero_clear_queued_sequence(void);
    extern void hero_change_state(s32, s32);
    extern void camera_hero_copy(s32);
    extern void vec_set_length(void *, void *, f32);
    extern void fps_cam_init(void *, void *, f32, s32, f32);
    extern void hero_camera_set(s32);
    extern void (**class_vtable_get(s32, s32, s32))(void);
    vu0_v4 eye_pos;
    s32 gun;
    s32 k0, k1, k2, k3;
    struct Moby *moby;
    u8 *option_row;
    void (**callback)(void);
    gun = equipped_gun;
    hero_004DF840.capsule_top = 0.8f;
    hero_004DF840.capsule_bottom = 0.7f;
    hero_004DF840.radius = 0.45f;
    hero_004DF840.capsule_top_target = 0.8f;
    hero_004DF840.capsule_bottom_target = 0.7f;
    (&equipped_gun)[2] = 0;
    if (gun != 9 && (((u8 *)&weapon_table_l01_004DF840[item_weapon_rows[gun]])[0] != 0 || item_quick_select_listed(gun))) {
        recent_guns_push(D_001D4C40_sda);
    }
    hero_004DF840.state = 0;
    hero_004DF840.anim_key_rate = 1.0f;
    hero_clear_queued_sequence();
    hero_change_state(0, 1);
    camera_hero_copy(0);
    hero_004DF840.unk_27D4 = -1;
    hero_004DF840.unk_27D8 = -1;
    hero_004DF840.unk_27DC = -1;
    hero_004DF840.look_eye_height = 1.75f;
    vec_set_length(&eye_pos, &hero_004DF840.unk_10[16], 1.75f);
    vec_add_ab(&eye_pos, &eye_pos, &hero_004DF840.pos);
    fps_cam_init(hero_004DF840.look_cam_matrix, &eye_pos, hero_004DF840.rot.z, (s32)hero_004DF840.body_moby, 0.0f);
    hero_004DF840.unk_1628 = hero_004DF840.unk_1480;
    hero_004DF840.unk_162C = &hero_004DF840.unk_14B0[0];
    hero_camera_set(display_is_50hz[0xA4]);
    if (display_is_50hz[0xA4] == 1) {
        hero_004DF840.look_cam_offset.x = -6.0f;
        hero_004DF840.look_cam_offset.z = 0.0f;
        hero_004DF840.look_cam_offset_len = 6.0f;
    }
    {
    s32 n;
    option_row = display_is_50hz + 0x74;
    for (n = 0; n < 3; n++) {
        camera_invert_v_options[n].value = *(s32 *)(option_row - 0x60);
        camera_invert_h_options[n].value = *(s32 *)(option_row - 0x30);
        camera_speed_options[n].value = *(s32 *)option_row;
        option_row += 0x10;
    }
    }
    hero_004DF840.unk_28C4 = 0;
    { s32 n; for (n = 31; n >= 0; n--) swing_node_mobys[n] = 0; }
    { s32 n; for (n = 31; n >= 0; n--) swing_node_alt_mobys[n] = 0; }
    { s32 n; for (n = 31; n >= 0; n--) swing_target_mobys[n] = 0; }
    { s32 n; for (n = 31; n >= 0; n--) lock_candidate_mobys[n] = 0; }
    for (moby = moby_array; moby < moby_list_last; moby++) {
        s32 class_id = moby->oclass;
        if (class_id == 0x323) {
            for (k0 = 0; k0 < 32; k0++) {
                if (!swing_node_mobys[k0]) { swing_node_mobys[k0] = moby; break; }
            }
        } else if (class_id == 0x2F6) {
            for (k1 = 0; k1 < 32; k1++) {
                if (!swing_node_alt_mobys[k1]) { swing_node_alt_mobys[k1] = moby; break; }
            }
        } else if (class_id == 0x99D) {
            for (k2 = 0; k2 < 32; k2++) {
                if (!swing_target_mobys[k2]) { swing_target_mobys[k2] = moby; break; }
            }
        } else if (moby && moby->pclass && (((u8 *)moby->pclass))[0x46] == 23) {
            for (k3 = 0; k3 < 32; k3++) {
                if (!lock_candidate_mobys[k3]) { lock_candidate_mobys[k3] = moby; break; }
            }
        }
    }
    callback = class_vtable_get(0x1E6F, 0, 12);
    if (callback) (*callback)();
}
/* localdecomp:end func_L01_004DF840 */

/* localdecomp:start func_L01_004DFCC8 */


extern void anim_frame_unpack(HeroResetView **, HeroResetView *, s32, s32);
extern void copy_qwords(s32, HeroResetView *, s32);
extern void flush_cache_syscall(s32);

/* Writes keyframe `keyframe` of a moby's sequence to `out` and returns `out`: an uncompressed
   frame is copied, a compressed one (address with a high nibble set) is unpacked. */
s32 moby_anim_frame(struct Moby *moby, s32 sequence, s32 keyframe, s32 out) {
    S_4DBFE8_Tbl *moby_class = moby->pclass;
    S_4DBFE8_Hdr *seq_header = moby_class->hdrs[sequence];
    HeroResetView *frame = seq_header->entries[keyframe];
    if ((u32)frame & 0xF0000000) {
        anim_frame_unpack(&seq_header->entries[seq_header->unk_10] + seq_header->unk_13, frame, out, moby_class->unk_08);
    } else {
        copy_qwords(out, frame, (frame->unk_06 + 1) << 4);
    }
    flush_cache_syscall(0);
    return out;
}
/* localdecomp:end func_L01_004DFCC8 */

/* localdecomp:start func_L01_004DFD60 */
extern s32 hero_health[];
extern s32 hero_max_health[];

/*
 * Whether health (`hero_health`) over the most health (`hero_max_health`) is 0.2 or less: the idle
 * then stands hurt.
 */
s32 hero_low_health(void) {
    return (f32)hero_health[0] / (f32)hero_max_health[0] <= 0.2f;
}
/* localdecomp:end func_L01_004DFD60 */

/* localdecomp:start func_L01_004DFDB0 */
extern s32 hero_joint2_attachment_enabled;
extern struct WeaponRow weapon_table_l01[];
extern s32 hero_item_in_slot(s32 slot);
extern s32 hero_low_health(void);

/*
 * The idle's sequence: 20 or 29 in critter mode 1, 1 in mode 3; a held gun's whole-body firing
 * sequence while firing; 74 at low health; 85 strafing, else 0.
 */
s32 hero_idle_sequence(s32 firing) {
    switch (hero.body_kind) {
    case 1:
        return hero_joint2_attachment_enabled == 0 ? 20 : 29;
    case 3:
        return 1;
    }
    if (firing && hero.firing_held && hero.gun_points_up == 0) {
        s32 item = hero_item_in_slot(0);
        struct WeaponRow *gun = weapon_table_l01 + item_weapon_rows[item];
        return gun->fire_anim;
    }
    if (hero_low_health()) {
        return 74;
    }
    if (hero.strafe_flag_wade) {
        return 85;
    }
    return 0;
}
/* localdecomp:end func_L01_004DFDB0 */

/* localdecomp:start func_L01_004DFE80 */
/* Returns the sequence number unchanged; the hero code passes moby sequence bytes through it
   before comparing them. */
s32 hero_sequence_passthrough(s32 sequence) {
    return sequence;
}
/* localdecomp:end func_L01_004DFE80 */

/* localdecomp:start func_L01_004DFE88 */
extern f32 armor_damage_factors[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBF90, 8");
/* Returns the damage factor for an armor level, from the table `armor_damage_factors`. */
f32 hero_armor_damage_factor(s32 armor) {
    return armor_damage_factors[armor];
}
/* localdecomp:end func_L01_004DFE88 */

/* localdecomp:start func_L01_004DFEA0 */
extern s16 armor_worn[]; /* the armor worn, 0-4 */
extern s32 level_current; /* the level */
extern u8 progress_flags[][16]; /* each level's areas' flags: 0x80 no help */
extern s32 area_deaths[][16]; /* each level's areas' deaths */
extern f32 hero_armor_damage_factor(s32 armor); /* the armor's damage factor */
extern s32 help_measure(s32 level, s32 area);
extern void hud_health_show(s32 frames);

/*
 * Health -= damage x the armor's factor x the help measure's, rounded, at least 1; never below 0.
 */
void hero_damage(s32 damage) {
    s32 armor;
    f32 factor;
    s32 deaths;

    if (damage == 0) {
        return;
    }
    armor = armor_worn[0];
    if (armor >= 5) {
        armor = 4;
    }
    if (armor < 0) {
        armor = 0;
    }
    factor = hero_armor_damage_factor(armor);
    /* where he keeps dying: less over a measure of 250 and 6 deaths */
    if (hero.body_kind == 0 &&
        !(progress_flags[level_current][hero.area & 0xF] & 0x80)) {
        deaths = area_deaths[level_current][hero.area & 0xF];
        if (help_measure(level_current, hero.area) > 250 && deaths > 6) {
            /* 0.07 less a death over 6, at most 0.5 less */
            f32 ease = (deaths - 6) * 0.0700000003f;
            if (ease > 0.5f) {
                ease = 0.5f;
            }
            ease = 1.0f - ease;
            factor *= ease;
        }
    }
    /* where he seldom dies: more under a measure of 50 with no deaths or one */
    if (hero.body_kind == 0 &&
        !(progress_flags[level_current][hero.area & 0xF] & 0x80)) {
        deaths = area_deaths[level_current][hero.area & 0xF];
        if (help_measure(level_current, hero.area) < 50 && deaths < 2) {
            if (deaths == 0) {
                factor *= 1.20000005f; /* x 1.2 with no deaths */
            } else if (deaths == 1) {
                factor *= 1.10000002f; /* x 1.1 with one */
            }
        }
    }
    if (hero.body_kind == 0 && damage > 0) {
        damage = (s32)(damage * factor + 0.5f);
        if (damage < 1) {
            damage = 1;
        }
    }
    hero.health -= damage;
    if (hero.health < 0) {
        hero.health = 0;
    }
    hud_health_show(300);
}
/* localdecomp:end func_L01_004DFEA0 */

/* localdecomp:start func_L01_004E0100 */
extern s32 hero_moby[];
extern s32 hero_back_clank[];
extern s32 hero_held_item_moby[];

/*
 * Returns the moby a joint spring of this kind turns: the hero's body for kinds 0, 2, 3, 4 and 6,
 * the Clank on his back for 1, the item moby for 7, else 0.
 */
s32 hero_spring_moby(s32 kind) {
    if (kind == 0 || kind == 2 || kind == 3 || kind == 4 || kind == 6) {
        return hero_moby[0];
    }
    if (kind == 1) {
        return hero_back_clank[0];
    }
    if (kind == 7) {
        return hero_held_item_moby[0];
    }
    return 0;
}
/* localdecomp:end func_L01_004E0100 */

/* localdecomp:start func_L01_004E0160 */
#include "vu0.h"
extern u8 hero_body_kind[];
/* Steps one joint spring: eases its three angles and scale toward their targets, hands the moby
   the resulting joint turn (removing the hook once everything has settled at rest), then zeroes
   the targets. */
void hero_joint_spring_step(struct HeroJointSpring *spring)
{
    extern s32 hero_spring_moby(s32);
    extern void moby_remove_joint_layer_004E0160(struct Moby *, JointTurn *);
    extern void joint_layer_hook_004E0160(struct Moby *, s32, JointTurn *);
    extern void angle_spring(f32 *, f32 *, f32, f32, f32, f32, s32);
    extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
    extern void matrix_from_angles_xyz(void *, void *);
    struct HeroJointSpringRecord *spring_bytes=(struct HeroJointSpringRecord *)spring;
    struct Moby *moby=(struct Moby *)hero_spring_moby(spring_bytes->kind);
    if (!moby) return;
    if (hero_body_kind[0] == 0) {
        s32 kind=spring_bytes->kind;
        if (kind==4 || kind==2 || kind==6 || kind==7 || kind==3) return;
    } else if (spring_bytes->kind==0) return;
    if (spring_bytes->direction.x==0.0f && spring_bytes->direction.y==0.0f && spring_bytes->direction.z==0.0f &&
        spring_bytes->target.x==0.0f && spring_bytes->target.y==0.0f && spring_bytes->target.z==0.0f &&
        fabs_asm(spring_bytes->unk_70.x)<0.003f && fabs_asm(spring_bytes->unk_70.y)<0.003f && fabs_asm(spring_bytes->unk_70.z)<0.003f &&
        spring_bytes->unk_AC==1.0f &&
        fabs_asm(spring_bytes->angle_x)<0.005f && fabs_asm(spring_bytes->angle2_x)<0.005f && fabs_asm(spring_bytes->angle3_x)<0.005f) {
        if (spring_bytes->unk_01) moby_remove_joint_layer_004E0160(moby,(JointTurn *)spring);
    } else {
        angle_spring(&spring_bytes->angle_x,(f32 *)spring_bytes->unk_50,spring_bytes->direction.x,spring_bytes->gain*1.44f,spring_bytes->damping*1.44f,0.0f,2);
        angle_spring(&spring_bytes->angle2_x,(f32 *)spring_bytes->unk_54,spring_bytes->direction.y,spring_bytes->gain*1.44f,spring_bytes->damping*1.44f,0.0f,2);
        angle_spring(&spring_bytes->angle3_x,(f32 *)spring_bytes->unk_58,spring_bytes->direction.z,spring_bytes->gain*1.44f,spring_bytes->damping*1.44f,0.0f,2);
        game_spring(&spring_bytes->unk_70.x,(f32 *)spring_bytes->unk_80,spring_bytes->target.x,spring_bytes->gain,spring_bytes->damping,0.0f);
        game_spring(&spring_bytes->unk_70.y,(f32 *)spring_bytes->unk_84,spring_bytes->target.y,spring_bytes->gain,spring_bytes->damping,0.0f);
        game_spring(&spring_bytes->unk_70.z,(f32 *)spring_bytes->unk_88,spring_bytes->target.z,spring_bytes->gain,spring_bytes->damping,0.0f);
        if (!spring_bytes->unk_01) joint_layer_hook_004E0160(moby,spring_bytes->point,(JointTurn *)spring);
        matrix_from_angles_xyz(spring_bytes->quat,&spring_bytes->angle_x);
        spring_bytes->unk_30=spring_bytes->unk_70;
        spring_bytes->unk_20=spring_bytes->unk_AC;
        spring_bytes->unk_24=spring_bytes->unk_AC;
        spring_bytes->unk_28=spring_bytes->unk_AC;
    }
    qzero(&spring_bytes->target);
    qzero(&spring_bytes->direction);
    spring_bytes->unk_AC=1.0f;
}
/* localdecomp:end func_L01_004E0160 */

/* localdecomp:start func_L01_004E04A0 */
void hero_joint_spring_step(struct HeroJointSpring *);
/* Steps all 43 of the hero's joint springs. */
void hero_joint_springs_update(void) {
    s32 i;
    for (i = 0; i < 43; i++) hero_joint_spring_step(&hero_joint_springs[i]);
}
/* localdecomp:end func_L01_004E04A0 */

/* localdecomp:start func_L01_004E04E8 */
#include "vu0.h"
/* one of the hero's joint springs (43 of them at `hero_joint_springs`) */
typedef struct {
    u8 unk_00;
    u8 active;
    u8 unk_02[0x40 - 2];
    vu0_q unk_40;
    u8 unk_50[0x60 - 0x50];
    vu0_q unk_60;
    u8 unk_70[0x90 - 0x70];
    vu0_q unk_90;
    u8 unk_A0[2];
    s16 kind;
    u8 unk_A4[0xAC - 0xA4];
    f32 unk_AC;
} HeroJointSpring;
extern void moby_remove_joint_layer_004E04E8(void *moby, void *spring);

/* from rac2-decomp's func_L00_002A53B8 */
void hero_joint_springs_reset(void) {
    s32 i;
    s32 moby;

    /* Reset all 43 joint springs: unhook the active ones from their mobys, zero their angles and
       targets, set their scale to 1. */
    for (i = 0; i < 43; i++) {
        if (((HeroJointSpring *)hero_joint_springs)[i].active != 0) {
            moby = hero_spring_moby(((HeroJointSpring *)hero_joint_springs)[i].kind);
            if (moby != 0) {
                moby_remove_joint_layer_004E04E8((void *)moby, &((HeroJointSpring *)hero_joint_springs)[i]);
            }
        }
        qzero(&((HeroJointSpring *)hero_joint_springs)[i].unk_40);
        qzero(&((HeroJointSpring *)hero_joint_springs)[i].unk_60);
        qzero(&((HeroJointSpring *)hero_joint_springs)[i].unk_90);
        ((HeroJointSpring *)hero_joint_springs)[i].unk_AC = 1.0f;
    }
}
/* localdecomp:end func_L01_004E04E8 */

/* localdecomp:start func_L01_004E0580 */
extern s32 frame_counter;
extern s32 frame_counter_004E0580;
__asm__(".extern D_L01_001DFB40_004E0580, 4");
/* Schedules the hero's blink: when not blinking and the scheduled frame has passed, starts one
   and sets the next 17 frames plus two random delays ahead (25 frames ahead when no delay range
   is set). */
void hero_blink_timer(void) {
    extern s32 rand_below(s32);
    s32 first_delay, second_delay;
    struct Hero *ratchet=(struct Hero *)&hero;
    if (ratchet->blink_frame==0) {
        s32 range=ratchet->blink_delay_range;
        s32 now=frame_counter_004E0580;
        if (range==0) {
            ratchet->next_blink_frame=frame_counter+25;
        } else if (ratchet->next_blink_frame<now) {
            ratchet->blink_frame=1;
            first_delay=rand_below(ratchet->blink_delay_range);
            second_delay=rand_below(ratchet->blink_delay_range);
            ratchet->next_blink_frame=(s32)((long)frame_counter + (s32)((u32)first_delay+17)) + second_delay;
        }
    }
}
/* localdecomp:end func_L01_004E0580 */

/* localdecomp:start func_L01_004E0618 */
/* Ps2EeAs reaches these tables through $gp only if it knows before the use that they are small
   data (retail's own file defined them there); gcc gives no size for them. */
__asm__(".extern D_L01_001DBE98, 0");
__asm__(".extern D_L01_001DBE68, 0");
typedef struct {
    u8 pad0[0x60];
    f32 target_x;
    f32 target_y;
    f32 target_z;
    u8 pad6C[0xB0 - 0x6C];
} HeroResetSpring;
/* the hero's joint springs (43, from `hero_joint_springs`) */
typedef struct {
    HeroResetSpring others[3];
    HeroResetSpring neck;
    HeroResetSpring others2[8];
    HeroResetSpring eyes;
} HeroSpringLayout;
/* a joint turn record (`joint_layer_hook`) on one of his eyelid joints */
typedef struct {
    u8 pad0[0xEA0];
    JointTurn lids[7];
    u8 pad1060[0x1160 - 0x1060];
    s32 blink;
    u8 pad1164[0x25C0 - 0x1164];
    struct Moby *moby;
} HeroEyelidState;
extern s32 hero_eyelid_joints[] __attribute__((section(".sdata")));
extern f32 hero_blink_amounts[] __attribute__((section(".sdata")));
extern vu0_q hero_eyelid_rotations[];
extern vu0_q hero_eyelid_scales[];
extern vu0_q hero_eyelid_translations[];
extern void hero_blink_timer(void);
extern void joint_layer_hook(struct Moby *moby, s32 joint, JointTurn *lid);
extern void moby_remove_joint_layer(struct Moby *moby, JointTurn *lid);

/*
 * HeroResetSpring 12 (the eyes' parent) takes the neck's targets: pitch / 2.8 within -10..17 deg, yaw x
 * 0.25 within +-8.5 deg (+-7 and +-2 deg in sequences 1 and 2); then the blink: its frames turn
 * his eyelids, and they let go when it ends.
 */
void hero_eyes_follow(void) {
    f32 yaw;
    f32 pitch;
    s32 i;
    s32 j;
    s32 k;

    yaw = (*(HeroSpringLayout *)hero_joint_springs).neck.target_z * 0.25f;
    (*(HeroSpringLayout *)hero_joint_springs).eyes.target_z = yaw;
    if (yaw > DEG_TO_RAD(8.5f)) {
        (*(HeroSpringLayout *)hero_joint_springs).eyes.target_z = DEG_TO_RAD(8.5f);
    } else if (yaw < -DEG_TO_RAD(8.5f)) {
        (*(HeroSpringLayout *)hero_joint_springs).eyes.target_z = -DEG_TO_RAD(8.5f);
    }
    pitch = (*(HeroSpringLayout *)hero_joint_springs).neck.target_y / 2.79999995f;
    (*(HeroSpringLayout *)hero_joint_springs).eyes.target_y = pitch;
    if (pitch > DEG_TO_RAD(17.0f)) {
        (*(HeroSpringLayout *)hero_joint_springs).eyes.target_y = DEG_TO_RAD(17.0f);
    }
    if ((*(HeroSpringLayout *)hero_joint_springs).eyes.target_y < -DEG_TO_RAD(10.0f)) {
        (*(HeroSpringLayout *)hero_joint_springs).eyes.target_y = -DEG_TO_RAD(10.0f);
    }
    if ((u8)((*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).moby->cur_seq - 1) < 2) {
        if ((*(HeroSpringLayout *)hero_joint_springs).eyes.target_z > DEG_TO_RAD(2.0f)) {
            (*(HeroSpringLayout *)hero_joint_springs).eyes.target_z = DEG_TO_RAD(2.0f);
        }
        if ((*(HeroSpringLayout *)hero_joint_springs).eyes.target_z < -DEG_TO_RAD(2.0f)) {
            (*(HeroSpringLayout *)hero_joint_springs).eyes.target_z = -DEG_TO_RAD(2.0f);
        }
        if ((*(HeroSpringLayout *)hero_joint_springs).eyes.target_y > DEG_TO_RAD(7.0f)) {
            (*(HeroSpringLayout *)hero_joint_springs).eyes.target_y = DEG_TO_RAD(7.0f);
        }
        if ((*(HeroSpringLayout *)hero_joint_springs).eyes.target_y < -DEG_TO_RAD(7.0f)) {
            (*(HeroSpringLayout *)hero_joint_springs).eyes.target_y = -DEG_TO_RAD(7.0f);
        }
    }
    hero_blink_timer();
    if ((*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).blink == 0) {
        return;
    }
    if (++(*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).blink >= 12) {
        (*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).blink = 0;
    }
    if ((*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).blink == 0) {
        /* the blink is over: the lids let go */
        for (i = 0; i < 7; i++) {
            if ((*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).lids[i].active) {
                moby_remove_joint_layer((*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).moby, &(*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).lids[i]);
            }
        }
        return;
    }
    for (j = 0; j < 7; j++) {
        if (!(*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).lids[j].active) {
            joint_layer_hook((*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).moby, hero_eyelid_joints[j], &(*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).lids[j]);
            (*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).lids[j].set = 1;
            (*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).lids[j].a = hero_eyelid_rotations[j];
            (*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).lids[j].b = hero_eyelid_scales[j];
            (*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).lids[j].c = hero_eyelid_translations[j];
        }
    }
    for (k = 0; k < 7; k++) {
        (*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).lids[k].amount = hero_blink_amounts[(*(HeroEyelidState *)&(*(HeroResetHeroBlock *)&hero)).blink];
    }
}
/* localdecomp:end func_L01_004E0618 */

/* localdecomp:start func_L01_004E0920 */
extern u8 cheat_big_clank;
extern f32 big_clank_scale __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBD3C, 4");
extern f32 approach_float(f32 *, f32, f32);
extern s32 timer_tick_short(void *);
extern f32 fast_sin(f32);
extern s32 rand_int(s32, s32);

/* hero_glow_color: the hero's moby colour, red 0x38 (0x88 at low health) and a green and blue that
   pulse with a 92-frame sine; while `fade` (0x20E) runs, the colour fades in over its first 17
   and out over its last 4 of 37 frames. Then the flash timer (0x116C/0x116E) in sequence 1. */
void hero_glow_colour_get(void) {
    struct Moby *moby;
    s32 period;
    s32 wave_r;
    s32 wave_g;
    s32 red;
    s32 green;
    s32 blue;
    s32 alpha;
    s32 dr;
    f32 s;
    f32 f;
    s32 fade;
    s32 len;
    s32 in;
    s32 out;

    if (cheat_big_clank) {
        approach_float(&big_clank_scale, 1.8f, 0.05f);
    } else {
        approach_float(&big_clank_scale, 1.0f, 0.05f);
    }
    if ((u8)(hero.body_kind - 1) < 2) {
        moby = (struct Moby *)hero.body_moby;
    } else if (hero.pack_moves_locked != 0) {
        return;
    } else {
        moby = (*(HeroGlowColorState *)&(*(HeroResetHeroBlock *)&hero)).other;
    }
    if (moby == 0) {
        return;
    }
    moby->mode_flags |= 0x10;
    alpha = 0x80;
    red = 0x38;
    green = 0x88;
    if (hero_low_health()) {
        red = 0x88;
    }
    period = 92;
    s = fast_sin((f32)(frame_counter % period) / (f32)period * 2.0f * 3.14159274f + -3.14159274f);
    wave_r = (s32)(s * 24.0f) + 12;
    wave_g = (s32)(s * 48.0f) + 24;
    red += wave_r;
    blue = wave_r + 64;
    green += wave_g;
    fade = (*(HeroGlowColorState *)&(*(HeroResetHeroBlock *)&hero)).fade;
    if (fade != 0) {
        len = 37;
        in = 17;
        out = 4;
        f = 1.0f;
        if (fade > len - out) {
            f = (f32)(len - fade) / (f32)out;
        }
        if (fade < in) {
            f = (f32)fade / (f32)in;
        }
        dr = (s32)((f32)wave_r * f);
        red -= dr;
        green -= (s32)((f32)wave_g * f);
        blue -= dr;
        red += (s32)(f * 112.0f);
        green -= (s32)(f * 72.0f);
    }
    moby->glow_color = (alpha << 24) | (blue << 16) | (green << 8) | red;
    if (hero.body_kind != 0) {
        return;
    }
    if (hero.state == 0x81) {
        return;
    }
    if (timer_tick_short(&hero.clank_blink_delay)) {
        if (moby->cur_seq == 1) {
            (*(HeroGlowColorState *)&(*(HeroResetHeroBlock *)&hero)).timer = rand_int(42, 167);
            (*(HeroGlowColorState *)&(*(HeroResetHeroBlock *)&hero)).flash = 1;
        }
    }
    if ((*(HeroGlowColorState *)&(*(HeroResetHeroBlock *)&hero)).flash != 0) {
        if (++(*(HeroGlowColorState *)&(*(HeroResetHeroBlock *)&hero)).flash >= 22) {
            (*(HeroGlowColorState *)&(*(HeroResetHeroBlock *)&hero)).flash = 0;
        }
    }
}
/* localdecomp:end func_L01_004E0920 */

/* localdecomp:start func_L01_004E0C18 */
typedef struct {
    u8 pad0[0x1A58];
    u8 *unk_1A58;
    u8 pad1A5C[0x25C0 - 0x1A5C];
    u8 *body_moby;
} HeroJoint2AttachmentState;

__asm__(".extern D_L01_001DBD54, 4");
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void moby_attach_to_joint(u8 *, u8 *, s32, s32);
extern void hero_anim_layers_update(void *, s32);
extern u8 D_001A65F0[];

/*
 * While `hero_joint2_attachment_enabled` is set, keeps a moby of class 0x1AB5 spawned and attached
 * to joint 2 of the hero's moby, runs its update, then updates the entry.
 */
void hero_joint2_attachment_update(void) {
    if (hero_joint2_attachment_enabled != 0) {
        if ((*(HeroJoint2AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).unk_1A58 == 0) {
            (*(HeroJoint2AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).unk_1A58 = moby_spawn(0x1AB5, 0x80);
            if ((*(HeroJoint2AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).unk_1A58 == 0) {
                goto done;
            }
            moby_follow_parent((*(HeroJoint2AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).unk_1A58, (u8 *)hero.body_moby);
            if ((*(HeroJoint2AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).unk_1A58 == 0) {
                goto done;
            }
        }
        moby_attach_to_joint((u8 *)hero.body_moby, (*(HeroJoint2AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).unk_1A58, 2, 0);
        ((void (*)(u8 *)) ((struct Moby *) (*(HeroJoint2AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).unk_1A58)->update)((*(HeroJoint2AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).unk_1A58);
done:
        hero_anim_layers_update(D_001A65F0, 1);
    }
}
/* localdecomp:end func_L01_004E0C18 */

/* localdecomp:start func_L01_004E0CB0 */
extern s32 hero_draw_callback_pending[];
extern void hero_queue_glow_draw(void);

/* If the word at hero +0x1A54 is set, queues the hero's draw callback through `hero_queue_glow_draw`. */
void hero_draw_callback_queue_if_set(void) {
    if (hero_draw_callback_pending[0]) {
        hero_queue_glow_draw();
    }
}
/* localdecomp:end func_L01_004E0CB0 */

/* localdecomp:start func_L01_004E0CD8 */


typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ f32 unk_24;
} HeroJoint5AttachmentEffectUnk24View;


/*
 * Keeps a glow moby (class 0x4B4) on joint 7 of the hero's moby and eases its color toward a
 * pulse; while the timer runs, the color follows the kind (1-4) and a sound plays on alternate
 * frames early on.
 */
void update_hero_joint_effect(void) {
    extern u8 *moby_spawn(s32, s32);
    extern void moby_update_bounds(void *);
    extern void moby_point_position(u8 *, s32, void *);
    extern void moby_joint_matrix(u8 *, s32, void *);
    extern void copy_matrix_rows3(void *, void *);
    extern void hero_queue_glow_draw(void);
    extern f32 approach_float(f32 *, f32, f32);
    extern f32 angle_add(f32, f32);
    extern s32 timer_tick_short(void *);
    extern void moby_play_sound(s32, s32, u8 *);
    extern f32 fast_sin(f32);
    extern s32 colour_lerp(s32, s32, f32);
    struct { vu0_q joint; vu0_q matrix[4]; } work;
    s32 pulse_from, pulse_to, color;
    f32 scale;
    if ((*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect == 0) {
        (*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect = moby_spawn(0x4B4, 0x80);
        if ((*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect) {
            ((struct HeroJoint5AttachmentEffect *)(*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect)->color = 0x801432D7;
            hero.unk_28AC = 0x301432D7;
            ((HeroGlowEffectStateEffectView *)(*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect)->unk_10 = *(vu0_q *)&hero.pos;
            ((HeroGlowEffectStateEffectView *)(*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect)->unk_F0 = *(vu0_q *)&hero.rot;
            ((struct HeroJoint5AttachmentEffect *)(*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect)->unk_32 = 64;
            (*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect[0x31] = 1;
            (*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect[0x30] = 0;
            ((struct HeroJoint5AttachmentEffect *)(*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect)->unk_34 = 0;
            ((struct HeroJoint5AttachmentEffect *)(*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect)->unk_2C *= 1.7f;
            ((HeroGlowEffectStateEffectView *)(*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect)->unk_34 |= 0x10;
            moby_update_bounds((*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect);
        }
    }
    if ((*(u8 *)&hero.body_moby->mode_flags ^ 1) & 1) {
        moby_point_position((u8 *)hero.body_moby, 7, &work.joint);
        (*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).joint = work.joint;
        hero_queue_glow_draw();
        if ((*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect) {
            vu0_q *mat = work.matrix;
            moby_joint_matrix((u8 *)hero.body_moby, 7, mat);
            ((HeroGlowEffectStateEffectView *)(*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect)->unk_10 = work.matrix[3];
            copy_matrix_rows3((*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect + 0xC0, mat);
            moby_update_bounds((*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect);
            scale = 1.7f;
            if (cheat_big_clank) scale = 3.1f;
            if (hero.unk_28A8) scale *= 1.4f;
            approach_float((f32 *)((*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect + 0x2C), ((HeroJoint5AttachmentEffectUnk24View *)((struct HeroJoint5AttachmentEffect *)(*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect)->unk_24)->unk_24 * scale, 0.02f);
        }
    }
    hero.throw_glow_phase = angle_add(hero.throw_glow_phase, 0.059341195f);
    pulse_from = 0x281414C8;
    pulse_to = 0x1E00004B;
    if (!timer_tick_short(&hero.unk_28A8)) {
        hero.throw_glow_phase = angle_add(hero.throw_glow_phase, 0.2443461f);
        switch ((*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).type) {
            case 1: pulse_from = 0x2814C814; pulse_to = 0x1E004B00; break;
            case 2: pulse_from = 0x2814C8C8; pulse_to = 0x1E004B4B; break;
            case 3: pulse_from = 0x323232FA; pulse_to = 0x1E000078; break;
            case 4: pulse_from = 0x28F01414; pulse_to = 0x1E4B0000; break;
        }
        if (hero.unk_28A8 >= 41 && (hero.unk_28A8 & 1)) {
            moby_play_sound((*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).type + 16, 0, (u8 *)hero.body_moby);
        }
    }
    color = colour_lerp(pulse_from, pulse_to, fast_sin(hero.throw_glow_phase) * 0.5f + 0.5f);
    if ((*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect) {
        ((struct HeroJoint5AttachmentEffect *)(*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect)->color = colour_lerp(((struct HeroJoint5AttachmentEffect *)(*(HeroGlowEffectState *)&(*(HeroResetHeroBlock *)&hero)).effect)->color, color, 0.12000000476837158f);
    }
    hero.unk_28AC = colour_lerp(hero.unk_28AC, color, 0.12000000476837158f);
}
/* localdecomp:end func_L01_004E0CD8 */

/* localdecomp:start func_L01_004E1020 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 pad_20[0xD0];
    /* 0xF0 */ vu0_q unk_F0;
} HeroJoint5AttachmentStateEffectView;

/*
 * Keeps a moby of class 0x47A on joint 5 of the hero's moby, turned by the hero's yaw and lit like
 * him; it plays sequence 1 in state 75 and sequence 0 otherwise.
 */
void hero_joint5_attachment_update(void) {
    extern u8 *moby_spawn(s32, s32);
    extern void moby_update_bounds(void *);
    extern void moby_joint_matrix(u8 *, s32, void *);
    extern void matrix_from_angles(void *, void *);
    extern void mat4_multiply(void *, void *, void *);
    extern void copy_matrix_rows3(void *, void *);
    extern void moby_anim_blend(u8 *, s32, s32, s32);
    vu0_q matrix[4];
    union { vu0_q q; f32 v[4]; } rotation;
    vu0_q rotate_matrix[4];
    if ((*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect == 0) {
        (*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect = moby_spawn(0x47A, 0x80);
        if ((*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect == 0) return;
        ((HeroJoint5AttachmentStateEffectView *)(*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect)->unk_10 = *(vu0_q *)&hero.pos;
        ((HeroJoint5AttachmentStateEffectView *)(*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect)->unk_F0 = *(vu0_q *)&hero.rot;
        ((struct HeroJoint5AttachmentEffect *)(*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect)->unk_32 = 64;
        (*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect[0x31] = 1;
        (*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect[0x30] = 0;
        ((struct HeroJoint5AttachmentEffect *)(*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect)->unk_34 = 0;
        moby_update_bounds((*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect);
    }
    if ((*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect) {
        moby_joint_matrix((u8 *)hero.body_moby, 5, matrix);
        ((HeroJoint5AttachmentStateEffectView *)(*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect)->unk_10 = matrix[3];
        moby_update_bounds((*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect);
        qzero(&rotation);
        rotation.v[2] = -hero.rot.z;
        matrix_from_angles(rotate_matrix, &rotation);
        mat4_multiply(matrix, matrix, rotate_matrix);
        copy_matrix_rows3((*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect+0xC0, matrix);
        ((struct HeroJoint5AttachmentEffect *)(*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect)->light = hero.body_moby->light;
        if (hero.state == 75) {
            if ((*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect[0x43] != 1) moby_anim_blend((*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect, 1, 0, 8);
        } else if ((*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect[0x43] != 0) moby_anim_blend((*(HeroJoint5AttachmentState *)&(*(HeroResetHeroBlock *)&hero)).effect, 0, 0, 14);
    }
}
/* localdecomp:end func_L01_004E1020 */

/* localdecomp:start func_L01_004E1180 */
extern u8 hero_footstep_sound_set[];
extern void hero_footstep_sound(s32, s32, s32, s32);
extern void hero_queue_sound(s32, s32, s32);

/* Plays the hero's footstep sound (foot 0, volume 50 of 30) and queues entry (0x1B, 6, 0) in his
   8-slot delayed list, probably a delayed sound. */
void hero_footstep_with_delayed_entry(void) {
    hero_footstep_sound(hero_footstep_sound_set[0], 0, 1, 0x32);
    hero_queue_sound(0x1B, 6, 0);
}
/* localdecomp:end func_L01_004E1180 */

/* localdecomp:start func_L01_004E11C0 */
extern void surface_sound_play(s32, s32, s32, s32, s32, s32);
/* When `play` is set, plays the footstep sound for the sound set and foot on the hero's moby,
   using the alternate variant when +0x1250 is set and +0x1278 is 13. `volume` is out of 30. */
void hero_footstep_sound(s32 sound_set, s32 foot, s32 play, s32 volume) {
    u8 buf[32];
    if (play != 0) {
        s32 variant = 0;
        if (hero.item_slots[1].moby != 0) {
            variant = hero.item_slots[1].item == 13;
        }
        volume = (volume << 10) / 30;
        surface_sound_play(sound_set, foot, variant, 0, (s32)hero.body_moby, volume);
    }
}
/* localdecomp:end func_L01_004E11C0 */

/* localdecomp:start func_L01_004E1218 */
extern s32 anim_frame_crossed(f32);

/* Plays the footsteps for body sequences 3, 4 and 20 as the animation crosses the frame for each
   foot; skipped early in state 2 and while +0xC0C is set. */
void hero_footsteps_update(void) {
    s32 sound_set;

    if (hero.state == 2) {
        if (hero.state_timer < 12)
            return;
    }

    sound_set = hero.ground_sound_class;

    switch (hero.body_moby->cur_seq) {
    case 3:
        if (hero.anim_changing != 0)
            return;
        if (anim_frame_crossed(49.5f) != 0)
            hero_footstep_sound(sound_set, 0, 1, 30);
        if (anim_frame_crossed(17.0f) != 0)
            hero_footstep_sound(sound_set, 1, 1, 30);
        return;
    case 4:
        if (hero.anim_changing != 0)
            return;
        if (anim_frame_crossed(12.5f) != 0)
            hero_footstep_sound(sound_set, 0, 1, 30);
        if (anim_frame_crossed(1.0f) != 0)
            hero_footstep_sound(sound_set, 1, 1, 30);
        return;
    case 20:
        if (hero.anim_changing != 0)
            return;
        if (anim_frame_crossed(8.0f) != 0)
            hero_footstep_sound(sound_set, 0, 1, 30);
        if (anim_frame_crossed(21.0f) != 0)
            hero_footstep_sound(sound_set, 1, 1, 30);
        return;
    }
}
/* localdecomp:end func_L01_004E1218 */

/* localdecomp:start func_L01_004E13A0 */
typedef struct {
    /* 0x0000 */ u8 unk_00[0x238];
    /* 0x0238 */ s32 mode;
    /* 0x023C */ u8 unk_23C[0x25C0-0x23C];
    /* 0x25C0 */ u8 *moby;
    /* 0x25C4 */ u8 unk_25C4[0x25E4-0x25C4];
    /* 0x25E4 */ u8 critter;
    /* 0x25E5 */ u8 unk_25E5[0x25F8-0x25E5];
    /* 0x25F8 */ s32 active;
    /* 0x25FC */ u8 unk_25FC[0x286C-0x25FC];
    /* 0x286C */ u8 *effect;
    /* 0x2870 */ u8 unk_2870[0x2888-0x2870];
    /* 0x2888 */ s16 a, b, c;
    /* 0x288E */ u8 unk_288E[0x28A8-0x288E];
    /* 0x28A8 */ s16 timer;
    /* 0x28AA */ s16 type;
} HeroAltBodyState;
extern f32 D_L01_002F571C __attribute__((section(".data")));
__asm__(".extern D_L01_001DBD3C, 4");
/* The hero's per-frame update while his body byte +0x25E4 is not 0 (1 is Clank): animation,
   movement, camera and effects, with some parts only for Clank or body 3. */
void hero_tick_other_body(void) {
    extern void hero_anim_update(void);
    extern void hero_update(void);
    extern void hero_floor_material(void);
    extern void hero_detect_ledge(void *, void *, void *);
    extern void hero_body_twist_clank(void);
    extern void hero_joint2_attachment_update(void);
    extern void hero_draw_callback_queue_if_set(void);
    extern void hero_transitions(void);
    extern void hero_enemy_roster_swap_004E13A0(void);
    extern void UpdateDelayedSounds(void);
    extern void hero_joint_springs_update(void);
    extern void hero_alt_body_moby_sync(void);
    extern void camera_pulse_update(void);
    extern void hero_camera_update(void);
    extern void hero_scale_update(void);
    extern void hero_glow_colour_get(void);
    extern void update_hero_joint_effect(void);
    extern void hero_joint5_attachment_update(void);
    extern void moby_play_sound(s32, s32, u8 *);
    extern void map_reveal_around(void *);
    extern void hero_shadow_update(void);
    extern void moby_env_transition_apply(u8 *);
    hero_anim_update();
    hero_update();
    hero_floor_material();
    if (hero.body_kind == 1) {
        hero_detect_ledge(&hero.pos, &hero.rot, &hero.ledge_hang);
        hero_body_twist_clank();
        if (hero.body_kind == 1) {
            hero_joint2_attachment_update();
            hero_draw_callback_queue_if_set();
        }
    }
    hero.look_lockout = 3;
    hero_transitions();
    hero_enemy_roster_swap_004E13A0();
    if (hero.body_kind == 0) return;
    UpdateDelayedSounds();
    hero_joint_springs_update();
    if (hero.body_kind == 0) return;
    hero_alt_body_moby_sync();
    camera_pulse_update();
    hero_camera_update();
    hero_scale_update();
    if (hero.body_kind == 1) {
        D_L01_002F571C = big_clank_scale;
        hero_glow_colour_get();
        update_hero_joint_effect();
        hero_joint5_attachment_update();
        if ((*(HeroAltBodyState *)&(*(HeroResetHeroBlock *)&hero)).effect) {
            moby_play_sound((s32)((*(HeroAltBodyState *)&(*(HeroResetHeroBlock *)&hero)).effect + 0x10), 0, (u8 *)hero.body_moby);
            hero.unk_28A8 = 47;
            (*(HeroAltBodyState *)&(*(HeroResetHeroBlock *)&hero)).type = *(u16 *)&(*(HeroAltBodyState *)&(*(HeroResetHeroBlock *)&hero)).effect;
        }
        (*(HeroAltBodyState *)&(*(HeroResetHeroBlock *)&hero)).effect = 0;
    }
    map_reveal_around(&hero.pos);
    if (hero.body_kind == 3) {
        if (hero.pending_item_0 == 0 || hero.pending_item_0 == 30) {
            goto clear_active;
        } else if (hero.guise_timer == 0) {
            hero.unk_2888 = 1;
            hero.guise_timer = 18;
            (*(HeroAltBodyState *)&(*(HeroResetHeroBlock *)&hero)).b = 1;
        }
        goto after_active;
clear_active:
        hero.pending_item_0 = 0;
    }
after_active:
    hero_shadow_update();
    moby_env_transition_apply((u8 *)hero.body_moby);
}
/* localdecomp:end func_L01_004E13A0 */

/* localdecomp:start func_L01_004E1560 */
extern u8 sound_slots_base[];
/*
 * Stops the hero's sounds: stops each of the 9 sound slots that is still in use by its moby (the
 * hero's when none is recorded), then marks every entry -1.
 */
void hero_sounds_stop(void) {
    extern void sound_stop(s32);
    struct Hero *ratchet = (struct Hero *)&hero;
    s32 *slot_ptr = (u8 *)&ratchet->unk_278C;
    s32 i;
    for (i = 8; i >= 0; i--, slot_ptr++) {
        s32 owner_moby = slot_ptr[9];
        s32 slot_to_stop;
        if (owner_moby != 0) {
            s32 slot = slot_ptr[0];
            struct SoundSlot *sound;
            if (slot == -1) goto clear;
            sound = (struct SoundSlot *)(sound_slots_base + (slot << 7));
            if (sound->owner != owner_moby || sound->state == 0) goto clear;
            slot_to_stop = slot;
        } else {
            s32 slot = slot_ptr[0];
            struct SoundSlot *sound;
            if (slot == -1) goto clear;
            sound = (struct SoundSlot *)(sound_slots_base + (slot << 7));
            if (sound->owner != *(s32 *)&ratchet->body_moby || sound->state == 0) goto clear;
            slot_to_stop = slot;
        }
        sound_stop(slot_to_stop);
clear:
        slot_ptr[0] = -1;
    }
}
/* localdecomp:end func_L01_004E1560 */

/* localdecomp:start func_L01_004E1638 */
#include "vu0.h"
extern s32 play_time_ticks;
extern s32 hero_pad;
extern s32 hero_record_last_state;
__asm__(".extern D_L01_001DBFA4, 4");
extern s32 level_current;

/* one stat record: u16 count (saturating), u32 time (rescaled frame counter), u32 mask of levels */
extern struct HelpSlots usage_records[], help_slots[];
typedef struct {
    /* 0x0000 */ u8 unk_00[0x1BC];
    /* 0x01BC */ s32 state_type_frames;
    /* 0x01C0 */ u8 unk_1C0[0x220 - 0x1C0];
    /* 0x0220 */ s16 unk_220;
    /* 0x0222 */ u8 unk_222[0x710 - 0x222];
    /* 0x0710 */ s32 unk_710;
    /* 0x0714 */ s32 unk_714;
    /* 0x0718 */ s32 unk_718;
    /* 0x071C */ s32 unk_71C;
    /* 0x0720 */ u8 unk_720[0x1434 - 0x720];
    /* 0x1434 */ s16 lockon_strafing;
    /* 0x1436 */ u8 unk_1436[0x16B0 - 0x1436];
    /* 0x16B0 */ s32 look_cam_mode;
    /* 0x16B4 */ u8 unk_16B4[0x25C4 - 0x16B4];
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[4];
    /* 0x25CC */ s32 state_type;
} HeroHelpState;
extern struct StoryFlags story_flags;
extern HelpWeaponRow weapon_table_l01_004E1638[];

/* Per-frame bookkeeping for help messages and records: counts entries into some states, watches
   for a quick left-right stick flick, and shows help messages for conditions such as the number
   of guns owned or maximum health. */
void hero_help_track(void) {
    extern s32 help_show(s32, s32);
    extern s32 challenge_mode_active(void);
    extern s32 item_can_quick_select(s32);
    extern void help_queue_update(void);
    extern s32 hero_camera_allowed(void);
    extern s32 pad_pressed_within(s32, s32, s32, s32);
    extern void objectives_refresh_all(void);
    s32 state, leftward, n, gun_count, i, now;
    f32 abs_x;
    vu0_v4 stick;

    state = hero.state;
    if (hero_record_last_state != state) {
        if (state == 0xD || state == 0xF) {
            {
                struct HelpSlots *records;
                s32 time_now;
                records = usage_records;
                if (records[5].count <= 0xFFFE) records[5].count++;
                time_now = play_time_ticks;
                time_now = (time_now * 5 + 2) / 6;
                if (records[5].time < time_now) records[5].time = time_now;
                records[5].mask = records[5].mask | (1 << level_current) | 0x80000000;
            }
        } else if (state == 0xA || state == 0x10) {
            {
                struct HelpSlots *records;
                s32 time_now;
                records = usage_records;
                if (records[4].count <= 0xFFFE) records[4].count++;
                time_now = play_time_ticks;
                time_now = (time_now * 5 + 2) / 6;
                if (records[4].time < time_now) records[4].time = time_now;
                records[4].mask = records[4].mask | (1 << level_current) | 0x80000000;
            }
        } else if (state == 8) {
            {
                struct HelpSlots *records;
                s32 time_now;
                records = usage_records;
                if (records[2].count <= 0xFFFE) records[2].count++;
                time_now = play_time_ticks;
                time_now = (time_now * 5 + 2) / 6;
                if (records[2].time < time_now) records[2].time = time_now;
                records[2].mask = records[2].mask | (1 << level_current) | 0x80000000;
            }
        }
        hero_record_last_state = hero.state;
    }
    if (help_slots[29].count == 0 && level_current < 5) {
        if (usage_records[39].count == 0 && hero.state != 1 && hero.state != 0x1D) {
            qzero(&stick);
            stick.x = ((struct Pad *)hero_pad)->rx;
            stick.y = ((struct Pad *)hero_pad)->ry;
            abs_x = fabs_asm(stick.x);
            leftward = stick.x < 0.0f;
            switch ((*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_710) {
            case 0:
                if (0.8f < abs_x) {
                    (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_714 = leftward;
                    (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_710 = 1;
                    (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_718 = 0;
                    (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_71C = 0;
                }
                break;
            case 1:
                n = (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_718 + 1;
                (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_718 = n;
                if (abs_x < 0.2f) {
                    if (n > 8) {
                        (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_71C = 0;
                        (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_710 = 2;
                    } else {
                        (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_710 = 0;
                    }
                } else if ((*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_714 != leftward) {
                    if (n > 8) {
                        (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_71C = 0;
                        (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_710 = 3;
                    } else {
                        (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_710 = 0;
                    }
                }
                break;
            case 2:
                (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_71C++;
                if (0.8f < abs_x && leftward != (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_714) {
                    (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_71C = 0;
                    (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_710 = 3;
                } else if ((*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_71C > 100) {
                    (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_710 = 0;
                }
                break;
            case 3:
                n = (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_71C + 1;
                (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_71C = n;
                if (n > 0x21 && (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_718 + 0x11 < n) {
                    {
                        struct HelpSlots *records;
                        s32 time_now;
                        records = usage_records;
                        if (records[40].count <= 0xFFFE) records[40].count++;
                        time_now = play_time_ticks;
                        time_now = (time_now * 5 + 2) / 6;
                        if (records[40].time < time_now) records[40].time = time_now;
                        records[40].mask = records[40].mask | (1 << level_current) | 0x80000000;
                    }
                    if (usage_records[40].count > 1) help_show(0xB7A, 0x1D);
                    (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_710 = 0;
                } else if (abs_x < 0.2f || leftward == (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_714) {
                    (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_710 = 0;
                }
                break;
            }
        }
    }
    if (frame_counter < 0x78) {
        if (level_current == 2 || level_current == 4 || level_current == 7) {
            now = (play_time_ticks * 5 + 2) / 6;
            if ((u32)(now - usage_records[20].time) > 180000 && (u32)(now - help_slots[60].time) > 180000 &&
                !(help_slots[60].mask & 0x80000000)) {
                help_show(0xB99, 0x3C);
            }
        }
    }
    if (frame_counter > 0 && (frame_counter & 0x7F) == 0) {
        if (story_flags.unk_DF < 7) {
            gun_count = 0;
            for (i = 0; i < 0x9C; i++) {
                if ((weapon_table_l01_004E1638 + item_weapon_rows[i])->unk_08 == 0 && i != 9 && ((u8 *)item_owned)[i] != 0) {
                    if (item_can_quick_select(i)) gun_count++;
                }
                if (story_flags.unk_85 == 0 && (i == 0xB || i == 0x14)) {
                    if (((u8 *)item_owned)[i]) gun_count--;
                }
                if (story_flags.unk_D6 != 0 && story_flags.unk_D6 == i) {
                    if (((u8 *)item_owned)[i]) gun_count--;
                }
            }
            if (usage_records[21].count == 0) {
                if (gun_count >= 9 && help_slots[19].count == 0) {
                    if (help_show(0xB3E, 0x13)) {
                        story_flags.unk_DF |= 1;
                        objectives_refresh_all();
                    }
                } else if (gun_count > 0x10 && !(story_flags.unk_DF & 2)) {
                    if (help_show(0xB3E, 0x13)) {
                        story_flags.unk_DF |= 2;
                        objectives_refresh_all();
                    }
                }
            }
            if (gun_count >= 9 && !(story_flags.unk_DF & 4)) {
                if (hero_camera_allowed()) {
                    if (help_show(0x14FC, 0x11F)) {
                        story_flags.unk_DF |= 4;
                        objectives_refresh_all();
                    }
                } else {
                    if (help_show(0x14FB, 0x11E)) {
                        story_flags.unk_DF |= 4;
                        objectives_refresh_all();
                    }
                }
            }
        }
        /* rac2's voice line 0xa23 (rac2 src/pal/levels/shared/L00_002A6688-mode.c: f229c == 17 && f1bc > 250
         * && its history record 0x7a unseen), here help 0x14 between 0x13 and 0x15. Retail keeps only the first
         * two tests' lw/bne/lw/slti: the arm is a dead store (st is not read again), so flow deletes it, flow2's
         * one-pass tidy drops the third test's jump but not the slti's (its block still has two successors),
         * and jump2 deletes that jump once its arm is empty, leaving the compare. No live form exists: a live
         * arm emits code retail lacks, and an arm cse or jump can delete (empty, constant, fresh local) takes
         * the whole test with it (114) or leaves only lw/li (104). Precedent: rac2 src/pal/game/00335118-g8.c
         * (`if (missing > 0) played = vars->item + 1;`: flow deletes the arm and jump2 the emptied test). */
        if (hero.state_type == 0x11 && (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).state_type_frames > 250 && help_slots[20].count == 0) state = hero.state;
        if (help_slots[21].count == 0) {
            if (challenge_mode_active()) {
                if (hero_max_health[0] == 200) help_show(0xB40, 0x15);
            } else {
                if (hero_max_health[0] == 100) help_show(0xB40, 0x15);
            }
        }
    }
    if (hero.lockon_strafing == 0 && (hero.look_cam_mode != 1 || pad_pressed_within(0x28, 2, 0, 0) == 0)) {
        (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_220 = 0;
    } else if (hero.state != 0) {
        (*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_220++;
    }
    if ((*(HeroHelpState *)&(*(HeroResetHeroBlock *)&hero)).unk_220 > 0x32) {
        {
            struct HelpSlots *records;
            s32 time_now;
            records = usage_records;
            if (records[37].count <= 0xFFFE) records[37].count++;
            time_now = play_time_ticks;
            time_now = (time_now * 5 + 2) / 6;
            if (records[37].time < time_now) records[37].time = time_now;
            records[37].mask = records[37].mask | (1 << level_current) | 0x80000000;
        }
    }
    help_queue_update();
}
/* localdecomp:end func_L01_004E1638 */

/* localdecomp:start func_L01_004E1F00 */
typedef struct {
    vu0_q matrix[4]; /* 0x0: his matrix rows */
    u8 pad_40[0x40];
    vu0_q pos; /* 0x80: position */
    vu0_q rot; /* 0x90: roll, pitch, yaw */
    u8 pad_A0[0x10];
    vu0_q unk_B0; /* 0xB0 */
    u8 pad_C0[0x20];
    vu0_q pickup_point; /* 0xE0: 0.7 u above his feet */
    u8 pad_F0[0x60];
    vu0_q carried; /* 0x150: what the platform carry moved him */
    u8 pad_160[0x10];
    f32 speed_own_a; /* 0x170 */
    f32 speed_own_b; /* 0x174 */
    u8 pad_178[0xA2];
    s16 unk_21A; /* 0x21A */
    u8 pad_21C[0xC4];
    vu0_q down; /* 0x2E0 */
    u8 pad_2F0[0x4C];
    f32 ground_clearance; /* 0x33C */
    u8 pad_340[0x10];
    f32 water_height; /* 0x350 */
    u8 pad_354[0x8];
    s32 ground_moby; /* 0x35C */
    s32 ground_frames; /* 0x360 */
    u8 pad_364[0x4];
    u16 unk_368; /* 0x368 */
    u8 pad_36A[0x2];
    u16 frames_off_any; /* 0x36C */
    u16 air_frames; /* 0x36E */
    u8 pad_370[0xFE];
    u8 past_apex; /* 0x46E */
    u8 pad_46F[0xF];
    u16 frames_to_land; /* 0x47E */
    u8 pad_480[0x70];
    vu0_q unk_4F0; /* 0x4F0 */
    u8 pad_500[0x24];
    f32 ledge_wall_yaw; /* 0x524 */
    u8 pad_528[0x4FC];
    s32 unk_A24; /* 0xA24 */
    u8 pad_A28[0x2C];
    s32 unk_A54; /* 0xA54 */
    u8 pad_A58[0x8];
    f32 unk_A60; /* 0xA60 */
    u8 pad_A64[0x8];
    f32 unk_A6C; /* 0xA6C */
    u8 pad_A70[0x9C4];
    u16 lockon_strafing; /* 0x1434 */
    u8 pad_1436[0x40];
    u8 in_puddle; /* 0x1476 */
    u8 unk_1477; /* 0x1477 */
    u8 unk_1478; /* 0x1478 */
    u8 pad_1479[0x4];
    u8 unk_147D; /* 0x147D */
    u8 unk_147E; /* 0x147E */
    u8 pad_147F[0xC1];
    vu0_q look_cam_matrix[3]; /* 0x1540: free-look camera matrix */
    vu0_q look_cam_pos; /* 0x1570 */
    u8 pad_1580[0x130];
    u8 camera_mode; /* 0x16B0 */
    u8 pad_16B1[0x32F];
    s32 unk_19E0; /* 0x19E0 */
    u8 pad_19E4[0xBDC];
    s32 body_moby; /* 0x25C0 */
    s32 state; /* 0x25C4 */
    u8 pad_25C8[0x4];
    s32 state_type; /* 0x25CC */
    s32 prev_state; /* 0x25D0 */
    u8 pad_25D4[0x10];
    u8 critter_mode; /* 0x25E4 */
    u8 pad_25E5[0x227];
    s32 camera_request; /* 0x280C */
} HeroCameraSource;

typedef struct {
    vu0_q matrix[4]; /* 0x0 */
    vu0_q pos; /* 0x40 */
    vu0_q rot; /* 0x50 */
    vu0_q pickup_point; /* 0x60 */
    vu0_q carried; /* 0x70 */
    vu0_q down; /* 0x80 */
    vu0_q unk_90; /* 0x90 */
    vu0_q unk_A0; /* 0xA0 */
    vu0_q look_cam_matrix[3]; /* 0xB0 */
    vu0_q look_cam_pos; /* 0xE0 */
    s32 body_moby; /* 0xF0 */
    s32 unk_F4; /* 0xF4 */
    s32 ground_moby; /* 0xF8 */
    s32 camera_request; /* 0xFC */
    s32 state; /* 0x100 */
    s32 state_type; /* 0x104 */
    s32 prev_state; /* 0x108 */
    f32 speed_own_a; /* 0x10C */
    f32 speed_own_b; /* 0x110 */
    f32 ground_clearance; /* 0x114 */
    f32 water_height; /* 0x118 */
    s32 ground_frames; /* 0x11C */
    u16 frames_off_any; /* 0x120 */
    u16 air_frames; /* 0x122 */
    u16 x368; /* 0x124 */
    u16 lockon_strafing; /* 0x126 */
    u16 frames_to_land; /* 0x128 */
    u8 past_apex; /* 0x12A */
    u8 critter_mode; /* 0x12B */
    u8 unk_12C; /* 0x12C */
    u8 camera_mode; /* 0x12D */
    u8 x1477; /* 0x12E */
    u8 x147D; /* 0x12F */
    u8 x1478; /* 0x130 */
    u8 x147E; /* 0x131 */
    u8 in_puddle; /* 0x132 */
    u8 unk_133; /* 0x133 */
    s32 unk_134; /* 0x134 */
    s32 unk_138; /* 0x138 */
    f32 unk_13C; /* 0x13C */
    f32 unk_140; /* 0x140 */
    s32 unk_144; /* 0x144 */
    f32 ledge_wall_yaw; /* 0x148 */
    u8 pad_14C[0x460 - 0x14C];
} CameraHeroData;

extern CameraHeroData camera_hero_copies[];
extern void copy_memory_aligned(void *dst, void *src, s32 n);

/* Copies the hero into camera `camera`'s CameraHeroData. */
void camera_hero_copy(s32 camera)
{
    CameraHeroData *copy = &camera_hero_copies[camera];

    copy->matrix[0] = *(vu0_q *)&hero.facing_dir;
    copy->matrix[1] = ((HeroCameraSource *)&(*(HeroResetHeroBlock *)&hero))->matrix[1];
    copy->matrix[2] = ((HeroCameraSource *)&(*(HeroResetHeroBlock *)&hero))->matrix[2];
    copy->matrix[3] = ((HeroCameraSource *)&(*(HeroResetHeroBlock *)&hero))->matrix[3];
    copy->pos = *(vu0_q *)&hero.pos;
    copy->rot = *(vu0_q *)&hero.rot;
    copy->pickup_point = *(vu0_q *)&hero.pickup_point;
    copy->carried = *(vu0_q *)&hero.carried;
    copy->down = *(vu0_q *)&hero.down;
    copy->unk_90 = ((HeroCameraSource *)&(*(HeroResetHeroBlock *)&hero))->unk_4F0;
    copy->unk_A0 = *(vu0_q *)&hero.gravity_point;
    copy->look_cam_pos = *(vu0_q *)&hero.look_cam_matrix[3];
    copy_memory_aligned(copy->look_cam_matrix, hero.look_cam_matrix, 0x30);
    copy->body_moby = (s32)hero.body_moby;
    copy->unk_F4 = ((HeroCameraSource *)&(*(HeroResetHeroBlock *)&hero))->unk_19E0;
    copy->ground_moby = (s32)hero.ground_moby;
    copy->camera_request = hero.camera_request;
    copy->state = hero.state;
    copy->state_type = hero.state_type;
    copy->prev_state = hero.prev_state;
    copy->speed_own_a = hero.speed_own_a;
    copy->speed_own_b = hero.speed_own_b;
    copy->ground_clearance = hero.ground_clearance;
    copy->water_height = hero.water_height;
    copy->ground_frames = hero.ground_frames;
    copy->frames_off_any = (u16)hero.frames_off_any;
    copy->air_frames = (u16)hero.air_frames;
    copy->x368 = (u16)hero.gravity_boots_on;
    copy->lockon_strafing = (u16)hero.lockon_strafing;
    copy->frames_to_land = (u16)hero.frames_to_land;
    copy->past_apex = hero.past_jump_apex;
    copy->critter_mode = hero.body_kind;
    copy->unk_12C = 0;
    copy->camera_mode = (u8)hero.look_cam_mode;
    copy->x1477 = hero.on_material_1;
    copy->x147D = hero.on_material_11;
    copy->x1478 = hero.on_material_3;
    copy->x147E = hero.on_material_13;
    copy->in_puddle = hero.in_puddle;
    copy->unk_133 = 0;
    copy->unk_134 = hero_pad;
    if (hero.state_type == 14) {
        copy->unk_138 = ((HeroCameraSource *)&(*(HeroResetHeroBlock *)&hero))->unk_A54;
        copy->unk_13C = ((HeroCameraSource *)&(*(HeroResetHeroBlock *)&hero))->unk_A6C;
        copy->unk_140 = ((HeroCameraSource *)&(*(HeroResetHeroBlock *)&hero))->unk_A60;
    } else if (hero.state_type == 13) {
        copy->unk_138 = ((HeroCameraSource *)&(*(HeroResetHeroBlock *)&hero))->unk_A24;
    }
    copy->unk_144 = ((HeroCameraSource *)&(*(HeroResetHeroBlock *)&hero))->unk_21A;
    copy->ledge_wall_yaw = hero.ledge_wall_yaw;
}
/* localdecomp:end func_L01_004E1F00 */

/* localdecomp:start func_L01_004E20E8 */
#include "vu0.h"
extern s32 game_mode_current;
extern u8 item_owned_11[];
extern struct CameraTransform camera_transform;
/* The hero's per-frame driver in normal play: input and movement, ledge and target searches,
   state transitions, animation, camera and effects. Bodies other than 0 take the shorter path
   through `hero_tick_other_body`. */
void hero_tick(void) {
    extern void vec_scale(void *,void *,f32);
    extern f32 vec_distance_xy(void *,void *);
    extern f32 fast_atan2(f32,f32);
    extern f32 angle_between(f32,f32);
    extern int coll_line(char *,char *,int,int,int);
    extern void map_reveal_around(void *);
    extern void moby_env_transition_apply(s32);
    extern s32 pad_pressed_within(s32,s32,s32,s32);
    extern void hero_joint_springs_update(void);
    extern void hero_eyes_follow(void);
    extern void hero_glow_colour_get(void);
    extern void hero_footsteps_update(void);
    extern void hero_tick_other_body(void);
    extern void hero_help_track(void);
    extern void camera_hero_copy(s32);
    extern void hero_tick(void);
    extern s32 hero_in_level_vehicle(void);
    extern void hero_damage_flash(void);
    extern void hero_scale_update(void);
    extern void camera_pulse_update(void);
    extern void hero_body_moby_sync(void);
    extern void hero_shadow_update(void);
    extern void hero_attach_matrices();
    extern void hero_gun_arm_raise(void);
    extern void hero_idle_glance(void);
    extern void moby_empty_update_19(void);
    extern void hero_head_look(void);
    extern void hero_joint_and_point_effects(void);
    extern void hero_floor_material(void);
    extern void hero_detect_ledge(void *,void *,void *);
    extern void hero_find_rail(void);
    extern void hero_find_zipline(void);
    extern void hero_enemy_roster_swap_004E20E8(void);
    extern void hero_hand_update(void);
    extern void hero_items_frame(void);
    extern void hero_update(void);
    extern void hero_slope_lean(void);
    extern void UpdateDelayedSounds(void);
    extern void hero_find_swingshot_node(void);
    extern void hero_find_active_swingshot_node(void);
    extern void hero_find_blue_swingshot_target(void);
    extern s32 hero_find_visible_target(void);
    extern void hero_transitions(void);
    extern void hero_anim_update(void);
    extern void set_hero_item_moby_flag_bit0(s32);
    extern void hero_update_item_visibility(void);
    extern void hero_model_color_pulse(s32);
    extern void hero_camera_update(void);
    extern void xp_level_check(void);
    extern s32 hero_camera_allowed(void);
    vu0_v4 point,top,bottom;
    s32 run_search;
    s32 in_search_area;
    hero.glow_draw_queued=0;
    (*(HeroFrameState *)&(*(HeroResetHeroBlock *)&hero)).draw_queue_count=0;
    if (hero.body_kind) {
        hero_tick_other_body();
        camera_hero_copy(0);
        if (hero.body_kind==5) hero_help_track();
        return;
    }
    run_search=0;
    hero_anim_update();
    hero_update();
    hero_floor_material();
    hero_detect_ledge(&hero.pos,&hero.rot,&hero.ledge_hang);
    hero_find_rail();
    hero_find_zipline();
    if (hero.ground_z==0.0f || hero.last_ground.z-hero.ground_z>2.0f || hero.on_material_11 || hero.in_puddle || hero.on_material_13 || hero.on_material_1 || hero.on_material_3) run_search=1;
    if (pad_pressed_within(0x20,0x11,0,0)) {
        if (hero.ground_clearance>0.7f && (*(HeroFrameState *)&(*(HeroResetHeroBlock *)&hero)).forward_speed>0.10000000894069672f) {
            vec_scale(&point,&hero.vel,20.0f);
            point.z=0.0f;
            {
                vu0_q a, b;
                __asm__("lqc2 %0, %1" : "=j"(a) : "m"(hero.pos));
                __asm__("lqc2 %0, %1" : "=j"(b) : "m"(point));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(b) : "j"(b), "j"(a));
                __asm__("sqc2 %1, %0" : "=m"(point) : "j"(b));
            }
            top=point;
            bottom=point;
            top.z+=1.0f;
            bottom.z-=1.5f;
            if (!coll_line((char *)&top,(char *)&bottom,2,0,0)) run_search=1;
        }
    }
    if (level_custom_gravity) run_search=0;
    if (pad_pressed_within(0x20,4,0,0)) {
        if ((*(HeroFrameState *)&(*(HeroResetHeroBlock *)&hero)).unk_1228==11) goto update;
        in_search_area=level_current==5;
        if (level_current==17) {
            *(vu0_q *)&point=0;
            point.x=424.5f;
            point.y=455.70001220703125f;
            point.z=120.2699966430664f;
            if (vec_distance_xy(&hero.pos,&point)<11.5f) {
                f32 angle=fast_atan2(point.x-hero.pos.x,point.y-hero.pos.y);
                if (angle_between(hero.rot.z,angle)<30.0f) in_search_area=1;
            }
        }
        if (in_search_area) {
            hero_find_visible_target();
            if ((*(HeroFrameState *)&(*(HeroResetHeroBlock *)&hero)).unk_AC4) run_search=1;
        }
    }
    if ((*(HeroFrameState *)&(*(HeroResetHeroBlock *)&hero)).unk_1228==11 || run_search) {
update:
        hero_find_swingshot_node();
        hero_find_active_swingshot_node();
        hero_find_blue_swingshot_target();
        hero_find_visible_target();
        if (((*(HeroFrameState *)&(*(HeroResetHeroBlock *)&hero)).grapple_target_in_sight || hero.swing_target_in_sight || (*(HeroFrameState *)&(*(HeroResetHeroBlock *)&hero)).unk_AC4) && run_search && hero.item_select_blocked==0 && hero.no_hold==0 && item_owned_11[0]) hero.was_flag=1;
    }
    hero_transitions();
    if (game_mode_current==2 || game_mode_current==6) {
        if (hero.look_cam_ready) set_hero_item_moby_flag_bit0(0);
        else hero_update_item_visibility();
        camera_hero_copy(0);
        return;
    }
    hero_model_color_pulse((s32)hero.body_moby);
    hero_enemy_roster_swap_004E20E8();
    if (hero.body_kind) {
        camera_hero_copy(0);
        return;
    }
    UpdateDelayedSounds();
    hero_joint_and_point_effects();
    hero_gun_arm_raise();
    hero_idle_glance();
    hero_head_look();
    moby_empty_update_19();
    hero_eyes_follow();
    hero_glow_colour_get();
    hero_slope_lean();
    hero_joint_springs_update();
    hero_body_moby_sync();
    hero_attach_matrices(0);
    hero_items_frame();
    hero_hand_update();
    if (hero.look_cam_ready || hero_camera_allowed()==2) {
        if (hero_camera_allowed()==2 && (camera_transform.counter || ((u8 *)camera_transform.object && camera_transform.object->unk_86==0))) hero_update_item_visibility();
        else set_hero_item_moby_flag_bit0(0);
    } else hero_update_item_visibility();
    camera_pulse_update();
    hero_scale_update();
    hero_help_track();
    xp_level_check();
    hero_footsteps_update();
    hero_camera_update();
    if (hero.state!=0x31 || hero_in_level_vehicle()) map_reveal_around(&hero.pos);
    moby_env_transition_apply((s32)hero.body_moby);
    hero_damage_flash();
    hero_shadow_update();
    if (hero_camera_allowed() && hero.camera_request!=4 && hero.camera_request!=0x51) hero.camera_request=0x20;
    camera_hero_copy(0);
}
/* localdecomp:end func_L01_004E20E8 */

/* localdecomp:start func_L01_004E26A0 */
extern s32 hero_riding_vehicle_of_kind(s32);

typedef struct {
    /* 0x00 */ u8 *item_moby;
    /* 0x04 */ u8 pad_04[0x4C];
} HeroResetMobyEntry;

typedef struct {
    /* 0x00 */ u8 *item_moby;
    /* 0x04 */ u8 pad_04[0x4C];
} HeroResetMoby2Entry;

typedef struct {
    /* 0x00 */ u8 *item_moby;
    /* 0x04 */ u8 pad_04[0x4C];
} HeroResetMoby3Entry;


/* Returns 1 when the hero's vehicle is one this level cares about: kind 4 in level 9, kind 1 or
   2 in level 19. */
s32 hero_in_level_vehicle(void) {
    s32 result = 0;

    switch (level_current) {
    case 9:
        result = hero_riding_vehicle_of_kind(4) != 0;
        break;
    case 19:
        if (hero_riding_vehicle_of_kind(1) || hero_riding_vehicle_of_kind(2)) {
            result = 1;
        }
        break;
    }
    return result;
}
/* localdecomp:end func_L01_004E26A0 */

/* localdecomp:start func_L01_004E2720 */
/*
 * Copies the 8 bytes of the hero's body moby (its lighting) to each of the up to 21 item mobys
 * attached to him.
 */
void copy_hero_color_to_item_mobys(void)
{
    struct Hero *hero_bytes = (u8 *)&hero;
    s32 i;
    s32 j;

    for (i = 0; i < 7; i++) {
        for (j = 0; j < 3; j++) {
            struct Moby *item_moby = ((HeroResetMobyEntry *)&hero_bytes->item_slots[0].moby)[i].item_moby;

            if (j == 1)
                item_moby = ((HeroResetMoby2Entry *)&hero_bytes->item_slots[0].moby2)[i].item_moby;
            else if (j == 2)
                item_moby = ((HeroResetMoby3Entry *)&hero_bytes->item_slots[0].moby3)[i].item_moby;
            if (item_moby != 0)
                item_moby->light = hero_bytes->body_moby->light;
        }
    }
}
/* localdecomp:end func_L01_004E2720 */

/* localdecomp:start func_L01_004E27A0 */
/* Does nothing. */
void moby_empty_update_18(void) {

}
/* localdecomp:end func_L01_004E27A0 */
