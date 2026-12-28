#ifndef STRUCTS_GLOBALS_UI_H
#define STRUCTS_GLOBALS_UI_H

/*
 * Globals of menus, the HUD and text. A struct has the fields that the code reads and writes; the rest is unknown.
 */

#include "version.h"
#include "common.h"
#include "vu0.h"

/* `acid_mod_slots`. */
struct AcidModSlots {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 id;
    /* 0x18 */ u8 unk_18[0x8];
};

/* `arena_challenge_menu_table`. */
struct ArenaChallengeMenuTable {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 unk_01[0x1];
    /* 0x02 */ s16 challenge;
    /* 0x04 */ s16 challenge2;
    /* 0x06 */ u8 unk_06[0x6];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D[0x3];
    /* 0x10 */ s32 reward;
    /* 0x14 */ s32 name;
    /* 0x18 */ s32 desc;
    /* 0x1C */ s32 requirement;
    /* 0x20 */ u8 unk_20[0x4];
};

/* `boot_level_select_entries`. */
struct BootLevelSelectEntries {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
};

/* `check_cache_table`. */
struct CheckCacheTable {
    /* 0x00 */ u8 segment;
    /* 0x01 */ u8 wrapped;
    /* 0x02 */ s16 id;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* `clank_ring_choice_7_available`. */
struct ClankRingChoice7Available {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
};

/* `container_coll_line_result`. */
struct ContainerCollLineResult {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 *hit;
};

/* `cuboids_starport`. */
struct CuboidsStarport {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_q pos;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ vu0_q rot;
};

/* `current_font_tables`. */
struct CurrentFontTables {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
};

/* `cutscene_hero_moby`, the data at 0x24. */
struct CutsceneHeroMobyUnk24 {
    /* 0x00 */ u8 unk_00[0x6];
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07[0x5];
    /* 0x0C */ u8 sequence_slot;
    /* 0x0D */ u8 unk_0D[0x3B];
    /* 0x48 */ void *unk_48[1];
};

/* `cutscene_hero_moby`. */
struct CutsceneHeroMoby {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x3];
    /* 0x24 */ struct CutsceneHeroMobyUnk24 *pclass;
    /* 0x28 */ u8 unk_28[0xA];
    /* 0x32 */ s16 draw_dist;
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x2];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[0x2];
    /* 0x42 */ u8 sequence_slot;
    /* 0x43 */ u8 sequence_slot2;
    /* 0x44 */ u8 unk_44[0x1E];
    /* 0x62 */ u8 lod_dist;
    /* 0x63 */ u8 metal_dist;
    /* 0x64 */ u8 unk_64[0x4];
    /* 0x68 */ u8 *key_positions;
    /* 0x6C */ u8 unk_6C[0x2C];
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 unk_9C[0xE];
    /* 0xAA */ s16 oclass;
    /* 0xAC */ u8 unk_AC[0x8];
    /* 0xB4 */ s16 bolts;
    /* 0xB6 */ u8 unk_B6[0x2];
};

/* `death_list`. */
struct DeathList {
    /* 0x00 */ u8 *obj;
    /* 0x04 */ s32 color;
    /* 0x08 */ s32 kind;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[16];
};

/* `display_is_50hz`. */
struct DisplayIs50hz {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07[0x1];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0xC];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[0xC];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[0x2C];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[0x3C];
    /* 0xA4 */ u8 view_setting;
    /* 0xA5 */ u8 unk_A5[0x8];
    /* 0xAD */ u8 unk_AD;
    /* 0xAE */ u8 unk_AE[8];
    /* 0xB6 */ u8 unk_B6;
    /* 0xB7 */ u8 language;
};

/* `fog_flash_view_settings`. */
struct FogFlashViewSettings {
    /* 0x000 */ u8 unk_00[0xB0];
    /* 0x0B0 */ f32 unk_B0;
    /* 0x0B4 */ u8 unk_B4[0xEC];
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ f32 unk_1A4;
    /* 0x1A8 */ u8 unk_1A8[0x68];
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ f32 unk_214;
    /* 0x218 */ f32 unk_218;
    /* 0x21C */ f32 unk_21C;
    /* 0x220 */ u8 unk_220[0x8];
    /* 0x228 */ s32 zero228;
    /* 0x22C */ f32 scaled22_c;
    /* 0x230 */ u8 unk_230[0x8];
    /* 0x238 */ f32 max238;
    /* 0x23C */ f32 hundred23_c;
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ s32 top;
    /* 0x24C */ s32 bottom;
    /* 0x250 */ s32 value250;
    /* 0x254 */ s32 value254;
    /* 0x258 */ s32 value258;
    /* 0x25C */ s32 red;
    /* 0x260 */ s32 green;
    /* 0x264 */ s32 blue;
    /* 0x268 */ s32 unk_268;
};

/* `font_current_glyphs`. */
struct FontCurrentGlyphs {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
};

/* `font_current_header`, the data at 0x50. */
struct FontCurrentHeaderDim {
    /* 0x00 */ s16 w;
    /* 0x02 */ s16 height_log;
};

/* `font_headers`, the data at 0x50. */
struct FontHeadersUnk50 {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
};

/* `font_headers`. */
struct FontHeaders {
    /* 0x000 */ u8 unk_00;
    /* 0x001 */ u8 unk_01;
    /* 0x002 */ u8 unk_02[0x2E];
    /* 0x030 */ u8 unk_30[16];
    /* 0x040 */ u8 unk_40[16];
    /* 0x050 */ struct FontHeadersUnk50 unk_50[16];
    /* 0x090 */ s32 unk_90[16];
    /* 0x0D0 */ s32 unk_D0[16];
};

/* `front_dma_cursor`. */
struct FrontDmaCursor {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ unsigned long unk_08;
    /* 0x10 */ unsigned long unk_10;
    /* 0x18 */ unsigned long unk_18;
    /* 0x20 */ unsigned long unk_20;
    /* 0x28 */ u32 unk_28;
    /* 0x2C */ u32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[0x18];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 unk_54[0xC];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61[0x3];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[0x4];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[0x30];
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ f32 fog_mul;
    /* 0xB0 */ vu0_q unk_B0;
    /* 0xC0 */ vu0_q unk_C0;
};

/* `front_hud_widget_slots`. */
struct FrontHudWidgetSlots {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 flags;
    /* 0x08 */ u8 unk_08[0x18];
    /* 0x20 */ s32 anim_key;
    /* 0x24 */ s32 flags2;
    /* 0x28 */ s32 max;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 init;
    /* 0x34 */ s32 update;
    /* 0x38 */ s32 draw;
    /* 0x3C */ u8 unk_3C[0x28];
    /* 0x64 */ s32 id;
    /* 0x68 */ s32 pending;
    /* 0x6C */ u8 unk_6C[0x4];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ u8 unk_74[0x8];
    /* 0x7C */ s32 hold_timer;
    /* 0x80 */ u8 unk_80[0x10];
};

/* `front_level_archive`, the data at 0x20. */
struct FrontLevelArchiveUnk20 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 size;
};

/* `front_level_archive`. */
struct FrontLevelArchive {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 off;
    /* 0x24 */ s32 size;
    /* 0x28 */ u8 unk_28[0x8];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 size_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 size_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 size_44;
};

/* `front_render_view`. */
struct FrontRenderView {
    /* 0x0000 */ s32 fog_color;
    /* 0x0004 */ s32 unk_04;
    /* 0x0008 */ s32 unk_08;
    /* 0x000C */ s32 unk_0C;
    /* 0x0010 */ vu0_q unk_10;
    /* 0x0020 */ vu0_q unk_20;
    /* 0x0030 */ vu0_q unk_30;
    /* 0x0040 */ vu0_q unk_40;
    /* 0x0050 */ vu0_q unk_50;
    /* 0x0060 */ vu0_q unk_60;
    /* 0x0070 */ s32 unk_70;
    /* 0x0074 */ s32 unk_74;
    /* 0x0078 */ s32 unk_78;
    /* 0x007C */ s32 unk_7C;
    /* 0x0080 */ s32 unk_80;
    /* 0x0084 */ s32 unk_84;
    /* 0x0088 */ s32 unk_88;
    /* 0x008C */ s32 unk_8C;
    /* 0x0090 */ s32 unk_90;
    /* 0x0094 */ s32 unk_94;
    /* 0x0098 */ s32 unk_98;
    /* 0x009C */ s32 unk_9C;
    /* 0x00A0 */ f32 near_clip;
    /* 0x00A4 */ f32 far_clip;
    /* 0x00A8 */ f32 aspect_x;
    /* 0x00AC */ f32 aspect_y;
    /* 0x00B0 */ f32 saved_fov;
    /* 0x00B4 */ f32 unk_B4;
    /* 0x00B8 */ f32 unk_B8;
    /* 0x00BC */ f32 unk_BC;
    /* 0x00C0 */ f32 proj;
    /* 0x00C4 */ f32 unk_C4;
    /* 0x00C8 */ f32 unk_C8;
    /* 0x00CC */ f32 unk_CC;
    /* 0x00D0 */ f32 unk_D0;
    /* 0x00D4 */ f32 unk_D4;
    /* 0x00D8 */ f32 unk_D8;
    /* 0x00DC */ f32 unk_DC;
    /* 0x00E0 */ f32 unk_E0;
    /* 0x00E4 */ f32 unk_E4;
    /* 0x00E8 */ f32 unk_E8;
    /* 0x00EC */ f32 unk_EC;
    /* 0x00F0 */ f32 unk_F0;
    /* 0x00F4 */ f32 unk_F4;
    /* 0x00F8 */ f32 unk_F8;
    /* 0x00FC */ f32 unk_FC;
    /* 0x0100 */ f32 proj2[16];
    /* 0x0140 */ f32 proj3;
    /* 0x0144 */ u8 unk_144[0x10];
    /* 0x0154 */ f32 unk_154;
    /* 0x0158 */ u8 unk_158[0x10];
    /* 0x0168 */ f32 unk_168;
    /* 0x016C */ u8 unk_16C[0xC];
    /* 0x0178 */ f32 unk_178;
    /* 0x017C */ u8 unk_17C[0x4];
    /* 0x0180 */ f32 unk_180;
    /* 0x0184 */ f32 unk_184;
    /* 0x0188 */ f32 unk_188;
    /* 0x018C */ f32 unk_18C;
    /* 0x0190 */ vu0_q unk_190;
    /* 0x01A0 */ vu0_q unk_1A0;
    /* 0x01B0 */ f32 unk_1B0;
    /* 0x01B4 */ f32 unk_1B4;
    /* 0x01B8 */ f32 unk_1B8;
    /* 0x01BC */ f32 unk_1BC;
    /* 0x01C0 */ s32 unk_1C0;
    /* 0x01C4 */ s32 unk_1C4;
    /* 0x01C8 */ f32 unk_1C8;
    /* 0x01CC */ f32 unk_1CC;
    /* 0x01D0 */ f32 unk_1D0;
    /* 0x01D4 */ f32 unk_1D4;
    /* 0x01D8 */ f32 unk_1D8;
    /* 0x01DC */ f32 unk_1DC;
    /* 0x01E0 */ vu0_q unk_1E0;
    /* 0x01F0 */ f32 unk_1F0;
    /* 0x01F4 */ f32 unk_1F4;
    /* 0x01F8 */ f32 unk_1F8;
    /* 0x01FC */ u8 unk_1FC[0x4];
    /* 0x0200 */ f32 unk_200;
    /* 0x0204 */ f32 unk_204;
    /* 0x0208 */ u8 unk_208[0x8];
    /* 0x0210 */ f32 half_width;
    /* 0x0214 */ f32 half_height;
    /* 0x0218 */ f32 scr_x;
    /* 0x021C */ f32 scr_y;
    /* 0x0220 */ f32 fog_mul;
    /* 0x0224 */ f32 fog_add;
    /* 0x0228 */ f32 fog_near_dist;
    /* 0x022C */ f32 fog_far_dist;
    /* 0x0230 */ f32 fog_slope;
    /* 0x0234 */ f32 fog_base;
    /* 0x0238 */ f32 fog_near_int;
    /* 0x023C */ f32 fog_far_int;
    /* 0x0240 */ s32 unk_240;
    /* 0x0244 */ s32 unk_244;
    /* 0x0248 */ s32 unk_248;
    /* 0x024C */ s32 unk_24C;
    /* 0x0250 */ s32 unk_250;
    /* 0x0254 */ s32 unk_254;
    /* 0x0258 */ s32 unk_258;
    /* 0x025C */ s32 unk_25C;
    /* 0x0260 */ s32 unk_260;
    /* 0x0264 */ s32 unk_264;
    /* 0x0268 */ s32 unk_268;
};

/* `galaxy_map_entries`. */
struct GalaxyMapEntries {
    /* 0x00 */ s32 id;
    /* 0x04 */ u8 flag;
    /* 0x05 */ s8 text[163];
    /* 0xA8 */ void *name;
    /* 0xAC */ void *unk_AC;
};

/* `gui_manager`. */
struct GuiManager {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
};

/* `guise_talk_phrases`. */
struct GuiseTalkPhrases {
    /* 0x000 */ s32 text_id;
    /* 0x004 */ s32 buttons[16];
    /* 0x044 */ s32 starts[16];
    /* 0x084 */ s32 durations[16];
    /* 0x0C4 */ s32 text_id2;
    /* 0x0C8 */ s32 unk_C8[16];
    /* 0x108 */ s32 unk_108[16];
    /* 0x148 */ s32 unk_148[16];
};

/* `help_box_mp`. */
struct HelpBoxMp {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 half_width;
    /* 0x0C */ s32 half_height;
    /* 0x10 */ s32 center_x;
    /* 0x14 */ s32 center_y;
    /* 0x18 */ s32 current_half_width;
    /* 0x1C */ s32 current_half_height;
    /* 0x20 */ s32 row;
    /* 0x24 */ s32 pending_id;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 count;
    /* 0x30 */ s32 ready;
    /* 0x34 */ s32 wait;
    /* 0x38 */ s16 unk_38;
    /* 0x3A */ s16 counter;
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 yoff_timer;
#ifdef VERSION_ASIA
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ f32 text_scale;
#endif
    /* 0x48 */ s32 display_time;
};

/* `help_message_records_mp`. */
struct HelpMessageRecordsMp {
    /* 0x00 */ u16 times_shown;
    /* 0x02 */ u8 unk_02[0x2];
    /* 0x04 */ u32 last_shown;
    /* 0x08 */ u32 level_mask;
};

/* `help_messages_mp`. */
struct HelpMessagesMp {
    /* 0x00 */ void *text;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 icon;
};

/* `help_slots`. */
struct HelpSlots {
    /* 0x00 */ u16 count;
    /* 0x02 */ u8 unk_02[0x2];
    /* 0x04 */ u32 time;
    /* 0x08 */ u32 mask;
};

/* `help_state`. */
struct HelpState {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 half_width;
    /* 0x0C */ s32 half_height;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 top;
    /* 0x18 */ s32 open_frames;
    /* 0x1C */ s32 close_frames;
    /* 0x20 */ s32 index;
    /* 0x24 */ s32 request;
    /* 0x28 */ s32 slot;
    /* 0x2C */ s32 count;
    /* 0x30 */ s32 ready;
    /* 0x34 */ s32 wait;
    /* 0x38 */ s16 hold;
    /* 0x3A */ s16 opened;
    /* 0x3C */ s32 timer3_c;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
#ifdef VERSION_ASIA
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ f32 text_scale;
#endif
    /* 0x48 */ s32 shown;
};

/* A row of `help_table`: one help message. */
typedef struct HelpTable {
    /* 0x00 */ char *text;
    /* 0x04 */ s32 id;
    /* 0x08 */ s32 voice; /* voice line, -1 for none */
    /* 0x0C */ s16 next;  /* id of the message that follows, below 0 for none */
    /* 0x0E */ s16 icon;
} HelpTable;

/* `hud_anim_defs`. */
struct HudAnimDefs {
    /* 0x00 */ u16 key;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07[0x1];
};

/* `hud_frame_refs`. */
struct HudFrameRefs {
    /* 0x00 */ u8 unk_00[0x2];
    /* 0x02 */ s16 hud_image_page_index;
};

/* `hud_header`. */
struct HudHeader {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14[8];
    /* 0x34 */ s32 unk_34[16];
    /* 0x74 */ s32 arr[1];
    /* 0x78 */ u8 unk_78[0x1C];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ u8 unk_98[0x4];
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ s32 unk_A4;
};

/* `hud_health_screen_table`. */
struct HudHealthScreenTable {
    /* 0x00 */ u8 unk_00[16];
};

/* `hud_image_pages`. */
struct HudImagePages {
    /* 0x00 */ void *w;
    /* 0x04 */ u16 base;
    /* 0x06 */ u8 width;
    /* 0x07 */ u8 log2_height;
};

/* `hud_sprite_textures`. */
struct HudSpriteTextures {
    /* 0x00 */ u8 unk_00[0x6];
    /* 0x06 */ u8 log2_width;
    /* 0x07 */ u8 log2_height;
};

/* `hud_widget_slots`. */
struct HudWidgetSlots {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x18];
    /* 0x20 */ s32 anim_key;
    /* 0x24 */ s32 flags;
    /* 0x28 */ s32 max;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 init;
    /* 0x34 */ s32 update;
    /* 0x38 */ s32 draw;
    /* 0x3C */ u8 unk_3C[0x28];
    /* 0x64 */ s32 id;
    /* 0x68 */ s32 pending;
    /* 0x6C */ u8 unk_6C[0x4];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ u8 unk_74[0x8];
    /* 0x7C */ s32 hold_timer;
    /* 0x80 */ u8 unk_80[0x10];
};

/* `hud_widget_slots_level`. */
struct HudWidgetSlotsLevel {
    /* 0x00 */ u8 unk_00[0x6C];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[0xC];
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ u8 unk_80[0x10];
};

/* `item_owned`. */
struct ItemOwned {
    /* 0x00 */ u8 unk_00[0x1E];
    /* 0x1E */ u8 unk_1E;
    /* 0x1F */ u8 unk_1F;
    /* 0x20 */ u8 unk_20;
};

/* `level_name_text_table`. */
struct LevelNameTextTable {
    /* 0x00 */ s32 text;
    /* 0x04 */ s32 unk_04;
};

/* `level_up_spirals`. */
struct LevelUpSpirals {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 owner;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[0xC];
};

/* `map_saved_icon_positions`. */
struct MapSavedIconPositions {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ s32 unk_0C;
};

/* `map_state`, the data at 0x20. */
struct MapStateList {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u16 flags;
    /* 0x06 */ u16 id_6;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 text_id;
    /* 0x0C */ s16 mapped_key;
    /* 0x0E */ u16 w;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ u8 unk_16[0x2];
    /* 0x18 */ f32 x;
    /* 0x1C */ f32 y;
    /* 0x20 */ f32 z;
    /* 0x24 */ s32 unk_24;
};

/* `map_state`, the data at 0x30. */
struct MapStateUnk30 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x4];
};

/* `map_state`. */
struct MapState {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ void *fog_mask;
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ s32 span_table;
    /* 0x018 */ s32 unk_18;
    /* 0x01C */ u8 unk_1C[0x4];
    /* 0x020 */ struct MapStateList *list;
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ s32 stream;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ struct MapStateUnk30 unk_30[8];
    /* 0x0B0 */ u8 unk_B0[0x4];
    /* 0x0B4 */ f32 scale[61];
    /* 0x1A8 */ s32 unk_1A8[61];
    /* 0x29C */ s32 unk_29C[61];
    /* 0x390 */ u8 unk_390[0x80];
    /* 0x410 */ s32 level;
    /* 0x414 */ s32 cur;
    /* 0x418 */ void *source;
    /* 0x41C */ s32 source_level;
    /* 0x420 */ s32 source_size;
    /* 0x424 */ u8 unk_424[0x4];
    /* 0x428 */ void *header;
    /* 0x42C */ s32 image_vram;
    /* 0x430 */ s32 clut_vram;
    /* 0x434 */ s32 unk_434;
    /* 0x438 */ s32 unk_438;
    /* 0x43C */ s32 unk_43C;
    /* 0x440 */ u8 unk_440[0x8];
    /* 0x448 */ unsigned long unk_448;
    /* 0x450 */ unsigned long unk_450;
    /* 0x458 */ unsigned long unk_458;
    /* 0x460 */ u8 unk_460[0x8];
    /* 0x468 */ s32 slots;
    /* 0x46C */ u8 unk_46C[0x4];
    /* 0x470 */ s32 unk_470;
    /* 0x474 */ u8 unk_474[0x4];
    /* 0x478 */ s32 unk_478;
    /* 0x47C */ s32 ids[5];
    /* 0x490 */ s32 selected;
    /* 0x494 */ s32 sizes[5];
};

/* `memory_slots_mp`. */
struct MemorySlotsMp {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ void *data;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ void *unk_14;
    /* 0x18 */ void *unk_18;
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ void *unk_20;
    /* 0x24 */ void *unk_24;
    /* 0x28 */ void *unk_28;
    /* 0x2C */ void *unk_2C;
    /* 0x30 */ void *unk_30;
    /* 0x34 */ void *unk_34;
    /* 0x38 */ void *unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0x4];
    /* 0x48 */ void *heap;
    /* 0x4C */ void *mark4_c;
    /* 0x50 */ void *mark50;
    /* 0x54 */ void *mark54;
    /* 0x58 */ void *mark58;
    /* 0x5C */ void *mark5_c;
    /* 0x60 */ void *mark60;
    /* 0x64 */ void *mark64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[0x18];
    /* 0x84 */ s32 memory;
};

/* `menu_106_rows`. */
struct Menu106Rows {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 state2;
    /* 0x14 */ u8 enabled;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `menu_1c3_rows`. */
struct Menu1c3Rows {
    /* 0x00 */ s32 label_id;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u32 bit;
    /* 0x10 */ s32 kind;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `menu_1c3_rows_ranger_missions`. */
struct Menu1c3RowsRangerMissions {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ void *bit;
    /* 0x10 */ s32 state;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `menu_1c4_rows`. */
struct Menu1c4Rows {
    /* 0x00 */ s32 label_id;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ void *list;
    /* 0x10 */ s32 state;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `menu_1c4_rows_ranger_missions`. */
struct Menu1c4RowsRangerMissions {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ void *list;
    /* 0x10 */ s32 state;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `menu_rows`. */
struct MenuRows {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ s32 kind;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `menu_screen_entries`. */
struct MenuScreenEntries {
    /* 0x00 */ s32 element_id;
    /* 0x04 */ s32 text_id;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[0x7];
};

/* `menu_unlock_rows`. */
struct MenuUnlockRows {
    /* 0x00 */ s32 key;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ void *bits;
    /* 0x10 */ s32 kind;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `message_screen_text_ids`. */
struct MessageScreenTextIds {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
};

/* `model_viewer_entry_rows`. */
struct ModelViewerEntryRows {
    /* 0x00 */ s32 moby_class;
    /* 0x04 */ s32 item;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 text_id;
};

/* `net_game_settings`. */
struct NetGameSettings {
    /* 0x000 */ u8 unk_00[0xC0];
    /* 0x0C0 */ s16 skins[8];
    /* 0x0D0 */ s16 teams[8];
    /* 0x0E0 */ s16 clients[8];
    /* 0x0F0 */ s16 states;
    /* 0x0F2 */ u8 unk_F2[0xE];
    /* 0x100 */ s16 reservations[8];
    /* 0x110 */ f32 rating_a[8];
    /* 0x130 */ f32 rating_b[8];
    /* 0x150 */ s32 accounts[8];
    /* 0x170 */ u8 unk_170[0x4];
    /* 0x174 */ s32 start_time;
    /* 0x178 */ s32 player_count;
    /* 0x17C */ s16 level;
    /* 0x17E */ s16 map_option;
    /* 0x180 */ s32 game_mode_;
    /* 0x184 */ u8 unk_184[0x4];
    /* 0x188 */ s8 option0;
    /* 0x189 */ u8 unk_189[0x4];
    /* 0x18D */ s8 unk_18D;
    /* 0x18E */ u8 unk_18E[0x1];
    /* 0x18F */ s8 option7;
    /* 0x190 */ u8 unk_190[0x4];
    /* 0x194 */ s8 option12;
    /* 0x195 */ u8 unk_195[0x1];
    /* 0x196 */ s8 mode_variant;
    /* 0x197 */ s8 kill_limit;
    /* 0x198 */ s8 capture_limit;
    /* 0x199 */ u8 unk_199[0x1];
    /* 0x19A */ s8 option18;
    /* 0x19B */ s8 option19;
    /* 0x19C */ s8 option20;
    /* 0x19D */ s8 teams_enabled;
    /* 0x19E */ u8 talking;
    /* 0x19F */ u8 option22;
    /* 0x1A0 */ s32 object_id;
};

/* `net_rating_settings`. */
struct NetRatingSettings {
    /* 0x000 */ f32 unk_00[3];
    /* 0x00C */ f32 unk_0C[3];
    /* 0x018 */ f32 unk_18[3];
    /* 0x024 */ f32 unk_24[3];
    /* 0x030 */ f32 unk_30[3];
    /* 0x03C */ f32 unk_3C[3];
    /* 0x048 */ f32 unk_48[3];
    /* 0x054 */ f32 max_kills[3];
    /* 0x060 */ f32 max_deaths[3];
    /* 0x06C */ f32 max_objectives[3];
    /* 0x078 */ f32 max_contribution[3];
    /* 0x084 */ f32 max_returns;
    /* 0x088 */ f32 result_scale[3];
    /* 0x094 */ f32 performance_scale[3];
    /* 0x0A0 */ f32 bonus_scale[3];
    /* 0x0AC */ f32 penalty_scale[3];
    /* 0x0B8 */ f32 win_scale[3];
    /* 0x0C4 */ f32 loss_scale[3];
    /* 0x0D0 */ u8 unk_D0[0x4];
    /* 0x0D4 */ f32 unk_D4;
    /* 0x0D8 */ f32 scale;
    /* 0x0DC */ f32 max_deviation;
    /* 0x0E0 */ f32 max_guest_rating_a;
    /* 0x0E4 */ f32 min_deviation;
    /* 0x0E8 */ f32 deviation_step;
    /* 0x0EC */ f32 unk_EC;
    /* 0x0F0 */ u8 unk_F0[0x1C];
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
};

/* `options_list_rows`. */
struct OptionsListRows {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ s32 image;
};

/* `overlay_dialog`. */
struct OverlayDialog {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ vu0_v4 angles;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 angles2;
    /* 0x40 */ s32 state;
    /* 0x44 */ s32 input_delay;
    /* 0x48 */ u8 unk_48[0xC];
    /* 0x54 */ s32 mode;
    /* 0x58 */ s32 state2;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 unk_64[0x4];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 vel_x;
    /* 0x74 */ u8 unk_74[0x8];
    /* 0x7C */ s16 unk_7C;
    /* 0x7E */ s16 unk_7E;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s16 answer;
    /* 0x86 */ u8 unk_86[0x6];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ u8 unk_98[0x8];
};

/* `overlay_state`. */
struct OverlayState {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ vu0_v4 angles;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 angles2;
    /* 0x40 */ s32 state;
    /* 0x44 */ s32 input_delay;
    /* 0x48 */ u8 unk_48[0xC];
    /* 0x54 */ s32 mode;
    /* 0x58 */ s32 step;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 unk_64[0x4];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 vel_x;
    /* 0x74 */ u8 unk_74[0x8];
    /* 0x7C */ s16 unk_7C;
    /* 0x7E */ s16 unk_7E;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s16 answer;
    /* 0x86 */ u8 unk_86[0x6];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ u8 unk_98[0x8];
};

/* `packet_write_ptr`. */
struct PacketWritePtr {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ unsigned long unk_08;
    /* 0x10 */ unsigned long unk_10;
    /* 0x18 */ unsigned long unk_18;
    /* 0x20 */ u8 unk_20[0x10];
};

/* `pad_player`. */
struct PadPlayer {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ u8 unk_100[0x48];
    /* 0x148 */ f32 x;
    /* 0x14C */ f32 y;
    /* 0x150 */ u8 unk_150[0x38];
    /* 0x188 */ u8 unk_188;
    /* 0x189 */ u8 unk_189;
    /* 0x18A */ u8 unk_18A[0xE];
    /* 0x198 */ s32 setup_step;
    /* 0x19C */ s32 pad_state;
    /* 0x1A0 */ s32 unk_1A0;
    /* 0x1A4 */ s32 pressed2;
    /* 0x1A8 */ u8 unk_1A8[0x4];
    /* 0x1AC */ s32 unk_1AC;
    /* 0x1B0 */ s32 unk_1B0;
    /* 0x1B4 */ u8 unk_1B4[0x8];
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ s32 pressed;
    /* 0x1C4 */ s32 held;
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ s32 input_block;
    /* 0x1D0 */ u8 unk_1D0[0x8];
    /* 0x1D8 */ s32 stick_moved;
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ u8 unk_1E0[0x168];
    /* 0x348 */ s32 unk_348;
    /* 0x34C */ u8 unk_34C[0x200];
    /* 0x54C */ u8 port;
    /* 0x54D */ u8 unk_54D[0x3];
    /* 0x550 */ u8 unk_550;
    /* 0x551 */ u8 unk_551;
    /* 0x552 */ u8 unk_552;
    /* 0x553 */ u8 unk_553[0x4];
    /* 0x557 */ u8 slot;
    /* 0x558 */ u8 unk_558;
    /* 0x559 */ u8 unk_559[0x3];
    /* 0x55C */ s32 unk_55C;
    /* 0x560 */ s32 mode_id;
    /* 0x564 */ s32 unk_564;
    /* 0x568 */ u8 unk_568[0x4];
    /* 0x56C */ s32 unk_56C;
    /* 0x570 */ s32 input_filter_arg;
    /* 0x574 */ u8 unk_574;
    /* 0x575 */ u8 unk_575;
    /* 0x576 */ u8 unk_576[0x2];
};

/* `pause_list_menu_rows`. */
struct PauseListMenuRows {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05[0x7];
    /* 0x0C */ s32 unk_0C;
};

/* `pause_menu_main_current_rows`. */
struct PauseMenuMainCurrentRows {
    /* 0x00 */ s32 element_id;
    /* 0x04 */ s32 text_id;
    /* 0x08 */ u8 enabled;
    /* 0x09 */ u8 unk_09[0x7];
    /* 0x10 */ u8 closes_screen;
    /* 0x11 */ u8 unk_11[0x3];
};

/* `pause_menu_state`. */
struct PauseMenuState {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 cursor_a;
    /* 0x08 */ s32 cursor_b;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 saved_image;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[35];
    /* 0x4F */ u8 unk_4F[0x1];
    /* 0x50 */ s32 slots_out[8];
    /* 0x70 */ u8 unk_70;
    /* 0x71 */ u8 unk_71;
    /* 0x72 */ u8 unk_72;
    /* 0x73 */ u8 unk_73[0x1];
    /* 0x74 */ s32 state2;
    /* 0x78 */ s32 level;
    /* 0x7C */ s32 mode;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 image_state;
};

/* `pause_options_rows`. */
struct PauseOptionsRows {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05[0x7];
    /* 0x0C */ s32 sprite;
};

/* `plasma_coil_arc_oscillators`. */
struct PlasmaCoilArcOscillators {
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
    /* 0x48 */ u8 unk_48[0x8];
    /* 0x50 */ vu0_q output0;
    /* 0x60 */ vu0_q output1;
    /* 0x70 */ u8 unk_70[0x10];
};

/* `popup_seen_bits`. */
struct PopupSeenBits {
    /* 0x00 */ u8 unk_00[0x98];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 unk_9C;
};

/* `popup_unlock_entries_any_phoenix_attack`. */
struct PopupUnlockEntriesAnyPhoenixAttack {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ void *bit;
    /* 0x10 */ s32 state;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `popup_unlock_entries_forced_phoenix_attack`. */
struct PopupUnlockEntriesForcedPhoenixAttack {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ void *list;
    /* 0x10 */ s32 state;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `popup_unlock_list`. */
struct PopupUnlockList {
    /* 0x00 */ s32 key;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ u32 bits;
    /* 0x10 */ s32 kind;
    /* 0x14 */ u8 unlocked;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `popup_unlock_list_any`. */
struct PopupUnlockListAny {
    /* 0x00 */ s32 key;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ void *bit;
    /* 0x10 */ s32 kind;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `popup_unlock_list_forced`. */
struct PopupUnlockListForced {
    /* 0x00 */ s32 key;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ void *list;
    /* 0x10 */ s32 state;
    /* 0x14 */ u8 unlocked;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `quick_select_slots`. */
struct QuickSelectSlots {
    /* 0x00 */ s32 icon;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ s32 unk_18;
};

/* `results_screen_state`. */
struct ResultsScreenState {
    /* 0x00 */ u8 text0[16];
    /* 0x10 */ u8 text1[16];
    /* 0x20 */ u8 text2[16];
    /* 0x30 */ f32 state;
    /* 0x34 */ s32 value34;
    /* 0x38 */ s32 value38;
    /* 0x3C */ s32 value3_c;
    /* 0x40 */ s32 enabled;
    /* 0x44 */ s32 argument;
    /* 0x48 */ s32 timer;
    /* 0x4C */ s32 duration;
    /* 0x50 */ f32 value50;
    /* 0x54 */ u8 unk_54[0xC];
    /* 0x60 */ s8 flag;
    /* 0x61 */ u8 unk_61[0x3];
};

/* `ring_slot_tables`. */
struct RingSlotTables {
    /* 0x00 */ s32 icon_id;
    /* 0x04 */ s32 type;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 item_weapon_row_index;
};

/* `save_screen_flags`. */
struct SaveScreenFlags {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u8 unk_10[0x4];
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u8 unk_1C[0xC];
    /* 0x28 */ u32 unk_28;
};

/* `text_screen_pages`. */
struct TextScreenPages {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 first_text;
    /* 0x08 */ s32 last_text;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 state;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 line_height;
    /* 0x24 */ s32 unk_24;
};

/* `text_table_header`. */
struct TextTableHeader {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ s32 unk_2C;
};

/* `text_table_info`. */
struct TextTableInfo {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ s32 unk_2C;
};

/* `unlock_entries_all`. */
struct UnlockEntriesAll {
    /* 0x00 */ s32 id;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ u32 bits;
    /* 0x10 */ s32 kind;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `unlock_entries_forced`. */
struct UnlockEntriesForced {
    /* 0x00 */ s32 key;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ void *list;
    /* 0x10 */ s32 kind;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `unlock_flag_rows`. */
struct UnlockFlagRows {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 flag_index;
};

/* `unlock_list_entries`. */
struct UnlockListEntries {
    /* 0x00 */ s32 id;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ void *bits;
    /* 0x10 */ s32 kind;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `unlock_list_entries_override`. */
struct UnlockListEntriesOverride {
    /* 0x00 */ s32 id;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ void *list;
    /* 0x10 */ s32 type;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `unlock_menu_entries`. */
struct UnlockMenuEntries {
    /* 0x00 */ s32 title_text;
    /* 0x04 */ s32 desc_text;
    /* 0x08 */ s32 image;
    /* 0x0C */ u32 data;
    /* 0x10 */ s32 kind;
    /* 0x14 */ u8 unlocked;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `unlock_menu_entries_ranger_missions`. */
struct UnlockMenuEntriesRangerMissions {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ s32 kind;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `unlock_state_rows`. */
struct UnlockStateRows {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ void *list;
    /* 0x10 */ s32 type;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `mp_controllers`. */
struct MpControllers {
    /* 0x000 */ u8 unk_00[0x188];
    /* 0x188 */ u8 small_motor;
    /* 0x189 */ u8 large_motor;
    /* 0x18A */ u8 unk_18A[0xE];
    /* 0x198 */ s32 phase;
    /* 0x19C */ u8 unk_19C[0x4];
    /* 0x1A0 */ s32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[0x4];
    /* 0x1A8 */ s32 unk_1A8;
    /* 0x1AC */ u8 unk_1AC[0x4];
    /* 0x1B0 */ s32 unk_1B0;
    /* 0x1B4 */ u8 unk_1B4[0x4];
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ u8 unk_1BC[0x4];
    /* 0x1C0 */ u32 unk_1C0;
    /* 0x1C4 */ s32 pressed;
    /* 0x1C8 */ u8 unk_1C8[0x4];
    /* 0x1CC */ s32 unk_1CC;
    /* 0x1D0 */ u8 unk_1D0[0x17C];
    /* 0x34C */ s32 idx;
    /* 0x350 */ u8 unk_350[0x4];
    /* 0x354 */ s32 arr[7];
    /* 0x370 */ u8 unk_370[0x1DC];
    /* 0x54C */ u8 port;
    /* 0x54D */ u8 unk_54D[0x3];
    /* 0x550 */ u8 multitap;
    /* 0x551 */ u8 unk_551[0x6];
    /* 0x557 */ u8 slot;
    /* 0x558 */ u8 connected;
    /* 0x559 */ u8 unk_559[0x13];
    /* 0x56C */ s32 filter;
    /* 0x570 */ s32 filter_arg;
    /* 0x574 */ u8 unk_574[0x4C];
};

/* `mp_default_passwords`. */
struct MpDefaultPasswords {
    /* 0x00 */ s32 entries[16];
};

/* `mp_disc_directory`, the data at 0x4958. */
struct MpDiscDirectoryImages {
    /* 0x00 */ s32 offset;
    /* 0x04 */ s32 len;
};

/* `mp_disc_directory`, the data at 0x7A08. */
struct MpDiscDirectoryEntries {
    /* 0x00 */ s32 offset;
    /* 0x04 */ u8 unk_04[0x4];
};

/* `mp_disc_directory`, the data at 0x12B8. */
struct MpDiscDirectoryScenes {
    /* 0x00 */ s32 sector;
    /* 0x04 */ s32 sectors;
};

/* `mp_disc_directory`, the data at 0x69E0. */
struct MpDiscDirectoryTbl {
    /* 0x00 */ s32 offset;
    /* 0x04 */ s32 size;
};

/* `mp_disc_directory`, the data at 0x7400. */
struct MpDiscDirectoryEntriesData {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 header;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ s32 payload;
    /* 0x14 */ u8 unk_14[0x4];
};

/* `mp_disc_directory`, the data at 0x8. */
struct MpDiscDirectoryFiles {
    /* 0x00 */ s32 sector;
    /* 0x04 */ s32 size;
};

/* `mp_disc_directory`. */
struct MpDiscDirectory {
    /* 0x0000 */ u8 unk_00[0x4];
    /* 0x0004 */ s32 base;
    /* 0x0008 */ struct MpDiscDirectoryFiles files[1];
    /* 0x0010 */ u8 unk_10[0x63C];
    /* 0x064C */ s32 base_64C;
    /* 0x0650 */ s32 offset;
    /* 0x0654 */ s32 count;
    /* 0x0658 */ s32 offset_658;
    /* 0x065C */ s32 sectors;
    /* 0x0660 */ u8 unk_660[0x10];
    /* 0x0670 */ s32 menu_sector;
    /* 0x0674 */ s32 menu_sectors;
    /* 0x0678 */ u8 unk_678[0x10];
    /* 0x0688 */ s32 archive_sector;
    /* 0x068C */ s32 archive_sectors;
    /* 0x0690 */ u8 unk_690[0xBF4 + DISC_TOC_SHIFT];
    /* 0x1284 */ s32 base_sector;
    /* 0x1288 */ u8 unk_1288[0x30];
    /* 0x12B8 */ struct MpDiscDirectoryScenes scenes[1];
    /* 0x12C0 */ u8 unk_12C0[0x3694];
    /* 0x4954 */ s32 base_4954;
    /* 0x4958 */ struct MpDiscDirectoryImages images[1];
    /* 0x4960 */ u8 unk_4960[0x1868];
    /* 0x61C8 */ s32 offset_61C8;
    /* 0x61CC */ s32 size;
    /* 0x61D0 */ u8 unk_61D0[0x810];
    /* 0x69E0 */ struct MpDiscDirectoryTbl tbl[312];
    /* 0x73A0 */ s32 offset_73A0;
    /* 0x73A4 */ s32 size_73A4;
    /* 0x73A8 */ u8 unk_73A8[0x58];
    /* 0x7400 */ struct MpDiscDirectoryEntriesData entries[38];
    /* 0x7790 */ s32 sector;
    /* 0x7794 */ u8 unk_7794[0x20C];
    /* 0x79A0 */ u8 header[4];
    /* 0x79A4 */ s32 base_sector_79A4;
    /* 0x79A8 */ u8 unk_79A8[0x8];
    /* 0x79B0 */ s32 first_sector;
    /* 0x79B4 */ s32 first_sectors;
    /* 0x79B8 */ s32 bank_sector;
    /* 0x79BC */ u8 unk_79BC[0x4];
    /* 0x79C0 */ s32 second_sector;
    /* 0x79C4 */ s32 second_sectors;
    /* 0x79C8 */ u8 unk_79C8[0x38];
    /* 0x7A00 */ u8 index[6168];
};

/* `mp_disc_directory_level`, the data at 0x8. */
struct MpDiscDirectoryLevelFiles {
    /* 0x00 */ s32 sector;
    /* 0x04 */ s32 size;
};

/* `mp_disc_directory_level`, the data at 0xC80. */
struct MpDiscDirectoryLevelUnkC80 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
};

/* `mp_disc_directory_level`, the data at 0xC50. */
struct MpDiscDirectoryLevelUnkC50 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
};

/* `mp_disc_directory_level`, the data at 0x4958. */
struct MpDiscDirectoryLevelUnk4958 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 len;
};

/* `mp_disc_directory_level`, the data at 0x12B8. */
struct MpDiscDirectoryLevelUnk12B8 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
};

/* `mp_disc_directory_level`. */
struct MpDiscDirectoryLevel {
    /* 0x0000 */ u8 unk_00[0x4];
    /* 0x0004 */ s32 base;
    /* 0x0008 */ struct MpDiscDirectoryLevelFiles files[1];
    /* 0x0010 */ u8 unk_10[0x684];
    /* 0x0694 */ s32 base_694;
    /* 0x0698 */ u8 unk_698[0x5B8];
    /* 0x0C50 */ struct MpDiscDirectoryLevelUnkC50 unk_C50[6 + DISC_TOC_SHIFT / 8];
    /* 0x0C80 */ struct MpDiscDirectoryLevelUnkC80 unk_C80[13];
    /* 0x0CE8 */ u8 unk_CE8[0x59C];
    /* 0x1284 */ s32 unk_1284;
    /* 0x1288 */ u8 unk_1288[0x30];
    /* 0x12B8 */ struct MpDiscDirectoryLevelUnk12B8 unk_12B8[1];
    /* 0x12C0 */ u8 unk_12C0[0x1388];
    /* 0x2648 */ s32 list[1];
    /* 0x264C */ u8 unk_264C[0x2308];
    /* 0x4954 */ s32 base_4954;
    /* 0x4958 */ struct MpDiscDirectoryLevelUnk4958 unk_4958[1];
};

/* `mp_dnas_auth_request`. */
struct MpDnasAuthRequest {
    /* 0x00 */ s32 magic;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ void *unk_08;
};

/* `mp_health_readout_heroes`. */
struct MpHealthReadoutHeroes {
    /* 0x0000 */ u8 unk_00[0x2476];
    /* 0x2476 */ u8 health_key;
    /* 0x2477 */ u8 unk_2477[0xB1];
    /* 0x2528 */ u8 *vehicle;
    /* 0x252C */ u8 unk_252C[0x28];
    /* 0x2554 */ u8 max_health_key;
    /* 0x2555 */ u8 unk_2555[0x3];
};

/* `mp_hud_gui`. */
struct MpHudGui {
    /* 0x0000 */ u8 *unk_00;
    /* 0x0004 */ s32 zero;
    /* 0x0008 */ u8 unk_08[0x7088];
    /* 0x7090 */ u8 pool[101376];
    /* 0x1FC90 */ u8 unk_1FC90[24];
    /* 0x1FCA8 */ u8 rooms[20720];
    /* 0x24D98 */ s32 unk_24D98;
    /* 0x24D9C */ s32 unk_24D9C;
    /* 0x24DA0 */ s32 unk_24DA0;
    /* 0x24DA4 */ s32 unk_24DA4;
    /* 0x24DA8 */ s32 unk_24DA8;
    /* 0x24DAC */ u8 unk_24DAC[0x8];
    /* 0x24DB4 */ s32 unk_24DB4;
    /* 0x24DB8 */ s32 unk_24DB8;
    /* 0x24DBC */ s32 unk_24DBC;
    /* 0x24DC0 */ u8 tbl_a[32];
    /* 0x24DE0 */ u8 tbl_b[256];
};

/* `mp_hud_item_table`. */
struct MpHudItemTable {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ u8 unk_4C[0xC];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 unk_60[0x10];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 unk_7C[0x14];
};

/* `mp_lobby_services`. */
struct MpLobbyServices {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 *unk_30;
    /* 0x34 */ u8 unk_34[0x10];
    /* 0x44 */ s32 ladder;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[0x2C];
    /* 0x78 */ s32 service;
};

/* `mp_menu_disc_mode_template`. */
struct MpMenuDiscModeTemplate {
    /* 0x00 */ u8 mode[1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0x2];
};

/* `mp_menu_frame_elements`. */
struct MpMenuFrameElements {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 first_panel;
    /* 0x14 */ s32 second_panel;
};

struct MpMenuScreen;

/* `mp_menu_manager`. */
struct MpMenuManager {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *vtable;
    /* 0x064 */ void *screens[43];
    /* 0x110 */ struct MpMenuScreen *stack[44];
    /* 0x1C0 */ s32 ids[44];
    /* 0x270 */ s32 current;
    /* 0x274 */ s32 popup;
    /* 0x278 */ s32 changed;
    /* 0x27C */ s32 idle_frames;
    /* 0x280 */ u8 idle_disabled;
    /* 0x281 */ u8 unk_281[0x3];
    /* 0x284 */ s32 goto_id;
    /* 0x288 */ s32 replace_id;
    /* 0x28C */ s32 popup_id;
    /* 0x290 */ s32 focus;
    /* 0x294 */ u8 unk_294[0x10];
    /* 0x2A4 */ s8 *storage;
    /* 0x2A8 */ s32 mode;
    /* 0x2AC */ s32 saved_mode;
    /* 0x2B0 */ s32 no_vehicles;
    /* 0x2B4 */ s32 teams;
    /* 0x2B8 */ s32 player_names;
    /* 0x2BC */ s32 style;
    /* 0x2C0 */ s32 capture_limit;
    /* 0x2C4 */ u8 nodes;
    /* 0x2C5 */ u8 unk_2C5[0x3];
    /* 0x2C8 */ s32 spawn_with_weapons;
    /* 0x2CC */ s32 charge_boots;
    /* 0x2D0 */ s32 weapons;
    /* 0x2D4 */ u8 unk_2D4[0x4];
    /* 0x2D8 */ s32 time_limit;
    /* 0x2DC */ s32 state;
    /* 0x2E0 */ s32 unk_2E0;
    /* 0x2E4 */ u8 unk_2E4;
};

/* `mp_pause_menu_items`. */
struct MpPauseMenuItems {
    /* 0x00 */ s32 element_id;
    /* 0x04 */ s32 text;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[0x6];
};

/* `mp_player_profiles`. */
struct MpPlayerProfiles {
    /* 0x000 */ s32 skin;
    /* 0x004 */ u8 invert_y;
    /* 0x005 */ u8 invert_x;
    /* 0x006 */ u8 unk_06[0x2];
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ u8 invert_y_C;
    /* 0x00D */ u8 invert_x_D;
    /* 0x00E */ u8 unk_0E[0x2];
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ u8 invert_y_14;
    /* 0x015 */ u8 invert_x_15;
    /* 0x016 */ u8 unk_16[0x2];
    /* 0x018 */ s32 unk_18;
    /* 0x01C */ u8 unk_1C;
    /* 0x01D */ u8 name[51];
    /* 0x050 */ u8 unlocks;
    /* 0x051 */ u8 unk_51[0x9B];
    /* 0x0EC */ u8 active;
    /* 0x0ED */ u8 unk_ED[0x3];
    /* 0x0F0 */ s32 bits[33];
    /* 0x174 */ s32 siege_seen;
    /* 0x178 */ s32 siege_variant_seen;
    /* 0x17C */ s32 ctf_seen;
    /* 0x180 */ s32 ctf_variant_seen;
    /* 0x184 */ s32 limited_deathmatch_seen;
    /* 0x188 */ s32 unlimited_deathmatch_seen;
    /* 0x18C */ u8 unk_18C[0x64];
};

/* `mp_profile_editor_row_bars`. */
struct MpProfileEditorRowBars {
    /* 0x00 */ s32 count;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 w;
    /* 0x10 */ f32 height;
    /* 0x14 */ s32 color;
};

/* `mp_recent_players`. */
struct MpRecentPlayers {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 name;
    /* 0x09 */ u8 unk_09[0x1F];
};

/* `mp_results_block`, the data at 0x2E8. */
struct MpResultsBlockTeams {
    /* 0x00 */ s32 ids[8];
    /* 0x20 */ f32 ratings[8];
    /* 0x40 */ f32 deviations[8];
    /* 0x60 */ f32 performance[8];
    /* 0x80 */ f32 rating_spread;
    /* 0x84 */ f32 mean_rating;
    /* 0x88 */ f32 mean_deviation;
    /* 0x8C */ s32 count;
    /* 0x90 */ f32 mean_score;
    /* 0x94 */ f32 score_spread;
    /* 0x98 */ s32 kills;
    /* 0x9C */ s32 deaths;
    /* 0xA0 */ s32 objective_total;
};

/* `mp_results_block`, the data at 0x140. */
struct MpResultsBlockCombat {
    /* 0x00 */ s16 kills;
    /* 0x02 */ s16 deaths;
};

/* `mp_results_block`, the data at 0x348. */
struct MpResultsBlockTeamResults {
    /* 0x00 */ f32 performance[8];
    /* 0x20 */ f32 rating_spread;
    /* 0x24 */ f32 mean_rating;
    /* 0x28 */ f32 mean_deviation;
    /* 0x2C */ u8 unk_2C[0x4];
    /* 0x30 */ f32 mean_score;
    /* 0x34 */ f32 score_spread;
    /* 0x38 */ u8 unk_38[0x6C];
};

/* `mp_results_block`. */
struct MpResultsBlock {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ s32 active[8];
    /* 0x120 */ s32 teams[34];
    /* 0x1A8 */ s32 winning_team;
    /* 0x1AC */ s32 target;
    /* 0x1B0 */ u8 unk_1B0[0x8];
    /* 0x1B8 */ s16 suicides[152];
    /* 0x2E8 */ struct MpResultsBlockTeams teams_2E8[8];
    /* 0x808 */ s32 rule_set;
    /* 0x80C */ s32 unk_80C;
    /* 0x810 */ u8 map;
    /* 0x811 */ u8 unk_811[0x3];
    /* 0x814 */ s32 elapsed_ms;
    /* 0x818 */ s32 result_type;
    /* 0x81C */ s32 extra_total_a;
    /* 0x820 */ s32 extra_total_b;
    /* 0x824 */ s32 extra_total_c;
    /* 0x828 */ s32 team_flag;
};

/* `mp_results_lower_bars`. */
struct MpResultsLowerBars {
    /* 0x00 */ s32 count;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 height;
    /* 0x10 */ f32 width;
    /* 0x14 */ u32 color;
};

/* `mp_results_row_layout`. */
struct MpResultsRowLayout {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 unk_08[5];
    /* 0x1C */ f32 unk_1C[5];
    /* 0x30 */ f32 unk_30;
};

/* `mp_results_scores_panel`. */
struct MpResultsScoresPanel {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 width;
    /* 0x0C */ f32 height;
    /* 0x10 */ u32 color;
};

/* `mp_results_team_view`, the data at 0x1C8. */
struct MpResultsTeamViewTeamResults {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 ratings[8];
    /* 0x40 */ f32 deviations[8];
    /* 0x60 */ u8 unk_60[0x2C];
    /* 0x8C */ s32 count;
    /* 0x90 */ u8 unk_90[0x14];
};

/* `mp_results_team_view`. */
struct MpResultsTeamView {
    /* 0x000 */ s32 teams[114];
    /* 0x1C8 */ struct MpResultsTeamViewTeamResults team_results[8];
};

/* `mp_stream_state_level`. */
struct MpStreamStateLevel {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x4];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ u8 unk_2E[0x2];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ u8 unk_40[0x4];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ s16 unk_4E;
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ u8 unk_52[0x6];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 unk_60[0xC];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s16 unk_70;
    /* 0x72 */ u8 unk_72[0x2];
    /* 0x74 */ s16 unk_74;
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u8 unk_78[0x1C];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s16 unk_98;
    /* 0x9A */ u8 unk_9A[0x2];
    /* 0x9C */ s16 unk_9C;
    /* 0x9E */ s16 unk_9E;
    /* 0xA0 */ u8 unk_A0[0x18];
    /* 0xB8 */ s32 unk_B8;
    /* 0xBC */ s32 unk_BC;
    /* 0xC0 */ u8 unk_C0[0x4];
    /* 0xC4 */ s16 unk_C4;
    /* 0xC6 */ s16 unk_C6;
    /* 0xC8 */ s16 unk_C8;
    /* 0xCA */ u8 unk_CA[0x2];
    /* 0xCC */ s16 unk_CC;
    /* 0xCE */ u8 unk_CE[0x6];
    /* 0xD4 */ s32 unk_D4;
};

/* `mp_vram_layout`. */
struct MpVramLayout {
    /* 0x00 */ s32 display;
    /* 0x04 */ s32 frame;
    /* 0x08 */ s32 depth_base;
    /* 0x0C */ s32 tex_base;
    /* 0x10 */ s32 texture_start;
    /* 0x14 */ s32 page1;
    /* 0x18 */ s32 page2;
    /* 0x1C */ s32 page3;
    /* 0x20 */ s32 palette_base;
    /* 0x24 */ s32 region0;
    /* 0x28 */ s32 region1;
    /* 0x2C */ s32 region2;
    /* 0x30 */ s32 region3;
    /* 0x34 */ s32 pixel_base;
    /* 0x38 */ s32 region5;
    /* 0x3C */ s32 region6;
    /* 0x40 */ s32 region7;
};

#endif
