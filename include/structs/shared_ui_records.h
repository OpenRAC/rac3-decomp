#ifndef STRUCTS_SHARED_UI_RECORDS_H
#define STRUCTS_SHARED_UI_RECORDS_H

/* Records that the shared ui code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by DrawHudSpriteSubpixel. */
struct DrawHudSpriteSubpixelPacket {
    /* 0x00 */ long unk_00;
    /* 0x08 */ long unk_08;
    /* 0x10 */ long unk_10;
    /* 0x18 */ long unk_18;
    /* 0x20 */ long unk_20;
    /* 0x28 */ long unk_28;
    /* 0x30 */ long unk_30;
    /* 0x38 */ long unk_38;
    /* 0x40 */ long unk_40;
    /* 0x48 */ long unk_48;
};

/* Used by acid_mod_fx. */
struct AcidModFxParticle {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by acid_mod_fx. */
struct AcidModFxRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by acid_mod_restore_color. */
struct AcidModRestoreRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07[0xd];
    /* 0x14 */ void *target;
};

/* Used by billboard_quad_init. */
struct BillboardQuadRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* Used by death_list_update, finish and func_L01_00314F28. */
struct DeathListRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 bounds;
    /* 0x20 */ u8 unk_20[0x3];
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ u8 unk_24[0x10];
    /* 0x34 */ u16 unk_34;
};

/* Used by holo_shield_update. */
struct HoloShieldRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0xb0];
    /* 0xD0 */ u8 unk_D0;
    /* 0xD1 */ u8 unk_D1[0xb];
    /* 0xDC */ void *unk_DC;
};

/* Used by holo_shield_update. */
struct HoloShieldNearby {
    /* 0x0000 */ u8 unk_00[0x10];
    /* 0x0010 */ vu0_v4 unk_10;
    /* 0x0020 */ u8 unk_20;
    /* 0x0021 */ u8 unk_21[3];
    /* 0x0024 */ void *cls;
    /* 0x0028 */ u8 unk_28[0xc];
    /* 0x0034 */ u16 unk_34;
    /* 0x0036 */ u8 unk_36[0x258a];
    /* 0x25C0 */ void *body_moby;
};

/* Used by holo_unfold_sparks. */
struct HoloUnfoldSparksParticle {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x28];
    /* 0x2C */ f32 unk_2C;
};

/* Used by hud_anim_update. */
struct HudAnimRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ f32 clamped;
    /* 0x1C */ s32 direction;
    /* 0x20 */ s32 state;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 playing;
    /* 0x29 */ u8 unk_29[3];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x50];
    /* 0x80 */ void *target;
    /* 0x84 */ s32 unk_84;
};

/* Used by hud_l01_label_show. */
struct HudLabelShowRecord {
    /* 0x000 */ u8 unk_00[0x187];
    /* 0x187 */ u8 unk_187;
    /* 0x188 */ u8 unk_188[8];
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ u8 unk_194[4];
    /* 0x198 */ s32 frames;
    /* 0x19C */ u8 unk_19C[8];
    /* 0x1A4 */ s32 font;
    /* 0x1A8 */ u8 unk_1A8[0xc];
    /* 0x1B4 */ s32 unk_1B4;
    /* 0x1B8 */ void *text;
};

/* Used by hud_load_mp. */
struct HudLoadDirectory {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x40];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 unk_5C[0x38];
    /* 0x94 */ s32 unk_94;
};

/* In mp_archive_header. Used by hud_load_mp. */
struct MpArchiveHeader2 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
};

/* Used by hud_quad_draw_rotated. */
struct HudQuadDrawVertices {
    /* 0x00 */ long tex;
    /* 0x08 */ long unk_08;
    /* 0x10 */ long unk_10;
    /* 0x18 */ long unk_18;
    /* 0x20 */ long unk_20;
    /* 0x28 */ long unk_28;
    /* 0x30 */ long u_fixed;
    /* 0x38 */ long unk_38;
    /* 0x40 */ long unk_40;
    /* 0x48 */ long v_fixed;
    /* 0x50 */ long unk_50;
    /* 0x58 */ long unk_58;
    /* 0x60 */ long unk_60;
    /* 0x68 */ long unk_68;
};

/* Used by hud_quad_draw_rotated. */
struct HudQuadDrawColors {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by hud_widgets_init. */
struct HudWidgetsFields {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x3c];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[0xc];
    /* 0x58 */ s32 unk_58;
};

/* Used by list_widget_select_row and menu_19e1_list_fill. */
struct ListWidgetSelectRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 top_row;
    /* 0x08 */ s32 cursor;
    /* 0x0C */ s32 row_count;
    /* 0x10 */ s32 visible_rows;
};

/* Used by list_widget_set_highlight_with_offset. */
struct ListWidgetSetRecord {
    /* 0x00 */ u8 unk_00[0x5c];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 width;
    /* 0x64 */ f32 height;
    /* 0x68 */ f32 end_offset;
    /* 0x6C */ f32 end_angle;
    /* 0x70 */ u8 unk_70[8];
    /* 0x78 */ f32 y_offset;
};

/* Used by list_widget_update_mp. */
struct ListWidgetRecord4 {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x40];
    /* 0x60 */ f32 width_60;
    /* 0x64 */ f32 height_64;
    /* 0x68 */ u8 unk_68[0x14];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 width_84;
    /* 0x88 */ f32 height_88;
    /* 0x8C */ u8 unk_8C[0x1d];
    /* 0xA9 */ u8 visible;
};

/* Used by map_init. */
struct MapUnpacked {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* In dma_packet_cursor. Used by map_screen_draw. */
struct DmaPacketCursor {
    /* 0x00 */ long unk_00;
    /* 0x08 */ long unk_08;
    /* 0x10 */ long tex;
    /* 0x18 */ long unk_18;
    /* 0x20 */ long unk_20;
    /* 0x28 */ long unk_28;
    /* 0x30 */ long unk_30;
    /* 0x38 */ long unk_38;
    /* 0x40 */ long unk_40;
    /* 0x48 */ long unk_48;
};

/* Used by map_transform_get. */
struct MapTransformPoints {
    /* 0x00 */ f32 world_x0;
    /* 0x04 */ f32 world_y0;
    /* 0x08 */ f32 world_x1;
    /* 0x0C */ f32 world_y1;
    /* 0x10 */ f32 map_x0;
    /* 0x14 */ f32 map_y0;
    /* 0x18 */ f32 map_x1;
    /* 0x1C */ f32 map_y1;
};

/* Used by moby_joint_offset_position, plasma_coil_arc_plane_normal and plasma_coil_gun_draw. */
struct PlasmaCoilRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0x38];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x54];
    /* 0xC0 */ vu0_v4 unk_C0;
};

/* Used by mp_map_move_selection, mp_map_selection_position and mp_team_base_index. */
struct MpMapRatchet {
    /* 0x0000 */ u8 unk_00[0x24c9];
    /* 0x24C9 */ u8 unk_24C9;
    /* 0x24CA */ u8 unk_24CA[0x6a];
    /* 0x2534 */ void *unk_2534;
    /* 0x2538 */ u8 unk_2538[0x10];
    /* 0x2548 */ s32 team;
    /* 0x254C */ u8 unk_254C[0xc];
    /* 0x2558 */ void *selection;
};

/* Used by rift_fire_sparkles. */
struct RiftFireSparklesStreak {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 work;
};

/* Used by ring_blocker_particle_update. */
struct RingBlockerParticleRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[1];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by ring_blocker_particle_update. */
struct RingBlockerParticleSource {
    /* 0x00 */ struct Moby *moby;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 total;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u8 unk_0C[2];
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ f32 position_x;
    /* 0x14 */ f32 position_y;
    /* 0x18 */ f32 position_z;
};

/* Used by ring_cover_segment_spawn and ring_cover_segment_update_us. */
struct RingCoverSegmentRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x2];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[0x3c];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 unk_7C[0x3c];
    /* 0xB8 */ void *parent;
    /* 0xBC */ u8 unk_BC[0x34];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by ring_game_spawn_cover and ring_game_spawn_pointer. */
struct RingGameSpawnRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0xf];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x2];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[0x28];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x4c];
    /* 0xB8 */ void *owner;
    /* 0xBC */ u8 unk_BC[0x4];
    /* 0xC0 */ u8 unk_C0[0x30];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by ring_game_spawn_cover. */
struct RingGameSpawnRecord3 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x18];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[0xb0];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by ring_shot_particle_update. */
struct RingShotParticleRecord {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03[1];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by scene_chunk_start_actors_mp. */
struct SceneChunkStartRecord {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u8 unk_0E[2];
    /* 0x10 */ s32 unk_10;
};

/* Used by scenery_glows_draw. */
struct SceneryGlowsVars {
    /* 0x00 */ s32 tie_group_index;
    /* 0x04 */ u8 unk_04[0x2c];
    /* 0x30 */ s32 color;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 size;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 camera_offset;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 unk_64[8];
    /* 0x6C */ s32 unk_6C;
};

/* Used by shield_copy_settings. */
struct ShieldCopySettingsRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 scale_x;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ f32 scale_y;
    /* 0x10 */ u8 unk_10[0xc];
    /* 0x1C */ s32 ring_count;
    /* 0x20 */ u8 unk_20[8];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[0x34];
    /* 0x60 */ f32 scale_z;
    /* 0x64 */ u8 unk_64[0xc];
    /* 0x70 */ s32 unk_70;
};

/* Used by tie_instance_update_bounds. */
struct TieInstanceUpdateRecord {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[3];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05[3];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[3];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[0xd];
    /* 0x1D */ u8 tie_class_index;
    /* 0x1E */ u8 unk_1E;
};

/* Used by tie_instance_update_bounds. */
struct TieInstanceUpdateMatrix {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[0xc];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by tweak_menu_create. */
struct TweakMenuCreateRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[0x87];
    /* 0xB8 */ void *owner;
};

/* Used by wobble_oscillators_update. */
struct WobbleOscillatorsRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 unk_48[8];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ u8 unk_5C[4];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
};

/* Used by acid_mod_tick. */
struct AcidModTickManager {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x98];
    /* 0xB8 */ void *source_moby;
};

/* Used by acid_mod_tick. */
struct AcidModTickTarget {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s8 unk_20;
    /* 0x21 */ u8 unk_21[0x77];
    /* 0x98 */ s32 unk_98;
};

/* Used by death_flames_spawn. */
struct DeathFlamesSpawnRecord {
    /* 0x000 */ u8 unk_00[0xd4];
    /* 0x0D4 */ void *unk_D4;
    /* 0x0D8 */ u8 unk_D8[0xc0];
    /* 0x198 */ void *unk_198;
};

struct GuiElementMethods;

/* Used by gui_container_add, gui_element_get_bounds and 33 more. */
struct GuiElementSetCornerColoursElement {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ struct GuiElementMethods *methods;
    /* 0x0C */ u8 unk_0C[0x8];
    /* 0x14 */ void *unk_14;
    /* 0x18 */ u8 unk_18[0x50];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[0xc];
    /* 0x7C */ s32 hold_timer;
};

/* Used by hud_anim_rewind. */
struct HudAnimRewindAnim {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 time;
    /* 0x1C */ u8 unk_1C[0xc];
    /* 0x28 */ u8 unk_28;
};

/* Used by hud_draw. */
struct HudRecord {
    /* 0x0000 */ u8 unk_00[0x24dd4];
    /* 0x24DD4 */ s32 unk_24DD4;
    /* 0x24DD8 */ s32 unk_24DD8;
};

/* Used by final_boss_upkeep, hero_update_timers and 1 more. */
struct LevelUpEffectD001A4EA0 {
    /* 0x0000 */ s32 unk_00;
    /* 0x0004 */ u8 unk_04[0x14];
    /* 0x0018 */ s16 row_index;
    /* 0x001A */ s16 slot;
    /* 0x001C */ u8 unk_1C[0x4];
    /* 0x0020 */ s32 attacker;
    /* 0x0024 */ u8 unk_24[0x8];
    /* 0x002C */ f32 position;
    /* 0x0030 */ u8 unk_30[0x22d0];
    /* 0x2300 */ void *unk_2300;
};

/* Used by camera_follow_snap, camera_place_behind_hero and 4 more. */
struct LevelUpEffectHeroPickupPoint {
    /* 0x0000 */ u8 unk_00[0x18];
    /* 0x0018 */ f32 unk_18;
    /* 0x001C */ u8 unk_1C[0xb4];
    /* 0x00D0 */ f32 unk_D0;
    /* 0x00D4 */ u8 unk_D4[0xc];
    /* 0x00E0 */ void *unk_E0;
    /* 0x00E4 */ u8 unk_E4[0x23fc];
    /* 0x24E0 */ void *unk_24E0;
    /* 0x24E4 */ u8 unk_24E4[0x5c];
    /* 0x2540 */ void *unk_2540;
    /* 0x2544 */ s32 unk_2544;
};

/* Used by gui_text_table_cell and list_l39_widget_set_row_state. */
struct ListL39WidgetSetRowStateList {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x98];
    /* 0xB0 */ s32 unk_B0;
};

/* Used by list_widget_set_column_font and list_widget_text_id. */
struct ListWidgetSetColumnFontList {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by list_widget_cell and list_widget_set_row_state. */
struct ListWidgetSetRowStateList {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x98];
    /* 0xB0 */ s32 unk_B0;
};

/* Used by load_stashed_hud_banks. */
struct LoadStashedHudBanks {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[0x3c];
    /* 0xA4 */ s32 slot;
};

/* Used by map_screen_draw. */
struct MapScreenRecord {
    /* 0x00 */ long unk_00;
    /* 0x08 */ long unk_08;
    /* 0x10 */ long tex;
    /* 0x18 */ long unk_18;
    /* 0x20 */ long unk_20;
    /* 0x28 */ long unk_28;
    /* 0x30 */ long unk_30;
    /* 0x38 */ long unk_38;
    /* 0x40 */ long unk_40;
    /* 0x48 */ long unk_48;
};

/* Used by mp_health_readout_frame. */
struct MpHealthReadoutFrameRecord {
    /* 0x000 */ u8 unk_00[0x308];
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ f32 unk_30C;
};

/* Used by mp_weapon_fill_shot_message. */
struct MpWeaponFillShotMessageMsg {
    /* 0x00 */ u8 unk_00[0x3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ u32 unk_08;
};

/* Used by pause_menu_image_upload. */
struct PauseMenuImageUploadState {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0x60];
    /* 0x84 */ s32 unk_84;
};

/* Used by plasma_coil_arc_draw. */
struct PlasmaCoilArcControls {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ vu0_v4 control;
    /* 0x60 */ vu0_v4 control2;
};

/* Used by quick_select_close. */
struct QuickSelectCloseMenu {
    /* 0x000 */ u8 unk_00[0x7E8];
    /* 0x7E8 */ u8 unk_7E8[0x88];
    /* 0x870 */ u8 unk_870[0x88];
    /* 0x8F8 */ u8 unk_8F8[0x88];
    /* 0x980 */ u8 unk_980[0x88];
    /* 0xA08 */ u8 unk_A08[0x88];
    /* 0xA90 */ u8 unk_A90[0xA8];
    /* 0xB38 */ s32 unk_B38;
    /* 0xB3C */ s32 unk_B3C;
};

/* Used by ring_cover_segment_spawn. */
struct RingCoverSegmentSpawnParent {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xd0];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by screen_overlay_draw. */
struct ScreenOverlayEffect {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ unsigned long unk_08;
};

/* Used by agent_bullet_tracer. */
struct AgentBulletTracerPacket {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
};

/* Used by load_stashed_hud_banks. */
struct LoadStashedHudBanksHudBankHeader {
    /* 0x00 */ u8 unk_00[0x54];
    /* 0x54 */ s32 size;
    /* 0x58 */ u8 unk_58[0x4];
    /* 0x5C */ s32 size2;
    /* 0x60 */ s32 size3;
    /* 0x64 */ u8 unk_64[0x30];
    /* 0x94 */ s32 slot;
    /* 0x98 */ u8 unk_98[0x4];
    /* 0x9C */ s32 slot2;
    /* 0xA0 */ s32 slot3;
};

/* Used by ring_cover_sync_segments. */
struct RingCoverSyncSegments {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xd0];
    /* 0xF0 */ f32 rotation_x;
};

/* Used by acid_mod_restore_color, level_up_falling_sparks and 1 more. */
struct AcidModRestoreColorVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ void *color_record;
    /* 0x14 */ u8 unk_14[0x4];
    /* 0x18 */ s32 unk_18;
};

#endif
