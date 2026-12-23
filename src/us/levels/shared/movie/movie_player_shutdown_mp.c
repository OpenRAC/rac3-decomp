#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"


/* localdecomp:start func_L39_006058F8 */
typedef struct { u8 pad[0xB0]; s32 handle; } MpMovieVideoDec;
extern void func_L01_004BF948_00607FF8(s32);
extern void func_L01_004CE7E8_00607FF8(s32);
extern void func_001260B0(s32);
extern void func_00126070(s32);
extern s32 func_00126DD0(s32);
extern void func_00125F90(s32, s32);
extern void func_0013A9D8(s32 *);
extern void video_dec_delete_mp(s32);
extern void audio_dec_delete_mp_us(s32);
extern void movie_file_close_mp_us(s32);
extern s32 D_L39_0024CCF4;
extern s32 D_L39_0024CCE0;
extern s32 movie_decode_thread_id_mp_us;
extern MpMovieVideoDec *movie_video_dec_mp_us;
extern s32 D_L39_0024CD10_006058F8;
extern s32 movie_stream_file_mp_us;
extern s32 mp_game_vsync_callback_us[];
void movie_player_shutdown_mp_us(void) {
    func_L01_004BF948_00607FF8(D_L39_0024CCF4);
    func_L01_004CE7E8_00607FF8(D_L39_0024CCE0);
    func_001260B0(movie_decode_thread_id_mp_us);
    func_00126070(movie_decode_thread_id_mp_us);
    func_00126DD0(2);
    func_00125F90(2, movie_video_dec_mp_us->handle);
    func_0013A9D8(mp_game_vsync_callback_us);
    video_dec_delete_mp((s32)movie_video_dec_mp_us);
    audio_dec_delete_mp_us(D_L39_0024CD10_006058F8);
    movie_file_close_mp_us(movie_stream_file_mp_us);
    *(volatile u32 *)0x1000E000 &= ~2; /* D_CTRL */
}
/* localdecomp:end func_L39_006058F8 */
