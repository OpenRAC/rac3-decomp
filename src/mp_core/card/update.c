#include "common.h"
#include "structs/mp_core_records.h"
#include "structs/globals_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_update_memory_cards(void);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_00288C80);

/* localdecomp:start mp_card_screen_hook_stub */
/*
 * Return without updating the card screen. The dialog loop calls this hook while handling
 * responses.
 */
void mp_card_screen_hook_stub(void) {
}
/* localdecomp:end mp_card_screen_hook_stub */

/* localdecomp:start mp_update_memory_cards */
/*
 * Needs @ps2as: retail builds D_2412DC's address with lui/addiu although gcc treats the sized word
 * as small data (Ps2EeAs learns the size only at the end of the file), which keeps it one insn
 * until reload and gives the 0x258 chain $v0 in state 23. In a run of independent zero stores
 * sched1 emits the last first, so the source order is state, cur, busy (and sub before index in
 * states 32 and 34).
 */
extern struct { u8 pad[0x64C]; s32 baseSector; s32 pad650[4]; s32 templateSector; s32 templateSectors; } mp_disc_directory_short;
extern s32 mp_card_scratch_buffer();
extern void mp_invalidate_card_caches(void);
extern u8 mp_save_header_bindings[], mp_save_entry_bindings[];
typedef struct {
    /* 0x00 */ s32 port;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 type;
    /* 0x0C */ s32 free;
    /* 0x10 */ s32 result;
    /* 0x14 */ s32 formatted;
    /* 0x18 */ s16 selectedSlot;
    /* 0x1A */ s16 scanSlot;
    /* 0x1C */ s32 unlockCount;
    /* 0x20 */ s32 reclaimable;
    /* 0x24 */ s32 recordErrors;
    /* 0x28 */ s32 headerBytes;
    /* 0x2C */ s32 entryBytes;
    /* 0x30 */ s32 slot0;
    /* 0x34 */ u8 unk_34[0x18];
    /* 0x4C */ s32 slot1;
    /* 0x50 */ u8 unk_50[0x18];
    /* 0x68 */ s32 slot2;
    /* 0x6C */ u8 unk_6C[0x18];
    /* 0x84 */ s32 slot3;
    /* 0x88 */ u8 unk_88[0x18];
} CardInfo;
typedef struct {
    CardInfo cards[2];
    s32 command, commandResult, selectedCard, activeCard, recordIndex, busy, file, state, step, request, requestCard, error, errorCard, buffer, transferBytes, saveEnabled, probeCard, pollFrames, clustersUsed;
} CardWorker;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 size;
    /* 0x14 */ u8 unk_14[0xC];
    /* 0x20 */ u8 name[0x20];
} CardDirectoryEntry;
typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 size;
    /* 0x08 */ u8 payload[0x40];
} SaveRecord;
extern CardWorker mp_memcard_block_short;
extern struct MpCardUnlockState mp_card_unlock_state;
extern CardDirectoryEntry mp_card_directory_entries[];
extern u8 mp_card_entry_name[];
extern char mp_card_directory_short[], mp_card_search_path_short[], mp_card_icon_info_path_short[], mp_icon_metadata_filename[], mp_card_icon_path_short[], mp_icon_image_filename[], mp_card_padding_path_short[];
extern char mp_padding_filename[], mp_card_settings_path_short[], mp_settings_filename[], mp_card_slot_path_format_short[];
extern u32 mp_current_level_short;
extern char mp_card_slot_prefix[], mp_card_slot_suffix[], mp_card_entry_path_format[], mp_unlock_scan_first_format_0[], mp_unlock_scan_first_format_1[], mp_unlock_scan_first_format_2[];
extern char mp_unlock_scan_second_format_0[], mp_unlock_scan_second_format_1[], mp_unlock_scan_second_format_2[], mp_unlock_scan_second_format_3[];
__asm__(".extern mp_settings_bindings, 4");
extern s32 mp_settings_bindings;
extern s16 mp_disc_read_state[];
extern u8 mp_card_io_buffer_short[], mp_unlock_record_buffer[], mp_card_record_buffer[];
extern s32 sce_mc_sync(s32, s32 *, s32 *);
extern s32 mp_sce_mc_get_info(s32, s32, s32 *, s32 *, s32 *);
extern s32 sce_mc_format(s32, s32);
extern s32 sce_mc_unformat(s32, s32);
extern s32 sce_mc_get_dir(s32, s32, char *, s32, s32, void *);
extern s32 func_0011D534(s32, s32, s32);
extern s32 func_001205B0(u8 *, char *);
extern s32 func_00120B70(u8 *, char *, s32);
extern void func_001206F4();
extern s32 func_00120048();
extern s32 sce_mc_open(s32, s32, char *, s32);
extern s32 sce_mc_read(s32, void *, s32);
extern s32 sce_mc_write(s32, void *, s32);
extern s32 sce_mc_close(s32);
extern s32 mp_sce_mc_mkdir(s32, s32, char *);
extern s32 sce_mc_delete(s32, s32, char *);
extern s32 sce_mc_seek(s32, s32, s32);
extern s32 mp_start_disc_read(s32, s32, s32);
extern s32 mp_pack_save_block();
extern s32 mp_validate_save_block();
extern void mp_read_slot_summary();
extern s32 mp_unpack_save_block();

/*
 * Poll one outstanding card command or advance the card worker. Probe both ports, dispatch queued
 * requests and report file, format and save errors to the dialog.
 */
void mp_update_memory_cards(void) {
    s32 slotsOrPath[4];
    char path[0x40];
    s32 headerSize;

    /* Busy frames poll the last command. Its result is consumed on a later frame. */
    if (mp_memcard_block_short.busy != 0) {
        mp_memcard_block_short.busy = sce_mc_sync(1, &mp_memcard_block_short.command, &mp_memcard_block_short.commandResult) == 0;
        return;
    }
    mp_memcard_block_short.busy = 1;
    switch (mp_memcard_block_short.state) {
    case 0:
        if ((u32)mp_memcard_block_short.probeCard >= 2) mp_memcard_block_short.probeCard = 0;
        if (mp_sce_mc_get_info(mp_memcard_block_short.cards[mp_memcard_block_short.probeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.probeCard].slot, &mp_memcard_block_short.cards[mp_memcard_block_short.probeCard].type, &mp_memcard_block_short.cards[mp_memcard_block_short.probeCard].free, &mp_memcard_block_short.cards[mp_memcard_block_short.probeCard].formatted) == 0) mp_memcard_block_short.state = 1;
        break;
    case 1:
        if (mp_memcard_block_short.commandResult != 0) {
            mp_memcard_block_short.cards[mp_memcard_block_short.probeCard].selectedSlot = -4;
            mp_memcard_block_short.cards[mp_memcard_block_short.probeCard].result = mp_memcard_block_short.commandResult;
            mp_memcard_block_short.cards[mp_memcard_block_short.probeCard].recordErrors = -1;
            mp_memcard_block_short.cards[mp_memcard_block_short.probeCard].reclaimable = 0;
            mp_memcard_block_short.cards[mp_memcard_block_short.probeCard].slot0 = -1;
            mp_memcard_block_short.cards[mp_memcard_block_short.probeCard].slot1 = -1;
            mp_memcard_block_short.cards[mp_memcard_block_short.probeCard].slot2 = -1;
            mp_memcard_block_short.cards[mp_memcard_block_short.probeCard].slot3 = -1;
            mp_memcard_block_short.cards[mp_memcard_block_short.probeCard].unlockCount = 0;
        }
        mp_memcard_block_short.probeCard++;
        if (mp_memcard_block_short.requestCard < mp_memcard_block_short.probeCard && mp_memcard_block_short.request >= 0) {
            mp_memcard_block_short.state = 2;
            if (mp_memcard_block_short.requestCard >= 0) {
                if (mp_memcard_block_short.cards[mp_memcard_block_short.requestCard].result == 0 || mp_memcard_block_short.request == 0x18) {
                    mp_memcard_block_short.activeCard = mp_memcard_block_short.requestCard;
                    mp_memcard_block_short.state = mp_memcard_block_short.request;
                    mp_memcard_block_short.error = 0;
                } else {
                    mp_memcard_block_short.error = 0x271A;
                }
            } else {
                mp_memcard_block_short.error = 0x271A;
            }
            mp_memcard_block_short.request = -1;
            mp_memcard_block_short.requestCard = -1;
        } else {
            if (mp_memcard_block_short.probeCard < 2) mp_memcard_block_short.state = 0; else mp_memcard_block_short.state = 2;
            mp_memcard_block_short.busy = 0;
        }
        break;
    /* Idle. A queued request or eleven idle frames restart the port scan. */
    case 2:
        mp_memcard_block_short.pollFrames++;
        if (mp_memcard_block_short.request >= 0 || mp_memcard_block_short.pollFrames > 10) {
            mp_memcard_block_short.pollFrames = 0;
            mp_memcard_block_short.probeCard = 0;
            mp_memcard_block_short.state = 0;
        }
        mp_memcard_block_short.busy = 0;
        break;
    case 3:
        if (mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].formatted == 0) {
            if (sce_mc_format(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot) == 0) mp_memcard_block_short.state = 4;
        } else {
            mp_memcard_block_short.busy = 0;
            mp_memcard_block_short.state = 2;
        }
        break;
    case 4:
        if (mp_memcard_block_short.commandResult != 0) {
            mp_memcard_block_short.error = 1;
            mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        }
        mp_memcard_block_short.state = 0;
        mp_memcard_block_short.activeCard = 0;
        mp_memcard_block_short.busy = 0;
        break;
    case 5:
        if (mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].formatted == 0) {
            if (sce_mc_unformat(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot) == 0) mp_memcard_block_short.state = 6;
        } else {
            mp_memcard_block_short.busy = 0;
            mp_memcard_block_short.state = 2;
        }
        break;
    case 6:
        if (mp_memcard_block_short.commandResult != 0) {
            mp_memcard_block_short.error = 2;
            mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        }
        mp_memcard_block_short.state = 0;
        mp_memcard_block_short.activeCard = 0;
        mp_memcard_block_short.busy = 0;
        break;
    /* List the save directory and check all four numbered slots. */
    case 7:
        if (sce_mc_get_dir(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot, mp_card_search_path_short, 0, 0xB, mp_card_directory_entries) == 0) {
            mp_memcard_block_short.step = 0;
            mp_memcard_block_short.state = 8;
        }
        break;
    case 8:
        switch (mp_memcard_block_short.step) {
        case 0:
            if (mp_memcard_block_short.commandResult > 0) {
                s32 index, clusters, hasIconInfo, hasIcon, hasPadding, hasSettings, slotOrBytes, withDirectory;
                hasIconInfo = 0;
                func_0011D534((s32)slotsOrPath, 0, 0x10);
                hasIcon = 0;
                hasPadding = 0;
                hasSettings = 0;
                index = 0;
                clusters = 0;
                for (; index < mp_memcard_block_short.commandResult; index++) {
                    CardDirectoryEntry *entry = &mp_card_directory_entries[index];
                    clusters += (u32)(entry->size + 0x3FF) >> 10;
                    if (func_001205B0(mp_card_directory_entries[index].name, mp_icon_metadata_filename) == 0) hasIconInfo = 1;
                    if (func_001205B0(mp_card_directory_entries[index].name, mp_icon_image_filename) == 0) hasIcon = 1;
                    if (func_001205B0(mp_card_directory_entries[index].name, mp_padding_filename) == 0) hasPadding = 1;
                    if (func_001205B0(mp_card_directory_entries[index].name, mp_settings_filename) == 0) hasSettings = 1;
                    if (func_00120B70(mp_card_directory_entries[index].name, mp_card_slot_prefix, 4) == 0 && func_00120B70(mp_card_directory_entries[index].name + 5, mp_card_slot_suffix, 4) == 0) {
                        slotOrBytes = entry->name[4] - '0';
                        if (slotOrBytes >= 0) {
                            if (slotOrBytes < 4) slotsOrPath[slotOrBytes] = 1;
                        }
                    }
                }
                withDirectory = clusters + 1;
                clusters = withDirectory + (mp_memcard_block_short.commandResult + 1) / 2;
                /* Allow a one-cluster difference in the 600-cluster directory budget. */
                if ((clusters == 0x257 || clusters == 0x258) && mp_memcard_block_short.commandResult == 10 && hasIconInfo && hasIcon && hasPadding && hasSettings
                    && slotsOrPath[0] && slotsOrPath[1] && slotsOrPath[2] && slotsOrPath[3]) {
                    mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].reclaimable = 0;
                    mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot = -1;
                    mp_memcard_block_short.step = 1;
                    mp_memcard_block_short.busy = 0;
                    break;
                }
                mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].reclaimable = clusters;
                mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot = -2;
            } else {
                mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot = -2;
                if (mp_memcard_block_short.commandResult == -2) {
                    mp_memcard_block_short.error = 3;
                    mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                } else if (mp_memcard_block_short.commandResult >= 0) {
                    mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot = -2;
                } else if (mp_memcard_block_short.commandResult != -4) {
                    mp_memcard_block_short.error = 4;
                    mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                }
            }
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        case 1:
            func_00120048(path, mp_card_slot_path_format_short, 0);
            if (sce_mc_open(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot, path, 1) == 0) mp_memcard_block_short.step++;
            break;
        case 2:
            if (mp_memcard_block_short.commandResult >= 0) {
                mp_memcard_block_short.file = mp_memcard_block_short.commandResult;
                mp_memcard_block_short.step = 3;
            } else {
                mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot = -2;
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                if (mp_memcard_block_short.commandResult == -7) mp_memcard_block_short.error = 0x2710;
                else if (mp_memcard_block_short.commandResult == -5) mp_memcard_block_short.error = 0x2711;
                else if (mp_memcard_block_short.commandResult == -4) mp_memcard_block_short.error = 0x2712;
                else if (mp_memcard_block_short.commandResult == -3) mp_memcard_block_short.error = 0x2713;
                else if (mp_memcard_block_short.commandResult == -2) mp_memcard_block_short.error = 3;
                else mp_memcard_block_short.error = 4;
                mp_memcard_block_short.state = 0;
                mp_memcard_block_short.activeCard = 0;
            }
            mp_memcard_block_short.busy = 0;
            break;
        case 3:
            mp_memcard_block_short.transferBytes = 8;
            if (sce_mc_read(mp_memcard_block_short.file, &mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].headerBytes, 8) == 0) mp_memcard_block_short.step = 4;
            break;
        case 4:
            if (mp_memcard_block_short.commandResult == mp_memcard_block_short.transferBytes) {
                mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].recordErrors = 0;
                if (mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].headerBytes != mp_save_block_size(mp_save_header_bindings)) mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].recordErrors++;
                if (mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].entryBytes != mp_save_block_size(mp_save_entry_bindings)) mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].recordErrors++;
                mp_memcard_block_short.busy = 0;
                mp_memcard_block_short.step = 5;
            } else {
                mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot = -2;
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                if (mp_memcard_block_short.commandResult >= 0) {
                    mp_memcard_block_short.error = 0x2716;
                    if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                        mp_memcard_block_short.state = 0;
                        mp_memcard_block_short.activeCard = 0;
                        mp_memcard_block_short.busy = 0;
                    }
                } else {
                    if (mp_memcard_block_short.commandResult == -5) mp_memcard_block_short.error = 0x2711;
                    else if (mp_memcard_block_short.commandResult == -4) mp_memcard_block_short.error = 0x2714;
                    else if (mp_memcard_block_short.commandResult == -3) mp_memcard_block_short.error = 0x2715;
                    else if (mp_memcard_block_short.commandResult == -2) mp_memcard_block_short.error = 3;
                    else mp_memcard_block_short.error = 4;
                    mp_memcard_block_short.state = 0;
                    mp_memcard_block_short.activeCard = 0;
                    mp_memcard_block_short.busy = 0;
                }
            }
            break;
        case 5:
            if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                mp_memcard_block_short.busy = 0;
                mp_memcard_block_short.state = 0x15;
            }
            break;
        }
        break;
    case 9:
        mp_memcard_block_short.state = 10;
        /* Reserve directory overhead before adding the rounded file sizes. */
        mp_memcard_block_short.clustersUsed = 6;
        mp_memcard_block_short.step = 0;
        mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot = 0;
    case 10:
        switch (mp_memcard_block_short.step) {
        case 0:
            if (mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].free + mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].reclaimable >= 0x258) {
                mp_memcard_block_short.step = 1;
            } else {
                mp_memcard_block_short.error = 7;
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                mp_memcard_block_short.state = 0;
                mp_memcard_block_short.activeCard = 0;
            }
            mp_memcard_block_short.busy = 0;
            break;
        case 1:
            if (mp_sce_mc_mkdir(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot, mp_card_directory_short) == 0) mp_memcard_block_short.step = 2;
            break;
        case 2:
            if (mp_memcard_block_short.commandResult == 0 || mp_memcard_block_short.commandResult == -4) {
                mp_memcard_block_short.step = 3;
            } else {
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                if (mp_memcard_block_short.commandResult == -3) mp_memcard_block_short.error = 7;
                else if (mp_memcard_block_short.commandResult == -2) mp_memcard_block_short.error = 6;
                else mp_memcard_block_short.error = 0xD;
                mp_memcard_block_short.state = 0;
                mp_memcard_block_short.activeCard = 0;
                mp_memcard_block_short.busy = 0;
            }
            break;
        case 3: {
            struct MpUpdateMemoryRecord *templateData;
            ((s32 (*)())mp_card_scratch_buffer)(mp_disc_directory_short.templateSectors << 11, &templateData);
            ((void (*)(s32, s32, s32))mp_start_disc_read)((s32)templateData, mp_disc_directory_short.templateSector + mp_disc_directory_short.baseSector, mp_disc_directory_short.templateSectors);
            mp_memcard_block_short.step = 4;
            mp_memcard_block_short.busy = 0;
            break;
        }
        case 4:
            if (mp_disc_read_state[0] == 0) mp_memcard_block_short.step = 5;
            mp_memcard_block_short.busy = 0;
            break;
        case 5: case 9: case 13: case 17: case 22:
            switch (mp_memcard_block_short.step) {
            case 5: func_001206F4(slotsOrPath, mp_card_icon_info_path_short); break;
            case 9: func_001206F4(slotsOrPath, mp_card_icon_path_short); break;
            case 22: func_001206F4(slotsOrPath, mp_card_padding_path_short); break;
            case 13: func_001206F4(slotsOrPath, mp_card_settings_path_short); break;
            case 17: func_00120048(slotsOrPath, mp_card_slot_path_format_short, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot); break;
            }
            if (sce_mc_open(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot, (char *)slotsOrPath, 0x203) == 0) {
                mp_memcard_block_short.file = -1;
                mp_memcard_block_short.step++;
            }
            break;
        case 6: case 10: case 14: case 18: case 23:
            if (mp_memcard_block_short.commandResult >= 0) {
                struct MpUpdateMemoryRecord *templateData;
                if (mp_memcard_block_short.file < 0) mp_memcard_block_short.file = mp_memcard_block_short.commandResult;
                ((s32 (*)())mp_card_scratch_buffer)(mp_disc_directory_short.templateSectors << 11, &templateData);
                switch (mp_memcard_block_short.step) {
                case 6:
                    mp_memcard_block_short.transferBytes = 0x3C4;
                    mp_memcard_block_short.buffer = (s32)templateData + templateData->unk_00;
                    mp_memcard_block_short.clustersUsed++;
                    break;
                case 10:
                    mp_memcard_block_short.transferBytes = templateData->transfer_bytes;
                    mp_memcard_block_short.buffer = (s32)templateData + templateData->unk_08;
                    mp_memcard_block_short.clustersUsed += (mp_memcard_block_short.transferBytes + 0x3FF) >> 10;
                    break;
                case 23:
                    mp_memcard_block_short.transferBytes = (0x258 - mp_memcard_block_short.clustersUsed) << 10;
                    mp_memcard_block_short.buffer = (s32)&mp_current_level_short;
                    break;
                case 14: {
                    s32 slotOrBytes = mp_pack_save_block(mp_card_io_buffer_short, 0, &mp_settings_bindings);
                    mp_memcard_block_short.buffer = (s32)mp_card_io_buffer_short;
                    mp_memcard_block_short.transferBytes = slotOrBytes;
                    mp_memcard_block_short.clustersUsed += (mp_memcard_block_short.transferBytes + 0x3FF) >> 10;
                    break;
                }
                case 18: {
                    s32 slotOrBytes = mp_save_block_size(mp_save_header_bindings);
                    slotOrBytes += mp_save_block_size(mp_save_entry_bindings) * 0x25;
                    mp_memcard_block_short.transferBytes = slotOrBytes + 8;
                    mp_memcard_block_short.buffer = (s32)templateData + templateData->unk_10;
                    mp_memcard_block_short.clustersUsed += (mp_memcard_block_short.transferBytes + 0x3FF) >> 10;
                    break;
                }
                }
                if (sce_mc_write(mp_memcard_block_short.file, (void *)mp_memcard_block_short.buffer, mp_memcard_block_short.transferBytes) == 0) mp_memcard_block_short.step++;
            } else {
                mp_memcard_block_short.error = 0xA;
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                mp_memcard_block_short.state = 0;
                mp_memcard_block_short.activeCard = 0;
                mp_memcard_block_short.busy = 0;
            }
            break;
        case 7: case 11: case 15: case 19: case 24:
            if (mp_memcard_block_short.commandResult == mp_memcard_block_short.transferBytes) {
                if (sce_mc_close(mp_memcard_block_short.file) == 0) mp_memcard_block_short.step++;
            } else {
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                if (mp_memcard_block_short.commandResult >= 0) {
                    mp_memcard_block_short.error = 0xB;
                    if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                        mp_memcard_block_short.state = 0;
                        mp_memcard_block_short.activeCard = 0;
                        mp_memcard_block_short.busy = 0;
                    }
                } else {
                    if (mp_memcard_block_short.commandResult == -4) mp_memcard_block_short.error = 8;
                    else if (mp_memcard_block_short.commandResult == -3) mp_memcard_block_short.error = 7;
                    else if (mp_memcard_block_short.commandResult == -2) mp_memcard_block_short.error = 6;
                    else mp_memcard_block_short.error = 0xD;
                    mp_memcard_block_short.state = 0;
                    mp_memcard_block_short.activeCard = 0;
                    mp_memcard_block_short.busy = 0;
                }
            }
            break;
        case 8: case 12: case 16: case 20:
            if (mp_memcard_block_short.commandResult == 0) {
                mp_memcard_block_short.step++;
            } else {
                mp_memcard_block_short.error = 0xC;
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                mp_memcard_block_short.state = 0;
                mp_memcard_block_short.activeCard = 0;
            }
            mp_memcard_block_short.busy = 0;
            break;
        case 21:
            if (++mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot < 4) mp_memcard_block_short.step = 0x11;
            else mp_memcard_block_short.step++;
            mp_memcard_block_short.busy = 0;
            break;
        case 25:
            mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].headerBytes = mp_save_block_size(mp_save_header_bindings);
            mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].entryBytes = mp_save_block_size(mp_save_entry_bindings);
            mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot = -1;
            mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].recordErrors = 0;
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            break;
        }
        break;
    /* Delete each entry before deleting the directory itself. */
    case 11:
        mp_memcard_block_short.state = 12;
        mp_memcard_block_short.step = 0;
        mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot = -2;
    case 12:
        switch (mp_memcard_block_short.step) {
        case 0:
            if (sce_mc_get_dir(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot, mp_card_search_path_short, 0, 1, mp_card_directory_entries) == 0) mp_memcard_block_short.step = 1;
            break;
        case 1:
            if (mp_memcard_block_short.commandResult == 1) {
                func_00120048(slotsOrPath, mp_card_entry_path_format, mp_card_directory_short, mp_card_entry_name);
                if (sce_mc_delete(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot, (char *)slotsOrPath) == 0) mp_memcard_block_short.step = 2;
                break;
            }
            if (mp_memcard_block_short.commandResult == 0) {
                mp_memcard_block_short.step = 3;
            } else {
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                if (mp_memcard_block_short.commandResult == -5) mp_memcard_block_short.error = 0x10;
                else if (mp_memcard_block_short.commandResult == -4) mp_memcard_block_short.error = 0xF;
                else if (mp_memcard_block_short.commandResult == -2) mp_memcard_block_short.error = 0xE;
                else mp_memcard_block_short.error = 0x12;
                mp_memcard_block_short.state = 0;
                mp_memcard_block_short.activeCard = 0;
            }
            mp_memcard_block_short.busy = 0;
            break;
        case 2:
            if (sce_mc_get_dir(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot, mp_card_search_path_short, 1, 1, mp_card_directory_entries) == 0) mp_memcard_block_short.step = 1;
            break;
        case 3:
            if (sce_mc_delete(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot, mp_card_directory_short) == 0) mp_memcard_block_short.step = 4;
            break;
        case 4:
            if (mp_memcard_block_short.commandResult != 0) {
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                if (mp_memcard_block_short.commandResult == -6) mp_memcard_block_short.error = 0x11;
                else if (mp_memcard_block_short.commandResult == -5) mp_memcard_block_short.error = 0x10;
                else if (mp_memcard_block_short.commandResult == -4) mp_memcard_block_short.error = 0xF;
                else if (mp_memcard_block_short.commandResult == -2) mp_memcard_block_short.error = 0xE;
                else mp_memcard_block_short.error = 0x12;
            }
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        }
        break;
    /* Walk all four slots through the same reader used for one selected save. */
    case 21:
        mp_memcard_block_short.state = 0x16;
        mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].scanSlot = -1;
        mp_memcard_block_short.recordIndex = 0;
        break;
    case 22:
        mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].scanSlot++;
        if (mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].scanSlot < 4) {
            mp_memcard_block_short.step = 0;
            mp_memcard_block_short.state = 0x17;
        } else {
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
        }
        break;
    case 13:
        if (mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot < 0) {
            mp_memcard_block_short.error = 0x13;
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        }
        mp_memcard_block_short.recordIndex = 0;
        mp_memcard_block_short.step = 0;
        mp_memcard_block_short.state = 14;
    case 14:
    case 23:
        switch (mp_memcard_block_short.step) {
        case 0:
            if (mp_memcard_block_short.state == 0x17) func_00120048(slotsOrPath, mp_card_slot_path_format_short, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].scanSlot);
            else func_00120048(slotsOrPath, mp_card_slot_path_format_short, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot);
            if (sce_mc_open(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot, (char *)slotsOrPath, 1) == 0) mp_memcard_block_short.step++;
            break;
        case 1:
            if (mp_memcard_block_short.commandResult >= 0) {
                mp_memcard_block_short.file = mp_memcard_block_short.commandResult;
                mp_memcard_block_short.step = 2;
            } else {
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                if (mp_memcard_block_short.commandResult == -7) mp_memcard_block_short.error = 0x14;
                else if (mp_memcard_block_short.commandResult == -5) mp_memcard_block_short.error = 0x15;
                else if (mp_memcard_block_short.commandResult == -4) mp_memcard_block_short.error = 0x16;
                else if (mp_memcard_block_short.commandResult == -3) mp_memcard_block_short.error = 0x17;
                else if (mp_memcard_block_short.commandResult == -2) mp_memcard_block_short.error = 0x18;
                else mp_memcard_block_short.error = 0x1C;
                mp_memcard_block_short.state = 0;
                mp_memcard_block_short.activeCard = 0;
            }
            mp_memcard_block_short.busy = 0;
            break;
        case 2:
            mp_memcard_block_short.transferBytes = 8;
            if (sce_mc_read(mp_memcard_block_short.file, &mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].headerBytes, 8) == 0) mp_memcard_block_short.step = 3;
            break;
        case 3:
            if (mp_memcard_block_short.commandResult == mp_memcard_block_short.transferBytes) {
                mp_memcard_block_short.busy = 0;
                mp_memcard_block_short.step = 4;
            } else {
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                if (mp_memcard_block_short.commandResult >= 0) {
                    mp_memcard_block_short.error = 0x1B;
                    if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                        mp_memcard_block_short.state = 0;
                        mp_memcard_block_short.activeCard = 0;
                        mp_memcard_block_short.busy = 0;
                    }
                } else {
                    if (mp_memcard_block_short.commandResult == -5) mp_memcard_block_short.error = 0x15;
                    else if (mp_memcard_block_short.commandResult == -4) mp_memcard_block_short.error = 0x19;
                    else if (mp_memcard_block_short.commandResult == -3) mp_memcard_block_short.error = 0x1A;
                    else if (mp_memcard_block_short.commandResult == -2) mp_memcard_block_short.error = 0x18;
                    else mp_memcard_block_short.error = 0x1C;
                    mp_memcard_block_short.state = 0;
                    mp_memcard_block_short.activeCard = 0;
                    mp_memcard_block_short.busy = 0;
                }
            }
            break;
        case 4:
            mp_memcard_block_short.transferBytes = mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].headerBytes;
            if (sce_mc_read(mp_memcard_block_short.file, mp_card_io_buffer_short, mp_memcard_block_short.transferBytes) == 0) mp_memcard_block_short.step = 5;
            break;
        case 5:
            if (mp_memcard_block_short.commandResult == mp_memcard_block_short.transferBytes) {
                if (mp_memcard_block_short.state == 0x17) {
                    mp_read_slot_summary(mp_card_io_buffer_short, mp_memcard_block_short.activeCard, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].scanSlot);
                    mp_memcard_block_short.step = 8;
                } else {
                    mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].recordErrors = ((s32 (*)())mp_unpack_save_block)(mp_card_io_buffer_short, mp_card_io_buffer_short + mp_memcard_block_short.commandResult, 0, mp_save_header_bindings);
                    mp_memcard_block_short.step = 6;
                }
                mp_memcard_block_short.busy = 0;
            } else {
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                if (mp_memcard_block_short.commandResult >= 0) {
                    mp_memcard_block_short.error = 0x1B;
                    if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                        mp_memcard_block_short.state = 0;
                        mp_memcard_block_short.activeCard = 0;
                        mp_memcard_block_short.busy = 0;
                    }
                } else {
                    if (mp_memcard_block_short.commandResult == -5) mp_memcard_block_short.error = 0x15;
                    else if (mp_memcard_block_short.commandResult == -4) mp_memcard_block_short.error = 0x19;
                    else if (mp_memcard_block_short.commandResult == -3) mp_memcard_block_short.error = 0x1A;
                    else if (mp_memcard_block_short.commandResult == -2) mp_memcard_block_short.error = 0x18;
                    else mp_memcard_block_short.error = 0x1C;
                    mp_memcard_block_short.state = 0;
                    mp_memcard_block_short.activeCard = 0;
                    mp_memcard_block_short.busy = 0;
                }
            }
            break;
        case 6:
            mp_memcard_block_short.transferBytes = mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].entryBytes;
            if (sce_mc_read(mp_memcard_block_short.file, mp_card_record_buffer, mp_memcard_block_short.transferBytes) == 0) mp_memcard_block_short.step = 7;
            break;
        case 7:
            if (mp_memcard_block_short.commandResult == mp_memcard_block_short.transferBytes) {
                mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].recordErrors += ((s32 (*)())mp_unpack_save_block)(mp_card_record_buffer, mp_card_record_buffer + mp_memcard_block_short.commandResult, mp_memcard_block_short.recordIndex, mp_save_entry_bindings);
                mp_memcard_block_short.recordIndex++;
                if (mp_memcard_block_short.recordIndex < 0x25) mp_memcard_block_short.step = 6;
                else mp_memcard_block_short.step = 8;
                mp_memcard_block_short.busy = 0;
            } else {
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                if (mp_memcard_block_short.commandResult >= 0) {
                    mp_memcard_block_short.error = 0x1B;
                    if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                        mp_memcard_block_short.state = 0;
                        mp_memcard_block_short.activeCard = 0;
                        mp_memcard_block_short.busy = 0;
                    }
                } else {
                    if (mp_memcard_block_short.commandResult == -5) mp_memcard_block_short.error = 0x15;
                    else if (mp_memcard_block_short.commandResult == -4) mp_memcard_block_short.error = 0x19;
                    else if (mp_memcard_block_short.commandResult == -3) mp_memcard_block_short.error = 0x1A;
                    else if (mp_memcard_block_short.commandResult == -2) mp_memcard_block_short.error = 0x18;
                    else mp_memcard_block_short.error = 0x1C;
                    mp_memcard_block_short.state = 0;
                    mp_memcard_block_short.activeCard = 0;
                    mp_memcard_block_short.busy = 0;
                }
            }
            break;
        case 8:
            if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                if (mp_memcard_block_short.state == 0x17) {
                    mp_memcard_block_short.busy = 0;
                    mp_memcard_block_short.state = 0x16;
                } else {
                    mp_invalidate_card_caches();
                    if (mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].recordErrors != 0) mp_memcard_block_short.error = 0x1C;
                    mp_memcard_block_short.state = 0;
                    mp_memcard_block_short.activeCard = 0;
                }
            }
            break;
        }
        break;
    case 15:
        if (mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].recordErrors != 0) {
            mp_memcard_block_short.error = 0x2717;
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        }
        if (mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot < 0) {
            mp_memcard_block_short.error = 0x1D;
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        }
        mp_memcard_block_short.step = 0;
        mp_memcard_block_short.state = 0x10;
    case 16:
        switch (mp_memcard_block_short.step) {
        case 0:
            func_00120048(slotsOrPath, mp_card_slot_path_format_short, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot);
            if (sce_mc_open(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot, (char *)slotsOrPath, 2) == 0) mp_memcard_block_short.step = 1;
            break;
        case 1:
            if (mp_memcard_block_short.commandResult >= 0) {
                mp_memcard_block_short.file = mp_memcard_block_short.commandResult;
                mp_memcard_block_short.step = 2;
            } else {
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                if (mp_memcard_block_short.commandResult == -7) mp_memcard_block_short.error = 0x1E;
                else if (mp_memcard_block_short.commandResult == -5) mp_memcard_block_short.error = 0x1F;
                else if (mp_memcard_block_short.commandResult == -4) mp_memcard_block_short.error = 0x20;
                else if (mp_memcard_block_short.commandResult == -3) mp_memcard_block_short.error = 0x21;
                else if (mp_memcard_block_short.commandResult == -2) mp_memcard_block_short.error = 0x22;
                else mp_memcard_block_short.error = 0x26;
                mp_memcard_block_short.state = 0;
                mp_memcard_block_short.activeCard = 0;
            }
            mp_memcard_block_short.busy = 0;
            break;
        case 2:
            if (sce_mc_seek(mp_memcard_block_short.file, 8, 0) == 0) mp_memcard_block_short.step = 3;
            break;
        case 3:
            if (mp_memcard_block_short.commandResult >= 0) {
                mp_memcard_block_short.step = 4;
            } else if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                mp_memcard_block_short.error = 0x26;
                mp_memcard_block_short.state = 0;
                mp_memcard_block_short.activeCard = 0;
                mp_memcard_block_short.busy = 0;
            }
            break;
        case 4:
            if (sce_mc_write(mp_memcard_block_short.file, mp_card_io_buffer_short, mp_save_block_size(mp_save_header_bindings)) == 0) mp_memcard_block_short.step = 5;
            break;
        case 5:
            if (mp_memcard_block_short.commandResult == mp_save_block_size(mp_save_header_bindings)) {
                mp_memcard_block_short.step = 6;
            } else {
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                if (mp_memcard_block_short.commandResult >= 0) {
                    mp_memcard_block_short.error = 0x25;
                    if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                        mp_memcard_block_short.state = 0;
                        mp_memcard_block_short.activeCard = 0;
                        mp_memcard_block_short.busy = 0;
                    }
                } else {
                    if (mp_memcard_block_short.commandResult == -5) mp_memcard_block_short.error = 0x1F;
                    else if (mp_memcard_block_short.commandResult == -4) mp_memcard_block_short.error = 0x23;
                    else if (mp_memcard_block_short.commandResult == -3) mp_memcard_block_short.error = 0x24;
                    else if (mp_memcard_block_short.commandResult == -2) mp_memcard_block_short.error = 0x22;
                    else mp_memcard_block_short.error = 0x26;
                    mp_memcard_block_short.state = 0;
                    mp_memcard_block_short.activeCard = 0;
                    mp_memcard_block_short.busy = 0;
                }
            }
            break;
        case 6:
            if (sce_mc_seek(mp_memcard_block_short.file, mp_memcard_block_short.cards[0].headerBytes + 8 + mp_memcard_block_short.recordIndex * mp_memcard_block_short.cards[0].entryBytes, 0) == 0) mp_memcard_block_short.step = 7;
            break;
        case 7:
            if (mp_memcard_block_short.commandResult == mp_memcard_block_short.cards[0].headerBytes + 8 + mp_memcard_block_short.recordIndex * mp_memcard_block_short.cards[0].entryBytes) {
                mp_memcard_block_short.step = 8;
            } else if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                mp_memcard_block_short.state = 0;
                mp_memcard_block_short.activeCard = 0;
                mp_memcard_block_short.busy = 0;
            }
            break;
        case 8:
            if (sce_mc_write(mp_memcard_block_short.file, mp_card_record_buffer, mp_save_block_size(mp_save_entry_bindings)) == 0) mp_memcard_block_short.step = 9;
            break;
        case 9:
            if (mp_memcard_block_short.commandResult == mp_save_block_size(mp_save_entry_bindings)) {
                mp_memcard_block_short.step = 0xA;
            } else {
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                if (mp_memcard_block_short.commandResult >= 0) {
                    mp_memcard_block_short.error = 0x25;
                    if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                        mp_memcard_block_short.state = 0;
                        mp_memcard_block_short.activeCard = 0;
                        mp_memcard_block_short.busy = 0;
                    }
                } else {
                    if (mp_memcard_block_short.commandResult == -5) mp_memcard_block_short.error = 0x1F;
                    else if (mp_memcard_block_short.commandResult == -4) mp_memcard_block_short.error = 0x23;
                    else if (mp_memcard_block_short.commandResult == -3) mp_memcard_block_short.error = 0x24;
                    else if (mp_memcard_block_short.commandResult == -2) mp_memcard_block_short.error = 0x18;
                    else mp_memcard_block_short.error = 0x1C;
                    mp_memcard_block_short.state = 0;
                    mp_memcard_block_short.activeCard = 0;
                    mp_memcard_block_short.busy = 0;
                }
            }
            break;
        case 10:
            if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                mp_memcard_block_short.state = 0;
                mp_memcard_block_short.activeCard = 0;
            }
            break;
        }
        break;
    case 17: {
        struct MpUpdateMemoryRecord *templateData;
        ((s32 (*)())mp_card_scratch_buffer)(mp_disc_directory_short.templateSectors << 11, &templateData);
        ((void (*)(s32, s32, s32))mp_start_disc_read)((s32)templateData, mp_disc_directory_short.templateSector + mp_disc_directory_short.baseSector, mp_disc_directory_short.templateSectors);
        mp_memcard_block_short.step = 0x12;
        mp_memcard_block_short.busy = 0;
        break;
    }
    case 18:
        if (mp_disc_read_state[0] == 0) {
            struct MpUpdateMemoryRecord *templateData;
            ((s32 (*)())mp_card_scratch_buffer)(mp_disc_directory_short.templateSectors << 11, &templateData);
            mp_memcard_block_short.step = 0x13;
            mp_memcard_block_short.buffer = (s32)templateData + templateData->unk_10;
        }
        mp_memcard_block_short.busy = 0;
        break;
    case 19:
        if (mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].recordErrors != 0) {
            mp_memcard_block_short.error = 0x2718;
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        }
        if (mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot < 0) {
            mp_memcard_block_short.error = 0x27;
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        }
        mp_memcard_block_short.recordIndex = 0;
        mp_memcard_block_short.step = 0;
        mp_memcard_block_short.state = 0x14;
    case 20:
        switch (mp_memcard_block_short.step) {
        case 0:
            func_00120048(slotsOrPath, mp_card_slot_path_format_short, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].selectedSlot);
            if (sce_mc_open(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot, (char *)slotsOrPath, 2) == 0) mp_memcard_block_short.step = 1;
            break;
        case 1:
            if (mp_memcard_block_short.commandResult >= 0) {
                mp_memcard_block_short.file = mp_memcard_block_short.commandResult;
                headerSize = mp_save_block_size(mp_save_header_bindings);
                headerSize += mp_save_block_size(mp_save_entry_bindings) * 0x25;
                mp_memcard_block_short.transferBytes = headerSize + 8;
                if (sce_mc_write(mp_memcard_block_short.file, (void *)mp_memcard_block_short.buffer, mp_memcard_block_short.transferBytes) == 0) mp_memcard_block_short.step = 2;
            } else {
                mp_memcard_block_short.error = 0x2B;
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                mp_memcard_block_short.state = 0;
                mp_memcard_block_short.activeCard = 0;
                mp_memcard_block_short.busy = 0;
            }
            break;
        case 2:
            if (mp_memcard_block_short.commandResult == mp_memcard_block_short.transferBytes) {
                if (sce_mc_close(mp_memcard_block_short.file) == 0) mp_memcard_block_short.step = 3;
            } else {
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
                if (mp_memcard_block_short.commandResult >= 0) {
                    mp_memcard_block_short.error = 0xB;
                    if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                        mp_memcard_block_short.state = 0;
                        mp_memcard_block_short.activeCard = 0;
                        mp_memcard_block_short.busy = 0;
                    }
                } else {
                    if (mp_memcard_block_short.commandResult == -4) mp_memcard_block_short.error = 0x28;
                    else if (mp_memcard_block_short.commandResult == -3) mp_memcard_block_short.error = 0x29;
                    else if (mp_memcard_block_short.commandResult == -2) mp_memcard_block_short.error = 0x2A;
                    else mp_memcard_block_short.error = 0x2D;
                    mp_memcard_block_short.state = 0;
                    mp_memcard_block_short.activeCard = 0;
                    mp_memcard_block_short.busy = 0;
                }
            }
            break;
        case 3:
            if (mp_memcard_block_short.commandResult != 0) {
                mp_memcard_block_short.error = 0x2C;
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
            }
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        }
        break;
    /* The multiplayer settings file has separate read and write requests, 32 and 34. */
    case 32:
        mp_memcard_block_short.state = 33;
        mp_memcard_block_short.step = 0;
        mp_memcard_block_short.recordIndex = 0;
    case 33:
        switch (mp_memcard_block_short.step) {
        case 0:
            if (sce_mc_open(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot, mp_card_settings_path_short, 1) == 0) {
                mp_memcard_block_short.step = 1;
            }
            break;
        case 1:
            if (mp_memcard_block_short.commandResult >= 0) {
                s32 slotOrBytes;

                mp_memcard_block_short.file = mp_memcard_block_short.commandResult;
                mp_memcard_block_short.buffer = (s32)mp_card_io_buffer_short;
                slotOrBytes = mp_save_block_size(&mp_settings_bindings);
                mp_memcard_block_short.transferBytes = slotOrBytes;
                if (sce_mc_read(mp_memcard_block_short.file, (void *)mp_memcard_block_short.buffer, slotOrBytes) == 0) {
                    mp_memcard_block_short.step = 2;
                }
                break;
            }
            mp_memcard_block_short.error = 0x2E;
            mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        case 2:
            if (mp_memcard_block_short.commandResult == mp_memcard_block_short.transferBytes) {
                if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                    mp_memcard_block_short.step = 3;
                }
                break;
            }
            mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
            if (mp_memcard_block_short.commandResult >= 0) {
                mp_memcard_block_short.error = 0x2F;
                if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                    mp_memcard_block_short.state = 0;
                    mp_memcard_block_short.activeCard = 0;
                    mp_memcard_block_short.busy = 0;
                }
                break;
            }
            if (mp_memcard_block_short.commandResult == -5) {
                mp_memcard_block_short.error = 0x30;
            } else if (mp_memcard_block_short.commandResult == -4) {
                mp_memcard_block_short.error = 0x31;
            } else if (mp_memcard_block_short.commandResult == -3) {
                mp_memcard_block_short.error = 0x32;
            } else if (mp_memcard_block_short.commandResult == -2) {
                mp_memcard_block_short.error = 0x33;
            } else {
                mp_memcard_block_short.error = 0x34;
            }
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        case 3:
            if (mp_memcard_block_short.commandResult != 0) {
                mp_memcard_block_short.error = 0x35;
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
            } else {
                mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].recordErrors = mp_unpack_save_block(mp_card_io_buffer_short, mp_card_io_buffer_short + mp_memcard_block_short.transferBytes, 0, &mp_settings_bindings);
            }
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        }
        break;

    case 34:
        mp_memcard_block_short.state = 35;
        mp_memcard_block_short.step = 0;
        mp_memcard_block_short.recordIndex = 0;
    case 35:
        switch (mp_memcard_block_short.step) {
        case 0:
            if (sce_mc_open(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot, mp_card_settings_path_short, 2) == 0) {
                mp_memcard_block_short.step = 1;
            }
            break;
        case 1:
            if (mp_memcard_block_short.commandResult >= 0) {
                s32 slotOrBytes;

                mp_memcard_block_short.file = mp_memcard_block_short.commandResult;
                slotOrBytes = mp_save_block_size(&mp_settings_bindings) + 8;
                mp_memcard_block_short.transferBytes = slotOrBytes;
                if (sce_mc_write(mp_memcard_block_short.file, (void *)mp_memcard_block_short.buffer, slotOrBytes) == 0) {
                    mp_memcard_block_short.step = 2;
                }
                break;
            }
            mp_memcard_block_short.error = 0x36;
            mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        case 2:
            if (mp_memcard_block_short.commandResult == mp_memcard_block_short.transferBytes) {
                if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                    mp_memcard_block_short.step = 3;
                }
                break;
            }
            mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
            if (mp_memcard_block_short.commandResult >= 0) {
                mp_memcard_block_short.error = 0x37;
                if (sce_mc_close(mp_memcard_block_short.file) == 0) {
                    mp_memcard_block_short.state = 0;
                    mp_memcard_block_short.activeCard = 0;
                    mp_memcard_block_short.busy = 0;
                }
                break;
            }
            if (mp_memcard_block_short.commandResult == -4) {
                mp_memcard_block_short.error = 0x38;
            } else if (mp_memcard_block_short.commandResult == -3) {
                mp_memcard_block_short.error = 0x39;
            } else if (mp_memcard_block_short.commandResult == -2) {
                mp_memcard_block_short.error = 0x3A;
            } else {
                mp_memcard_block_short.error = 0x3B;
            }
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        case 3:
            if (mp_memcard_block_short.commandResult != 0) {
                mp_memcard_block_short.error = 0x3C;
                mp_memcard_block_short.errorCard = mp_memcard_block_short.activeCard;
            }
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
            break;
        }
        break;
    /* Scan other save files for unlocks, five slots per filename pattern. */
    case 24:
        mp_memcard_block_short.state = 0x19;
        mp_memcard_block_short.step = 0;
        mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].unlockCount = 1;
    case 25: {
        s32 pattern = mp_memcard_block_short.step / 5;
        s32 slot = mp_memcard_block_short.step % 5;
        switch (pattern) {
        case 0: func_00120048(slotsOrPath, mp_unlock_scan_first_format_0, slot); break;
        case 1: func_00120048(slotsOrPath, mp_unlock_scan_first_format_1, slot); break;
        case 2: func_00120048(slotsOrPath, mp_unlock_scan_first_format_2, slot); break;
        case 3: *(u8 *)slotsOrPath = 0; break;
        }
        if (*(u8 *)slotsOrPath == 0) {
            mp_memcard_block_short.state = 0x1C;
            mp_memcard_block_short.busy = 0;
        } else if (sce_mc_open(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot, (char *)slotsOrPath, 1) == 0) {
            mp_memcard_block_short.state = 0x1A;
        }
        break;
    }
    case 26:
        if (mp_memcard_block_short.commandResult >= 0) {
            mp_memcard_block_short.file = mp_memcard_block_short.commandResult;
            if (sce_mc_read(mp_memcard_block_short.file, mp_card_io_buffer_short, 0x2800) == 0) mp_memcard_block_short.state = 0x1B;
        } else {
            mp_memcard_block_short.busy = 0;
            mp_memcard_block_short.state = 0x19;
            mp_memcard_block_short.step = (mp_memcard_block_short.step / 5 + 1) * 5;
        }
        break;
    case 27:
        if (mp_memcard_block_short.commandResult >= 0x2800) {
            SaveRecord *record;
            if (sce_mc_close(mp_memcard_block_short.file) != 0) return;
            if (mp_validate_save_block(mp_unlock_record_buffer) != 0) {
                record = (SaveRecord *)(mp_unlock_record_buffer + 8);
                while (record->type != -1) {
                    if (record->type == 10) {
                        mp_card_unlock_state.unlock_bits |= 0x40;
                        if (record->payload[0x1F] != 0) {
                            mp_card_unlock_state.unlock_bits |= 1;
                            mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].unlockCount++;
                        }
                        break;
                    }
                    record = (SaveRecord *)((u8 *)record + ((record->size + 3) / 4 * 4 + 8));
                }
            }
            mp_memcard_block_short.step++;
        } else {
            mp_memcard_block_short.step = (mp_memcard_block_short.step / 5 + 1) * 5;
        }
        mp_memcard_block_short.state = 0x19;
        mp_memcard_block_short.busy = 0;
        break;
    case 28:
        mp_memcard_block_short.state = 0x1D;
        mp_memcard_block_short.step = 0;
        mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].unlockCount++;
    case 29:
        switch (mp_memcard_block_short.step / 5) {
        case 0: func_00120048(slotsOrPath, mp_unlock_scan_second_format_0, mp_memcard_block_short.step % 4); break;
        case 1: func_00120048(slotsOrPath, mp_unlock_scan_second_format_1, mp_memcard_block_short.step % 4); break;
        case 2: func_00120048(slotsOrPath, mp_unlock_scan_second_format_2, mp_memcard_block_short.step % 4); break;
        case 3: func_00120048(slotsOrPath, mp_unlock_scan_second_format_3, mp_memcard_block_short.step % 4); break;
        case 4: *(u8 *)slotsOrPath = 0; break;
        }
        if (*(u8 *)slotsOrPath == 0) {
            mp_memcard_block_short.state = 0;
            mp_memcard_block_short.activeCard = 0;
            mp_memcard_block_short.busy = 0;
        } else if (sce_mc_open(mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].port, mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].slot, (char *)slotsOrPath, 1) == 0) {
            mp_memcard_block_short.state = 0x1E;
        }
        break;
    case 30:
        if (mp_memcard_block_short.commandResult >= 0) {
            mp_memcard_block_short.file = mp_memcard_block_short.commandResult;
            if (sce_mc_read(mp_memcard_block_short.file, mp_card_io_buffer_short, 0x2800) == 0) mp_memcard_block_short.state = 0x1F;
        } else {
            mp_memcard_block_short.busy = 0;
            mp_memcard_block_short.state = 0x1D;
            mp_memcard_block_short.step = (mp_memcard_block_short.step / 5 + 1) * 5;
        }
        break;
    case 31:
        if (mp_memcard_block_short.commandResult >= 0x2800) {
            SaveRecord *record;
#ifdef VERSION_KR
            /* The Korean version gives these two bits to every save of this size. */
            mp_card_unlock_state.unlock_bits |= 0x41;
            mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].unlockCount++;
#endif
            if (sce_mc_close(mp_memcard_block_short.file) != 0) return;
            if (mp_validate_save_block(mp_unlock_record_buffer) != 0) {
                record = (SaveRecord *)(mp_unlock_record_buffer + 8);
                while (record->type != -1) {
                    if (record->type == 10) {
                        struct MpUpdateMemoryPayload *payload = record->payload;
                        mp_card_unlock_state.unlock_bits |= 0x80;
                        if (payload->unk_29 != 0) { mp_card_unlock_state.unlock_bits |= 2; mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].unlockCount++; }
                        if (payload->unk_1D != 0) { mp_card_unlock_state.unlock_bits |= 4; mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].unlockCount++; }
                        if (payload->unk_25 != 0) { mp_card_unlock_state.unlock_bits |= 8; mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].unlockCount++; }
                        if (payload->unk_2D != 0) { mp_card_unlock_state.unlock_bits |= 0x10; mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].unlockCount++; }
                        if (payload->unk_1C != 0) { mp_card_unlock_state.unlock_bits |= 0x20; mp_memcard_block_short.cards[mp_memcard_block_short.activeCard].unlockCount++; }
                        break;
                    }
                    record = (SaveRecord *)((u8 *)record + ((record->size + 3) / 4 * 4 + 8));
                }
            }
            mp_memcard_block_short.step++;
        } else {
            mp_memcard_block_short.step = (mp_memcard_block_short.step / 5 + 1) * 5;
        }
        mp_memcard_block_short.state = 0x1D;
        mp_memcard_block_short.busy = 0;
        break;
    }
}
/* localdecomp:end mp_update_memory_cards */
