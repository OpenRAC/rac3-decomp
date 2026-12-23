#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sound/snd_send_command_sync.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 snd_send_command_sync(s32, s32, void *);
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
extern void EIntr_00133BB8(void);
typedef struct {
    u8 pad0[0x12C];
    int f12C;
    u8 pad130[0x13C - 0x130];
    int f13C;
    u8 pad140[0x1C0 - 0x140];
    int f1C0;
    int f1C4;
    u8 pad1C8[0x878 - 0x1C8];
    int f878;
} MpegSlice;
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot_00133C58(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
extern s32 _Error();
extern char mpeg_slice_start_code_message[];
extern char mpeg_slice_error_message[];
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x68 - 0x14];
} MpegFrameBuffer;
typedef struct {
    u8 pad0[0x10C];
    u32 f10C;
    u32 f110;
    u32 f114;
    s32 f118[3];
    s32 f124;
    u8 pad128[0x134 - 0x128];
    s32 f134;
    s32 f138;
    s32 f13C;
    s32 f140;
    u8 pad144[0x14C - 0x144];
    s32 f14C;
    s32 f150;
    s32 f154;
    u8 pad158[0x184 - 0x158];
    s32 f184;
    s32 f188;
    s32 f18C;
    u8 pad190[0x198 - 0x190];
    s32 f198;
    u8 pad19C[0x1F8 - 0x19C];
    MpegFrameBuffer fb[9];
    u8 pad5A0[0x858 - 0x5A0];
    s32 f858;
    u8 pad85C[0x87C - 0x85C];
    s32 f87C;
} MpegSequence;
typedef struct {
    s32 w;
    s32 h;
    u8 pad8[0x40 - 8];
    MpegSequence *q;
} MpegHandle;
extern void arena_rewind();
extern u32 reserve_aligned_buffer_space();
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    u8 pad174[0x1BC - 0x174];
    s32 f1BC;
    u8 pad1C0[0x85C - 0x1C0];
    s32 f85C;
    s32 f860;
    s32 f864;
} MpegPictureHeader;
extern u32 mpeg_get_bits();
extern void mpeg_skip_header_bits_boot();
extern void mpeg_extension_and_user_data();
typedef struct {
    u8 pad0[0x134];
    u32 f134;
    u32 f138;
    u8 pad13C[0x144 - 0x13C];
    int f144;
    int f148;
    int f14C;
    int f150;
    u8 pad154[0x858 - 0x154];
    int f858;
} MpegSequenceExtension;
extern char mpeg_chroma_format_message[];
extern char mpeg_unsupported_profile_message[];
int mpeg_get_bits_001345A8(void *s, int n);
extern s32 _Error();
typedef struct {
    u8 pad0[0x828];
    s32 x828;           
    u32 x82C;           
    u8 pad830[0x850 - 0x830];
    u32 x850;           
    u32 x854;           
} MpegQuantizers;
extern u32 mpeg_get_bits();
extern void mpeg_ipu_wait_if_busy(MpegQuantizers *);
extern s32 _Error();
extern char mpeg_chroma_intra_matrix_message[];
extern char mpeg_chroma_non_intra_matrix_message[];
typedef struct { u8 pad[0x878]; s32 x878; } MpegExtensionState;
typedef struct { void (*f[11])(MpegExtensionState *); } MpegExtensionHandlers;
extern void mpeg_byte_align_boot_001349F8(MpegExtensionState *);
extern void mpeg_skip_start_code_boot_001349F8(MpegExtensionState *);
extern void mpeg_skip_header_bits_boot_001349F8(MpegExtensionState *, s32);
extern s32 mpeg_peek_bits_boot_001349F8(MpegExtensionState *, s32);
extern u32 mpeg_get_bits_001349F8(MpegExtensionState *, s32);
extern u8 mpeg_extension_handlers_boot[];
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    u8 pad164[0x838 - 0x164];
    long f838;
    long f840;
    u8 pad848[0x868 - 0x848];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 f878;
} MpegHeaderState;
typedef struct {
    s32 type;
    s32 pad4;
    long f8;
    long f10;
} MpegCallbackEvent;
extern void mpeg_byte_align_boot_00134C08();
extern void mpeg_skip_header_bits_boot();
extern s32 mpeg_peek_bits_boot_00134C08();
extern u32 mpeg_get_bits();
extern void mpeg_sequence_header();
extern void _groupOfPicturesHeader();
extern void mpeg_picture_header();
extern s32 mpeg_dispatch_callback_boot(s32, s32 *);
extern u32 mpeg_get_bits();
typedef struct {
    u8 pad[0x154];
    s32 f154;
    s32 f158;
    s32 f15C;
} MpegDisplayExtension;
typedef struct {
    u8 pad0[0x14C];
    s32 f14C;
    u8 pad150[0x184 - 0x150];
    s32 f184;
    s32 f188;
    u8 pad18C[0x194 - 0x18C];
    s32 f194;
    u8 pad198[0x19C - 0x198];
    s32 hoff[3];
    s32 voff[3];
} MpegDisplayOffsets;
extern u32 mpeg_get_bits();
typedef struct {
    u8 pad0[0x68];
} Fb_1350A8;
typedef struct {
    Fb_1350A8 *a;
    Fb_1350A8 *b;
    s32 pad;
    Fb_1350A8 *c;
} MpegFrameSet;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x18 - 0x10];
    s32 f18;
    u8 pad1C[0x24 - 0x1C];
    s32 (*f24)();
    u8 pad28[0x30 - 0x28];
    s32 (*f30)();
    u8 pad34[0x3C - 0x34];
    s32 f3C;
    u8 pad40[0x48 - 0x40];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    s32 f54;
    u8 pad58[0x60 - 0x58];
    s32 f60;
    s32 f64;
    u8 pad68[0x8C - 0x68];
    s32 f8C;
    long f90;
    s32 f98;
    s32 f9C;
    long fA0;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    u8 padB4[0xC0 - 0xB4];
    s32 fC0;
    s32 fC4;
    s32 fC8[14];
    long f100;
    s32 f108;
    s32 f10C;
    s32 f110;
    s32 f114;
    s32 f118[4];
    u8 pad128[0x1C8 - 0x128];
    MpegFrameSet g[3];
    Fb_1350A8 fb[9];
    u8 pad5A0[0x85C - 0x5A0];
    s32 f85C;
    s32 f860;
    s32 f864;
    void *f868;
} MpegWorkArea;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x10 - 0xC];
    long f10;
    long f18;
    long f20;
    long f28;
    long f30;
    long f38;
    MpegWorkArea *f40;
} MpegCreateHandle;
extern char mpeg_work_area_too_small_message[];
extern char mpeg_bstag_alignment_message[];
extern char mpeg_idct_alignment_message[];
extern s32 func_0011A264(s32, s32, s32);
extern s32 _Error();
extern s32 mpeg_error_format_001350A8(void *, char *, ...);
extern void arena_init();
extern u32 reserve_aligned_buffer_space();
extern void mpeg_assign_work_buffers();
extern s32 mpeg_reset();
extern s32 sce_mpeg_clear_ref_buff();
extern s32 arena_save_mark();
extern s32 mpeg_stop_ipu_dma();
extern s32 mpeg_restart_ipu_dma();
typedef struct { u8 pad[0xC4]; s32 xC4; u8 pad2[0x24]; s32 xEC; s32 xF0; s32 xF4; s32 xF8; } MpegPictureRequest;
typedef struct { u8 pad[0x40]; MpegPictureRequest *x40; } MpegPictureRequestHandle;
extern void mpeg_decode_until_output(MpegPictureRequestHandle *);
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 pC[0x98 - 0xC];
    s32 x98;
    u8 p9C[0xC0 - 0x9C];
    s32 xC0;
    u8 pC4[0x128 - 0xC4];
    s32 x128;
    u8 p12C[0x858 - 0x12C];
    s32 x858;
    u8 p85C[0x878 - 0x85C];
    s32 x878;
} MpegPlayback;
typedef struct {
    u8 p0[8];
    s32 x8;
    u8 pC[0x40 - 0xC];
    MpegPlayback *x40;
} MpegPlaybackHandle;
extern void mpeg_clear_each(MpegPlayback *);
typedef struct { u8 pad[0x184]; s32 x184; } MpegPictureMode;
typedef struct { u8 pad[0x40]; MpegPictureMode *x40; } MpegProcessHandle;
extern void mpeg_decode_frame_picture(MpegProcessHandle *, s32, s32);
extern void mpeg_decode_field_pictures(MpegProcessHandle *, s32, s32);
typedef struct { u8 pad[0x28]; s32 x28; } MpegReference;
typedef struct { u8 pad[0x1C8]; MpegReference *a0; MpegReference *b0; u8 p1[8]; MpegReference *a1; MpegReference *b1; u8 p2[8]; MpegReference *a2; MpegReference *b2; } MpegReferences;
typedef struct { u8 pad[0x40]; MpegReferences *x40; } MpegReferenceHandle;
typedef struct {
    u8 pad[0x28];
    s32 x28;
} MpegPicture;
typedef struct {
    u8 pad[0x130];
    s32 x130;
    u8 pad134[0x50];
    s32 x184;
    u8 pad188[0x48];
    MpegPicture *x1D0;
    u8 pad1D4[0xC];
    MpegPicture *x1E0;
    u8 pad1E4[0xC];
    MpegPicture *x1F0;
} MpegPictureDecoder;
extern char mpeg_odd_field_pictures_message[];
extern char mpeg_unknown_picture_structure_message[];
extern s32 _Error();
extern s32 mpeg_decode_picture_slices(MpegPictureDecoder *);
typedef struct { u32 x0; u32 x4; u32 x8; } MpegArena;
extern s32 _Error();
extern char mpeg_work_area_size_message[];
typedef struct { u8 pad[0x40]; u8 *x40; } MpegSuspendHandle;
extern void sce_ipu_stop_dma(u8 *);
typedef struct { u8 pad[0x40]; u8 *x40; } MpegResumeHandle;
extern void sce_ipu_restart_dma(u8 *);
typedef struct {
    u8 pad0[0xEC];
    u32 fEC;
    u8 padF0[4];
    int fF4;
    int fF8;
    u8 padFC[0x184 - 0xFC];
    int f184;
} MpegDestination;
typedef struct {
    u32 f0;
    u8 pad4[0xC - 4];
    int fC;
    int f10;
} MpegCopySource;
int DIntr(void);
int EIntr(void);
typedef struct {
    u8 pad0[4];
    int f4;
    int f8;
    int fC;
    int f10;
    u8 pad14[4];
    long f18;
    long f20;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
} MpegField;
typedef struct {
    long a;
    long b;
    long c;
} MpegFieldTime;
typedef struct {
    u8 pad0[0x10];
    MpegFieldTime ts[2];
} MpegFieldOutput;
typedef struct {
    u8 pad0[8];
    int f8;
    u8 padC[0x8C - 0xC];
    int f8C;
    long f90;
    int f98;
    int f9C;
    long fA0;
    u8 padA8[0xC0 - 0xA8];
    int fC0;
    int fC4;
    int fC8;
    int fCC;
    int fD0;
    int fD4;
    int fD8;
    u8 padDC[0xE0 - 0xDC];
    int fE0;
    int fE4;
    u8 padE8[0xF0 - 0xE8];
    int fF0;
    int fF4;
    int fF8;
    u8 padFC[0x100 - 0xFC];
    long f100;
    int f108;
    u8 pad10C[0x128 - 0x10C];
    int f128;
    u8 pad12C[0x184 - 0x12C];
    int f184;
    u8 pad188[0x834 - 0x188];
    int f834;
    u8 pad838[0x868 - 0x838];
    MpegFieldOutput *f868;
} MpegFieldState;
extern char mpeg_small_picture_buffer_message[];
int ksnprintf(char *buf, int n, const char *fmt, ...);
void mpeg_convert_picture_boot();
void _cpr8();
typedef struct {
    u8 pad0[4];
    int f4;
    int f8;
    u8 padC[0xC0 - 0xC];
    int fC0;
    u8 padC4[0x128 - 0xC4];
    int f128;
    u8 pad12C[0x130 - 0x12C];
    int f130;
    u8 pad134[0x184 - 0x134];
    int f184;
    u8 pad188[0x1CC - 0x188];
    int f1CC;
    u8 pad1D0[0x1DC - 0x1D0];
    MpegField *f1DC;
    u8 pad1E0[0x1EC - 0x1E0];
    MpegField *f1EC;
} MpegFlushState;
typedef struct {
    u8 pad0[8];
    int f8;
    u8 padC[0x40 - 0xC];
    MpegFlushState *f40;
} MpegFlushHandle;
extern char mpeg_missing_second_field_message[];
extern void mpeg_output_frame_picture(MpegFlushState *s, int a, int b);
void mpeg_output_field_pair(MpegFieldState *s, MpegField *a1, MpegField *a2, int n);
typedef struct {
    u8 pad0[0x108];
    s32 f108;
    u8 pad10C[0x160 - 0x10C];
    s32 f160;
    u8 pad164[0x184 - 0x164];
    s32 f184;
    u8 pad188[0x1C8 - 0x188];
    s32 f1C8;
    u8 pad1CC[0x1D4 - 0x1CC];
    s32 f1D4;
    u8 pad1D8[0x1D8 - 0x1D8];
    s32 f1D8;
    u8 pad1DC[0x1E4 - 0x1DC];
    s32 f1E4;
    u8 pad1E8[0x1E8 - 0x1E8];
    s32 f1E8;
    u8 pad1EC[0x1F4 - 0x1EC];
    s32 f1F4;
} MpegDisplayOrder;
typedef struct {
    u64 buf;
    u64 pos;
    u32 x10;
    u8 *ptr;
    s32 bits;
    u8 *start;
    u8 *end;
} MpegSystemBits;
typedef struct {
    u64 buf;
    u64 pos;
    u32 x10;
    u8 *ptr;
    s32 bits;
    u8 *start;
    u8 *end;
} MpegPackBits;
typedef struct {
    u32 ext;
    u32 scr;
    u32 scr_hi;
    u32 sys;
} MpegPackHeader;
extern void mpeg_skip_system_header_boot(MpegPackBits *, MpegPackHeader *);
typedef struct {
    unsigned long buf;   
    unsigned long pos;   
    u8 *base;            
    u8 *ptr;             
    s32 cnt;             
    u8 *top;             
    u8 *end;             
    s32 size;            
} MpegPsBitStream;
typedef struct {
    unsigned long id;    
    u32 len;             
    u32 scr;             
    unsigned long pts;   
    unsigned long dts;   
    u32 datapos;         
    s32 datalen;         
    u32 pktpos;          
} MpegPesPacket;
typedef struct { u8 b[16]; } MpegPesTrickBits;
extern const MpegPesTrickBits mpeg_pes_trick_mode_bits;
extern char mpeg_pack_header_field_message[];
extern s32 DIntr(void);
extern s32 EIntr(void);
typedef struct { u8 pad[0xC]; s32 xC; u8 pad2[0x858]; s32 x868; } MpegReporter;
extern s32 mpeg_dispatch_callback_boot(s32, s32 *);
extern s32 mpeg_print_error_boot(s32);
extern s32 DIntr(void);
extern s32 EIntr(void);
extern void set_ipu_to_dma_chcr(s32);
extern void set_ipu_from_dma_chcr(s32);
typedef struct {
    u32 d4madr;     
    u32 d4tadr;     
    u32 d4qwc;      
    u32 d4chcr;     
    u32 d3madr;     
    u32 d3qwc;      
    u32 d3chcr;     
    u32 ipubp;      
} IpuSavedState;
extern void set_ipu_from_dma_chcr_0013A368(u32);
extern void set_ipu_to_dma_chcr_0013A368(u32);
typedef int u128_13A598 __attribute__((mode(TI)));
extern volatile u128_13A598 ipu_init_quant_matrices[];
extern u128_13A598 ipu_init_vq_clut[];
void ipu_init_set_to_dma_chcr(int x);
#define IPU_CMD_13A598 (*(volatile u32 *)0x10002000)
#define IPU_CTRL_13A598 (*(volatile s32 *)0x10002010)
#define IPU_IN_13A598 (*(volatile u128_13A598 *)0x10007010)
extern s8 rom_version_string_0013A7D0[];
extern char D_00152270_0013A7D0[];
extern s32 sceOpen();
extern void sceRead();
extern void sceClose();
extern u8 rom_version_string[];
extern void get_rom_version(void);
extern s32 scf_is_t10k(void);
extern void get_osd_config_param_syscall(u32 *);
extern u8 scf_devkit_language[];
extern s32 scf_is_t10k(void);
extern void get_osd_config_param_syscall(u32 *);
extern u8 scf_devkit_screen_type[];
extern s16 scf_devkit_time_zone[];
extern s32 scf_is_t10k(void);
extern void get_osd_config_param_syscall(u32 *);
extern s32 scf_is_t10k(void);
extern void get_osd_config_param_syscall(u32 *);
extern s32 get_osd_config_param2_syscall(u8 *, s32, s32);
extern u8 scf_devkit_summer_time[];
typedef struct {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 x3;
    u8 x4;
    u8 x5;
    u8 x6;
    u8 x7;
} ScfBcdClock;
typedef struct {
    s8 d[12];
} ScfMonthDays;
extern ScfMonthDays scf_month_days;
extern void scf_adjust_clock_minutes(void *, s32);
extern u8 boot_recognised_argument_count;
extern char boot_bopt_argument_prefix[];
extern char boot_gooey_argument[];
extern void func_001260D0(void);
extern s32 libc_strncmp(char *, char *, s32);
extern s32 libc_strcmp(char *, char *);
extern void parse_boot_options(char *);
extern void *func_0013AFF8(void);
extern void flush_cache_syscall(s32);
typedef struct { s32 a; s32 pad; long b; } E_13C578;
extern s32 snd_quiet_errors;
extern s32 *snd_command_buffers[2];
extern s32 snd_command_buffer_free[2];
extern E_13C578 *snd_command_callbacks[2];
extern u8 *snd_batch_reply_buffers[2];
extern s32 snd_load_pending;
extern s32 snd_load_callback;
extern long snd_load_callback_arg;
typedef struct { s32 a, b; } SndRpcClientView;
extern SndRpcClientView snd_command_rpc_client;
extern SndRpcClientView snd_loader_rpc_client;
extern s32 snd_disc_status;
extern s32 snd_disc_error_code;
extern s32 snd_load_reply;
extern u8 snd_command_buffer_0[];
extern u8 snd_command_buffer_1[];
extern u8 snd_command_callback_table_0[];
extern u8 snd_command_callback_table_1[];
extern u8 snd_batch_reply_buffer_0[];
extern u8 snd_batch_reply_buffer_1[];
extern char snd_bind_rpc_fail_format[];
extern char snd_source_file_name[];
extern void func_00121FE8(s32);
extern s32 func_00122630(void *, s32, s32);
extern void libc_printf();
typedef struct { void (*fn)(s32, long); s32 pad; long arg; } SndCommandCallback;
extern s32 *snd_reply_buffer;
extern s32 snd_disc_callback;
extern s32 snd_disc_pending;
extern s32 snd_disc_complete;
extern s32 snd_single_command_pending;
extern s32 *snd_command_buffers[2];
extern SndCommandCallback *snd_command_callbacks_0013B620[2];
extern u8 *snd_batch_reply_buffers[2];
extern s32 snd_current_command_buffer;
extern s32 snd_flush_hold;
extern s32 snd_load_pending;
extern s32 snd_load_callback;
extern long snd_load_callback_arg;
extern s32 snd_load_reply;
extern void (*snd_single_command_callback)(s32, long);
extern long snd_single_command_callback_arg;
extern s32 snd_ServiceRpcCompletion(void);
extern void flush_cache_syscall_short(s32);
extern void snd_FlushCommandRing(void);
extern s32 snd_CheckLoadInProgress(s32);
extern s32 snd_reply_result_count;
extern s32 *snd_reply_buffer;
extern s32 snd_quiet_errors;
extern s32 snd_command_rpc_client_0013B818[2];
extern char snd_reply_pending_message[];
extern void flush_cache_syscall(s32);
extern s32 func_00122A10(void *);
extern s32 libc_printf_0013B818(const char *, ...);
extern s32 snd_reply_result_count;
extern s32 *snd_reply_buffer;
extern void sync_dcache_range(void *, void *);
extern s32 snd_load_error;
extern s32 snd_load_pending;
extern s32 snd_quiet_errors;
extern s32 snd_load_reply;
extern s32 D_1D4A04;
extern s32 snd_load_request_args;
extern u8 snd_loader_rpc_client_0013BAB8[8];
extern char snd_load_already_pending_message[];
extern char snd_load_disc_busy_message[];
extern char snd_bank_load_rpc_fail_message[];
extern char snd_rpc_busy_message[];
extern void libc_printf_0013BAB8(char *);
extern s32 snd_CheckLoadInProgress(s32);
extern void sync_dcache_range(void *, void *);
extern s32 func_00122A10(void *);
extern s32 func_00122810();
extern s32 snd_Pump(void);
extern void flush_cache_syscall_short(s32);
extern s32 snd_load_error;
extern s32 snd_load_pending;
extern s32 snd_quiet_errors;
extern s32 snd_load_callback;
extern s32 snd_load_reply;
extern s32 D_1D4A04;
extern s32 snd_load_request_args;
extern s32 snd_load_request_offset;
extern u8 snd_loader_rpc_client_0013BAB8[8];
extern char snd_load_already_pending_message[];
extern char snd_load_disc_busy_message[];
extern char snd_bank_load_rpc_fail_message[];
extern char snd_rpc_busy_message[];
extern void libc_printf_0013BAB8(char *);
extern s32 snd_CheckLoadInProgress(s32);
extern void sync_dcache_range(void *, void *);
extern s32 func_00122A10(void *);
extern s32 func_00122810();
extern s32 snd_Pump(void);
extern void flush_cache_syscall_short(s32);
extern s32 snd_load_error;
extern s32 D_1D4A04;
extern s32 snd_load_request_args;
extern char snd_request_57_pending_message[];
extern void sync_dcache_range(void *, void *);
extern char snd_rpc_busy_message[];
extern s32 func_00122A10();
extern s32 func_00122810();
extern s32 snd_Pump(void);
extern void flush_cache_syscall(s32);
extern s32 snd_load_error;
extern s32 snd_load_pending;
extern s32 snd_quiet_errors;
extern s32 snd_load_reply;
extern s32 D_1D4A04;
extern s32 snd_load_request_args;
extern char snd_request_59_pending_message[];
extern char snd_request_59_rpc_fail_message[];
extern char snd_rpc_busy_message[];
extern void libc_printf();
extern void sync_dcache_range(void *, void *);
extern s32 func_00122A10();
extern s32 func_00122810();
extern s32 snd_Pump(void);
extern void flush_cache_syscall(s32);
typedef struct { u8 b[0x18]; } SndCommand60Block;
typedef struct { s32 a; SndCommand60Block v; } SndCommand60Data;
extern s32 snd_queue_command_21(s32, s32, s32, s32, s32, s32, s32, s32);

/* localdecomp:start func_0013C348 */
__asm__(".extern D_001D4DE4, 4");
__asm__(".extern D_001D4E18, 4");
__asm__(".extern D_001D4DE0, 4");
__asm__(".extern D_001D4DC0, 8");
__asm__(".extern D_001D4DC8, 8");
__asm__(".extern D_001D4DD0, 8");
__asm__(".extern D_001D4DA0, 4");
extern s32 snd_flush_hold;
extern s32 snd_current_command_buffer;
extern s32 snd_command_reply[2];
extern u8 snd_sync_send_buffer[];
extern u8 snd_send_buffer_payload[];
extern char snd_external_command_too_large_message[];
extern char snd_rpc_busy_message[];
extern s32 func_00122A10();
extern s32 func_00122810();
extern s32 snd_Pump(void);
extern void flush_cache_syscall(s32);
extern void func_0011A0B0(void *, void *, s32);
extern s32 snd_ServiceRpcCompletion(void);
extern void snd_FlushCommandRing(void);
/* Sends one sound server command and waits for its reply, which it returns. Command 0x68 copies
   a 12-byte header and then appends the block it points to; any command queued meanwhile is sent
   afterwards. */
s32 snd_send_command_sync(s32 cmd, s32 len, void *data) {
    s32 i;
    s32 result;

    if (cmd != 0x68) {
        for (i = 0; i < len; i++) snd_sync_send_buffer[i] = ((u8 *)data)[i];
    } else {
        if ((u32)(((s32 *)data)[2] + 0xC) > 0x200) {
            libc_printf(snd_external_command_too_large_message);
            for (;;) ;
        }
        for (i = 0; i < 0xC; i++) snd_sync_send_buffer[i] = ((u8 *)data)[i];
        func_0011A0B0(snd_send_buffer_payload, ((void **)data)[3], ((s32 *)data)[2]);
    }
    while (snd_reply_buffer != 0) {
        snd_Pump();
        flush_cache_syscall(0);
    }
    snd_SetupDmaTransfer(snd_command_reply, 1);
    while (func_00122A10(&snd_command_rpc_client) != 0) {
        if (snd_quiet_errors == 0) libc_printf(snd_rpc_busy_message);
        snd_Pump();
        flush_cache_syscall(0);
    }
    if (len != 0) {
        func_00122810(&snd_command_rpc_client, cmd, 1, snd_sync_send_buffer, len, snd_command_reply, 0xC, 0, 0);
    } else {
        func_00122810(&snd_command_rpc_client, cmd, 1, 0, 0, snd_command_reply, 0xC, 0, 0);
    }
    do {} while (snd_ServiceRpcCompletion() == 0);
    result = snd_command_reply[1];
    if (*snd_command_buffers[snd_current_command_buffer] != 0 && snd_flush_hold == 0) snd_FlushCommandRing();
    return result;
}
/* localdecomp:end func_0013C348 */

/* localdecomp:start func_0013C578 */
extern char snd_command_too_large_message[];
extern char snd_wait_continuing_message[];
extern char snd_command_buffer_full_message[];
extern s32 snd_CommitRingEntry(void);
/* Adds a command (number, length, data, reply callback and argument) to the current command
   buffer, waiting while the buffer is full. A command with no data and no callback is sent
   straight away when the link is idle. */
s32 snd_queue_command(s32 cmd, s32 len, void *data, s32 done_callback, long done_arg) {
    s32 entry_size, i, wait_count, was_held, buffer;
    u8 *write_ptr;

    was_held = 0;
    if (snd_flush_hold == 0 && snd_reply_buffer == 0 && len == 0 && done_callback == 0) {
        snd_SetupDmaTransfer(snd_command_reply, 1);
        while (func_00122A10(&snd_command_rpc_client) != 0) {
            if (snd_quiet_errors == 0) libc_printf(snd_rpc_busy_message);
            snd_Pump();
            flush_cache_syscall(0);
        }
        return func_00122810(&snd_command_rpc_client, cmd, 1, 0, 0, snd_command_reply, 0xC, 0, 0);
    }
    entry_size = len + 4;
    wait_count = 0;
    if (entry_size % 4) entry_size += 4 - entry_size % 4;
    if (entry_size > 0x200) {
        libc_printf(snd_command_too_large_message);
        for (;;) ;
    }
    while (*snd_command_buffers[snd_current_command_buffer] == 0x100 || snd_command_buffer_free[snd_current_command_buffer] < entry_size) {
        if (snd_flush_hold != 0) {
            snd_flush_hold = 0;
            was_held = 1;
        }
        snd_Pump();
        if (wait_count == 1 && snd_quiet_errors == 0) {
            libc_printf(snd_command_buffer_full_message, snd_current_command_buffer, *snd_command_buffers[snd_current_command_buffer]);
        }
        wait_count++;
    }
    if (wait_count != 0 && snd_quiet_errors == 0) libc_printf(snd_wait_continuing_message, wait_count);
    if (was_held) snd_flush_hold = 1;
    buffer = snd_current_command_buffer;
    write_ptr = (u8 *)snd_command_buffers[buffer] - (snd_command_buffer_free[buffer] - 0x1000);
    *(s16 *)write_ptr = cmd;
    write_ptr += 2;
    *(s16 *)write_ptr = len;
    write_ptr += 2;
    if (cmd != 0x68) {
        for (i = 0; i < len; i++) write_ptr[i] = ((u8 *)data)[i];
    } else {
        for (i = 0; i < 0xC; i++) write_ptr[i] = ((u8 *)data)[i];
        func_0011A0B0(write_ptr + 0xC, ((void **)data)[3], ((s32 *)data)[2]);
    }
    snd_command_buffer_free[snd_current_command_buffer] -= entry_size;
    snd_command_callbacks[snd_current_command_buffer][*snd_command_buffers[snd_current_command_buffer]].a = done_callback;
    snd_command_callbacks[snd_current_command_buffer][*snd_command_buffers[snd_current_command_buffer]].b = done_arg;
    return snd_CommitRingEntry();
}
/* localdecomp:end func_0013C578 */
