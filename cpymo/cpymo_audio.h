#ifndef INCLUDE_CPYMO_AUDIO
#define INCLUDE_CPYMO_AUDIO

#include <stddef.h>
#include <stdbool.h>

#include "cpymo_package.h"
#include "cpymo_error.h"

/* SE 支持多路同时播放（原作的 se.id = 1..N）。
 * 第 1 路仍是 CPYMO_AUDIO_CHANNEL_SE，既有代码与脚本无需改动。 */
#define CPYMO_AUDIO_SE_CHANNELS 4

#define CPYMO_AUDIO_CHANNEL_BGM 0
#define CPYMO_AUDIO_CHANNEL_SE 1
#define CPYMO_AUDIO_CHANNEL_VO (CPYMO_AUDIO_CHANNEL_SE + CPYMO_AUDIO_SE_CHANNELS)
#define CPYMO_AUDIO_MAX_CHANNELS (CPYMO_AUDIO_CHANNEL_VO + 1)

#ifdef DISABLE_AUDIO
#ifndef DISABLE_FFMPEG_AUDIO
#define DISABLE_FFMPEG_AUDIO
#endif
#endif

#ifdef DISABLE_AUDIO
typedef struct {
	float volumes[CPYMO_AUDIO_MAX_CHANNELS];
} cpymo_audio_system;
#endif

#if (!defined DISABLE_FFMPEG_AUDIO)

#ifdef __CXX
extern "C" {
#endif

#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libswresample/swresample.h>

#ifdef __CXX
}
#endif

typedef struct {
	bool enabled, loop;

	float volume;
	
	AVFormatContext *format_context;
	AVCodecContext *codec_context;
	SwrContext *swr_context;

	AVPacket *packet;
	AVFrame *frame;
	uint8_t *converted_buf;
	size_t converted_buf_size, converted_buf_all_size;

	size_t converted_frame_current_offset;

	AVIOContext *io_context;
	cpymo_package_stream_reader package_reader;

	int stream_id;

	/* 声相：-1 全左 … 0 中 … 1 全右（只在双声道输出上生效） */
	float pan;

	/* 淡出：按混合走的样本时长推进，不阻塞脚本 */
	float fade_left, fade_total, fade_from;
} cpymo_audio_channel;

typedef struct {
	bool enabled;
	cpymo_audio_channel channels[CPYMO_AUDIO_MAX_CHANNELS];

	char *bgm_name;

	/* 每一路 SE 的当前循环文件名；只有循环播放时才记，非循环为 NULL。
	 * 播视频后要靠它把循环音效接回去，也是 se_stop 的清理对象。 */
	char *se_names[CPYMO_AUDIO_SE_CHANNELS];
} cpymo_audio_system;

#elif (!defined DISABLE_AUDIO)
typedef void *cpymo_audio_system;
#endif

void cpymo_audio_copy_mixed_samples(void * dst, size_t len, cpymo_audio_system *s);
bool cpymo_audio_channel_get_samples(
	void **samples,
	size_t *in_out_len,
	size_t channelID,
	cpymo_audio_system *);

void cpymo_audio_init(cpymo_audio_system *);
void cpymo_audio_free(cpymo_audio_system *);

float cpymo_audio_get_channel_volume(size_t cid, const cpymo_audio_system *s);

void cpymo_audio_set_channel_volume(size_t cid, cpymo_audio_system *s, float vol);

/* SE 音量是「一路设置、所有 SE 路生效」的；读取取第一路。 */
void cpymo_audio_set_se_volume(cpymo_audio_system *s, float vol);

void cpymo_audio_set_channel_pan(size_t cid, cpymo_audio_system *s, float pan);
float cpymo_audio_get_channel_pan(size_t cid, const cpymo_audio_system *s);
float cpymo_audio_get_se_volume(const cpymo_audio_system *s);

bool cpymo_audio_channel_is_playing(size_t cid, cpymo_audio_system *s);
bool cpymo_audio_channel_is_looping(size_t cid, cpymo_audio_system *s);

/* SE 多路：任一路在响 / 任一路在循环 */
bool cpymo_audio_se_any_playing(cpymo_audio_system *s);
bool cpymo_audio_se_any_looping(cpymo_audio_system *s);

struct cpymo_engine;
bool cpymo_audio_enabled(struct cpymo_engine *e);

bool cpymo_audio_wait_se(struct cpymo_engine *, float);

error_t cpymo_audio_bgm_play(struct cpymo_engine *e, cpymo_str bgmname, bool loop);
void cpymo_audio_bgm_stop(struct cpymo_engine *e);

error_t cpymo_audio_se_play(struct cpymo_engine *e, cpymo_str sename, bool loop);

/* se_index: 0..CPYMO_AUDIO_SE_CHANNELS-1，对应脚本里的 #se 名,loop[,id] */
error_t cpymo_audio_se_play_at(
	struct cpymo_engine *e, cpymo_str sename, bool loop, int se_index);

/* 停掉全部 SE */
void cpymo_audio_se_stop(struct cpymo_engine *e);

/* 只停某一路 SE（越界会被夹到合法范围） */
void cpymo_audio_se_stop_at(struct cpymo_engine *e, int se_index);

error_t cpymo_audio_vo_play(struct cpymo_engine *e, cpymo_str voname);
void cpymo_audio_vo_stop(struct cpymo_engine *e);

error_t cpymo_audio_play_video(struct cpymo_engine *e, const char *path);

/* 毫秒淡出（seconds <= 0 等价于立即停） */
void cpymo_audio_fade_out(struct cpymo_engine *e, size_t cid, float seconds);
void cpymo_audio_bgm_fade_out(struct cpymo_engine *e, float seconds);
void cpymo_audio_se_fade_out_at(struct cpymo_engine *e, int se_index, float seconds);
void cpymo_audio_vo_fade_out(struct cpymo_engine *e, float seconds);

const char *cpymo_audio_get_bgm_name(struct cpymo_engine *e);

/* 第一路的循环文件名（兼容旧调用）；按路取用 *_at */
const char *cpymo_audio_get_se_name(struct cpymo_engine *e);
const char *cpymo_audio_get_se_name_at(struct cpymo_engine *e, int se_index);

#endif
