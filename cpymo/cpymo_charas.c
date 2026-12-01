#include "cpymo_prelude.h"
#include "cpymo_charas.h"
#include "cpymo_engine.h"
#include <assert.h>
#include <stdlib.h>
#include <math.h>

void cpymo_charas_free(cpymo_charas *c)
{
	while (c->chara) {
		struct cpymo_chara *to_free = c->chara;
		c->chara = c->chara->next;

		cpymo_backend_image_free(to_free->img);
		free(to_free);
	}

	if (c->anime_owned && c->anime_pos)
		free(c->anime_pos);
}

void cpymo_charas_gc(cpymo_charas *p, bool trim_memory)
{
	struct cpymo_chara *pcur = p->chara, **ppcur = &p->chara;
	while (pcur) {
		struct cpymo_chara *pnext = pcur->next;
		if (!pcur->alive && (trim_memory || cpymo_tween_value(&pcur->alpha) <= 0.0001f)) {
			*ppcur = pnext;

			cpymo_backend_image_free(pcur->img);
			free(pcur);
		}
		else {
			ppcur = &pcur->next;
		}

		pcur = pnext;
	}
}

static bool cpymo_charas_wait_all_tween(cpymo_engine *e, float delta_time)
{
	cpymo_engine_request_redraw(e);
	bool waiting = false;

	bool forward_key_pressed = cpymo_input_foward_key_just_pressed(e);

	struct cpymo_chara * pcur = e->charas.chara;
	while (pcur) {

		if (forward_key_pressed) {
			cpymo_tween_finish(&pcur->pos_x);
			cpymo_tween_finish(&pcur->pos_y);
			cpymo_tween_finish(&pcur->alpha);
			cpymo_tween_finish(&pcur->scale);
		}

		if (!cpymo_tween_finished(&pcur->pos_x)
			|| !cpymo_tween_finished(&pcur->pos_y)
			|| !cpymo_tween_finished(&pcur->alpha)
			|| !cpymo_tween_finished(&pcur->scale))
			waiting = true;

		cpymo_tween_update(&pcur->pos_x, delta_time);
		cpymo_tween_update(&pcur->pos_y, delta_time);
		cpymo_tween_update(&pcur->alpha, delta_time);
		cpymo_tween_update(&pcur->scale, delta_time);

		pcur = pcur->next;
	}

	cpymo_charas_gc(&e->charas, false);

	return !waiting;
}

static inline float smooth_alpha(float x) {
	return -x * x + 2 * x;
};

void cpymo_charas_draw(const cpymo_engine *e)
{
	const cpymo_charas *c = &e->charas;
	const struct cpymo_chara *pcur = c->chara;

	while (pcur) {
		float anime_offset_x = 0;
		float anime_offset_y = 0;
		if (pcur->play_anime) {
			assert(c->anime_pos != NULL);
			assert(c->anime_pos_current * 2 + 1 < c->anime_pos_count * 2);
			anime_offset_x = c->anime_pos[c->anime_pos_current * 2] * (float)e->gameconfig.imagesize_w / 540.0f;
			anime_offset_y = c->anime_pos[c->anime_pos_current * 2 + 1] * (float)e->gameconfig.imagesize_h / 360.0f;
		}

		float draw_x = cpymo_tween_value_eased(&pcur->pos_x, pcur->pos_ease) + anime_offset_x;
		float draw_y = cpymo_tween_value_eased(&pcur->pos_y, pcur->pos_ease) + anime_offset_y;
		float draw_w = (float)pcur->img_w;
		float draw_h = (float)pcur->img_h;

		/* 缩放以立绘中心为锚点。scale 恰为 1 时上面四个量就是原来的表达式，
		 * 不额外做任何加减，旧脚本不会出现亚像素位移。*/
		float scale = cpymo_tween_value(&pcur->scale);
		if (scale != 1.0f) {
			float scaled_w = draw_w * scale;
			float scaled_h = draw_h * scale;
			draw_x += (draw_w - scaled_w) * 0.5f;
			draw_y += (draw_h - scaled_h) * 0.5f;
			draw_w = scaled_w;
			draw_h = scaled_h;
		}

		cpymo_backend_image_draw(
			draw_x,
			draw_y,
			draw_w,
			draw_h,
			pcur->img,
			0,
			0,
			pcur->img_w,
			pcur->img_h,
			smooth_alpha(cpymo_tween_value(&pcur->alpha)),
			cpymo_backend_image_draw_type_chara);

		pcur = pcur->next;
	}
}

error_t cpymo_chara_convert_to_mode0_pos(
	cpymo_engine *e,
	struct cpymo_chara *c,
	int coord_mode,
	float *x, float *y)
{
	if (coord_mode < 0 || coord_mode > 6)
		return CPYMO_ERR_INVALID_ARG;

	if (coord_mode == 0 || coord_mode == 4) {
		// 立绘左沿距屏幕左沿的距离
	}
	else if (coord_mode == 1 || coord_mode == 3 || coord_mode == 5) {
		// 立绘中点距屏幕左沿的距离
		*x -= (float)c->img_w / 2.0f;
	}
	else if (coord_mode == 2 || coord_mode == 6) {
		// 立绘右沿距屏幕右沿的距离
		*x = (float)e->gameconfig.imagesize_w - *x - (float)c->img_w;
	}

	if (coord_mode <= 2) {
		// 立绘上沿距屏幕上沿的距离
	}
	else if (coord_mode == 3) {
		// 立绘中点距屏幕上沿的距离
		*y -= (float)c->img_h / 2.0f;
	}
	else if (coord_mode >= 4) {
		// 立绘下沿距屏幕下沿的距离
		*y = (float)e->gameconfig.imagesize_h - *y - (float)c->img_h;
	}

	return CPYMO_ERR_SUCC;
}

error_t cpymo_charas_new_chara(
	cpymo_engine *e, 
	struct cpymo_chara **out, 
	cpymo_str filename, 
	int chara_id, int layer, 
	int coord_mode, float x, float y, 
	float begin_alpha, float time)
{
	struct cpymo_chara *ch = NULL;
	error_t err = cpymo_charas_find(&e->charas, &ch, chara_id);
	if (err == CPYMO_ERR_SUCC) {
		ch->alive = false;
		cpymo_tween_to(&ch->alpha, 0, time);
	}

	ch = (struct cpymo_chara *)cpymo_utils_malloc_trim_memory(
		e, sizeof(struct cpymo_chara) + filename.len + 1);
	if (ch == NULL) return CPYMO_ERR_OUT_OF_MEM;
	cpymo_str_copy(ch->chara_name, filename.len + 1, filename);

	err = cpymo_assetloader_load_chara_image(
		&ch->img, &ch->img_w, &ch->img_h, filename, &e->assetloader);
	if (err == CPYMO_ERR_OUT_OF_MEM) {
		cpymo_engine_trim_memory(e);
		err = cpymo_assetloader_load_chara_image(
			&ch->img, &ch->img_w, &ch->img_h, filename, &e->assetloader);
	}
	if (err != CPYMO_ERR_SUCC) {
		free(ch);

		if (err == CPYMO_ERR_NOT_FOUND || err == CPYMO_ERR_CAN_NOT_OPEN_FILE) {
			char name[32];
			cpymo_str_copy(name, sizeof(name), filename);
			printf("[Error] Can not load chara \"%s\".\n", name);
			return CPYMO_ERR_SUCC;
		}

		return err;
	}

	err = cpymo_chara_convert_to_mode0_pos(e, ch, coord_mode, &x, &y);
	if (err != CPYMO_ERR_SUCC) {
		cpymo_backend_image_free(ch->img);
		free(ch);
		return err;
	}

	ch->play_anime = false;
	ch->chara_id = chara_id;
	ch->layer = layer;
	ch->alive = true;
	ch->next = NULL;
	cpymo_tween_assign(&ch->pos_x, x);
	cpymo_tween_assign(&ch->pos_y, y);
	ch->pos_ease = cpymo_tween_ease_linear;
	cpymo_tween_assign(&ch->alpha, begin_alpha);
	cpymo_tween_assign(&ch->scale, 1.0f);
#ifdef LOW_FRAME_RATE
	cpymo_tween_assign(&ch->alpha, 1.0f);
#else
	cpymo_tween_to(&ch->alpha, 1.0f, time);
#endif


	if (e->charas.chara == NULL) {
		e->charas.chara = ch;
	}
	else if (e->charas.chara->layer > layer) {
		if (e->charas.chara->layer >= layer) {
			ch->next = e->charas.chara;
			e->charas.chara = ch;
		}
		else {
			e->charas.chara = ch;
		}
	}
	else {
		struct cpymo_chara *prev = e->charas.chara;
		while (prev) {
			struct cpymo_chara *next = prev->next;

			if (next == NULL) {
				prev->next = ch;
				break;
			}
			else if (prev->layer <= layer && next->layer >= layer) {
				ch->next = prev->next;
				prev->next = ch;
				break;
			}
			else prev = prev->next;
		}
	}
	

	*out = ch;

	//print_charas(&e->charas);

	return CPYMO_ERR_SUCC;
}

error_t cpymo_charas_find(cpymo_charas * c, struct cpymo_chara ** out, int chara_id)
{
	assert(*out == NULL);

	struct cpymo_chara *pcur = c->chara;
	while (pcur) {
		if (pcur->chara_id == chara_id && pcur->alive) {
			*out = pcur;
			return CPYMO_ERR_SUCC;
		}

		pcur = pcur->next;
	}

	return CPYMO_ERR_NOT_FOUND;
}

error_t cpymo_charas_kill(cpymo_engine *e, int chara_id, float time)
{
	struct cpymo_chara *ch = NULL;
	error_t err = cpymo_charas_find(&e->charas, &ch, chara_id);
	CPYMO_THROW(err);

	ch->alive = false;
	cpymo_tween_to(&ch->alpha, 0, time);

	return CPYMO_ERR_SUCC;
}

static void cpymo_charas_stop_all_tween(cpymo_engine *e)
{
	struct cpymo_chara *chara = e->charas.chara;
	while (chara) {
		cpymo_tween_finish(&chara->pos_x);
		cpymo_tween_finish(&chara->pos_y);
		cpymo_tween_finish(&chara->alpha);
		cpymo_tween_finish(&chara->scale);
		chara = chara->next;
	}

	cpymo_charas_gc(&e->charas, false);
}

void cpymo_charas_wait(cpymo_engine *e)
{
	if (cpymo_engine_skipping(e)) 
		cpymo_charas_stop_all_tween(e);
	else 
		cpymo_wait_register(&e->wait, &cpymo_charas_wait_all_tween);
}

void cpymo_charas_kill_all(cpymo_engine *e, float time)
{
	struct cpymo_chara *ch = e->charas.chara;
	while (ch) {
		if (ch->alive) {
			ch->alive = false;
			cpymo_tween_to(&ch->alpha, 0, time);
		}

		ch = ch->next;
	}
}

void cpymo_charas_fast_kill_all(cpymo_charas * c)
{
	cpymo_charas_free(c);
	cpymo_charas_init(c);
}

error_t cpymo_charas_pos(cpymo_engine *e, int chara_id, int coord_mode, float x, float y)
{
	struct cpymo_chara *c = NULL;
	error_t err = cpymo_charas_find(&e->charas, &c, chara_id);
	CPYMO_THROW(err);

	err = cpymo_chara_convert_to_mode0_pos(e, c, coord_mode, &x, &y);
	CPYMO_THROW(err);

	cpymo_tween_assign(&c->pos_x, x);
	cpymo_tween_assign(&c->pos_y, y);
	c->pos_ease = cpymo_tween_ease_linear;

	cpymo_engine_request_redraw(e);

	return CPYMO_ERR_SUCC;
}

error_t cpymo_charas_tween_pos(
	cpymo_engine *e, int chara_id, int coord_mode, float x, float y, float time,
	int ease)
{
	struct cpymo_chara *c = NULL;
	error_t err = cpymo_charas_find(&e->charas, &c, chara_id);
	CPYMO_THROW(err);

	err = cpymo_chara_convert_to_mode0_pos(e, c, coord_mode, &x, &y);
	CPYMO_THROW(err);

	if (ease < 0) ease = 0;
	if (ease > 3) ease = 3;
	c->pos_ease = (cpymo_tween_ease)ease;
	cpymo_tween_to(&c->pos_x, x, time);
	cpymo_tween_to(&c->pos_y, y, time);

	cpymo_engine_request_redraw(e);

	return CPYMO_ERR_SUCC;
}

static void cpymo_charas_stop_all_anime(cpymo_engine *e)
{
#ifdef LOW_FRAME_RATE
	return;
#endif

	cpymo_charas *c = &e->charas;

	// 没有偏移数据时没什么可收尾的（也避免下面访问 NULL[-2]）。
	if (c->anime_pos == NULL || c->anime_pos_count == 0) {
		c->anime_owned = false;
		c->anime_pos = NULL;
		c->anime_pos_current = 0;
		c->anime_loop = 0;
		return;
	}

	struct cpymo_chara *ch = c->chara;
	
	float last_pos_x = c->anime_pos[(c->anime_pos_count - 1) * 2] * (float)e->gameconfig.imagesize_w / 540.0f;
	float last_pos_y = c->anime_pos[(c->anime_pos_count - 1) * 2 + 1] * (float)e->gameconfig.imagesize_h / 360.0f;

	/* 只把末帧偏移折进真正参与这次动画的角色。以前是无条件对全部
	 * 角色折进：全屏 quake 设了全部角色、末帧又是 0,0，看不出差别，
	 * 但只作用在部分角色上的动画会给别的角色留下位移。 */
	while (ch) {
		if (ch->play_anime) {
			cpymo_tween_assign(
				&ch->pos_x, last_pos_x + cpymo_tween_value(&ch->pos_x));
			cpymo_tween_assign(
				&ch->pos_y, last_pos_y + cpymo_tween_value(&ch->pos_y));
		}

		ch->play_anime = false;
		ch = ch->next;
	}

	if (c->anime_owned && c->anime_pos)
		free(c->anime_pos);

	c->anime_owned = false;
	c->anime_pos = NULL;
	c->anime_pos_current = 0;
	c->anime_loop = 0;

	cpymo_bg_follow_chara_quake(&e->bg, false);
}

void cpymo_charas_stop_anime(cpymo_engine *e)
{
	cpymo_charas_stop_all_anime(e);
}

void cpymo_charas_set_play_anime(cpymo_charas * c, int id)
{
#ifdef LOW_FRAME_RATE
	return;
#endif
	struct cpymo_chara *ch = NULL;
	if (cpymo_charas_find(c, &ch, id) == CPYMO_ERR_SUCC)
		ch->play_anime = true;
}

void cpymo_charas_set_all_chara_play_anime(cpymo_charas *c)
{
#ifdef LOW_FRAME_RATE
	return;
#endif
	struct cpymo_chara *ch = c->chara;
	while (ch) {
		ch->play_anime = true;
		ch = ch->next;
	}
}

static error_t cpymo_charas_anime_finished_callback(cpymo_engine *e)
{
	cpymo_engine_request_redraw(e);
	cpymo_charas_stop_all_anime(e);
	return CPYMO_ERR_SUCC;
}

static bool cpymo_charas_wait_for_anime(cpymo_engine *e, float delta_time)
{
#ifdef LOW_FRAME_RATE
	return true;
#endif

	(void)delta_time;

	if (cpymo_input_foward_key_just_pressed(e))
		return true;

	/* 帧在 cpymo_charas_update 里推进，这里只判断是否播完。
	   负数是无限循环（loop 永不降到 0），只有继续键能让它结束。*/
	cpymo_charas *c = &e->charas;
	return c->anime_loop == 0;
}

void cpymo_charas_update(cpymo_engine *e, float delta_time)
{
#ifdef LOW_FRAME_RATE
	return;
#endif

	cpymo_charas *c = &e->charas;
	if (c->anime_pos == NULL || c->anime_pos_count == 0) return;

	// period <= 0 会让下面的 while 永远转下去，直接结束这个动画，
	// 否则阻塞式脚本会永远等下去。
	if (c->anime_period <= 0.0f) {
		cpymo_charas_stop_all_anime(e);
		return;
	}

	c->anime_timer += delta_time;
	while (c->anime_timer >= c->anime_period) {
		cpymo_engine_request_redraw(e);

		c->anime_timer -= c->anime_period;
		c->anime_pos_current++;

		if (c->anime_pos_current >= c->anime_pos_count) {
			c->anime_pos_current = 0;

			// 负数是无限循环：不递减，也就永不结束。
			if (c->anime_loop > 0) c->anime_loop--;
		}
	}
}

static void cpymo_charas_setup_anime(
	cpymo_engine *e,
	float period,
	int loop_num,
	float *offsets,
	size_t offsets_xy_count,
	bool offsets_owned)
{
	cpymo_charas *c = &e->charas;

	// 已经有一个动画在跑（例如后台循环）时先收尾，再换新的。
	if (c->anime_pos) cpymo_charas_stop_all_anime(e);

	cpymo_engine_request_redraw(e);

	c->anime_period = period;
	c->anime_pos_current = 0;
	c->anime_pos_count = offsets_xy_count;
	c->anime_pos = offsets;
	c->anime_loop = loop_num;
	c->anime_owned = offsets_owned;
	c->anime_timer = 0;
}

void cpymo_charas_play_anime(
	cpymo_engine *e,
	float period,
	int loop_num,
	float *offsets,
	size_t offsets_xy_count,
	bool offsets_owned)
{
#ifdef LOW_FRAME_RATE
	if (offsets_owned) free(offsets);
	return;
#endif

	/* 阻塞式：脚本停在这一行，播完 loop_num 轮或玩家按继续键后收尾。*/
	cpymo_charas_setup_anime(
		e, period, loop_num, offsets, offsets_xy_count, offsets_owned);

	cpymo_wait_register_with_callback(
		&e->wait, 
		&cpymo_charas_wait_for_anime,
		&cpymo_charas_anime_finished_callback);
}

void cpymo_charas_play_anime_bg(
	cpymo_engine *e,
	float period,
	float *offsets,
	size_t offsets_xy_count,
	bool offsets_owned)
{
#ifdef LOW_FRAME_RATE
	if (offsets_owned) free(offsets);
	return;
#endif

	/* 非阻塞：剧情继续往下走，动画一直循环（loop = -1），
	   直到被下一次播放覆盖，或被 chara_anime_do 的 0 轮停止。*/
	cpymo_charas_setup_anime(
		e, period, -1, offsets, offsets_xy_count, offsets_owned);
}

error_t cpymo_charas_scale(cpymo_engine *e, int chara_id, float scale, float time)
{
	struct cpymo_chara *c = NULL;
	error_t err = cpymo_charas_find(&e->charas, &c, chara_id);
	CPYMO_THROW(err);

	if (scale <= 0.0f) scale = 1.0f;

	if (time > 0.0f) cpymo_tween_to(&c->scale, scale, time);
	else cpymo_tween_assign(&c->scale, scale);

	cpymo_engine_request_redraw(e);

	return CPYMO_ERR_SUCC;
}
