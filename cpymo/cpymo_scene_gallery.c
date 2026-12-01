#include "cpymo_prelude.h"
#include "cpymo_scene_gallery.h"
#include "cpymo_engine.h"
#include "cpymo_list_ui.h"
#include "cpymo_parser.h"
#include "cpymo_ui.h"
#include "cpymo_accessibility.h"
#include "cpymo_interpreter.h"
#include "../cpymo-backends/include/cpymo_backend_text.h"
#include <stdlib.h>
#include <string.h>

/* 与相册（#album）保持同一套语义：
 *   未解锁的条目**照样列出来**，只是画成锁定占位（"？？？"）且确认无效；
 *   只有解锁后才显示标题、才能跳转。 */

typedef struct {
	char *list;

	uintptr_t count;
	cpymo_str *target;
	bool *unlocked;
	cpymo_backend_text *title;
	cpymo_backend_text locked_text;

#ifdef ENABLE_TEXT_EXTRACT
	char **title_text;
#endif

	float font_size;
} cpymo_scene_gallery;

static void cpymo_scene_gallery_deleter(cpymo_engine *e, void *ui_)
{
	cpymo_scene_gallery *g = (cpymo_scene_gallery *)ui_;

	if (g->title)
		for (uintptr_t i = 0; i < g->count; ++i)
			cpymo_backend_text_free(g->title[i]);

	if (g->locked_text) cpymo_backend_text_free(g->locked_text);

#ifdef ENABLE_TEXT_EXTRACT
	if (g->title_text) {
		for (uintptr_t i = 0; i < g->count; ++i)
			if (g->title_text[i]) free(g->title_text[i]);
		free(g->title_text);
	}
#endif

	if (g->list) free(g->list);
	if (g->target) free(g->target);
	if (g->unlocked) free(g->unlocked);
}

static void *cpymo_scene_gallery_get_next(
	const cpymo_engine *e, const void *ui_data, const void *cur)
{
	const cpymo_scene_gallery *g = (const cpymo_scene_gallery *)ui_data;
	uintptr_t index = cpymo_list_ui_encode_uint_node_dec(cur);

	if (index + 1 < g->count)
		return cpymo_list_ui_encode_uint_node_enc(index + 1);
	return NULL;
}

static void *cpymo_scene_gallery_get_prev(
	const cpymo_engine *e, const void *ui_data, const void *cur)
{
	const cpymo_scene_gallery *g = (const cpymo_scene_gallery *)ui_data;
	uintptr_t index = cpymo_list_ui_encode_uint_node_dec(cur);

	if (index > 0 && index <= g->count)
		return cpymo_list_ui_encode_uint_node_enc(index - 1);
	return NULL;
}

static void cpymo_scene_gallery_draw_node(
	const cpymo_engine *e, const void *node_to_draw, float y)
{
	uintptr_t index = cpymo_list_ui_encode_uint_node_dec(node_to_draw);
	const cpymo_scene_gallery *g =
		(const cpymo_scene_gallery *)cpymo_list_ui_data_const(e);

	if (index >= g->count) return;

	if (!g->unlocked[index]) {
		cpymo_backend_text_draw(
			g->locked_text, 0, y + g->font_size,
			cpymo_color_white, 1.0f,
			cpymo_backend_image_draw_type_ui_element);
		return;
	}

	cpymo_backend_text_draw(
		g->title[index], 0, y + g->font_size, cpymo_color_white, 1.0f,
		cpymo_backend_image_draw_type_ui_element);
}

static error_t cpymo_scene_gallery_ok(struct cpymo_engine *e, void *selected)
{
	const cpymo_scene_gallery *g =
		(const cpymo_scene_gallery *)cpymo_list_ui_data_const(e);
	uintptr_t index = cpymo_list_ui_encode_uint_node_dec(selected);

	if (index >= g->count) return CPYMO_ERR_SUCC;

	/* 与相册一致：未解锁的条目点了没反应 */
	if (!g->unlocked[index]) return CPYMO_ERR_SUCC;

	char *target = (char *)malloc(g->target[index].len + 1);
	if (target == NULL) return CPYMO_ERR_OUT_OF_MEM;
	cpymo_str_copy(target, g->target[index].len + 1, g->target[index]);

	if (e->interpreter) {
		if (e->interpreter->pending_change)
			free(e->interpreter->pending_change);
		e->interpreter->pending_change = target;
	}
	else free(target);

	cpymo_accessibility_play_sound(SOUND_ENTER);
	cpymo_ui_exit(e);
	return CPYMO_ERR_SUCC;
}

#ifdef ENABLE_TEXT_EXTRACT
static error_t cpymo_scene_gallery_selection_changed(
	cpymo_engine *e, void *selected)
{
	const cpymo_scene_gallery *g =
		(const cpymo_scene_gallery *)cpymo_list_ui_data_const(e);
	uintptr_t index = cpymo_list_ui_encode_uint_node_dec(selected);

	if (index >= g->count) return CPYMO_ERR_SUCC;

	if (!g->unlocked[index]) {
		cpymo_a11y_speak("？？？");
		return CPYMO_ERR_SUCC;
	}

	if (g->title_text && g->title_text[index])
		cpymo_a11y_speak(g->title_text[index]);

	return CPYMO_ERR_SUCC;
}
#endif

error_t cpymo_scene_gallery_enter(cpymo_engine *e)
{
	cpymo_scene_gallery *g = NULL;

	error_t err = cpymo_list_ui_enter(
		e, (void **)&g, sizeof(cpymo_scene_gallery),
		&cpymo_scene_gallery_draw_node,
		&cpymo_scene_gallery_ok,
		&cpymo_scene_gallery_deleter,
		(void *)0,
		&cpymo_scene_gallery_get_next,
		&cpymo_scene_gallery_get_prev,
		false,
		5);
	CPYMO_THROW(err);

	cpymo_list_ui_enable_loop(e);

	g->list = NULL;
	g->target = NULL;
	g->unlocked = NULL;
	g->title = NULL;
	g->locked_text = NULL;
#ifdef ENABLE_TEXT_EXTRACT
	g->title_text = NULL;
#endif

	size_t list_size = 0;
	err = cpymo_assetloader_load_script(
		&g->list, &list_size, "scene_list", &e->assetloader);
	if (err != CPYMO_ERR_SUCC) {
		cpymo_ui_exit(e);
		return err;
	}

	cpymo_parser p;
	cpymo_parser_init(&p, g->list, list_size);

	g->count = 0;
	do {
		cpymo_str target = cpymo_parser_curline_pop_commacell(&p);
		cpymo_str_trim(&target);
		if (target.len) g->count++;
	} while (cpymo_parser_next_line(&p));

	if (g->count == 0) {
		free(g->list);
		g->list = NULL;
		cpymo_ui_exit(e);
		return CPYMO_ERR_NO_MORE_CONTENT;
	}

	cpymo_parser_reset(&p);

	g->target = (cpymo_str *)malloc(
		(sizeof(cpymo_str) + sizeof(cpymo_backend_text)) * g->count);
	g->unlocked = (bool *)malloc(sizeof(bool) * g->count);

	if (g->target == NULL || g->unlocked == NULL) {
		free(g->list);
		g->list = NULL;
		cpymo_ui_exit(e);
		return CPYMO_ERR_OUT_OF_MEM;
	}

	g->title = (cpymo_backend_text *)(g->target + g->count);
	for (uintptr_t i = 0; i < g->count; ++i)
		g->title[i] = NULL;

	const cpymo_gameconfig *c = &e->gameconfig;
	g->font_size = c->fontsize / 240.0f * c->imagesize_h * 0.8f;

	float locked_w = 0;
	err = cpymo_backend_text_create(
		&g->locked_text, &locked_w, cpymo_str_pure("？？？"), g->font_size);
	if (err != CPYMO_ERR_SUCC) {
		g->locked_text = NULL;
		free(g->list);
		g->list = NULL;
		cpymo_ui_exit(e);
		return err;
	}

#ifdef ENABLE_TEXT_EXTRACT
	g->title_text = (char **)malloc(sizeof(char *) * g->count);
	for (uintptr_t i = 0; i < g->count; ++i) g->title_text[i] = NULL;
	cpymo_list_ui_set_selection_changed_callback(
		e, &cpymo_scene_gallery_selection_changed);
#endif

	uintptr_t i = 0;
	do {
		cpymo_str target = cpymo_parser_curline_pop_commacell(&p);
		cpymo_str title = cpymo_parser_curline_pop_commacell(&p);
		cpymo_str unlock = cpymo_parser_curline_pop_commacell(&p);

		cpymo_str_trim(&target);
		cpymo_str_trim(&title);
		cpymo_str_trim(&unlock);

		if (target.len == 0) continue;

		g->target[i] = target;

		/* 与音乐盒一致的三档语义：
		   第 3 列省略 -> 全部解锁；写 - / played -> 进入过该脚本（看过这个场景）；
		   其它 -> 当变量名，非 0 才解锁。 */
		if (unlock.len == 0) {
			g->unlocked[i] = true;
		}
		else if (cpymo_str_equals_str(unlock, "played")
			|| cpymo_str_equals_str(unlock, "-")) {
			/* 有 #标签 就按「到达过该标签」，否则按「进入过该脚本」 */
			uint64_t h;
			cpymo_str_hash_init(&h);
			cpymo_str_hash_append_cstr(&h, "scene:");
			cpymo_str_hash_append(&h, target);
			g->unlocked[i] = cpymo_hash_flags_check(&e->flags, h);
		}
		else {
			g->unlocked[i] = cpymo_vars_get(&e->vars, unlock) != 0;
		}

#ifdef ENABLE_TEXT_EXTRACT
		g->title_text[i] = cpymo_str_copy_malloc(title);
#endif

		float width;
		err = cpymo_backend_text_create(&g->title[i], &width, title, g->font_size);
		if (err != CPYMO_ERR_SUCC) {
			for (uintptr_t k = 0; k < g->count; ++k)
				if (g->title[k]) cpymo_backend_text_free(g->title[k]);
			free(g->list);
			g->list = NULL;
			cpymo_ui_exit(e);
			return err;
		}

		i++;
	} while (cpymo_parser_next_line(&p) && i < g->count);

	g->count = i;

	uintptr_t first = 0;
	while (first < g->count && !g->unlocked[first]) first++;
	if (first >= g->count) first = 0;

	cpymo_list_ui_set_current_node(e, cpymo_list_ui_encode_uint_node_enc(first));

#ifdef ENABLE_TEXT_EXTRACT
	if (g->unlocked[first] && g->title_text[first])
		cpymo_a11y_speak(g->title_text[first]);
	else cpymo_a11y_speak("？？？");
#endif

	return CPYMO_ERR_SUCC;
}
