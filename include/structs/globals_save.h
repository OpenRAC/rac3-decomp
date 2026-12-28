#ifndef STRUCTS_GLOBALS_SAVE_H
#define STRUCTS_GLOBALS_SAVE_H

/*
 * Globals of saves. A struct has the fields that the code reads and writes; the rest is unknown.
 */

#include "version.h"
#include "common.h"

/* `disc_toc`, the data at 0x4590. */
struct DiscTocGadgets {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 sector;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 sound_bank;
};

/* `disc_toc`, the data at 0x12B8. */
struct DiscTocUnk12B8 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 count;
};

/* `disc_toc`, the data at 0x1300. */
struct DiscTocUnk1300 {
    /* 0x000 */ u8 unk_00[0x8];
    /* 0x008 */ s32 extra_sector;
    /* 0x00C */ s32 extra_sectors;
    /* 0x010 */ u8 unk_10[0x13C];
};

/* `disc_toc`, the data at 0x1338. */
struct DiscTocUnk1338 {
    /* 0x000 */ s32 unk_00[83];
};

/* `disc_toc`, the data at 0xC80. */
struct DiscTocFrames {
    /* 0x00 */ s32 offset;
    /* 0x04 */ s32 size;
};

/* `disc_toc`, the data at 0xC50. */
struct DiscTocIntro {
    /* 0x00 */ s32 offset;
    /* 0x04 */ s32 size;
};

/* `disc_toc`, the data at 0x1EB8. */
struct DiscTocUnk1EB8 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 count2;
};

/* `disc_toc`, the data at 0x1D60. */
struct DiscTocUnk1D60 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
};

/* `disc_toc`, the data at 0x1D78. */
struct DiscTocUnk1D78 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
};

/* `disc_toc`, the data at 0x1E78. */
struct DiscTocUnk1E78 {
    /* 0x00 */ s32 offset;
    /* 0x04 */ u8 unk_04[0x4];
};

/* `disc_toc`, the data at 0x8. */
struct DiscTocUnk08 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 size;
};

/* `disc_toc`, the data at 0x7400. */
struct DiscTocUnk7400 {
    /* 0x00 */ s32 lba;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ s32 lba2;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ s32 lba3;
    /* 0x14 */ u8 unk_14[0x4];
};

/* `disc_toc`, the data at 0x2238. */
struct DiscTocClank {
    /* 0x00 */ s32 sector;
    /* 0x04 */ s32 size;
};

/* `disc_toc`, the data at 0x6188. */
struct DiscTocUnk6188 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 count;
};

/* `disc_toc`, the data at 0x79D0. */
struct DiscTocEntries {
    /* 0x00 */ s32 sector;
    /* 0x04 */ s32 size;
};

/* `disc_toc`, the data at 0x1288. */
struct DiscTocUnk1288 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 count;
};

/* `disc_toc`. */
struct DiscToc {
    /* 0x0000 */ u8 unk_00[0x4];
    /* 0x0004 */ s32 base;
    /* 0x0008 */ struct DiscTocUnk08 unk_08[1];
    /* 0x0010 */ u8 unk_10[0x63C];
    /* 0x064C */ s32 base_64C;
    /* 0x0650 */ s32 unk_650;
    /* 0x0654 */ s32 unk_654;
    /* 0x0658 */ s32 offset;
    /* 0x065C */ s32 sectors;
    /* 0x0660 */ s32 unk_660;
    /* 0x0664 */ s32 unk_664;
    /* 0x0668 */ s32 unk_668;
    /* 0x066C */ s32 unk_66C;
    /* 0x0670 */ u8 unk_670[0x4];
    /* 0x0674 */ s32 unk_674;
    /* 0x0678 */ u8 unk_678[0x10];
    /* 0x0688 */ s32 unk_688;
    /* 0x068C */ s32 unk_68C;
    /* 0x0690 */ u8 unk_690[0x4];
    /* 0x0694 */ s32 base_694;
    /* 0x0698 */ u8 unk_698[0x5B8];
    /* 0x0C50 */ struct DiscTocIntro intro[6 + DISC_TOC_SHIFT / 8];
    /* 0x0C80 */ struct DiscTocFrames frames[13];
    /* 0x0CE8 */ u8 unk_CE8[0x3F8];
    /* 0x10E0 */ u8 unk_10E0[1];
    /* 0x10E1 */ u8 unk_10E1[0x9F];
    /* 0x1180 */ u8 unk_1180[1];
    /* 0x1181 */ u8 unk_1181[0xF7];
    /* 0x1278 */ u8 unk_1278[1];
    /* 0x1279 */ u8 unk_1279[0xB];
    /* 0x1284 */ s32 base_1284;
    /* 0x1288 */ struct DiscTocUnk1288 unk_1288[1];
    /* 0x1290 */ u8 unk_1290[0x28];
    /* 0x12B8 */ struct DiscTocUnk12B8 unk_12B8[1];
    /* 0x12C0 */ u8 unk_12C0[0x40];
    /* 0x1300 */ struct DiscTocUnk1300 unk_1300[1];
    /* 0x144C */ u8 unk_144C[0x914];
    /* 0x1D60 */ struct DiscTocUnk1D60 unk_1D60[1];
    /* 0x1D68 */ u8 unk_1D68[0x10];
    /* 0x1D78 */ struct DiscTocUnk1D78 unk_1D78[1];
    /* 0x1D80 */ u8 unk_1D80[0xF8];
    /* 0x1E78 */ struct DiscTocUnk1E78 unk_1E78[1];
    /* 0x1E80 */ u8 unk_1E80[0x34];
    /* 0x1EB4 */ s32 base_1EB4;
    /* 0x1EB8 */ struct DiscTocUnk1EB8 unk_1EB8[1];
    /* 0x1EC8 */ u8 unk_1EC8[0x1E0];
    /* 0x20A8 */ s32 sector;
    /* 0x20AC */ s32 size;
    /* 0x20B0 */ s32 sector_20B0;
    /* 0x20B4 */ s32 size_20B4;
    /* 0x20B8 */ u8 unk_20B8[0x180];
    /* 0x2238 */ struct DiscTocClank clank[2];
    /* 0x2248 */ u8 unk_2248[0x4];
    /* 0x224C */ s32 base_224C;
    /* 0x2250 */ s32 unk_2250[1];
    /* 0x2254 */ u8 unk_2254[0x3F4];
    /* 0x2648 */ s32 unk_2648[1];
    /* 0x264C */ u8 unk_264C[0x1F40];
    /* 0x458C */ s32 unk_458C;
    /* 0x4590 */ u8 unk_4590[0x3C0];
    /* 0x4950 */ u8 unk_4950[0x4];
    /* 0x4954 */ s32 base_sector;
    /* 0x4958 */ u8 unk_4958[0xFF8];
    /* 0x5950 */ u8 unk_5950[0xB78];
    /* 0x64C8 */ u8 unk_64C8[16];
    /* 0x64D8 */ u8 unk_64D8[0x558];
    /* 0x6A30 */ s32 image_offset;
    /* 0x6A34 */ s32 image_size;
    /* 0x6A38 */ u8 unk_6A38[0x648];
    /* 0x7080 */ u8 unk_7080[8];
    /* 0x7088 */ u8 unk_7088[0x320];
    /* 0x73A8 */ u8 unk_73A8[4];
    /* 0x73AC */ u8 unk_73AC[0x5F4];
    /* 0x79A0 */ u8 unk_79A0[0x4];
    /* 0x79A4 */ s32 unk_79A4;
    /* 0x79A8 */ u8 unk_79A8[0x8];
    /* 0x79B0 */ s32 unk_79B0;
    /* 0x79B4 */ s32 unk_79B4;
    /* 0x79B8 */ u8 unk_79B8[0x8];
    /* 0x79C0 */ s32 unk_79C0;
    /* 0x79C4 */ s32 unk_79C4;
    /* 0x79C8 */ u8 unk_79C8[0x38];
    /* 0x7A00 */ u8 unk_7A00[0x4];
    /* 0x7A04 */ s32 unk_7A04;
    /* 0x7A08 */ u8 unk_7A08[0x1810];
    /* 0x9218 */ u8 unk_9218[0x4];
    /* 0x921C */ s32 unk_921C;
};

/* `gadget_buffer_area`, the data at 0x0. */
struct GadgetBufferAreaSlot {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
};

/* `gadget_buffer_area`. */
struct GadgetBufferArea {
    /* 0x00 */ struct GadgetBufferAreaSlot slot;
    /* 0x08 */ u8 unk_08[0x2];
    /* 0x0A */ u16 palette;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ s16 texture;
    /* 0x12 */ s16 class_slot;
    /* 0x14 */ s16 current;
    /* 0x16 */ s16 slot_16;
    /* 0x18 */ u8 unk_18[0x18];
    /* 0x30 */ s32 sound;
    /* 0x34 */ s32 arr[8];
};

/* `gravity_slots_mp`. */
struct GravitySlotsMp {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 z;
    /* 0x1C */ u8 *owner;
};

/* `memory_card_state`, the data at 0x30. */
struct MemoryCardStateSlots {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 score;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 time;
    /* 0x10 */ u8 unk_10[0x5];
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ s32 corrupt;
};

/* `memory_card_state`, the data at 0x0. */
struct MemoryCardStateCard {
    /* 0x00 */ s32 port;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 type;
    /* 0x0C */ s32 free;
    /* 0x10 */ s32 info_result;
    /* 0x14 */ s32 formatted;
    /* 0x18 */ s16 save_file;
    /* 0x1A */ s16 summary_file;
    /* 0x1C */ s32 old_save_bonus_count;
    /* 0x20 */ s32 used_kb;
    /* 0x24 */ s32 load_errors;
    /* 0x28 */ s32 global_block_size;
    /* 0x2C */ s32 level_block_size;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x18];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x18];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[0x18];
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ u8 unk_88[0x18];
};

/* `memory_card_state`. */
struct MemoryCardState {
    /* 0x000 */ u8 unk_00[0x8];
    /* 0x008 */ s32 type;
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ s32 held;
    /* 0x018 */ s16 save_slot;
    /* 0x01A */ u8 unk_1A[0x6];
    /* 0x020 */ s32 unk_20;
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ s32 global_block_size;
    /* 0x02C */ s32 level_block_size;
    /* 0x030 */ struct MemoryCardStateSlots slots[10];
    /* 0x148 */ s32 job_card2;
    /* 0x14C */ s32 active_card;
    /* 0x150 */ s32 level_index;
    /* 0x154 */ s32 waiting;
    /* 0x158 */ s32 file;
    /* 0x15C */ s32 state;
    /* 0x160 */ s32 step;
    /* 0x164 */ s32 timer;
    /* 0x168 */ s32 job_card;
    /* 0x16C */ s32 message;
    /* 0x170 */ s32 message_card;
    /* 0x174 */ s32 io_buffer;
    /* 0x178 */ s32 io_size;
    /* 0x17C */ s32 unk_17C;
    /* 0x180 */ s32 poll_card;
    /* 0x184 */ s32 poll_delay;
    /* 0x188 */ s32 written_kb;
};

/* `old_save_bonus_record`. */
struct OldSaveBonusRecord {
    /* 0x00 */ s32 score;
    /* 0x04 */ u8 unk_04[0x2E];
    /* 0x32 */ u8 count;
    /* 0x33 */ u8 unk_33[0x5];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[0xE];
    /* 0x5A */ u8 unk_5A;
    /* 0x5B */ u8 unk_5B;
};

/* `texture_upload_queue`. */
struct TextureUploadQueue {
    /* 0x00 */ s32 data;
    /* 0x04 */ s16 zero;
    /* 0x06 */ s16 clut_address;
    /* 0x08 */ s32 clut;
    /* 0x0C */ u8 width;
    /* 0x0D */ u8 height;
    /* 0x0E */ s16 address;
};

/* `mp_card_dir_entries`. */
struct MpCardDirEntries {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 size;
    /* 0x14 */ u8 unk_14[0xC];
    /* 0x20 */ u8 name[4];
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25[0x1B];
};

/* `mp_card_unlock_state`. */
struct MpCardUnlockState {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s32 unlock_bits;
};

/* `mp_memcard_block`, the data at 0x0. */
struct MpMemcardBlockCards {
    /* 0x00 */ s32 port;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 type;
    /* 0x0C */ s32 free_clusters_out;
    /* 0x10 */ s32 result;
    /* 0x14 */ s32 format;
    /* 0x18 */ s16 save_index;
    /* 0x1A */ s16 scan_slot;
    /* 0x1C */ s32 bonus_count;
    /* 0x20 */ s32 used_kb;
    /* 0x24 */ s32 record_errors;
    /* 0x28 */ s32 main_size;
    /* 0x2C */ s32 level_size;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x18];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x18];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[0x18];
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ u8 unk_88[0x18];
};

/* `mp_memcard_block`. */
struct MpMemcardBlock {
    /* 0x000 */ u8 unk_00[0x8];
    /* 0x008 */ s32 type;
    /* 0x00C */ s32 free_clusters;
    /* 0x010 */ s32 result;
    /* 0x014 */ s32 formatted;
    /* 0x018 */ s16 file_status;
    /* 0x01A */ u8 unk_1A[0x6];
    /* 0x020 */ s32 reclaimable;
    /* 0x024 */ s32 load_errors;
    /* 0x028 */ s32 main_size;
    /* 0x02C */ s32 level_size;
    /* 0x030 */ u8 unk_30[0x110];
    /* 0x140 */ s32 command;
    /* 0x144 */ s32 result_144;
    /* 0x148 */ s32 card_index;
    /* 0x14C */ s32 port;
    /* 0x150 */ s32 level_index;
    /* 0x154 */ s32 busy;
    /* 0x158 */ s32 file;
    /* 0x15C */ s32 state;
    /* 0x160 */ s32 step;
    /* 0x164 */ s32 request;
    /* 0x168 */ s32 request_card;
    /* 0x16C */ s32 error;
    /* 0x170 */ s32 error_port;
    /* 0x174 */ s32 buffer;
    /* 0x178 */ s32 size;
    /* 0x17C */ s32 pending;
    /* 0x180 */ s32 poll_port;
    /* 0x184 */ s32 idle_frames;
    /* 0x188 */ s32 used_kb;
};

#endif
