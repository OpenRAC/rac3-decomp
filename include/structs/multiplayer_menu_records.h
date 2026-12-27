#ifndef STRUCTS_MULTIPLAYER_MENU_RECORDS_H
#define STRUCTS_MULTIPLAYER_MENU_RECORDS_H

/* Records that the multiplayer menu code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by ASN1_OBJECT_free and asn1_type_clear. */
struct ASN1OBJECTFreeValue {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by ASN1_OBJECT_new. */
struct ASN1OBJECTNewObject {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by EVP_CipherInit, evp_cipher_ctx_new and 2 more. */
struct EvpCipherCtxRecord {
    /* 0x00 */ s32 context;
    /* 0x04 */ s32 enc;
    /* 0x08 */ u8 unk_08[0x6c];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 unk_84[4];
    /* 0x88 */ long unk_88;
};

/* Used by EVP_MD_CTX_copy, tls1_cert_verify_mac and tls1_final_finish_mac. */
struct Tls1Record {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by H, base and 4 more. */
struct MpMenuItemRecord {
    /* 0x00 */ s32 item;
    /* 0x04 */ s8 unk_04;
    /* 0x05 */ u8 unk_05[0x32];
    /* 0x37 */ s8 unk_37;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 width;
    /* 0x44 */ f32 height;
};

/* Used by alg_call_init_if_unset, alg_load_decrypt_key_checked and 13 more. */
struct CryptoRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 window;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ u8 unk_14[0x14];
    /* 0x28 */ void *unk_28;
    /* 0x2C */ void *unk_2C;
};

/* Used by alg_copy_key_entry. */
struct AlgCopyKeyFrom {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by alg_object_new and alg_slot_set_owner_and_methods. */
struct AlgRecord {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ s32 owner;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ s32 unk_2C;
};

/* Used by alg_register_params. */
struct AlgRegisterParamsRecord {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
};

/* Used by alg_register_params. */
struct AlgRegisterParamsRecord2 {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
};

/* Used by audio_dec_reset_mp_us. */
struct AudioDecResetRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x2c];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48[8];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
};

/* Used by ber_node_add_child. */
struct BerNodeAddParent {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ long header;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ u32 child;
};

/* Used by ber_node_set_header. */
struct BerNodeSetRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u32 tag;
    /* 0x14 */ u8 header;
    /* 0x15 */ u8 unk_15[1];
    /* 0x16 */ u8 unk_16;
};

/* Used by bigint_init. */
struct BigintNum {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by bio_add_flags and bio_copy_next_retry. */
struct BioRecord {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[8];
    /* 0x24 */ void *bio;
};

/* Used by cipher_session_decrypt_final. */
struct CipherSessionDecryptRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 slot[0x38];
    /* 0x48 */ void *key_obj;
    /* 0x4C */ u8 unk_4C[0xc];
    /* 0x58 */ void *iv_obj;
    /* 0x5C */ u8 unk_5C[8];
    /* 0x64 */ u32 state;
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ u32 inl;
    /* 0x70 */ void *unk_70;
    /* 0x74 */ u32 block_size;
};

/* Used by cipher_session_set_keys_by_mode. */
struct CipherSessionSetRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 slot[0x2c];
    /* 0x3C */ u8 slot2[0x2c];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ void *unk_70;
    /* 0x74 */ s32 cipher_block_size;
};

/* Used by crypto_attr_copy_with_flags, crypto_attrs_copy and crypto_attrs_insert. */
struct CryptoAttrsRecord {
    /* 0x00 */ s32 group;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 length;
    /* 0x14 */ s32 unk_14;
};

/* Used by crypto_method_ctx_new. */
struct CryptoMethodCtxRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by crypto_time_parse. */
struct CryptoTimeParseWords {
    /* 0x00 */ u32 counter;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
};

/* Used by dh_compute_key, dh_generate_key and 3 more. */
struct DhRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 params;
    /* 0x08 */ s32 method;
    /* 0x0C */ s32 ctx;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 unk_14;
};

/* Used by dnas_bind_driver. */
struct DnasBindDriverImage {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32;
    /* 0x33 */ u8 unk_33;
    /* 0x34 */ u8 unk_34[0xC];
    /* 0x40 */ u8 unk_40[0x10];
};

/* Used by dnas_block_info. */
struct DnasBlockInfoRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by dnas_sha1_compress. */
struct DnasSha1CompressRecord {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
};

/* Used by dnas_sha1_init. */
struct DnasSha1Record {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
};

/* Used by func_L39_004EBFE0, ssl3_get_server_done and ssl3_send_alert. */
struct Ssl3Ssl {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ void *ctx_70;
    /* 0x74 */ u8 unk_74[8];
    /* 0x7C */ void *ctx_7C;
    /* 0x80 */ u8 unk_80[0x30];
    /* 0xB0 */ void *unk_B0;
};

/* Used by func_L39_0055ED80. */
struct ClassL39_0055ed80Record {
    /* 0x000 */ u8 unk_00[0x80];
    /* 0x080 */ u8 unk_80[0x68];
    /* 0x0E8 */ f32 angle;
    /* 0x0EC */ u8 unk_EC[0x14];
    /* 0x100 */ u8 unk_100[0x60];
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 unk_164[0x1c];
    /* 0x180 */ u8 unk_180[0x60];
    /* 0x1E0 */ f32 unk_1E0;
    /* 0x1E4 */ u8 unk_1E4[0x2c];
    /* 0x210 */ f32 angle2;
    /* 0x214 */ f32 unk_214;
};

/* Used by func_L39_005BF880. */
struct ClassL39_005bf880Record {
    /* 0x00 */ u8 unk_00[0x6c];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[6];
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u8 unk_78[0x1c];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s16 unk_98;
    /* 0x9A */ u8 unk_9A[4];
    /* 0x9E */ s16 unk_9E;
    /* 0xA0 */ u8 unk_A0[0x14];
    /* 0xB4 */ s32 unk_B4;
};

/* Used by func_L39_005C5C20. */
struct ClassL39_005c5c20Record {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
};

/* Used by func_L39_006BE7E0. */
struct ClassL39_006be7e0Screen {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0x240];
    /* 0x2A4 */ void *unk_2A4;
    /* 0x2A8 */ u8 unk_2A8[4];
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ u8 unk_2B4;
    /* 0x2B5 */ u8 unk_2B5[0xb];
    /* 0x2C0 */ u8 unk_2C0;
    /* 0x2C1 */ u8 unk_2C1[0x43];
    /* 0x304 */ u8 unk_304[0x10];
};

/* Used by func_U_L39_006A5AA0, mp_results_layout and 2 more. */
struct MpResultsPage {
    /* 0x000 */ u8 unk_00[0x470];
    /* 0x470 */ s32 unk_470;
    /* 0x474 */ u8 unk_474[4];
    /* 0x478 */ s32 unk_478;
    /* 0x47C */ s32 unk_47C;
    /* 0x480 */ u8 unk_480[0xc];
    /* 0x48C */ s32 unk_48C;
};

/* Used by generalized_time_format. */
struct GeneralizedTimeFormatRecord {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 unk_14;
};

/* Used by mp_account_initialize and mp_lobby_make_account. */
struct MpAccount {
    /* 0x00 */ s32 account;
    /* 0x04 */ u8 unk_04[0x24];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s8 unk_2C;
    /* 0x2D */ s8 unk_2D;
    /* 0x2E */ s8 unk_2E;
    /* 0x2F */ s8 unk_2F;
    /* 0x30 */ s8 unk_30;
    /* 0x31 */ s8 unk_31;
};

/* Used by mp_account_reset. */
struct MpAccountResetRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x24];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s8 unk_2C;
    /* 0x2D */ s8 unk_2D;
    /* 0x2E */ s8 unk_2E;
    /* 0x2F */ s8 unk_2F;
    /* 0x30 */ s8 unk_30;
    /* 0x31 */ s8 unk_31;
};

/* Used by mp_announcements_refresh, mp_clan_message_screen_update and mp_clan_request_messages. */
struct MpClanRecord {
    /* 0x000 */ s32 clan;
    /* 0x004 */ u8 unk_04[0x30];
    /* 0x034 */ u8 unk_34;
    /* 0x035 */ u8 unk_35[0x3b7];
    /* 0x3EC */ u8 unk_3EC;
    /* 0x3ED */ u8 unk_3ED[3];
    /* 0x3F0 */ s32 list_index;
    /* 0x3F4 */ u8 unk_3F4;
    /* 0x3F5 */ u8 unk_3F5[7];
    /* 0x3FC */ s32 change_count;
};

/* Used by mp_announcements_refresh. */
struct MpAnnouncementsRefreshMenu {
    /* 0x000 */ u8 unk_00[0x114];
    /* 0x114 */ void *unk_114;
    /* 0x118 */ u8 unk_118[0x190];
    /* 0x2A8 */ u8 unk_2A8;
    /* 0x2A9 */ u8 unk_2A9[3];
    /* 0x2AC */ s32 news_serial;
    /* 0x2B0 */ s32 entry_count_2B0;
    /* 0x2B4 */ s32 change_count;
    /* 0x2B8 */ u8 unk_2B8;
    /* 0x2B9 */ u8 unk_2B9[3];
    /* 0x2BC */ s32 entry_count_2BC;
};

/* Used by mp_announcements_refresh, mp_news_request and mp_news_retry. */
struct MpNewsService {
    /* 0x0000 */ u8 unk_00[0x2f88];
    /* 0x2F88 */ u8 unk_2F88;
    /* 0x2F89 */ u8 unk_2F89;
    /* 0x2F8A */ u8 all;
    /* 0x2F8B */ u8 unk_2F8B[1];
    /* 0x2F8C */ s32 unk_2F8C;
    /* 0x2F90 */ s32 news_serial;
    /* 0x2F94 */ s32 unk_2F94;
};

/* Used by mp_announcements_screen_enter, mp_buddies_panel_clear and 9 more. */
struct MpMenu {
    /* 0x0000 */ u8 unk_00[0xfc];
    /* 0x00FC */ s32 element;
    /* 0x0100 */ u8 unk_100[0x10];
    /* 0x0110 */ void *widget_110;
    /* 0x0114 */ void *list;
    /* 0x0118 */ void *widget_118;
    /* 0x011C */ void *widget_11C;
    /* 0x0120 */ void *widget_120;
    /* 0x0124 */ void *widget_124;
    /* 0x0128 */ u8 unk_128[0x28];
    /* 0x0150 */ void *widget_150;
    /* 0x0154 */ void *widget_154;
    /* 0x0158 */ void *widget_158;
    /* 0x015C */ void *widget_15C;
    /* 0x0160 */ u8 unk_160[0x13c];
    /* 0x029C */ u8 unk_29C;
    /* 0x029D */ u8 unk_29D[0xb];
    /* 0x02A8 */ u8 unk_2A8;
    /* 0x02A9 */ u8 unk_2A9[3];
    /* 0x02AC */ u8 unk_2AC;
    /* 0x02AD */ u8 unk_2AD[7];
    /* 0x02B4 */ u8 unk_2B4;
    /* 0x02B5 */ u8 unk_2B5[3];
    /* 0x02B8 */ u8 unk_2B8;
    /* 0x02B9 */ u8 unk_2B9[0x37];
    /* 0x02F0 */ s32 unk_2F0;
    /* 0x02F4 */ u8 unk_2F4[8];
    /* 0x02FC */ s32 unk_2FC;
    /* 0x0300 */ s32 unk_300;
    /* 0x0304 */ u8 unk_304[0xc];
    /* 0x0310 */ s32 unk_310;
    /* 0x0314 */ u8 unk_314[0x24];
    /* 0x0338 */ s32 unk_338;
    /* 0x033C */ u8 unk_33C[0x7c];
    /* 0x03B8 */ s32 unk_3B8;
    /* 0x03BC */ u8 unk_3BC[0x3b4];
    /* 0x0770 */ s32 unk_770;
    /* 0x0774 */ f32 unk_774;
    /* 0x0778 */ u8 unk_778[0x204c];
    /* 0x27C4 */ s32 unk_27C4;
};

/* Used by mp_buddies_panel_update. */
struct MpBuddiesPanelMenu {
    /* 0x0000 */ u8 unk_00[0x110];
    /* 0x0110 */ void *unk_110;
    /* 0x0114 */ u8 unk_114[0x10];
    /* 0x0124 */ void *unk_124;
    /* 0x0128 */ void *unk_128;
    /* 0x012C */ void *unk_12C;
    /* 0x0130 */ void *unk_130;
    /* 0x0134 */ u8 unk_134[4];
    /* 0x0138 */ void *unk_138;
    /* 0x013C */ void *unk_13C;
    /* 0x0140 */ void *unk_140;
    /* 0x0144 */ void *unk_144;
    /* 0x0148 */ void *unk_148;
    /* 0x014C */ void *unk_14C;
    /* 0x0150 */ void *unk_150;
    /* 0x0154 */ void *unk_154;
    /* 0x0158 */ void *unk_158;
    /* 0x015C */ void *unk_15C;
    /* 0x0160 */ u8 unk_160[0x150];
    /* 0x02B0 */ s32 unk_2B0;
    /* 0x02B4 */ u8 unk_2B4[0x250c];
    /* 0x27C0 */ s32 account_id_27C0;
    /* 0x27C4 */ s32 account_id_27C4;
};

/* Used by mp_buddies_request and mp_buddies_retry. */
struct MpBuddiesRequestRecord {
    /* 0x00 */ u8 buddies;
    /* 0x01 */ u8 unk_01[7];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[3];
    /* 0x0C */ s32 unk_0C;
};

/* Used by mp_channel_auto_pick, mp_city_choose_channel and mp_city_input. */
struct MpCityChannels {
    /* 0x000 */ u8 unk_00[0xdc];
    /* 0x0DC */ s32 unk_DC;
    /* 0x0E0 */ u8 unk_E0[0x7d];
    /* 0x15D */ u8 unk_15D;
    /* 0x15E */ u8 unk_15E[0xa];
    /* 0x168 */ u8 enabled;
    /* 0x169 */ u8 unk_169[3];
    /* 0x16C */ s32 interval;
    /* 0x170 */ u8 unk_170[0x29];
    /* 0x199 */ u8 unk_199;
    /* 0x19A */ u8 unk_19A[0x12];
    /* 0x1AC */ s32 unk_1AC;
};

/* Used by mp_channel_join_game_chat. */
struct MpChannelJoinChannels {
    /* 0x000 */ u8 unk_00[0xdc];
    /* 0x0DC */ s32 unk_DC;
    /* 0x0E0 */ u8 unk_E0[0x7d];
    /* 0x15D */ u8 unk_15D;
    /* 0x15E */ u8 unk_15E[0xa];
    /* 0x168 */ u8 unk_168;
    /* 0x169 */ u8 unk_169[0x30];
    /* 0x199 */ u8 unk_199;
    /* 0x19A */ u8 unk_19A[0x12];
    /* 0x1AC */ s32 unk_1AC;
};

/* In mp_menu_manager. Used by mp_city_check_membership, mp_clan_invites_send and 22 more. */
struct MpMenuManager2 {
    /* 0x000 */ u8 unk_00[0x90];
    /* 0x090 */ void *box;
    /* 0x094 */ u8 unk_94[4];
    /* 0x098 */ void *screen_98;
    /* 0x09C */ u8 unk_9C[0xc];
    /* 0x0A8 */ void *screen_A8;
    /* 0x0AC */ u8 unk_AC[0x28];
    /* 0x0D4 */ void *screen_D4;
    /* 0x0D8 */ u8 unk_D8[0x14];
    /* 0x0EC */ void *screen_EC;
    /* 0x0F0 */ u8 unk_F0[8];
    /* 0x0F8 */ void *screen_F8;
    /* 0x0FC */ u8 unk_FC[4];
    /* 0x100 */ void *screen_100;
    /* 0x104 */ s32 screen_104;
    /* 0x108 */ void *screen_108;
    /* 0x10C */ u8 unk_10C[0x168];
    /* 0x274 */ s32 saved_popup;
    /* 0x278 */ u8 unk_278[0xc];
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ u8 unk_288[4];
    /* 0x28C */ s32 menu_id;
};

/* Used by mp_city_choose_channel, mp_city_input, 2 more and mp_city_init. */
struct MpCityScreen {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0x22c];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ u8 unk_294[0x10];
    /* 0x2A4 */ void *unk_2A4;
    /* 0x2A8 */ s32 world_id;
    /* 0x2AC */ u8 unk_2AC[0x44];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ u8 unk_2F4[0x4];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 has_previous[0x4];
    /* 0x300 */ u8 has_next[0x18];
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ u8 unk_31C[0x8274];
    /* 0x8590 */ u8 unk_8590[0x1D8];
    /* 0x8768 */ u8 unk_8768[0x10];
};

/* Used by mp_city_choose_channel. */
struct MpCityChooseGames {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 enabled;
    /* 0x11 */ u8 unk_11[3];
    /* 0x14 */ s32 interval;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ u8 unk_1C;
};

/* Used by mp_city_input. */
struct MpCityInputGames {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 enabled;
    /* 0x11 */ u8 unk_11[3];
    /* 0x14 */ s32 interval;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ u8 unk_1C;
};

/* Used by mp_city_input. */
struct MpCityInputRecord {
    /* 0x000 */ u8 unk_00[0x2a8];
    /* 0x2A8 */ s32 world_id;
    /* 0x2AC */ s32 team;
    /* 0x2B0 */ s32 current_channel;
    /* 0x2B4 */ s32 game_field;
};

/* Used by mp_city_poll_channels. */
struct MpCityPollRecord {
    /* 0x000 */ u8 unk_00[0x15d];
    /* 0x15D */ u8 unk_15D;
    /* 0x15E */ u8 unk_15E[0x3b];
    /* 0x199 */ u8 unk_199;
    /* 0x19A */ u8 unk_19A[6];
    /* 0x1A0 */ s32 unk_1A0;
};

/* Used by mp_city_refresh_players. */
struct MpCityRefreshChannels {
    /* 0x000 */ u8 unk_00[0x15d];
    /* 0x15D */ u8 unk_15D;
    /* 0x15E */ u8 unk_15E[6];
    /* 0x164 */ s32 revision;
    /* 0x168 */ u8 unk_168[8];
    /* 0x170 */ s32 list_index;
};

/* Used by mp_city_refresh_players. */
struct MpCityRefreshBuddies {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[3];
    /* 0x04 */ s32 list_index;
};

/* Used by mp_city_select_init and mp_city_select_close. */
struct MpCitySelectScreen {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0x240];
    /* 0x2A4 */ void *unk_2A4;
    /* 0x2A8 */ u8 unk_2A8[0xd8];
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ s32 unk_38C;
    /* 0x390 */ s32 unk_390;
    /* 0x394 */ u8 unk_394[0x4];
    /* 0x398 */ s32 unk_398;
    /* 0x39C */ s32 unk_39C;
    /* 0x3A0 */ s32 unk_3A0;
    /* 0x3A4 */ s32 unk_3A4;
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ u8 unk_3AC[0x10];
};

/* Used by mp_clan_initialize. */
struct MpClanInitializeRecord {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ u8 unk_04[0x30];
    /* 0x034 */ s8 unk_34;
    /* 0x035 */ u8 unk_35[0x27];
    /* 0x05C */ s8 unk_5C;
    /* 0x05D */ u8 unk_5D[7];
    /* 0x064 */ s8 unk_64;
    /* 0x065 */ u8 unk_65[7];
    /* 0x06C */ s8 unk_6C;
    /* 0x06D */ u8 unk_6D[0xf];
    /* 0x07C */ s8 unk_7C;
    /* 0x07D */ u8 unk_7D[7];
    /* 0x084 */ s8 unk_84;
    /* 0x085 */ u8 unk_85[7];
    /* 0x08C */ s8 unk_8C;
    /* 0x08D */ u8 unk_8D[7];
    /* 0x094 */ s8 unk_94;
    /* 0x095 */ u8 unk_95[7];
    /* 0x09C */ s8 unk_9C;
    /* 0x09D */ u8 unk_9D[7];
    /* 0x0A4 */ s8 unk_A4;
    /* 0x0A5 */ u8 unk_A5[7];
    /* 0x0AC */ s8 unk_AC;
    /* 0x0AD */ u8 unk_AD[7];
    /* 0x0B4 */ s8 unk_B4;
    /* 0x0B5 */ u8 unk_B5[7];
    /* 0x0BC */ s8 unk_BC;
    /* 0x0BD */ u8 unk_BD[7];
    /* 0x0C4 */ s8 unk_C4;
    /* 0x0C5 */ u8 unk_C5[7];
    /* 0x0CC */ s8 unk_CC;
    /* 0x0CD */ u8 unk_CD[7];
    /* 0x0D4 */ s8 unk_D4;
    /* 0x0D5 */ u8 unk_D5[0x14b];
    /* 0x220 */ s8 unk_220;
    /* 0x221 */ u8 unk_221[0x16b];
    /* 0x38C */ s8 unk_38C;
    /* 0x38D */ u8 unk_38D[0x27];
    /* 0x3B4 */ s8 unk_3B4;
    /* 0x3B5 */ u8 unk_3B5[3];
    /* 0x3B8 */ s32 unk_3B8;
    /* 0x3BC */ s8 unk_3BC;
    /* 0x3BD */ u8 unk_3BD[3];
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ s32 unk_3C4;
    /* 0x3C8 */ u8 unk_3C8[0x24];
    /* 0x3EC */ s8 unk_3EC;
    /* 0x3ED */ u8 unk_3ED[3];
    /* 0x3F0 */ s32 unk_3F0;
    /* 0x3F4 */ s8 unk_3F4;
    /* 0x3F5 */ u8 unk_3F5[3];
    /* 0x3F8 */ s32 unk_3F8;
    /* 0x3FC */ s32 unk_3FC;
    /* 0x400 */ u8 unk_400[0x24];
    /* 0x424 */ s8 unk_424;
    /* 0x425 */ u8 unk_425[3];
    /* 0x428 */ s32 unk_428;
    /* 0x42C */ s8 unk_42C;
    /* 0x42D */ u8 unk_42D[3];
    /* 0x430 */ s32 unk_430;
    /* 0x434 */ s32 unk_434;
    /* 0x438 */ u8 unk_438[0x24];
    /* 0x45C */ s8 unk_45C;
    /* 0x45D */ u8 unk_45D[3];
    /* 0x460 */ s32 unk_460;
    /* 0x464 */ s8 unk_464;
    /* 0x465 */ u8 unk_465[3];
    /* 0x468 */ s32 unk_468;
    /* 0x46C */ s32 unk_46C;
    /* 0x470 */ u8 unk_470[0x2c];
    /* 0x49C */ s8 unk_49C;
    /* 0x49D */ u8 unk_49D[3];
    /* 0x4A0 */ s32 unk_4A0;
    /* 0x4A4 */ s8 unk_4A4;
    /* 0x4A5 */ u8 unk_4A5[3];
    /* 0x4A8 */ s32 unk_4A8;
    /* 0x4AC */ s32 unk_4AC;
    /* 0x4B0 */ u8 unk_4B0[0x2c];
    /* 0x4DC */ s8 unk_4DC;
    /* 0x4DD */ u8 unk_4DD[3];
    /* 0x4E0 */ s32 unk_4E0;
    /* 0x4E4 */ s8 unk_4E4;
    /* 0x4E5 */ u8 unk_4E5[3];
    /* 0x4E8 */ s32 unk_4E8;
    /* 0x4EC */ s32 unk_4EC;
    /* 0x4F0 */ u8 unk_4F0[0x25];
    /* 0x515 */ s8 unk_515;
    /* 0x516 */ u8 unk_516[2];
    /* 0x518 */ s32 unk_518;
    /* 0x51C */ s8 unk_51C;
    /* 0x51D */ u8 unk_51D[3];
    /* 0x520 */ s32 unk_520;
    /* 0x524 */ s32 unk_524;
};

/* Used by mp_clan_invites_refresh_outgoing and mp_clan_request_sent_invites. */
struct MpClanRequestClans {
    /* 0x000 */ u8 unk_00[0x424];
    /* 0x424 */ u8 unk_424;
    /* 0x425 */ u8 unk_425[3];
    /* 0x428 */ s32 unk_428;
    /* 0x42C */ u8 unk_42C;
    /* 0x42D */ u8 unk_42D[7];
    /* 0x434 */ s32 last;
};

/* Used by mp_clan_message_screen_check_state. */
struct MpClanMessageRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x30];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35[3];
    /* 0x38 */ void *clan;
};

/* Used by mp_clan_message_screen_update. */
struct MpClanMessageMenu {
    /* 0x000 */ u8 unk_00[0x114];
    /* 0x114 */ void *widget;
    /* 0x118 */ u8 unk_118[0x190];
    /* 0x2A8 */ s32 change_count;
    /* 0x2AC */ u8 unk_2AC;
    /* 0x2AD */ u8 unk_2AD[3];
    /* 0x2B0 */ s32 message_count;
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ s32 unk_2B8;
};

/* Used by mp_clan_request_members. */
struct MpClanRequestRecord {
    /* 0x000 */ s32 clan_id;
    /* 0x004 */ u8 unk_04[0x3b0];
    /* 0x3B4 */ u8 unk_3B4;
    /* 0x3B5 */ u8 unk_3B5[7];
    /* 0x3BC */ u8 unk_3BC;
    /* 0x3BD */ u8 unk_3BD[3];
    /* 0x3C0 */ s32 unk_3C0;
};

/* Used by mp_clan_reset. */
struct MpClanResetRecord {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ u8 unk_04[0x30];
    /* 0x034 */ s8 unk_34;
    /* 0x035 */ u8 unk_35[0x27];
    /* 0x05C */ s8 unk_5C;
    /* 0x05D */ u8 unk_5D[7];
    /* 0x064 */ s8 unk_64;
    /* 0x065 */ u8 unk_65[7];
    /* 0x06C */ s8 unk_6C;
    /* 0x06D */ u8 unk_6D[0xf];
    /* 0x07C */ s8 unk_7C;
    /* 0x07D */ u8 unk_7D[7];
    /* 0x084 */ s8 unk_84;
    /* 0x085 */ u8 unk_85[7];
    /* 0x08C */ s8 unk_8C;
    /* 0x08D */ u8 unk_8D[7];
    /* 0x094 */ s8 unk_94;
    /* 0x095 */ u8 unk_95[7];
    /* 0x09C */ s8 unk_9C;
    /* 0x09D */ u8 unk_9D[7];
    /* 0x0A4 */ s8 unk_A4;
    /* 0x0A5 */ u8 unk_A5[7];
    /* 0x0AC */ s8 unk_AC;
    /* 0x0AD */ u8 unk_AD[7];
    /* 0x0B4 */ s8 unk_B4;
    /* 0x0B5 */ u8 unk_B5[7];
    /* 0x0BC */ s8 unk_BC;
    /* 0x0BD */ u8 unk_BD[7];
    /* 0x0C4 */ s8 unk_C4;
    /* 0x0C5 */ u8 unk_C5[7];
    /* 0x0CC */ s8 unk_CC;
    /* 0x0CD */ u8 unk_CD[7];
    /* 0x0D4 */ s8 unk_D4;
    /* 0x0D5 */ u8 unk_D5[0x14b];
    /* 0x220 */ s8 unk_220;
    /* 0x221 */ u8 unk_221[0x16b];
    /* 0x38C */ s8 unk_38C;
    /* 0x38D */ u8 unk_38D[0x2b];
    /* 0x3B8 */ s32 unk_3B8;
    /* 0x3BC */ s8 unk_3BC;
    /* 0x3BD */ u8 unk_3BD[3];
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ s32 unk_3C4;
    /* 0x3C8 */ u8 unk_3C8[0x28];
    /* 0x3F0 */ s32 unk_3F0;
    /* 0x3F4 */ s8 unk_3F4;
    /* 0x3F5 */ u8 unk_3F5[3];
    /* 0x3F8 */ s32 unk_3F8;
    /* 0x3FC */ s32 unk_3FC;
    /* 0x400 */ u8 unk_400[0x28];
    /* 0x428 */ s32 unk_428;
    /* 0x42C */ s8 unk_42C;
    /* 0x42D */ u8 unk_42D[3];
    /* 0x430 */ s32 unk_430;
    /* 0x434 */ s32 unk_434;
    /* 0x438 */ u8 unk_438[0x28];
    /* 0x460 */ s32 unk_460;
    /* 0x464 */ s8 unk_464;
    /* 0x465 */ u8 unk_465[3];
    /* 0x468 */ s32 unk_468;
    /* 0x46C */ s32 unk_46C;
    /* 0x470 */ u8 unk_470[0x30];
    /* 0x4A0 */ s32 unk_4A0;
    /* 0x4A4 */ s8 unk_4A4;
    /* 0x4A5 */ u8 unk_4A5[3];
    /* 0x4A8 */ s32 unk_4A8;
    /* 0x4AC */ s32 unk_4AC;
    /* 0x4B0 */ u8 unk_4B0[0x30];
    /* 0x4E0 */ s32 unk_4E0;
    /* 0x4E4 */ s8 unk_4E4;
    /* 0x4E5 */ u8 unk_4E5[3];
    /* 0x4E8 */ s32 unk_4E8;
    /* 0x4EC */ s32 unk_4EC;
    /* 0x4F0 */ u8 unk_4F0[0x28];
    /* 0x518 */ s32 unk_518;
    /* 0x51C */ s8 unk_51C;
    /* 0x51D */ u8 unk_51D[3];
    /* 0x520 */ s32 unk_520;
    /* 0x524 */ s32 unk_524;
};

/* Used by mp_clan_set_opponent, mp_menu_notice_handler and mp_profiles_login. */
struct MpClan {
    /* 0x000 */ s32 clan_id;
    /* 0x004 */ u8 unk_04[0x24];
    /* 0x028 */ s32 opponent_id;
    /* 0x02C */ s32 leader_id;
    /* 0x030 */ u8 unk_30[4];
    /* 0x034 */ u8 is_leader;
    /* 0x035 */ u8 unk_35[0x153];
    /* 0x188 */ s32 unk_188;
};

/* Used by mp_create_init. */
struct MpCreateScreen {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0x240];
    /* 0x2A4 */ void *unk_2A4;
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[8];
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ s32 unk_2E0;
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ u8 unk_2E8;
    /* 0x2E9 */ u8 unk_2E9[3];
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ s32 unk_2F4;
    /* 0x2F8 */ u8 unk_2F8[0x8C];
    /* 0x384 */ u8 unk_384[0x2A8];
    /* 0x62C */ u8 unk_62C[0x10];
};

/* Used by mp_dnas_error_text. */
struct MpDnasErrorRecord {
    /* 0x000 */ u8 unk_00[0x4f];
    /* 0x04F */ s8 unk_4F;
    /* 0x050 */ u8 unk_50[0x9f];
    /* 0x0EF */ s8 unk_EF;
    /* 0x0F0 */ u8 unk_F0[0x9f];
    /* 0x18F */ s8 unk_18F;
};

/* Used by mp_error_dialog_destroy. */
struct MpErrorDialogScreen2 {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ s32 unk_60;
    /* 0x064 */ u8 unk_64[0x24c];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ s32 settings;
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ u8 unk_2CC[0xB8];
    /* 0x384 */ u8 unk_384[0xD40];
    /* 0x10C4 */ u8 unk_10C4[0x1D4];
    /* 0x1298 */ u8 unk_1298[0x1D4];
    /* 0x146C */ u8 unk_146C[0x7124];
    /* 0x8590 */ vu0_v4 unk_8590;
};

/* Used by mp_error_dialog_init. */
struct MpErrorDialogScreen {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0x240];
    /* 0x2A4 */ void *unk_2A4;
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ u8 unk_2AC[4];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ u8 unk_2CC;
    /* 0x2CD */ u8 unk_2CD[0x3];
    /* 0x2D0 */ u8 unk_2D0[0x10];
};

/* Used by mp_find_game_init. */
struct MpFindGameScreen {
    /* 0x0000 */ u8 unk_00[0x60];
    /* 0x0060 */ void *unk_60;
    /* 0x0064 */ u8 unk_64[0x240];
    /* 0x02A4 */ void *unk_2A4;
    /* 0x02A8 */ u8 unk_2A8;
    /* 0x02A9 */ u8 unk_2A9[7];
    /* 0x02B0 */ s32 unk_2B0;
    /* 0x02B4 */ s32 unk_2B4;
    /* 0x02B8 */ u8 unk_2B8[0xe0c];
    /* 0x10C4 */ u8 unk_10C4[0x1d4];
    /* 0x1298 */ u8 unk_1298[0x1d4];
    /* 0x146C */ u8 unk_146C[0x1d4];
    /* 0x1640 */ s32 unk_1640;
    /* 0x1644 */ u8 unk_1644[0x10];
};

/* Used by mp_game_info_init. */
struct MpGameInfoScreen {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0x240];
    /* 0x2A4 */ void *unk_2A4;
    /* 0x2A8 */ u8 unk_2A8[0x18];
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ u8 unk_2C4[0x4c];
    /* 0x310 */ s32 unk_310;
    /* 0x314 */ u8 unk_314[0x2C];
    /* 0x340 */ u8 unk_340[0x10];
};

/* Used by mp_game_info_input, mp_game_join and mp_game_request_players. */
struct MpGameRecord {
    /* 0x000 */ u8 game;
    /* 0x001 */ u8 unk_01[1];
    /* 0x002 */ u8 unk_02;
    /* 0x003 */ u8 unk_03[0xe];
    /* 0x011 */ u8 unk_11;
    /* 0x012 */ u8 unk_12;
    /* 0x013 */ u8 unk_13[0x35];
    /* 0x048 */ u8 target[0xcd8];
    /* 0xD20 */ s32 unk_D20;
};

/* Used by mp_game_initialize and mp_lobby_make_game. */
struct MpGame {
    /* 0x0000 */ s8 game;
    /* 0x0001 */ s8 unk_01;
    /* 0x0002 */ s8 unk_02;
    /* 0x0003 */ s8 unk_03;
    /* 0x0004 */ s8 unk_04;
    /* 0x0005 */ u8 unk_05[3];
    /* 0x0008 */ s32 unk_08;
    /* 0x000C */ s32 unk_0C;
    /* 0x0010 */ s8 unk_10;
    /* 0x0011 */ s8 unk_11;
    /* 0x0012 */ s8 unk_12;
    /* 0x0013 */ s8 unk_13;
    /* 0x0014 */ s32 unk_14;
    /* 0x0018 */ s32 unk_18;
    /* 0x001C */ u8 unk_1C[4];
    /* 0x0020 */ s8 unk_20;
    /* 0x0021 */ u8 unk_21[0x3db];
    /* 0x03FC */ s32 unk_3FC;
    /* 0x0400 */ u8 unk_400[0x920];
    /* 0x0D20 */ s32 unk_D20;
    /* 0x0D24 */ u8 unk_D24[0x920];
    /* 0x1644 */ s32 unk_1644;
};

/* Used by mp_game_list_poll and mp_game_list_refresh. */
struct MpGameListRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[3];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D[3];
    /* 0x20 */ s32 started_at;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ u16 limit;
};

/* Used by mp_game_settings_unpack_listing. */
struct MpGameSettingsRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ u8 unk_26[2];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
};

/* Used by mp_ignore_receive. */
struct MpIgnoreReceiveReply {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 status_18;
    /* 0x1C */ u8 unk_1C[0x28];
    /* 0x44 */ u8 status_44;
};

/* Used by mp_ignore_request and mp_ignore_retry. */
struct MpIgnoreRequestList {
    /* 0x00 */ u8 list;
    /* 0x01 */ u8 unk_01[7];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[3];
    /* 0x0C */ s32 unk_0C;
};

/* Used by mp_ignore_setup. */
struct MpIgnoreSetupList {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[7];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[0x1b];
    /* 0x24 */ s32 capacity;
    /* 0x28 */ u8 first_page[0x18];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 cursor;
};

/* Used by mp_keyboard_init, mp_keyboard_append, mp_keyboard_input and 5 more. */
struct MpKeyboardScreen {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0x22c];
    /* 0x290 */ s32 focus;
    /* 0x294 */ u8 unk_294[0x10];
    /* 0x2A4 */ void *unk_2A4;
    /* 0x2A8 */ u8 caps;
    /* 0x2A9 */ u8 shift;
    /* 0x2AA */ u8 unk_2AA[0x2];
    /* 0x2AC */ s32 base_page;
    /* 0x2B0 */ s32 page;
    /* 0x2B4 */ s32 pages;
    /* 0x2B8 */ s16 unk_2B8;
    /* 0x2BA */ u8 unk_2BA[0xa];
    /* 0x2C4 */ void *unk_2C4;
    /* 0x2C8 */ u8 text[0xc8];
    /* 0x390 */ s32 length;
    /* 0x394 */ s32 unk_394;
    /* 0x398 */ s32 counter;
    /* 0x39C */ s32 unk_39C;
    /* 0x3A0 */ s32 unk_3A0;
    /* 0x3A4 */ s32 unk_3A4;
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ s32 unk_3B0;
    /* 0x3B4 */ s32 unk_3B4;
    /* 0x3B8 */ s32 unk_3B8;
    /* 0x3BC */ u8 unk_3BC;
    /* 0x3BD */ u8 unk_3BD[0x3];
    /* 0x3C0 */ u8 unk_3C0[0x10];
};

/* Used by mp_keyboard_close. */
struct MpKeyboardCloseScreen {
    /* 0x000 */ u8 unk_00[0x39c];
    /* 0x39C */ s32 unk_39C;
    /* 0x3A0 */ s32 unk_3A0;
    /* 0x3A4 */ s32 unk_3A4;
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ s32 unk_3B0;
    /* 0x3B4 */ s32 unk_3B4;
    /* 0x3B8 */ s32 unk_3B8;
};

/* Used by mp_ladder_receive_rank. */
struct MpLadderReceiveReply {
    /* 0x000 */ u8 unk_00[0x18];
    /* 0x018 */ s32 status_18;
    /* 0x01C */ u8 unk_1C[0x1b8];
    /* 0x1D4 */ u8 status_1D4;
};

/* Used by mp_ladder_request_page, mp_ladder_retry and mp_stats_refresh_players. */
struct MpLadder {
    /* 0x00 */ u8 ladder;
    /* 0x01 */ u8 unk_01[3];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[3];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x48];
    /* 0x5C */ s32 stat_id;
    /* 0x60 */ s32 ladder_type;
    /* 0x64 */ s32 unk_64;
};

/* Used by mp_ladder_setup. */
struct MpLadderSetupList {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[7];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[0x5b];
    /* 0x64 */ s32 capacity;
    /* 0x68 */ u8 first_page[0x18];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 cursor;
};

/* Used by mp_list_box_create_elements. */
struct MpListBoxRecord2 {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ s32 element_id_170;
    /* 0x174 */ s32 element_id_174;
    /* 0x178 */ s32 element_id_178;
};

/* Used by mp_list_box_set_size and mp_list_box_state_set. */
struct MpListBoxUpper {
    /* 0x000 */ u8 unk_00[0x168];
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ u8 unk_16C[0x4];
    /* 0x170 */ s32 element_id_170;
    /* 0x174 */ s32 element_id_174;
    /* 0x178 */ s32 element_id_178;
    /* 0x17C */ u8 unk_17C[0x408];
    /* 0x584 */ u8 unk_584;
    /* 0x585 */ u8 unk_585;
};

/* Used by mp_list_box_update. */
struct MpListBoxTail {
    /* 0x000 */ u8 unk_00[0x168];
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ u8 unk_16C[0x4];
    /* 0x170 */ s32 element_id_170;
    /* 0x174 */ s32 element_id_174;
    /* 0x178 */ s32 element_id_178;
    /* 0x17C */ void *unk_17C;
    /* 0x180 */ u8 unk_180[0x3fc];
    /* 0x57C */ s32 unk_57C;
    /* 0x580 */ s32 unk_580;
    /* 0x584 */ u8 unk_584[0x18];
    /* 0x59C */ s32 unk_59C;
};

/* Used by mp_lobby_clear_errors_us. */
struct MpLobbyClearObject {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
};

/* Used by mp_lobby_make_connection and mp_session_initialize. */
struct MpConnection {
    /* 0x00 */ u8 unk_00[0x98];
    /* 0x98 */ s8 unk_98;
    /* 0x99 */ s8 unk_99;
    /* 0x9A */ s8 unk_9A;
    /* 0x9B */ s8 unk_9B;
    /* 0x9C */ s8 unk_9C;
    /* 0x9D */ s8 unk_9D;
};

/* Used by mp_lobby_reserve_buddies, mp_lobby_reserve_challenge_history,
   mp_lobby_reserve_challenges and 12 more. */
struct MpLobbyReserveRecord {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 memory;
    /* 0x30 */ u8 unk_30[0x4];
    /* 0x34 */ s32 service_34;
    /* 0x38 */ s32 service_38;
    /* 0x3C */ u8 unk_3C[0x4];
    /* 0x40 */ s32 service_40;
    /* 0x44 */ s32 service_44;
    /* 0x48 */ u8 unk_48[0x4];
    /* 0x4C */ s32 channels;
    /* 0x50 */ u8 unk_50[0x4];
    /* 0x54 */ s32 service_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
    /* 0x5A */ u8 unk_5A;
    /* 0x5B */ u8 unk_5B;
    /* 0x5C */ u8 unk_5C;
    /* 0x5D */ u8 unk_5D;
    /* 0x5E */ u8 unk_5E;
    /* 0x5F */ u8 unk_5F;
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61;
    /* 0x62 */ u8 unk_62;
    /* 0x63 */ u8 unk_63;
    /* 0x64 */ u8 unk_64;
    /* 0x65 */ u8 unk_65[0xb];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ u8 unk_74;
    /* 0x75 */ u8 unk_75[0x3];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 unk_7C;
};

/* Used by mp_main_menu_init. */
struct MpMainMenuScreen {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0x240];
    /* 0x2A4 */ void *unk_2A4;
    /* 0x2A8 */ u8 unk_2A8;
    /* 0x2A9 */ u8 unk_2A9[0x7];
    /* 0x2B0 */ u8 unk_2B0[0x10];
};

/* Used by mp_match_rules_load and mp_menu_run_ctf_options. */
struct MpScreen {
    /* 0x000 */ u8 unk_00[0x2a8];
    /* 0x2A8 */ s32 minutes;
    /* 0x2AC */ s32 weapons;
    /* 0x2B0 */ s32 mode;
    /* 0x2B4 */ u8 nodes;
    /* 0x2B5 */ u8 unk_2B5[3];
    /* 0x2B8 */ s32 kill_limit;
    /* 0x2BC */ s32 captures;
    /* 0x2C0 */ s32 style;
    /* 0x2C4 */ u8 teams;
    /* 0x2C5 */ u8 rule_two;
    /* 0x2C6 */ u8 rule_three;
    /* 0x2C7 */ u8 rule_four;
    /* 0x2C8 */ u8 rule_six;
};

/* In mp_menu_frame_elements. Used by mp_menu_close, mp_menu_enter and 2 more. */
struct MpMenuFrameElement {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ s32 element_id_10;
    /* 0x014 */ s32 element_id_14;
    /* 0x018 */ u8 unk_18[0x24];
    /* 0x03C */ s32 element_id_3C;
    /* 0x040 */ u8 unk_40[0x220];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ s32 element_id_274;
};

/* Used by mp_menu_init. */
struct MpMenuRecord {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0xa8];
    /* 0x10C */ s32 unk_10C;
    /* 0x110 */ u8 unk_110[0x180];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ u8 unk_294[0x10];
    /* 0x2A4 */ void *unk_2A4;
    /* 0x2A8 */ u8 unk_2A8[0x10];
};

/* Used by mp_menu_manager_init. */
struct MpMenuManagerRecord {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0x20c];
    /* 0x270 */ s32 no_screen_270;
    /* 0x274 */ s32 no_screen_274;
    /* 0x278 */ u8 unk_278[0xc];
    /* 0x284 */ s32 no_request_284;
    /* 0x288 */ s32 no_request_288;
    /* 0x28C */ s32 no_request_28C;
};

/* Used by mp_menu_notice_handler. */
struct MpMenuNoticeGameInfoScreen {
    /* 0x000 */ u8 unk_00[0x2a8];
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 unk_2B4;
};

/* Used by mp_menu_profile_load. */
struct MpMenuProfileAccount {
    /* 0x00 */ s32 account_id;
    /* 0x04 */ u8 unk_04[0x24];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C;
};

/* Used by mp_menu_profile_load. */
struct MpMenuProfileRecord {
    /* 0x00 */ u8 unk_00[0x11];
    /* 0x11 */ u8 unk_11[0x83];
    /* 0x94 */ s32 player_id;
    /* 0x98 */ u8 flag_a;
    /* 0x99 */ u8 unk_99[4];
    /* 0x9D */ u8 flag_b;
};

/* Used by mp_menu_run_team_skin_picker, mp_team_skin_configure, mp_team_skin_set_position and 2
   more. */
struct MpTeamSkinScreen {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0x240];
    /* 0x2A4 */ void *unk_2A4;
    /* 0x2A8 */ s32 team_out;
    /* 0x2AC */ s32 skin_out;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 team_count;
    /* 0x2B8 */ u8 allow_team;
    /* 0x2B9 */ u8 unlock_skin21;
    /* 0x2BA */ u8 unlock_skin18;
    /* 0x2BB */ u8 unk_2BB;
    /* 0x2BC */ f32 unk_2BC;
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ u8 unk_2C4[0x10];
};

/* Used by mp_menu_two_choice_popup and mp_two_choice_configure. */
struct MpScreen2 {
    /* 0x000 */ u8 unk_00[0x110];
    /* 0x110 */ void *widget_110;
    /* 0x114 */ void *widget_114;
    /* 0x118 */ u8 unk_118[0x190];
    /* 0x2A8 */ s32 choice;
    /* 0x2AC */ u8 monitor_card;
};

/* Used by mp_message_box_screen_init. */
struct MpMessageBoxRecord {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0x240];
    /* 0x2A4 */ void *unk_2A4;
    /* 0x2A8 */ u8 unk_2A8[8];
    /* 0x2B0 */ f32 unk_2B0;
    /* 0x2B4 */ u8 unk_2B4;
    /* 0x2B5 */ u8 unk_2B5;
    /* 0x2B6 */ u8 unk_2B6[0x2];
    /* 0x2B8 */ u8 unk_2B8[0x10];
};

/* Used by mp_news_receive_transfer, mp_news_receive_slot_79 and mp_news_receive_slot_73. */
struct MpNewsReceiveService {
    /* 0x0000 */ u8 unk_00[0x2fbc];
    /* 0x2FBC */ u8 pending;
    /* 0x2FBD */ u8 unk_2FBD[0x3];
    /* 0x2FC0 */ s32 unk_2FC0;
    /* 0x2FC4 */ u8 unk_2FC4;
    /* 0x2FC5 */ u8 unk_2FC5[0x3];
    /* 0x2FC8 */ s32 unk_2FC8;
    /* 0x2FCC */ s32 unk_2FCC;
    /* 0x2FD0 */ u8 unk_2FD0[0x18];
    /* 0x2FE8 */ u8 unk_2FE8;
    /* 0x2FE9 */ u8 unk_2FE9[0x3];
    /* 0x2FEC */ s32 unk_2FEC;
    /* 0x2FF0 */ u8 unk_2FF0[0xac];
    /* 0x309C */ void *unk_309C;
    /* 0x30A0 */ s32 unk_30A0;
    /* 0x30A4 */ s32 unk_30A4;
};

/* Used by mp_news_receive_transfer. */
struct MpNewsReceivePart {
    /* 0x000 */ u8 unk_00[0x1d0];
    /* 0x1D0 */ s32 unk_1D0;
    /* 0x1D4 */ s32 unk_1D4;
    /* 0x1D8 */ u8 unk_1D8[4];
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ s32 unk_1E0;
};

/* Used by mp_online_quick_play. */
struct MpOnlineQuickScreenValue {
    /* 0x000 */ u8 unk_00[0x2a8];
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ s32 flags;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 mode;
};

/* Used by mp_panel_init. */
struct MpPanelRecord3 {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ s32 sprite;
    /* 0x5C */ s32 colour;
};

/* Used by mp_player_details_select and mp_stats_input. */
struct MpScreen3 {
    /* 0x000 */ u8 unk_00[0x2a8];
    /* 0x2A8 */ s32 account_id;
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ u8 unk_2B0[4];
    /* 0x2B4 */ s8 allow_follow;
    /* 0x2B5 */ u8 unk_2B5[1];
    /* 0x2B6 */ s8 unk_2B6;
};

/* Used by mp_player_lookup_account_info. */
struct MpPlayerLookupStats {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ u32 unk_28;
    /* 0x2C */ u32 unk_2C;
    /* 0x30 */ u8 unk_30;
};

/* Used by mp_profile_editor_finish_load, mp_profile_editor_refresh, 2 more and 2 more. */
struct MpProfileEditorScreen {
    /* 0x000 */ u8 unk_00[0x110];
    /* 0x110 */ void *item_110;
    /* 0x114 */ u8 unk_114[0x4];
    /* 0x118 */ void *item_118;
    /* 0x11C */ void *item_11C;
    /* 0x120 */ void *item_120;
    /* 0x124 */ void *item_124;
    /* 0x128 */ void *selector;
    /* 0x12C */ u8 unk_12C[0x4];
    /* 0x130 */ void *item_130;
    /* 0x134 */ void *item_134;
    /* 0x138 */ void *item_138;
    /* 0x13C */ u8 unk_13C[0x16c];
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ u8 unk_2B0[0x4];
    /* 0x2B4 */ s32 counter;
    /* 0x2B8 */ s32 counter2;
    /* 0x2BC */ u8 unk_2BC;
};

/* Used by mp_profile_editor_save. */
struct MpProfileEditorRecord {
    /* 0x00 */ u8 unk_00[0x3d];
    /* 0x3D */ u8 unk_3D;
    /* 0x3E */ u8 unk_3E[0x12];
    /* 0x50 */ u8 unk_50;
    /* 0x51 */ u8 unk_51[0x9b];
    /* 0xEC */ u8 unk_EC;
};

/* Used by mp_profiles_screen_init. */
struct MpProfilesScreenMenu {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0x22c];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ u8 unk_294[0x10];
    /* 0x2A4 */ void *unk_2A4;
    /* 0x2A8 */ u8 unk_2A8[0x10];
    /* 0x2B8 */ u8 unk_2B8;
    /* 0x2B9 */ u8 unk_2B9;
    /* 0x2BA */ u8 unk_2BA;
    /* 0x2BB */ u8 unk_2BB;
    /* 0x2BC */ u8 unk_2BC[0x7c];
    /* 0x338 */ s32 unk_338;
    /* 0x33C */ u8 unk_33C[0x10];
};

/* Used by mp_recent_input. */
struct MpRecentInputScreen {
    /* 0x000 */ u8 unk_00[0x290];
    /* 0x290 */ s32 focus;
    /* 0x294 */ u8 unk_294[0x14];
    /* 0x2A8 */ s32 unk_2A8;
};

/* Used by mp_session_reset. */
struct MpSessionResetConnection {
    /* 0x00 */ u8 unk_00[0x98];
    /* 0x98 */ s8 unk_98;
    /* 0x99 */ s8 unk_99;
    /* 0x9A */ s8 unk_9A;
    /* 0x9B */ s8 unk_9B;
    /* 0x9C */ s8 unk_9C;
    /* 0x9D */ s8 unk_9D;
};

/* In net_rating_settings. Used by mp_skill_ratio. */
struct NetRatingSetting {
    /* 0x000 */ u8 unk_00[0xd0];
    /* 0x0D0 */ f32 unk_D0;
    /* 0x0D4 */ f32 scale;
    /* 0x0D8 */ u8 unk_D8[0x14];
    /* 0x0EC */ f32 unk_EC;
    /* 0x0F0 */ u8 unk_F0[0x1c];
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
};

/* Used by mp_skill_paired_ratio, mp_skill_ratio and mp_skill_update_player. */
struct MpSkillStats {
    /* 0x000 */ u8 unk_00[4];
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ u8 unk_10[4];
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ s32 unk_18;
    /* 0x01C */ s32 unk_1C;
    /* 0x020 */ u8 unk_20[4];
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ s32 divisor;
    /* 0x030 */ u8 unk_30[4];
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ s32 unk_38;
    /* 0x03C */ u8 unk_3C[8];
    /* 0x044 */ s32 unk_44;
    /* 0x048 */ s32 unk_48;
    /* 0x04C */ s32 unk_4C;
    /* 0x050 */ s32 unk_50;
    /* 0x054 */ s32 unk_54;
    /* 0x058 */ s32 unk_58;
    /* 0x05C */ s32 unk_5C;
    /* 0x060 */ s32 unk_60;
    /* 0x064 */ s32 unk_64;
    /* 0x068 */ s32 unk_68;
    /* 0x06C */ s32 unk_6C;
    /* 0x070 */ s32 unk_70;
    /* 0x074 */ s32 unk_74;
    /* 0x078 */ s32 unk_78;
    /* 0x07C */ s32 unk_7C;
    /* 0x080 */ s32 unk_80;
    /* 0x084 */ s32 unk_84;
    /* 0x088 */ s32 unk_88;
    /* 0x08C */ s32 unk_8C;
    /* 0x090 */ s32 unk_90;
    /* 0x094 */ s32 unk_94;
    /* 0x098 */ u8 unk_98[0x18];
    /* 0x0B0 */ s32 unk_B0;
    /* 0x0B4 */ s32 unk_B4;
    /* 0x0B8 */ u8 unk_B8[0x38];
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ u8 unk_100[0x64];
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ u8 unk_168[8];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 unk_174[8];
    /* 0x17C */ s32 unk_17C;
};

/* Used by mp_slider_init. */
struct MpSliderRecord2 {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s32 minimum;
    /* 0x4C */ s32 maximum;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 step;
};

/* Used by mp_staging_close. */
struct MpStagingCloseScreen {
    /* 0x000 */ u8 unk_00[0x2ac];
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ u8 unk_2B4;
};

/* Used by mp_staging_edit_player, mp_staging_request_slot_change and 4 more. */
struct MpStagingScreen {
    /* 0x000 */ u8 unk_00[0x11c];
    /* 0x11C */ void *item_11C;
    /* 0x120 */ void *item_120;
    /* 0x124 */ void *item_124;
    /* 0x128 */ u8 unk_128[0x168];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ u8 unk_294[0x14];
    /* 0x2A8 */ u8 unk_2A8;
    /* 0x2A9 */ u8 unk_2A9[0xf];
    /* 0x2B8 */ s32 action;
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ u8 unk_2C0[0xc];
    /* 0x2CC */ u32 unk_2CC;
    /* 0x2D0 */ u8 unk_2D0[0x15];
    /* 0x2E5 */ u8 allow_team;
    /* 0x2E6 */ u8 unk_2E6[0x12];
    /* 0x2F8 */ s32 unk_2F8;
};

/* Used by mp_staging_refresh_match. */
struct MpStagingRefreshScreen {
    /* 0x000 */ u8 unk_00[0x110];
    /* 0x110 */ void *unk_110;
    /* 0x114 */ void *unk_114;
    /* 0x118 */ void *unk_118;
    /* 0x11C */ u8 unk_11C[0xc];
    /* 0x128 */ void *unk_128;
    /* 0x12C */ u8 unk_12C[0x188];
    /* 0x2B4 */ u8 unk_2B4;
    /* 0x2B5 */ u8 unk_2B5;
    /* 0x2B6 */ u8 unk_2B6[0x16];
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ u8 unk_2D8;
    /* 0x2D9 */ u8 unk_2D9;
    /* 0x2DA */ u8 unk_2DA;
    /* 0x2DB */ u8 unk_2DB;
    /* 0x2DC */ u8 unk_2DC;
    /* 0x2DD */ u8 unk_2DD;
    /* 0x2DE */ u8 unk_2DE;
    /* 0x2DF */ u8 unk_2DF;
    /* 0x2E0 */ s32 state;
    /* 0x2E4 */ u8 unk_2E4;
    /* 0x2E5 */ u8 unk_2E5;
    /* 0x2E6 */ u8 unk_2E6[2];
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ u8 unk_2F4;
    /* 0x2F5 */ u8 unk_2F5[3];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[4];
    /* 0x300 */ u8 unk_300;
    /* 0x301 */ u8 unk_301;
    /* 0x302 */ u8 unk_302;
    /* 0x303 */ u8 unk_303;
};

/* Used by mp_staging_refresh_match. */
struct MpStagingRefreshListing {
    /* 0x000 */ u8 unk_00[0x18];
    /* 0x018 */ s32 unk_18;
    /* 0x01C */ u8 unk_1C[0x12a];
    /* 0x146 */ u8 unk_146;
    /* 0x147 */ u8 unk_147[0x39];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ u8 unk_184[4];
    /* 0x188 */ s32 unk_188;
};

/* Used by mp_stats_current_row, mp_stats_fill_column, 4 more and mp_stats_init. */
struct MpStatsScreen {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0xc4];
    /* 0x128 */ void *item;
    /* 0x12C */ u8 unk_12C[0x14];
    /* 0x140 */ void *unk_140;
    /* 0x144 */ void *unk_144;
    /* 0x148 */ void *unk_148;
    /* 0x14C */ u8 unk_14C[0x144];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ u8 unk_294[0x10];
    /* 0x2A4 */ void *unk_2A4;
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ u8 unk_2AC;
    /* 0x2AD */ u8 unk_2AD[0x3];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ u8 unk_2B4;
    /* 0x2B5 */ u8 unk_2B5[0x3];
    /* 0x2B8 */ s32 count;
    /* 0x2BC */ u8 unk_2BC[0x8];
    /* 0x2C4 */ u8 unk_2C4[0x4];
    /* 0x2C8 */ u8 unk_2C8[0x18];
    /* 0x2E0 */ u8 unk_2E0[0x14];
    /* 0x2F4 */ u8 unk_2F4[0x2C];
    /* 0x320 */ u8 unk_320[0x9C];
    /* 0x3BC */ u8 unk_3BC[0x1C];
    /* 0x3D8 */ u8 unk_3D8[0x30];
    /* 0x408 */ u8 unk_408[0xB8];
    /* 0x4C0 */ u8 unk_4C0[0x4];
    /* 0x4C4 */ u8 unk_4C4[0x2B4];
    /* 0x778 */ u8 unk_778[0x3E8];
    /* 0xB60 */ u8 unk_B60;
    /* 0xB61 */ u8 unk_B61;
    /* 0xB62 */ u8 unk_B62[0x2];
    /* 0xB64 */ s32 unk_B64;
    /* 0xB68 */ s32 unk_B68;
    /* 0xB6C */ u8 unk_B6C[0x38];
    /* 0xBA4 */ s32 stat_id;
    /* 0xBA8 */ s32 first_rank;
    /* 0xBAC */ s32 unk_BAC;
    /* 0xBB0 */ u8 unk_BB0;
    /* 0xBB1 */ u8 unk_BB1[0x3];
    /* 0xBB4 */ s32 unk_BB4;
    /* 0xBB8 */ u8 unk_BB8[0x190];
    /* 0xD48 */ s32 rank;
    /* 0xD4C */ s32 unk_D4C;
    /* 0xD50 */ s32 unk_D50;
    /* 0xD54 */ u8 unk_D54[0x948];
    /* 0x169C */ u8 unk_169C[0x112C];
    /* 0x27C8 */ u8 unk_27C8[0xD0];
    /* 0x2898 */ u8 unk_2898[0x10];
};

/* Used by mp_stats_refresh_players. */
struct MpStatsRefreshRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 account_id;
    /* 0x28 */ u8 unk_28[0x10];
};

/* Used by mp_stats_set_heading. */
struct MpStatsSetScreen {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ void *unk_130;
    /* 0x134 */ u8 unk_134[0xc];
    /* 0x140 */ void *unk_140;
    /* 0x144 */ void *unk_144;
    /* 0x148 */ void *unk_148;
    /* 0x14C */ u8 unk_14C[0x16c];
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ u8 unk_2BC[0x8a8];
    /* 0xB64 */ s32 unk_B64;
    /* 0xB68 */ u8 unk_B68[0x3c];
    /* 0xBA4 */ s32 unk_BA4;
    /* 0xBA8 */ s32 unk_BA8;
    /* 0xBAC */ u8 unk_BAC[4];
    /* 0xBB0 */ u8 unk_BB0;
    /* 0xBB1 */ u8 unk_BB1[0x19b];
    /* 0xD4C */ s32 unk_D4C;
};

/* Used by mp_text_row_get_value_rect. */
struct MpTextRowRecord8 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by mp_titled_list_init and mp_titled_list_input. */
struct MpTitledListScreen {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0x22c];
    /* 0x290 */ s32 state;
    /* 0x294 */ u8 unk_294[0x10];
    /* 0x2A4 */ void *unk_2A4;
    /* 0x2A8 */ u8 unk_2A8[0x400];
    /* 0x6A8 */ s32 unk_6A8;
    /* 0x6AC */ s32 unk_6AC;
    /* 0x6B0 */ s32 unk_6B0;
    /* 0x6B4 */ u8 unk_6B4;
    /* 0x6B5 */ u8 unk_6B5[0x3];
    /* 0x6B8 */ u8 unk_6B8[0x10];
};

/* Used by net_request_check_timeout. */
struct NetRequestCheckRecord {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[6];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 error_10;
    /* 0x14 */ s32 error_14;
};

/* Used by rsa_key_fetch_two_prime. */
struct RsaKeyFetchRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
};

/* Used by ssl3_mac. */
struct Ssl3MacSsl {
    /* 0x00 */ u8 unk_00[0x54];
    /* 0x54 */ void *unk_54;
    /* 0x58 */ u8 unk_58[0x10];
    /* 0x68 */ u32 md_size_68;
    /* 0x6C */ void *ctx_6C;
    /* 0x70 */ u8 unk_70[4];
    /* 0x74 */ u32 md_size_74;
    /* 0x78 */ void *ctx_78;
};

/* Used by ssl3_request_renegotiation. */
struct Ssl3RequestRenegotiationSsl {
    /* 0x000 */ long unk_00;
    /* 0x008 */ u8 unk_08[0x18];
    /* 0x020 */ s32 unk_20;
    /* 0x024 */ u8 unk_24[0x30];
    /* 0x054 */ void *ssl;
    /* 0x058 */ u8 unk_58[0xbc];
    /* 0x114 */ s32 unk_114;
};

/* Used by ssl_clear_bad_session. */
struct SslClearBadRecord {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x80];
    /* 0xB0 */ s32 entry;
    /* 0xB4 */ u8 unk_B4[0x28];
    /* 0xDC */ void *ctx;
};

/* Used by ssl_session_hash. */
struct SslSessionHashRecord {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 unk_49;
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 unk_4B;
};

/* Used by tmp_pair_apply. */
struct TmpPairApplyRecord {
    /* 0x00 */ s32 length;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by alg_obj_call_method_14, alg_obj_call_method_18 and 2 more. */
struct AlgObjCallMethod14Rec {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ void *unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by alg_call_registered_hook, alg_fetch_or_make_entry and 1 more. */
struct AlgRegisterLengthEntryCtx {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[0x18];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by alg_set_iv_8. */
struct AlgSetIv8Rec {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ void *unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by alg_try_descriptors_embedded. */
struct AlgTryDescriptorsEmbeddedObj {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ void *unk_08;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ u8 unk_10[0x1C];
    /* 0x2C */ s32 unk_2C;
};

/* Used by ber_node_add_child. */
struct BerNodeAddChild {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *parent;
    /* 0x1C */ u32 child;
};

/* Used by ber_node_insert_after. */
struct BerNodeInsertAfterNewNode {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *parent;
    /* 0x1C */ void *node;
};

/* Used by bio_free_all. */
struct BioFreeAllBio {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ s32 references;
};

/* Used by crypto_attrs_new, ssl3_new and 1 more. */
struct CryptoAttrsNewAttrs {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 unk_08[0xc];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x28];
    /* 0x40 */ u8 unk_40[0x2C];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[0x88];
    /* 0xF8 */ s32 unk_F8;
    /* 0xFC */ s32 unk_FC;
};

/* Used by dnas_read_be32. */
struct DnasReadBe32Bytes {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
};

/* Used by file_read. */
struct FileReadBio {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 unk_20;
};

/* Used by file_write. */
struct FileWriteBio {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 unk_20;
};

/* Used by mp_channel_clear_filter_reply. */
struct MpChannelClearFilterReplyChannels {
    /* 0x00 */ u8 unk_00[0xec];
    /* 0xEC */ s8 unk_EC;
    /* 0xED */ u8 unk_ED[0x3];
    /* 0xF0 */ s32 unk_F0;
};

/* Used by mp_cities_retry. */
struct MpCitiesRetryCities {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[0x3];
    /* 0x04 */ s32 unk_04;
};

/* Used by mp_city_reset_lists. */
struct MpCityResetListsChannels {
    /* 0x000 */ u8 unk_00[0x168];
    /* 0x168 */ u8 enabled;
    /* 0x169 */ u8 unk_169[0x3];
    /* 0x16C */ s32 unk_16C;
};

/* Used by mp_city_reset_lists. */
struct MpCityResetListsGames {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 enabled;
    /* 0x11 */ u8 unk_11[0x3];
    /* 0x14 */ s32 unk_14;
};

/* Used by mp_city_reset_lists. */
struct MpCityResetListsScreen {
    /* 0x0000 */ u8 unk_00[0x11c];
    /* 0x011C */ void *unk_11C;
    /* 0x0120 */ u8 unk_120[0x10];
    /* 0x0130 */ void *unk_130;
    /* 0x0134 */ u8 unk_134[0x4];
    /* 0x0138 */ void *unk_138;
    /* 0x013C */ u8 unk_13C[0x1d8];
    /* 0x0314 */ u8 unk_314;
    /* 0x0315 */ u8 unk_315[0x7eef];
    /* 0x8204 */ u8 unk_8204;
    /* 0x8205 */ u8 unk_8205[0xB];
    /* 0x8210 */ u8 unk_8210[0x10];
};

/* Used by mp_city_select_filter. */
struct MpCitySelectFilterCities {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 revision;
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ u8 unk_0E[0x6];
    /* 0x14 */ u8 unk_14[0x10];
};

/* Used by mp_city_select_set_mode and mp_menu_run_city_select. */
struct MpCitySelectSetModeScreen {
    /* 0x000 */ u8 unk_00[0x2a8];
    /* 0x2A8 */ s32 city;
    /* 0x2AC */ u8 unk_2AC[0xfc];
    /* 0x3A8 */ s32 mode;
};

/* Used by mp_clan_invites_send. */
struct MpClanInvitesSendIgnoreList {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[0x3];
    /* 0x04 */ s32 unk_04;
};

/* Used by mp_clan_invites_send. */
struct MpClanInvitesSendScreen {
    /* 0x000 */ u8 unk_00[0x2a8];
    /* 0x2A8 */ u8 unk_2A8;
    /* 0x2A9 */ u8 unk_2A9[0x7];
    /* 0x2B0 */ s32 invite_count;
    /* 0x2B4 */ u8 unk_2B4[0x10];
};

/* Used by mp_clan_join_screen_tick_refresh. */
struct MpClanJoinScreenTickRefreshMenu {
    /* 0x000 */ u8 unk_00[0x2a8];
    /* 0x2A8 */ s32 frames;
    /* 0x2AC */ u8 overflow;
};

/* Used by mp_clan_receive_leader_message. */
struct MpClanReceiveLeaderMessageErrors {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by mp_find_game_select_filters. */
struct MpFindGameSelectFiltersScreen {
    /* 0x0000 */ u8 unk_00[0x2ac];
    /* 0x02AC */ s32 unk_2AC;
    /* 0x02B0 */ u8 unk_2B0[0xE14];
    /* 0x10C4 */ u8 unk_10C4[0x1D4];
    /* 0x1298 */ u8 unk_1298[0x1D4];
    /* 0x146C */ u8 unk_146C[0x1D4];
    /* 0x1640 */ void *unk_1640;
};

/* Used by mp_game_request_info. */
struct MpGameRequestInfoGame {
    /* 0x00 */ u8 unk_00[0x3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ s32 unk_0C;
};

/* Used by mp_ignore_request and mp_ignore_retry. */
struct MpIgnoreRetryList {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[0x7];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[0x3];
    /* 0x0C */ s32 unk_0C;
};

/* Used by mp_button_destroy, mp_choice_row_destroy and 13 more. */
struct MpImageWidgetDestroyWidget {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0x16c];
    /* 0x1D0 */ void *unk_1D0;
};

/* Used by mp_lobby_reset. */
struct MpLobbyResetLobby {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 account;
    /* 0x34 */ s32 buddies;
    /* 0x38 */ s32 clan;
    /* 0x3C */ s32 game;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 channels;
    /* 0x50 */ s32 connection;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58[0x18];
    /* 0x70 */ s32 game_list;
    /* 0x74 */ u8 unk_74[0x4];
    /* 0x78 */ s32 cities;
};

/* Used by mp_lobby_start. */
struct MpLobbyStartLobby {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 first_error;
};

/* Used by mp_city_close, mp_license_close and 6 more. */
struct MpMainMenuInputItem {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0xAC];
    /* 0x110 */ u8 unk_110[0x4];
    /* 0x114 */ void *widget;
    /* 0x118 */ u8 unk_118[0x14];
    /* 0x12C */ void *unk_12C;
    /* 0x130 */ u8 unk_130[0x160];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ u8 unk_294[0x14];
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ u8 unk_2AC[0x8];
    /* 0x2B4 */ u8 unk_2B4;
    /* 0x2B5 */ u8 unk_2B5[0x63];
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ u8 unk_31C[0xa30];
    /* 0xD4C */ s32 unk_D4C;
};

/* Used by mp_menu_manager_draw. */
struct MpMenuManagerManagerBytes {
    /* 0x000 */ u8 unk_00[0x270];
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ s32 unk_274;
};

/* Used by mp_menu_pad_event. */
struct MpMenuPadEventSelf {
    /* 0x000 */ u8 unk_00[0x270];
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ s32 unk_274;
};

/* Used by mp_menu_run_overlay. */
struct MpMenuRunOverlayManager {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0x210];
    /* 0x274 */ s32 saved_popup;
    /* 0x278 */ u8 unk_278[0x14];
    /* 0x28C */ s32 menu_id;
};

/* Used by mp_menu_titled_list. */
struct MpMenuTitledListScreen {
    /* 0x000 */ u8 unk_00[0x6b0];
    /* 0x6B0 */ s32 unk_6B0;
    /* 0x6B4 */ u8 unk_6B4;
};

/* Used by mp_message_box_screen_create_elements. */
struct MpMessageBoxScreenCreateElementsMenu {
    /* 0x000 */ u8 unk_00[0x2b0];
    /* 0x2B0 */ f32 shadow_id;
    /* 0x2B4 */ u8 unk_2B4;
};

/* Used by mp_name_field_init. */
struct MpNameFieldRec {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 unk_2D[0x10];
};

/* Used by mp_news_receive_slot_74. */
struct MpNewsReceiveSlot74Part {
    /* 0x000 */ u8 unk_00[0x1dc];
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ s32 unk_1E0;
};

/* Used by mp_news_receive_slot_74. */
struct MpNewsReceiveSlot74Service {
    /* 0x0000 */ u8 unk_00[0x2fd0];
    /* 0x2FD0 */ u8 unk_2FD0;
    /* 0x2FD1 */ u8 unk_2FD1[0x3];
    /* 0x2FD4 */ s32 unk_2FD4;
};

/* Used by mp_news_receive_slot_79. */
struct MpNewsReceiveSlot79Reply {
    /* 0x000 */ u8 unk_00[0x98];
    /* 0x098 */ s32 unk_98;
    /* 0x09C */ u8 unk_9C[0x124];
    /* 0x1C0 */ s32 unk_1C0;
};

/* Used by mp_player_lookup_initialize. */
struct MpPlayerLookupInitializeService {
    /* 0x000 */ u8 unk_00[0x14c];
    /* 0x14C */ s8 unk_14C;
    /* 0x14D */ u8 unk_14D[0x73];
    /* 0x1C0 */ s8 unk_1C0;
};

/* Used by mp_profile_editor_check_unlock. */
struct MpProfileEditorCheckUnlockScreen {
    /* 0x000 */ u8 unk_00[0x128];
    /* 0x128 */ void *selector;
    /* 0x12C */ u8 unk_12C[0x188];
    /* 0x2B4 */ s32 counter;
    /* 0x2B8 */ s32 counter2;
};

/* Used by mp_profiles_login. */
struct MpProfilesLoginScreen {
    /* 0x000 */ u8 unk_00[0x2b9];
    /* 0x2B9 */ u8 connected;
    /* 0x2BA */ u8 unk_2BA[0x7e];
    /* 0x338 */ s32 timer;
};

/* Used by mp_session_disconnect. */
struct MpSessionDisconnectState {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 error;
    /* 0x14 */ s32 first_error;
};

/* Used by mp_session_prepare. */
struct MpSessionPrepareState {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 error;
    /* 0x14 */ s32 first_error;
};

/* Used by mp_staging_check_clan. */
struct MpStagingCheckClanScreen {
    /* 0x000 */ u8 unk_00[0x2c4];
    /* 0x2C4 */ s32 delay;
    /* 0x2C8 */ u8 unk_2C8[0x4];
    /* 0x2CC */ s32 unk_2CC;
};

/* Used by mp_staging_update_ready. */
struct MpStagingUpdateReadyController {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ u8 unk_60;
    /* 0x061 */ u8 unk_61[0x163];
    /* 0x1C4 */ s32 unk_1C4;
    /* 0x1C8 */ u8 unk_1C8[0x390];
    /* 0x558 */ u8 unk_558;
};

/* Used by mp_staging_update_skill. */
struct MpStagingUpdateSkillNetwork {
    /* 0x000 */ u8 unk_00[0x168];
    /* 0x168 */ u8 unk_168;
    /* 0x169 */ u8 unk_169[0x48b];
    /* 0x5F4 */ s32 unk_5F4;
};

/* Used by mp_stats_refresh_players. */
struct MpStatsRefreshPlayersBuddies {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[0x3];
    /* 0x04 */ s32 count;
    /* 0x08 */ void *unk_08;
};

/* Used by mp_stats_refresh_players. */
struct MpStatsRefreshPlayersRank {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s32 rank;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
};

/* Used by mp_ladder_request_page, mp_ladder_retry and 1 more. */
struct MpStatsRefreshPlayersStats {
    /* 0x00 */ u8 ladder;
    /* 0x01 */ u8 unk_01[0x3];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[0x3];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x48];
    /* 0x5C */ s32 stat_id;
    /* 0x60 */ s32 ladder_type;
    /* 0x64 */ s32 limit;
};

/* Used by mp_widget_get_scale. */
struct MpWidgetGetScaleWidget {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
};

/* Used by mp_widget_set_position. */
struct MpWidgetSetPositionWidget {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
};

/* Used by mp_widget_set_scale. */
struct MpWidgetSetScaleWidget {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ f32 scale_x;
    /* 0x5C */ f32 scale_y;
};

/* Used by ssl3_check_renegotiation. */
struct Ssl3CheckRenegotiationSsl {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x20];
    /* 0x54 */ void *unk_54;
};

/* Used by ssl3_check_renegotiation. */
struct Ssl3CheckRenegotiationState {
    /* 0x00 */ u8 unk_00[0x8c];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 unk_90[0x14];
    /* 0xA4 */ s32 unk_A4;
};

/* Used by ssl3_generate_master_secret. */
struct Ssl3GenerateMasterSecretSsl {
    /* 0x000 */ u8 unk_00[0x54];
    /* 0x054 */ void *unk_54;
    /* 0x058 */ u8 unk_58[0x84];
    /* 0x0DC */ void *unk_DC;
    /* 0x0E0 */ u8 unk_E0[0x48];
    /* 0x128 */ void *ctx;
};

/* Used by ssl3_handshake_mac. */
struct Ssl3HandshakeMacConnection {
    /* 0x000 */ u8 unk_00[0xb0];
    /* 0x0B0 */ void *unk_B0;
    /* 0x0B4 */ u8 unk_B4[0x74];
    /* 0x128 */ void *ctx;
};

/* Used by ssl_set_message_callback. */
struct SslSetMessageCallbackSsl {
    /* 0x00 */ u8 unk_00[0xc4];
    /* 0xC4 */ s32 callback;
    /* 0xC8 */ s32 unk_C8;
};

/* Used by X509_LOOKUP_ctrl and X509_LOOKUP_shutdown. */
struct X509LOOKUPShutdownCtx {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 table;
    /* 0x08 */ void *unk_08;
};

/* Used by X509_STORE_add_lookup. */
struct X509STOREAddLookup {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ void *stack;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ void *store;
};

/* Used by evp_cipher_ctx_effective_bits and evp_cipher_ctx_key_length. */
struct EvpCipherCtxEffectiveBitsCtx {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 length;
    /* 0x0C */ u8 unk_0C[0x74];
    /* 0x80 */ s32 length2;
    /* 0x84 */ u8 unk_84[0x4];
    /* 0x88 */ long unk_88;
};

/* Used by mp_city_input. */
struct MpCityInputGames2 {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s32 world_id;
    /* 0x20 */ u8 unk_20[0x28];
    /* 0x48 */ s32 game_field;
};

/* Used by mp_city_input. */
struct MpCityInputRecord2 {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x28];
    /* 0x48 */ s32 unk_48;
};

/* Used by mp_city_refresh_players. */
struct MpCityRefreshPlayersGroup {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 total;
    /* 0x08 */ void *unk_08;
};

/* Used by mp_clan_answer_invite_reply, mp_clan_delete_message_reply and 2 more. */
struct MpClanAnswerInviteReplyClan {
    /* 0x00 */ u8 unk_00[0x74];
    /* 0x74 */ s8 unk_74;
    /* 0x75 */ u8 unk_75[0x3];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 unk_7C[0x10];
    /* 0x8C */ s8 unk_8C;
    /* 0x8D */ u8 unk_8D[0x3];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ u8 unk_94[0x18];
    /* 0xAC */ s8 unk_AC;
    /* 0xAD */ u8 unk_AD[0x3];
    /* 0xB0 */ s32 unk_B0;
    /* 0xB4 */ u8 unk_B4[0x8];
    /* 0xBC */ s8 unk_BC;
    /* 0xBD */ u8 unk_BD[0x3];
    /* 0xC0 */ s32 unk_C0;
};

/* Used by mp_clan_invites_input and mp_stats_refresh_players. */
struct MpClanInvitesInputMpLobbyServices {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ void *buddies;
    /* 0x38 */ u8 unk_38[0xc];
    /* 0x44 */ void *stats;
    /* 0x48 */ s32 unk_48;
};

/* Used by mp_city_input, mp_city_select_input and 7 more. */
struct MpClanMessageScreenCheckStateMpMenuManager {
    /* 0x000 */ u8 unk_00[0x94];
    /* 0x094 */ void *menu;
    /* 0x098 */ u8 unk_98[0x8];
    /* 0x0A0 */ void *menu2;
    /* 0x0A4 */ u8 unk_A4[0x2c];
    /* 0x0D0 */ void *screen;
    /* 0x0D4 */ u8 unk_D4[0x1b0];
    /* 0x284 */ s32 unk_284;
};

/* Used by mp_controls_bind and mp_controls_refresh_diagram. */
struct MpControlsBindScreen {
    /* 0x000 */ u8 unk_00[0x12C];
    /* 0x12C */ u8 unk_12C[0x17C];
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ u8 unk_2AC[0x1c];
    /* 0x2C8 */ s32 profile;
};

/* Used by mp_ignore_add_reply. */
struct MpIgnoreAddReplyList {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ u8 unk_15[0x3];
    /* 0x18 */ s32 unk_18;
};

/* Used by mp_menu_notice_handler and mp_staging_refresh_match. */
struct MpMenuNoticeHandlerD001E1FD0Sda {
    /* 0x00 */ u8 unk_00[0x3c];
    /* 0x3C */ void *unk_3C;
    /* 0x40 */ u8 unk_40[0x14];
    /* 0x54 */ s32 news;
};

/* Used by mp_city_check_membership, mp_city_choose_channel and 26 more. */
struct MpNewsChatReplyMpLobbyContext {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0xc];
    /* 0x30 */ void *unk_30;
    /* 0x34 */ void *buddies;
    /* 0x38 */ void *clan;
    /* 0x3C */ void *game;
    /* 0x40 */ void *unk_40;
    /* 0x44 */ void *ladder;
    /* 0x48 */ void *service;
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ void *session_key;
    /* 0x54 */ void *news;
    /* 0x58 */ u8 unk_58[0x18];
    /* 0x70 */ void *games;
};

/* Used by mp_news_chat_reply and mp_news_security_reply. */
struct MpNewsChatReplyNews {
    /* 0x0000 */ u8 unk_00[0x2f54];
    /* 0x2F54 */ s8 unk_2F54;
    /* 0x2F55 */ u8 unk_2F55[0x3];
    /* 0x2F58 */ s32 unk_2F58;
};

/* Used by camera_volume_reframe_update, mp_profile_editor_check_unlock and 1 more. */
struct MpProfileEditorEditMpActivePad {
    /* 0x000 */ u8 unk_00[0x1a0];
    /* 0x1A0 */ u32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[0x20];
    /* 0x1C4 */ u32 unk_1C4;
};

/* Used by mp_profile_editor_transfer. */
struct MpProfileEditorTransferRecord {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ void *unk_60;
    /* 0x64 */ void *unk_64;
    /* 0x68 */ u8 unk_68[0x20];
    /* 0x88 */ void *unk_88;
    /* 0x8C */ void *unk_8C;
    /* 0x90 */ u8 unk_90[0x18];
    /* 0xA8 */ void *unk_A8;
    /* 0xAC */ void *unk_AC;
    /* 0xB0 */ u8 unk_B0[0x8];
    /* 0xB8 */ void *unk_B8;
    /* 0xBC */ u8 unk_BC[0x8];
    /* 0xC4 */ void *unk_C4;
};

/* Used by mp_session_open_session. */
struct MpSessionOpenSessionBuf {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by mp_session_open_session. */
struct MpSessionOpenSessionMessage {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by mp_split_setup_init. */
struct MpSplitSetupScreen {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ void *unk_60;
    /* 0x064 */ u8 unk_64[0xb0];
    /* 0x114 */ void *widget;
};

/* Used by mp_stats_refresh_players. */
struct MpStatsRefreshPlayersRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 account_id;
    /* 0x28 */ u8 unk_28[0x10];
};

/* Used by script_vm_reset. */
struct ScriptVmResetArg0 {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ u8 unk_08[0x28];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x14];
    /* 0x48 */ u8 unk_48[0x88];
    /* 0xD0 */ s32 unk_D0;
};

/* Used by ssl3_check_renegotiation. */
struct Ssl3CheckRenegotiationRecord {
    /* 0x000 */ u8 unk_00[0x114];
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ s32 counter;
    /* 0x11C */ s32 counter2;
};

/* Used by ssl3_cleanup_key_block. */
struct Ssl3CleanupKeyBlockRecord {
    /* 0x000 */ u8 unk_00[0x184];
    /* 0x184 */ u32 unk_184;
    /* 0x188 */ void *unk_188;
};

/* Used by ssl3_cleanup_key_block, ssl3_enc and 1 more. */
struct Ssl3CleanupKeyBlockSsl {
    /* 0x00 */ u8 unk_00[0x54];
    /* 0x54 */ void *unk_54;
    /* 0x58 */ u8 unk_58[0x18];
    /* 0x70 */ void *ctx;
    /* 0x74 */ u8 unk_74[0x8];
    /* 0x7C */ void *ctx2;
    /* 0x80 */ u8 unk_80[0x30];
    /* 0xB0 */ void *unk_B0;
};

/* Used by ssl3_generate_master_secret. */
struct Ssl3GenerateMasterSecretRecord {
    /* 0x000 */ u8 unk_00[0x104];
    /* 0x104 */ void *unk_104;
    /* 0x108 */ void *unk_108;
};

/* Used by ssl3_send_cert_verify. */
struct Ssl3SendCertVerifyRecord {
    /* 0x00 */ u8 unk_00[0xf8];
    /* 0xF8 */ s32 unk_F8;
    /* 0xFC */ s32 unk_FC;
};

/* Used by ssl3_setup_key_block. */
struct Ssl3SetupKeyBlockRecord {
    /* 0x000 */ u8 unk_00[0x184];
    /* 0x184 */ s32 length;
    /* 0x188 */ void *unk_188;
    /* 0x18C */ void *unk_18C;
    /* 0x190 */ void *unk_190;
};

/* Used by ssl_get_default_timeout, ssl_get_rbio and 2 more. */
struct SslGetDefaultTimeoutSsl {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ void *unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0xa4];
    /* 0xB8 */ s32 unk_B8;
};

/* Used by tls1_cert_verify_mac, tls1_final_finish_mac and 1 more. */
struct Tls1CertVerifyMacSsl {
    /* 0x000 */ u8 unk_00[0x54];
    /* 0x054 */ void *unk_54;
    /* 0x058 */ u8 unk_58[0x14];
    /* 0x06C */ void *hmac;
    /* 0x070 */ u8 unk_70[0x8];
    /* 0x078 */ void *hmac2;
    /* 0x07C */ u8 unk_7C[0x34];
    /* 0x0B0 */ void *unk_B0;
    /* 0x0B4 */ u8 unk_B4[0x28];
    /* 0x0DC */ void *unk_DC;
    /* 0x0E0 */ u8 unk_E0[0x48];
    /* 0x128 */ void *ctx;
};

/* Used by tls1_final_finish_mac. */
struct Tls1FinalFinishMacRecord {
    /* 0x000 */ u8 unk_00[0x104];
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ s32 sha;
};

/* Used by widget_get_color, widget_get_position and 1 more. */
struct WidgetGetColorObj {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x4];
    /* 0x0C */ s32 unk_0C;
};

/* Used by x509_get_not_after, x509_get_not_before and 1 more. */
struct X509GetNotAfterCertificate {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ void *unk_08;
};

/* Used by mp_stats_enable_rows, mp_stats_fill_column and 2 more. */
struct MpStatsEnableRowsVtable {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ s32 unk_24;
};

#endif
