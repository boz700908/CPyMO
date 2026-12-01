#include "cpymo_prelude.h"
#include "cpymo_scene_gallery.h"
#include "cpymo_engine.h"
#include "cpymo_list_ui.h"
#include "cpymo_parser.h"
#include "cpymo_ui.h"
#include "cpymo_accessibility.h"
#include "cpymo_interpreter.h"
#include "cpymo_ui_patch.h"
#include "cpymo_ui_extra.h"
#include "../cpymo-backends/include/cpymo_backend_text.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

/* 与音乐盒（cpymo_music_box.c）同一套写法：
 *   - 列表交给 cpymo_list_ui，同样的 nodes_per_screen / 循环 / 无障碍回调；
 *   - 条目补丁层（cpymo.ui.item_set / item_hide / item_add）页面键 "scene"；
 *   - 未解锁条目照样列出，画「？？？」，确认无效（与相册一致）。 */

#if CPYMO_FEATURE_LEVEL >= 1
#define CPYMO_SCENE_GALLERY_UI_PATCH(e) \
	((e)->feature_level >= 1 ? &(e)->lua.ui_patch : NULL)
#else
#define CPYMO_SCENE_GALLERY_UI_PATCH(e) NULL
#endif

typedef struct {
	char *list;

	uintptr_t count;
	cpymo_str *target;       /* 目标脚本[#标签] */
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
			if (g->title[i]) cpymo_backend_text_free(g->title[i]);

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
	const cpymo_ui_patch *patch = CPYMO_SCENE_GALLERY_UI_PATCH(e);
	uintptr_t index = cpymo_list_ui_encode_uint_node_dec(cur);

	/* 追加项接在最后一个场景之后 */
	if (index >= g->count) {
		uintptr_t k = index - g->count + 1;
		if (k < cpymo_ui_patch_extra_count(patch, CPYMO_UI_PATCH_PAGE_SCENE))
			return cpymo_list_ui_encode_uint_node_enc(g->count + k);
		return NULL;
	}

	for (uintptr_t n = 0; n < g->count; ++n) {
		if (++index >= g->count) break;
		if (cpymo_ui_patch_hidden(
			patch, CPYMO_UI_PATCH_PAGE_SCENE, (int)index))
			continue;
		return cpymo_list_ui_encode_uint_node_enc(index);
	}

	if (cpymo_ui_patch_extra_count(patch, CPYMO_UI_PATCH_PAGE_SCENE) > 0)
		return cpymo_list_ui_encode_uint_node_enc(g->count);

	return NULL;
}

static void *cpymo_scene_gallery_get_prev(
	const cpymo_engine *e, const void *ui_data, const void *cur)
{
	const cpymo_scene_gallery *g = (const cpymo_scene_gallery *)ui_data;
	const cpymo_ui_patch *patch = CPYMO_SCENE_GALLERY_UI_PATCH(e);
	uintptr_t index = cpymo_list_ui_encode_uint_node_dec(cur);

	if (index >= g->count) {
		if (index > g->count)
			return cpymo_list_ui_encode_uint_node_enc(index - 1);

		for (uintptr_t n = g->count; n > 0; --n) {
			uintptr_t i = n - 1;
			if (cpymo_ui_patch_hidden(
				patch, CPYMO_UI_PATCH_PAGE_SCENE, (int)i))
				continue;
			return cpymo_list_ui_encode_uint_node_enc(i);
		}
		return NULL;
	}

	for (uintptr_t n = 0; n < g->count; ++n) {
		if (index == 0) return NULL;
		--index;
		if (cpymo_ui_patch_hidden(
			patch, CPYMO_UI_PATCH_PAGE_SCENE, (int)index))
			continue;
		return cpymo_list_ui_encode_uint_node_enc(index);
	}

	return NULL;
}

static void cpymo_scene_gallery_draw_node(
	const cpymo_engine *e, const void *node_to_draw, float y)
{
	uintptr_t node_index = cpymo_list_ui_encode_uint_node_dec(node_to_draw);
	const cpymo_scene_gallery *g =
		(const cpymo_scene_gallery *)cpymo_list_ui_data_const(e);
	const cpymo_ui_patch *patch = CPYMO_SCENE_GALLERY_UI_PATCH(e);

	if (node_index >= g->count) {
		int extra = cpymo_ui_patch_extra_index(
			patch, CPYMO_UI_PATCH_PAGE_SCENE, g->count, node_index);
		if (extra >= 0) {
			const char *extra_text = cpymo_ui_patch_extra_text(
				patch, CPYMO_UI_PATCH_PAGE_SCENE, (size_t)extra);
			cpymo_ui_extra_draw_text(extra_text, 0, y, g->font_size);
		}
		return;
	}

	if (cpymo_ui_patch_hidden(
		patch, CPYMO_UI_PATCH_PAGE_SCENE, (int)node_index))
		return;

	/* 未解锁：画「？？？」，不画真标题 */
	if (!g->unlocked[node_index]) {
		if (g->locked_text)
			cpymo_backend_text_draw(
				g->locked_text, 0, y + g->font_size,
				cpymo_color_white, 1.0f,
				cpymo_backend_image_draw_type_ui_element);
		return;
	}

	const char *patched = cpymo_ui_patch_text(
		patch, CPYMO_UI_PATCH_PAGE_SCENE, (int)node_index, NULL);
	if (patched && *patched) {
		cpymo_ui_extra_draw_text(patched, 0, y, g->font_size);
		return;
	}

	cpymo_backend_text_draw(
		g->title[node_index], 0, y + g->font_size, cpymo_color_white, 1.0f,
		cpymo_backend_image_draw_type_ui_element);
}

static error_t cpymo_scene_gallery_ok(struct cpymo_engine *e, void *selected)
{
	const cpymo_scene_gallery *g =
		(const cpymo_scene_gallery *)cpymo_list_ui_data_const(e);
	uintptr_t node_index = cpymo_list_ui_encode_uint_node_dec(selected);

	/* 追加项不是场景，点击只派发给 Lua 回调 */
	if (node_index >= g->count) {
#if CPYMO_FEATURE_LEVEL >= 1
		cpymo_lua_ui_page_click(
			&e->lua, CPYMO_UI_PATCH_PAGE_SCENE,
			(int)(node_index - g->count));
#endif
		return CPYMO_ERR_SUCC;
	}

	/* 未解锁点了没反应（与相册一致） */
	if (!g->unlocked[node_index]) return CPYMO_ERR_SUCC;

#if CPYMO_FEATURE_LEVEL >= 1
	if (cpymo_lua_ui_item_click(
		&e->lua, CPYMO_UI_PATCH_PAGE_SCENE, (int)node_index))
		return CPYMO_ERR_SUCC;
#endif

	char *target = (char *)malloc(g->target[node_index].len + 1);
	if (target == NULL) return CPYMO_ERR_OUT_OF_MEM;
	cpymo_str_copy(target, g->target[node_index].len + 1, g->target[node_index]);

	if (e->interpreter) {
		if (e->interpreter->pending_change)
			free(e->interpreter->pending_change);
		e->interpreter->pending_change = target;

		/* 进重播模式：不自动存档；场景演到「接下一章」时由解释器送回本页 */
		e->extra_replay = true;
		if (e->extra_bgm) free(e->extra_bgm);
		{
			const char *bgm = cpymo_audio_get_bgm_name(e);
			e->extra_bgm = (bgm && *bgm) ? cpymo_str_copy_malloc(cpymo_str_pure(bgm)) : NULL;
		}
	}
	else free(target);

	cpymo_accessibility_play_sound(SOUND_ENTER);
	cpymo_ui_exit(e);
	return CPYMO_ERR_SUCC;
}

#ifdef ENABLE_TEXT_EXTRACT
static error_t cpymo_scene_gallery_selection_changed(cpymo_engine *e, void *selected)
{
	const cpymo_scene_gallery *g =
		(const cpymo_scene_gallery *)cpymo_list_ui_data_const(e);
	const cpymo_ui_patch *patch = CPYMO_SCENE_GALLERY_UI_PATCH(e);
	uintptr_t node_index = cpymo_list_ui_encode_uint_node_dec(selected);

	if (node_index >= g->count) {
		int extra = cpymo_ui_patch_extra_index(
			patch, CPYMO_UI_PATCH_PAGE_SCENE, g->count, node_index);
		if (extra >= 0) {
			const char *t = cpymo_ui_patch_extra_text(
				patch, CPYMO_UI_PATCH_PAGE_SCENE, (size_t)extra);
			if (t && *t) cpymo_a11y_speak(t);
		}
		return CPYMO_ERR_SUCC;
	}

	if (cpymo_ui_patch_hidden(
		patch, CPYMO_UI_PATCH_PAGE_SCENE, (int)node_index))
		return CPYMO_ERR_SUCC;

	/* 未解锁只念「？？？」 */
	if (!g->unlocked[node_index]) {
		cpymo_a11y_speak("？？？");
		return CPYMO_ERR_SUCC;
	}

	const char *patched = cpymo_ui_patch_text(
		patch, CPYMO_UI_PATCH_PAGE_SCENE, (int)node_index, NULL);
	if (patched && *patched) cpymo_a11y_speak(patched);
	else if (g->title_text && g->title_text[node_index])
		cpymo_a11y_speak(g->title_text[node_index]);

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
	for (uintptr_t i = 0; i < g->count; ++i) g->title[i] = NULL;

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

		if (unlock.len == 0) {
			g->unlocked[i] = true;
		}
		else if (cpymo_str_equals_str(unlock, "played")
			|| cpymo_str_equals_str(unlock, "-")) {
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
			for (uintptr_t k = 0; k < g->count; ++k) {
				if (g->title[k]) {
					cpymo_backend_text_free(g->title[k]);
					g->title[k] = NULL;
				}
			}
			free(g->list);
			g->list = NULL;
			cpymo_ui_exit(e);
			return err;
		}

		i++;
	} while (cpymo_parser_next_line(&p) && i < g->count);

	g->count = i;

	cpymo_ui_patch_set_base(
		CPYMO_SCENE_GALLERY_UI_PATCH(e), CPYMO_UI_PATCH_PAGE_SCENE, g->count);

	cpymo_list_ui_set_current_node(e, cpymo_list_ui_encode_uint_node_enc(0));

#ifdef ENABLE_TEXT_EXTRACT
	if (g->unlocked[0] && g->title_text[0]) cpymo_a11y_speak(g->title_text[0]);
	else cpymo_a11y_speak("？？？");
#endif

	return CPYMO_ERR_SUCC;
}
