#ifndef INCLUDE_CPYMO_SCENE_GALLERY
#define INCLUDE_CPYMO_SCENE_GALLERY

#include "cpymo_error.h"

struct cpymo_engine;

/* 场景回想（场景鉴赏）：
 *   script/scene_list.txt 每行 `脚本名,标题[,解锁变量]`
 *   解锁变量为空表示始终可见；变量值为 0 视为未解锁（隐藏）。
 *   确认后把目标脚本名挂到解释器的 pending_change，退出后自动切换脚本。 */
error_t cpymo_scene_gallery_enter(struct cpymo_engine *);

#endif
