
```
   __________        __  _______
  / ____/ __ \__  __/  |/  / __ \
 / /   / /_/ / / / / /|_/ / / / /
/ /___/ ____/ /_/ / /  / / /_/ /
\____/_/    \__, /_/  /_/\____/
           /____/
```

![BANNER](https://github.com/Strrationalism/CPyMO/raw/main/cpymo-backends/3ds/banner.png)

![LICENSE](https://www.gnu.org/graphics/agplv3-88x31.png)

此项目仅用于您运行**合法持有**的游戏软件副本，持有盗版副本可能会让您面临法律问题。
这是一个使用C实现的pymo引擎的复刻，以方便在各种平台上制作并运行pymo游戏。

如果你需要使用CPyMO制作游戏，可以参见[CPyMO + YukimiScript开发模板](https://github.com/Strrationalism/CPyMO-YukimiScript-Template)。

仓库根另有两份中文文档：[`CPyMO 开发与移植指南.md`](CPyMO%20%E5%BC%80%E5%8F%91%E4%B8%8E%E7%A7%BB%E6%A4%8D%E6%8C%87%E5%8D%97.md) 讲从零写一个游戏、以及把别人的 PyMO 游戏移植过来的完整流程；[`CPyMO 指令参考.md`](CPyMO%20%E6%8C%87%E4%BB%A4%E5%8F%82%E8%80%83.md) 逐条列出引擎实际支持的脚本命令，PyMO 与 YukimiScript 两种写法并列。

pymo参见：<https://github.com/pymo/pymo>

# 常见问题

## 运行秋之回忆、秋之回忆2、缘之空时弹出“请安装MO2PyMO补丁”的提示应该怎么办

在[这里](https://github.com/PyMO-Ecosphere/MO2PyMO)按提示下载安装MO2PyMO补丁。

## 在3DS上没有声音怎么办

你需要确保已经Dump了3DS的DSP固件。
如果你没有Dump，那么你需要先安装DSP1（<https://github.com/zoogie/DSP1/releases/tag/v1.0> ），并使用它Dump你的3DS的DSP固件。

## 如何启动Windows版CPyMO

把`cpymo.exe`复制到游戏文件夹并双击启动。

## 各平台该下载哪一个

发布产物都自带运行时资源（音效、启动音乐、语音库），不需要另外下载。

平台            | 产物                                              | 说明
--------------- | ------------------------------------------------- | ----
Windows         | `cpymo.exe`                                       | **单个 exe**。启动音乐、音效与读屏桥 Tolk 都已编进 exe，首次用到语音时自解析到 `%LOCALAPPDATA%\CPyMO\runtime\`。
Linux           | `.deb` / `.rpm` / `.pkg.tar.zst` / `.apk` / `.AppImage` | 安装后就是 `/usr/bin/cpymo` 一个文件；AppImage 是单个可执行文件，`chmod +x` 后直接运行。
macOS           | `CPyMO-*.dmg`                                     | 内含 `CPyMO.app`。未签名也未公证，首次请右键→打开，或执行 `xattr -dr com.apple.quarantine /Applications/CPyMO.app`。
Nintendo Switch | `cpymo.nro`                                        | **单文件**。语音库、音效与启动音乐都打进 romfs，只拷一个文件就能完整出声；想换音库或音效时把文件放到 `sdmc:/switch/` 下（`tts/` 目录与同级 wav），外置优先。

其余平台沿用各自原有的产物格式：3DS 是 `cpymo.cia` / `cpymo.3dsx`，PSP 是 `EBOOT.PBP`，PS Vita 是 `cpymo.vpk`，Wii 是 `boot.dol`，Android 是 `apk`，iOS 是 `ipa`，Web 是 Emscripten 的 `html`。

### 普通版与无障碍版

有语音输出通道的平台，两版成对发布，命名与 GitHub Actions 的产物名完全一致：

平台 | 普通版 | 无障碍版
---- | ------ | --------
Windows / Linux / macOS | `CPyMO for Windows x64`（x86、ARM64、ARM64EC、Linux x64、macOS x64、macOS Apple Silicon 同理） | 同名后加 `(Accessibility)`
Android | `CPyMO for Android` | `CPyMO for Android (Accessibility)`
iOS | `CPyMO for iOS` | `CPyMO for iOS (Accessibility)`
Web | `CPyMO for Web` | `CPyMO for Web (Accessibility)`
Nintendo Switch | `CPyMO for Nintendo Switch` | `CPyMO for Nintendo Switch (Accessibility)`

两版用同一套构建脚本、同一套打包流程，区别只在是否开启无障碍编译开关；无障碍版不会改变普通版的产物。

3DS、PSP、PS Vita、Wii、UWP 以及 SDL 1.2 的两个桌面版本只发普通版。这些运行环境里没有可用的语音输出通道（Tolk、Speech Dispatcher、NSSpeechSynthesizer 与各主机原生 TTS 都没有对应实现），所以不另发一个「装了也不出声」的无障碍版。

## 各平台的功能支持级别

这一节的「级别」说的是构建支持的功能能力；下面「平台支持列表」里的三个梯队讲的是游戏能跑到什么程度，两者不是一回事。

CPyMO 用编译期常量 `CPYMO_FEATURE_LEVEL` 标记一个构建支持到哪一级功能，级别越高能跑的脚本越多；低级别构建遇到不认识的命令只打印警告然后跳过，不会崩。

- **Level 0**：原始 CPyMO 的引擎能力，直接运行 PyMO / YukimiScript 脚本。遇到 `#lua` 块会打印一条未知命令警告后继续。
- **Level 1**：在 Level 0 之上接入 Lua 5.4（`#lua` 块与 `cpymo.*` 系列 API）。渲染后端与 Level 0 完全一致，不需要更强的硬件，只是多占一点内存。完全不用 `#lua` 的游戏在两级下表现相同。
- **Level 2 / 3**：图形后端增强（旋转、缩放、加法混合等），**尚未实现**，目前没有任何平台的产物到这两级。

Level 2 / 3 的完整设计与排期见 [`CPyMO HD.md`](CPyMO%20HD.md)。

平台 | 级别 | 说明
---- | ---- | ----
Windows x64 / x86 / ARM64 / ARM64EC | Level 1 | 普通版与无障碍版都是
Linux x64 | Level 1 | 同上
macOS x64 / Apple Silicon | Level 1 | 同上
Android | Level 1 | 同上
iOS | Level 1 | 同上
Web（Emscripten） | Level 1 | 同上
Windows（SDL 1.2） | Level 1 | 只发普通版
Linux（SDL 1.2） | Level 1 | 只发普通版
CPyMO ASCII Art | Level 1 | 终端后端，用于调试
Nintendo Switch | Level 0 | 构建脚本没有 Lua 开关
Nintendo 3DS | Level 0 | 同上
Nintendo Wii | Level 0 | 同上
Sony PSP | Level 0 | 同上
Sony PS Vita | Level 0 | 构建脚本固定 `-DDISABLE_AUTOSAVE`，与 Level 1 编译期冲突
Universal Windows Platform | Level 0 | 显式源文件清单，未接 Lua
CPyMO Text | Level 0 | 构建脚本固定 `-DLOW_FRAME_RATE`，与 Level 1 编译期冲突

切换级别只需改该平台的构建参数：CMake 用 `-DENABLE_LUA=ON`，Makefile 用 `LUA=1`，两者都会加上 `-DCPYMO_FEATURE_LEVEL=1 -DLINK_WITH_ONELUA`。上表里标 Level 0 的主机后端若要升级，得先解决它与 `-DDISABLE_AUTOSAVE` / `-DLOW_FRAME_RATE` 的编译期冲突。

## 是否支持变量输入

这里的「变量输入」指脚本命令 `input <变量> [提示]`：弹出一个输入框，把结果写进变量。CPyMO 的变量是 int32，所以只接受 0-9 与前导负号，退格删除，回车确认（空输入按 0），ESC 取消并保持原值。这条命令属于引擎核心，**与 Feature Level 无关**，Level 0 的产物同样可用；无障碍版还会把提示文本朗读一次。

平台是否真能输入，取决于后端有没有实现 `cpymo_backend_input_text_begin / end / poll`。这三个函数是弱符号，没有实现的后端在运行期地址为 NULL，此时命令会打印

```
[Warning] Backend does not support text input, the "input" command is skipped.
```

然后不写变量、直接结束，脚本照常往下走，不会卡在输入框上。

平台 | 变量输入 | 说明
---- | -------- | ----
Windows / Linux / macOS | 支持 | 物理键盘
Android / iOS | 支持 | 调用系统软键盘
Web（Emscripten） | 支持 | 浏览器输入法
Nintendo Switch | 预期支持 | 复用 SDL2 后端，`begin()` 会调用 `SDL_StartTextInput()`，devkitPro 的移植把它映射到系统软键盘；万一收不到字符，仍可用 ESC 取消。未在真机验证。
Sony PSP / PS Vita | 不支持 | 后端只编译各自目录的 `.c`，没有这三个弱符号的实现，命令被跳过（见上文警告）
Nintendo 3DS / Wii / UWP / SDL 1.2 桌面 / CPyMO Text / ASCII Art | 不支持 | 后端未实现，命令被跳过（见上文警告）

## 在3DS/PSP/Wii上运行游戏时，我需要对游戏的数据包进行转换？

一般情况下，3DS和PSP版本CPyMO可以直接运行s60v5版本，如果你想获得更好的体验或者你在使用Wii，可以下载[CPyMO GUITool](https://github.com/PyMO-Ecosphere/CPyMO-GUITool)来创建面向3DS、PSP和Wii的游戏包。

# 平台支持列表

## 第一梯队

**CPyMO主要在这些平台上开发，并将主要在这些平台上进行测试和除错。**

平台               | 后端 | 视频播放器 | 音频支持            | 字体支持          | 额外功能
----------------- | ---- | -------- | ------------------ | ---------------- | -------
Windows           | SDL2 | FFmpeg   | FFmpeg, SDL2_mixer | 加载系统字体       | 视障帮助
Nintendo 3DS      | 3DS  | FFmpeg   | FFmpeg             | 自带字体          | 游戏选择器
Sony PSP          | SDL2 | 无       | FFmpeg             | 外置字体          | 游戏选择器

## 第二梯队

**CPyMO可以编译到这些平台，但没有进行全面的测试。**

平台            | 后端  | 视频播放器 | 音频支持            | 字体支持     | 额外功能
--------------- | ---- | -------- | ------------------ | ----------- | ---------------
Linux           | SDL2 | FFmpeg   | FFmpeg, SDL2_mixer | 外置字体     | 视障帮助
macOS           | SDL2 | FFmpeg   | FFmpeg, SDL2_mixer | 加载系统字体  | 视障帮助
iOS             | SDL2 | FFmpeg   | FFmpeg             | 外置字体     | 游戏选择器,视障帮助
Nintendo Switch | SDL2 | FFmpeg   | FFmpeg             | 加载系统字体  | 游戏选择器,视障帮助
UWP             | SDL2 | FFmpeg   | FFmpeg             | 加载系统字体  | 游戏选择器
Emscripten      | SDL2 | FFmpeg   | FFmpeg, SDL2_mixer | 外置字体     | 视障帮助
Android         | SDL2 | FFmpeg   | FFmpeg             | 外置字体     | 游戏选择器,视障帮助

## 第三梯队

**CPyMO可以编译到这些平台，但可能有部分次要功能不可用。**

平台               | 后端       | 视频播放器 | 音频支持                       | 字体支持      | 额外功能
----------------  | --------- | --------- | ---------------------------- | ---------- | ----------
Sony PS Vita      | SDL2      | 不支持     | SDL2_mixer                   | 外置字体     | 游戏选择器
Nintendo Wii      | SDL 1.2   | 不支持     | SDL_mixer                    | 外置字体     | 游戏选择器
Windows (SDL 1.2) | SDL 1.2   | FFmpeg    | FFmpeg, SDL_mixer            | 加载系统字体  |
Linux (SDL 1.2)   | SDL 1.2   | FFmpeg    | FFmpeg, SDL_mixer            | 外置字体     |
POSIX (ASCII ART) | ASCII ART | 不支持     | 不支持                        | 外置字体     | 在控制台上操作并输出画面
POSIX (Text)      | Text      | 不支持     | 不支持                        | 无需        | 在控制台上操作并输出游戏文本

**注：SDL 1.2后端不支持对Alpha图像再次设置透明度。**

# 与pymo行为差异

* CPyMO的存档位置和存档格式与pymo不同，不能与之互换。
* CPyMO不会考虑MID格式的音频播放。
* CPyMO的蒙版渐变动画效果与PyMO不同。
* 涉及动画时间曲线的部分CPyMO均做了缓动效果，而pymo则使用线性效果。
* CPyMO的菜单和UI与PyMO不同。
* CPyMO不支持预载，预载选项会被CPyMO直接忽略。
* CPyMO忽略除字体大小以外所有的字体设置，将自动启用字体阴影和字体反锯齿。
* 音效支持**4 路同时播放**（`#se 文件名,<循环>[,<通道 1-4>]`，同一通道再播只顶掉自己），PyMO 只有一路。
* `#vo 文件名[,声相]` 可指定声相（-100 全左 … 100 全右），PyMO 没有这个参数。
* `#bg` 支持**缩放百分比**（第 6 个参数 `zoom`，100 为原尺寸，以背景中心为锚点）；`#chara_pos` 支持**毫秒补间**与**缓动曲线**（第 5、6 个参数）。
* 停止类命令支持**毫秒淡出**：`#bgm_stop [ms]`、`#se_stop [id[,ms]]`、`#vo_stop [ms]`；淡出在混音回调里推进，不阻塞脚本。
* 另有 PyMO 没有的命令：`#vo_stop`、`#msgoff` / `#msgon`（只藏对话框、文字照常）、`#volume <bgm|se|vo>,<0-100>`、`#save`、`#backlog`、`#scenes`。
* 鉴赏解锁：CG **看过**自动解锁；音乐默认**全部解锁**（保持旧游戏行为），`music_list` 第 3 列写 `played` 才按「听过」判定、写变量名则按变量判定。未解锁条目照样列出但显示「？？？」，**朗读也念「？？？」，不泄露标题**。
* 已读标记与全局变量除退出/存档时写盘外，**每 30 秒自动落盘一次**（PyMO 只在退出与存档时写；Android 上进程常被杀，不落盘就会白读）。

# 由SDL2支持的桌面平台 (Windows、Linux与macOS)

## 额外依赖

你需要使用vcpkg包管理器安装以下依赖：

* SDL2
* ffmpeg

如果你使用Microsoft Visual Studio，默认的CMakeSettings.json中指示的依赖版本为x64-windows-static。

如果你需要在macOS上运行，那么你需要首先安装libxcb:

```bash
brew install libxcb
```

## 全屏

按下Alt + Enter键可在全屏/窗口模式中切换。

## 在Windows下使用nmake进行构建

首先你需要确保：

* 你已经构建了当前平台的SDL2库，并将二进制目录（含有include和lib文件夹）设置为环境变量%SDL2%（或通过nmake的-a参数传入）。
* 你已经构建了当前平台的FFmpeg库，并将二进制目录（含有include和lib文件夹）设置为环境变量%FFMPEG%（或通过nmake的-a参数传入）。
* 已经安装了某一版本的Windows SDK和MSVC编译器工具链。

关于音频支持，将会按照以下路径进行检查：

* 将会首先检查环境变量FFMPEG是否存在，它需要指向FFMPEG二进制库目录，如果存在则会编译生成依赖于FFMPEG并带有播放视频功能的CPyMO。
* 如果FFMPEG环境变量不存在，则会检查环境变量SDL2_MIXER是否存在，它需要指向SDL2_MIXER的二进制库目录，如果存在则编译生成依赖于SDL2_MIXER的CPyMO。
* 如果两个环境变量均不存在则编译生成不能播放音频和视频文件的CPyMO。

除此之外，你还可以使用以下编译开关：

* 若`NO_CONSOLE`环境变量存在或通过-a传入并设置为1，则禁用命令行窗口，使得CPyMO仅创建一个游戏窗口。
* 若`RC_FILE`环境变量存在或通过-a传入，则允许传入用户指定的资源文件（主要用于修改图标）。
* 若`TARGET`环境变量存在或通过-a传入，则允许用户通过TARGET指定输出的可执行文件名称。
* 若`ENABLE_TEXT_EXTRACT_COPY_TO_CLIPBOARD`环境变量为1或通过-a传入1，则将会导出游戏文本到剪切板（用于视障玩家）。
* 若`ENABLE_EXIT_CONFIRM`环境变量为1或通过-a传入1，则会在退出游戏时询问是否要退出。
* 若`LEAKCHECK`环境变量为1或通过-a传入1，则会启动stb_leakcheck进行内存泄漏检查。
* 若`DISABLE_VSYNC`环境变量为1或通过-a传入1，则禁用垂直同步并以最高可能帧率运行。

之后启动Visual Studio开发人员命令提示符，使用cd命令进入`cpymo-backends/sdl2`目录，执行`nmake -f Makefile.Win32`即可构建CPyMO。

## 使用GNU Make进行构建

1. 你需要安装SDL2，可以选择直接安装`libsdl2-dev`，或者将SDL2的预编译二进制库存入环境变量`SDL2`中。
2. 如果你需要使用FFmpeg播放音频和视频，可以选择安装以下库，或者将其预编译的库存入环境变量`FFmpeg`中：
    * libavformat-dev
    * libavutil-dev
    * libavcodec-dev
    * libswscale-dev
    * libswresample-dev
3. 如果你需要使用SDL2_mixer播放音频，则可以选择安装`libsdl2-mixer-dev`，或者将SDL2_mixer的预编译二进制库存入环境变量`SDL2_mixer`中，并定义环境变量`export USE_SDL2_MIXER=1`.
4. 如果你不想播放音视频，可直接定义`export DISABLE_AUDIO=1`。
5. 通过定义`TARGET`环境变量来指定输出文件名的名称。
6. 通过定义`DEBUG=1`环境变量来启动调试信息，之后便可使用gdb进行调试。
7. 执行`make -j`即可产生可执行文件。

在Windows下，你也许需要拷贝以下dll文件到可执行文件目录才可以在非MSYS2环境下运行CPyMO并启动调试：

* avcodec-58.dll
* avformat-58.dll
* avutil-56.dll
* libwinpthread-1.dll
* SDL2.dll
* swresample-3.dll

在构建之前，你可以进行一些配置：

* 使用`RC_FILE`环境变量可以自定义RC文件。（仅Windows）
* 使`NO_CONSOLE`环境变量为`1`可以禁止CPyMO创建控制台窗口。（仅Windows）
* 使`ENABLE_TEXT_EXTRACT_COPY_TO_CLIPBOARD`环境变量为`1`可将游戏文本复制到控制台上。（用于视障玩家）
* 若`ENABLE_EXIT_CONFIRM`环境变量为1或通过-a传入1，则会在退出游戏时询问是否要退出。
* 若`LEAKCHECK`环境变量为1或通过-a传入1，则会启动stb_leakcheck进行内存泄漏检查。
* 若`DISABLE_VSYNC`环境变量为1或通过-a传入1，则禁用垂直同步并以最高可能帧率运行。
* 若`CPYMO_MAX_SAVES`传入，则根据这个值设置最大存档个数。
* 若`CPYMO_LANG`传入，则根据这个值设置编译后的默认语言。

# Nintendo 3DS 平台

[在Universal Updater应用商店中查看](https://db.universal-team.net/3ds/cpymo)

## 额外依赖

* devkitPro + 3ds dev
* FFmpeg 5.0

### 编译3DS用的FFmpeg依赖

在终端或devkitPro的MSYS2控制台（如果你使用Windows的话），cd到`cpymo-backends/3ds/`目录下，执行`./build-3ds-ffmpeg.sh`，这将为3DS编译FFmpeg。

## 产生3dsx与cia文件

于`./cpymo-backends/3ds/`目录下执行`make`即可生成3dsx程序。

如果你需要创建cia文件，首先需要确保已经安装了`makerom`命令，之后在`./cpymo-backends/3ds/`下执行`make cia`即可。

你可以在 <https://github.com/3DSGuy/Project_CTR> 找到makerom的可执行文件。

## 启动

**你需要确保你的SD卡没有打开写保护。**
你需要将你的游戏放置于SD卡的`/pymogames/`下，保证路径中只有半角英文、数字和下划线，之后该游戏便会被CPyMO for 3DS检测到。
如果你已经安装了Citra且citra命令可用，你可以直接使用`make run`来调用Citra模拟器来启动CPyMO。

CPyMO for 3DS支持3D显示，可使用3D滑块来打开3D显示功能。
按下START键可以快速退出CPyMO。
按下SELECT键在四种屏幕模式之间切换。
ZL和ZR键功能和A、Y键相同，用于单手操作。

**如果你无法启动cia版本，可以尝试启动3dsx版本。**

### 以调试模式启动

如果你需要查看CPyMO控制台，你需要在游戏列表中**按住L键**，同时按下A键选择游戏，即可激活调试模式。
在这种模式下，下屏会显示CPyMO控制台，Start键将不再可用，对话文本会被强制显示在上屏。

### 如何启动3DSX版本？

1. 将cpymo.3dsx放入SD卡的3ds目录下。
2. 启动Homebrew Launcher，建议使用这里的Homebrew Launcher Dummy（<https://github.com/PabloMK7/homebrew_launcher_dummy> ）。
3. 执行cpymo.3dsx。

## 为3DS适配游戏

如果你需要为3DS适配PyMO游戏，那么建议你使用以下参数：

* 分辨率：400×300 (3DS分辨率为400x240，但支持向外扩展适应全屏）
* 音频格式：ogg，16bit signed little-endian，32000Hz
* 背景格式：jpg
* 其他图片：带透明通道的png，不要使用额外的mask灰阶图片
* platform参数：pygame
* 默认字体大小：28
* 视频格式：H264 MP4，低于30FPS，仅New 3DS系列支持播放视频

## 关于字体

3DS版本的CPyMO不会加载游戏中自带的字体或者其他TTF字体，而是使用[思源黑体](https://github.com/adobe-fonts/source-han-sans)。
思源黑体已经被转换为可以被3DS直接识别的bcfnt格式，CPyMO for 3DS中的思源黑体将会按照其原本的[SIL协议](https://github.com/adobe-fonts/source-han-sans/blob/master/LICENSE.txt)随CPyMO for 3DS一起分发。

如果自带的字体不能满足你的需求，那么你可以将bcfnt格式的字体放入SD卡中的`/pymogames/font.bcfnt`路径处，CPyMO将会优先加载这个字体。

# Nintendo Switch 平台

## 额外依赖

* devkitPro + switch dev
* switch-sdl2
* switch-ffmpeg

直接使用devkitPro pacman安装即可。

## 编译

cd到`cpymo-backends/sdl2`，执行`make -j -f Makefile.Switch`即可编译到任天堂Switch平台。
使用`make run -j -f Makefile.Switch`即可使用yuzu模拟器运行。

## 无障碍（读屏）版本

无障碍版本在进程内直接运行任天堂 Switch 自带的 ReadSpeaker 语音引擎（vtdb2 音库）提供中文朗读，并叠加语义手势与音效、震动反馈，音效三档与震动时长与 Android / iOS 完全一致。

编译：

```
make -j -f Makefile.Switch ENABLE_TEXT_EXTRACT=1
```

### 语音资源（构建产物已附带，可自行替换）

构建会把语音引擎与音库（源文件在仓库的 `tts-assets/`）连同音效、启动音乐一起放进 `.nro` 自身的 romfs，产物只有一个 `.nro`，拷到 SD 卡即可朗读，不需要再自己提取，也不必另外拷贝 `tts/` 目录。

如果你要换用自己的固件导出，或换上另一语言的音库，需要准备下面四个文件，并且放在**同一个目录**里：

```text
rtld.bin          语音引擎加载器（NSO 模块）
main.bin          语音引擎主体（NSO 模块）
sdk.bin           引擎依赖的运行时（NSO 模块）
D32-YAFANG.vtdb2  中文音库（ReadSpeaker 自带普通话女声）
```

* 前三个文件是 Switch 系统自带的 ReadSpeaker 语音引擎的三个 NSO 模块，请从**你自己合法持有的固件**中导出；本程序只把它们映射进内存并执行，不会修改它们，也不需要额外的导出表或转译层。
* `D32-YAFANG.vtdb2` 是随 ReadSpeaker 分发的音库。程序只认这一个文件名（以及旧式 `.vtdb`），不会自动改名，请保持上表写法。
* 这四个文件只作为 romfs 数据随 `.nro` 分发，不会被编进可执行代码，也不会被修改内容。

放置位置按以下顺序查找，第一个凑齐三件 `.bin` 的目录生效（空目录会被跳过）：

1. 环境变量 `CPYMO_SWITCH_TTS_DIR` 指向的目录（优先级最高）
2. `.nro` 同级的 `tts/` 目录
3. `sdmc:/pymogames/tts`
4. `sdmc:/switch/tts`
5. `sdmc:/switch/cpymo/tts`
6. `romfs:/tts`（构建时打进 `.nro` 自身 romfs 的那一份，上面几项都没有时才用它）

只想要单文件时，把 `cpymo.nro` 拷到 `sdmc:/switch/` 就够了。下面是最完整的外置布局，用于替换音库或音效（外置优先于 romfs）：

```text
sdmc:/switch/cpymo.nro
sdmc:/switch/enter.wav
sdmc:/switch/menu.wav
sdmc:/switch/select.wav
sdmc:/switch/startup.wav
sdmc:/switch/tts/rtld.bin
sdmc:/switch/tts/main.bin
sdmc:/switch/tts/sdk.bin
sdmc:/switch/tts/D32-YAFANG.vtdb2
```

语音引擎加载失败时，控制台（Eden 的日志窗口）会打印 `[tts] FAIL: ...`，第一行通常就写明了是哪个文件没找到、或者是不是文件放错了目录。

### 语音资源的版权声明

* Switch 自带的 ReadSpeaker / Nuance Vocalizer 语音引擎（`rtld.bin`、`main.bin`、`sdk.bin`）与 `vtdb2` 音库的著作权归任天堂及各自权利人所有，**不是本项目的源码**，也不在本项目的 AGPL-3.0 授权范围内。
* 本项目只调用你主机固件里已经存在的语音引擎，不提供、不修改、不绕过任何授权或校验机制；使用前请自行确认你对所持有的固件与音库拥有合法使用权。
* 仓库中的 `tts-assets/` 目录只是为了让自动化构建能直接产出可自测的包，**不构成**对上述任何资源的授权，也不表示本项目有权分发它们。请勿将其用于商业用途或二次分发；若权利人提出要求，将立即移除。
* 除中文音库外，其他语言的 `vtdb2` 音库同理：需要你有权使用的对应文件，放入同一目录并把名字改成 `D32-*.vtdb2` 中你实际持有的那个即可（程序按固定名查找）。

安装后读写位置与 `.nro` 版一致：存档在 `sdmc:/pymogames/`，语音参数在 `sdmc:/pymogames/tts.conf`。想覆盖 romfs 里的音库或音效，把文件放到 `sdmc:/switch/` 下的对应位置即可（外置优先）。

音效文件 `enter.wav`、`menu.wav`、`select.wav` 与普通版本一致，放在 `.nro` 同级目录。

`sdmc:/switch/startup.wav` 是启动音乐（《Song of PyMO》），同样放在 `.nro` 同级目录（无障碍构建里它也在 romfs 中，没有外置文件时从 romfs 播）：应用启动进入游戏选择器后从头播放一次、不循环；选中游戏进入后立即停止，避免压住游戏开场音乐；直接拉起单一游戏的构建不播放。缺这个文件时只是没有启动音乐，不影响其他功能。

语音参数保存在 `sdmc:/pymogames/tts.conf`，设置页新增 5 项：语速、音高、音量、音色、情感。只有切换到新值时才写入，浏览时朗读“名称 + 值”，修改时只朗读“值”。

## 启动

将游戏放入SD卡的`/pymogames/`目录即可。

如果产生乱码，请自行在`/pymogames/`目录下放置`default.ttf`。

## 自定义字体

将字体文件改名为`default.ttf`放入`/pymogames/`目录即可加载该字体文件。

默认将会加载Switch自带的字体。

## 为Switch适配游戏

如果你需要为Switch适配游戏，那么建议你使用以下参数：

* 分辨率：1920×1080
* 音频格式：ogg，32bit signed float little-endian，48000Hz
* 图片格式：带透明通道的png，不要使用mask灰阶图片
* platform参数：pygame
* 视频格式：H264 MP4

# iOS 平台

## 无障碍版本

GitHub Action 和 Release 中的"CPyMO for iOS (Accessibility)"版本即为带有视障帮助的版本，包含语音朗读、音效反馈、震动提示和自定义手势操作。

## 安装

可以通过Sideloady等侧载软件在iOS上侧载CPyMO for iOS。

## 启动

使用iTunes打开CPyMO文档目录，将default.ttf和游戏放入之后点击CPyMO图标即可启动。

# Sony Playstation Portable 平台

## 依赖

1. [pspsdk](https://github.com/pspdev/pspsdk).
2. 使用`psp-pacman`安装:
    * sdl2
    * sdl2-image
3. 使用`./cpymo-backends/sdl2/build-psp-ffmpeg.sh`编译FFmpeg

## 编译

在`cpymo-backends/sdl2`下执行`make -f Makefile.PSP`即可生成`EBOOT.PBP`.

## 安装

在PSP的内置存储或记忆棒的`PSP/GAME`目录下创建目录`CPYMO`，然后将`EBOOT.PBP`和`default.ttf`放入，之后将游戏放入该文件夹即可。

建议字体文件`default.ttf`小于2MB。

所有的游戏数据包必须使用pymo-convert转换为psp目标才可正常运行。

## 为PSP适配游戏

如果你需要为PSP适配PyMO游戏，那么建议你使用以下参数：

* 分辨率：480×272
* 音频格式：16bit, 44100Hz, mp3
* 背景格式：jpg
* 其他图片：带透明通道的png，不要使用额外的mask灰阶图片
* platform参数：pygame
* 不支持视频

# Sony Playstation Vita 平台

**PSV版本不支持自动存档，需要手动存档。**

## 额外依赖

1. 你需要安装[vdpm](https://github.com/vitasdk/vdpm)，并使用其安装vitasdk。
2. 执行以下命令安装依赖：

```sh
vdpm sdl2
vdpm sdl2_mixer
vdpm flac
vdpm libmodplug
vdpm mpg123
vdpm libogg
vdpm libvorbis
vdpm libmikmod
```

## 编译

在`cpymo-backends/sdl2`下执行`make -f Makefile.PSV -j`即可得到CPyMO.vpk。

## 安装

安装CPyMO.vpk之后，你还需要在`ux0:/pymogames`目录下放置`default.ttf`和游戏文件。

## 为PSV适配游戏

如果你需要为PSV适配游戏，那么建议你使用以下参数：

* 分辨率：960×544
* 图像：带透明通道的png，不要使用mask灰阶图片
* 声音：ogg，16bit signed，little endian，44100Hz
* 不支持视频

# Emscripten 平台

你可以使用Emscripten将CPyMO编译到Web Assembly或者JavsScript。

[在这里你可以找到部署在Github Pages上的Demo](https://strrationalism.github.io/CPyMO-Web-Demo/)。

## 编译

在`cpymo-backends/sdl2`下修改`Makefile.Emscripten`.

变量`WASM`设置为1时编译到 Web Assembly 二进制文件，为0时编译到 JavaScript。

设置`ENABLE_ACCESSIBILITY=1`可构建 Web 无障碍版本：游戏文本通过 ARIA live region 朗读；支持 Vibration API 的设备会提供触觉反馈。普通 Web 构建默认不启用这些输出。
无障碍 Web 版本复用移动端操作：单指滑动移动选择、双击确认、长按返回、双指左/右滑复制或追加复制、双指下滑返回、双指双击按住跳过。音效使用`enter.wav`、`menu.wav`和`select.wav`，并被一同预加载。
变量`BUILD_GAME_DIR`指定要集成的游戏目录，留空则不集成游戏。
以上两个变量可通过环境传入。

在 GitHub Actions 手动运行`CI`时，可选填`web_game_archive_url`（游戏 ZIP 压缩包直链）及`web_build_type`（`js`或`wasm`）。工作流支持重定向和失败重试；两项同时提供时会下载、解压并上传独立的`CPyMO Web Game`附件，并固定使用 FFmpeg 音视频后端以保留游戏视频支持。

默认编译出的结果将不支持视频播放，并且采用SDL2_mixer作为音频后端（只能在BGM通道播放mp3，其他通道不支持mp3），默认采用这种方式是出于编译结果大小的考虑。

* 如果你需要播放MP3格式的语音或音效，或者需要播放视频，那么你需要在编译前执行：
    1. 在`cpymo-backends/sdl2`目录下执行`build-emscripten-ffmpeg.sh`。
    2. 执行`export AUDIO_BACKEND=ffmpeg`启动FFmpeg音视频后端。
* 如果你完全不需要音视频功能，可以执行`export AUDIO_BACKEND=none`关闭音视频功能以降低编译结果大小。

游戏目录中必须存在`/system/default.ttf`作为游戏字体使用。

之后使用`make -j`即可构建。

## 启动

仅当集成了游戏时，可通过`make run -j`来使用emrun启动CPyMO。

# 视障帮助（无障碍功能）

CPyMO 为视障玩家提供了全平台统一的无障碍支持，包括语音朗读、音效反馈和震动提示。

## 功能概述

**语音朗读 (TTS)**：自动朗读游戏文本、菜单选项和设置项。各平台使用各自的语音输出通道：
- Windows：通过 [Tolk](https://github.com/boz700908/tolk) 调用屏幕阅读器（NVDA、JAWS、争渡、保益等），预编译库覆盖 x86/x64/ARM64/ARM64EC
- macOS：使用 NSSpeechSynthesizer 系统语音
- Linux：使用 speech-dispatcher 语音服务
- iOS：使用 AVSpeechSynthesizer，并自动适配 VoiceOver
- Android：使用 Android TextToSpeech API
- Switch：在进程内运行主机自带的 ReadSpeaker 语音引擎（`vtdb2` 音库），不经系统 TTS，也不依赖任何外部语音服务

Android 的触摸手势依赖 TalkBack 提供的探索事件，iOS 会自动适配 VoiceOver；Switch 没有面向应用的屏幕阅读器开关，因此不做“系统朗读是否开启”的判断——带无障碍的构建一律朗读，不需要朗读就不启用该构建开关。

**音效反馈**：在操作时播放短促音效，帮助确认操作已被识别：
- 确认/进入
- 取消/菜单
- 选择/切换
- 桌面端/iOS/Switch 使用 WAV 格式（enter.wav、menu.wav、select.wav）
- Android 使用 OGG 格式（enter.ogg、menu.ogg、select.ogg）
- 桌面端 SDL2 输出原始 PCM 时会对 WAV 做 2 倍增益（+6dB），以匹配 Android SoundPool 在系统音频通路中的感知音量

**震动反馈**：
- Android / iOS / Switch（线性马达）：
  - 轻震 10ms：选择/切换项
  - 中震 20ms：快进保持
  - 重震 50ms：取消/长按
- 桌面端（手柄转子马达，有旋转惯性，需更长时长才能被感知）：
  - 轻震 60ms：选择/切换项
  - 重震 150ms：取消/长按
- 无震动硬件的平台（桌面端）自动转移到手柄震动

**自动朗读**：所有页面（游戏选择器、存档/读档、音乐盒、设置）进入时自动朗读第一个项目。

**图片选项朗读**：`select_img` / `select_imgs` 图片选项菜单在进入和切换选项时也会朗读。由于图片本身没有文字，朗读内容取自图片名：`select_imgs` 朗读各项的图片名；`select_img` 是同一张图切片，朗读“图片名 + 序号”（不念总数）。

**设置页面特殊行为**：浏览设置项时朗读"名称+值"，更改设置值时仅朗读"值"。

**朗读打断与排队**：所有平台共用引擎层的一条规则——按键与手势本身从不打断正在朗读的内容；只有当某次操作会产生“对它自己的回答”（切换选项、进入新页面、文本推进）时，才用新内容替换正在朗读的那一句；连续操作只保留最新的回答、不排队累积，避免朗读越走越落后。退出或隐藏窗口会立刻停止并清空队列，不念告别语。

**复制朗读内容**：可将上次朗读的文字复制到剪贴板，与 Android 无障碍手势对齐：
- **键盘**：Shift+C 复制，Shift+D 追加复制（换行分隔）
- **手柄**：左摇杆按下 复制，右摇杆按下 追加复制
- **Android**：双指向左滑动 复制，双指向右滑动 追加复制
- **iOS**：双指向左滑动 复制，双指向右滑动 追加复制
- **Web**：双指向左滑动 复制，双指向右滑动 追加复制
- **Switch**：双指向左滑动 复制，双指向右滑动 追加复制

所有无障碍手势均只向共享输入队列提交语义动作，再由引擎统一处理；平台桥接层不保存可复制文本、不伪造键盘事件，也不直接驱动游戏状态。这样键盘、手柄、触摸与系统辅助功能会遵循同一输入去重和复制逻辑。各平台既有的音效文件、桌面 WAV 的 2 倍增益，以及触觉时长保持不变。

Linux 无障碍版本需要安装 speech-dispatcher（提供 `spd-say`）：Debian/Ubuntu 可执行 `sudo apt install speech-dispatcher`，Arch 可执行 `sudo pacman -S speech-dispatcher`。

## 构建无障碍版本

无障碍版本与普通版本分开构建，通过构建选项控制。

**CMake 构建**（桌面端、iOS）：
```bash
# 启用无障碍
cmake -B build -DENABLE_ACCESSIBILITY=ON
cmake --build build
```

**Makefile 构建**（SDL2 桌面端）：
```bash
# Linux/macOS
ENABLE_TEXT_EXTRACT=1 ENABLE_TEXT_EXTRACT_COPY_TO_CLIPBOARD=1 make -j

# Linux (speech-dispatcher)
ENABLE_TEXT_EXTRACT=1 ENABLE_TEXT_EXTRACT_LINUX_ACCESSIBILITY=1 make -j

# macOS (NSSpeechSynthesizer)
ENABLE_TEXT_EXTRACT=1 ENABLE_TEXT_EXTRACT_MACOS_ACCESSIBILITY=1 make -j
```

**iOS**：
```bash
cmake -S. -Bbuild -DPLATFORM=OS64 -DENABLE_ACCESSIBILITY=ON
cmake --build build
```

**Android**：
在 `gradle.properties` 中设置：
```properties
ENABLE_TEXT_EXTRACT=true
ENABLE_TEXT_EXTRACT_ANDROID_ACCESSIBILITY=true
```

## iOS 无障碍手势

无障碍版 iOS 在普通触控操作基础上叠加了以下手势：

| 手势 | 功能 |
|------|------|
| 单指上下左右滑动 | 方向键 |
| 单指轻点 | 移动鼠标位置但不点击 |
| 单指双击 | 确认（回车） |
| 单指按住 0.5 秒 | 取消（ESC） |
| 单指按住后移动 | 探索模式（移动鼠标指针） |
| 双指双击 | 快进（CTRL） |
| 双指双击并按住 | 长按快进 |
| 双指向左滑动 | 复制上次朗读文本到剪贴板 |
| 双指向右滑动 | 追加复制上次朗读文本 |
| 双指向下滑动 | 取消（ESC） |

## Android 无障碍手势

Android 无障碍版本通过 TalkBack 和自定义手势进行操作：

| 手势 | 功能 |
|------|------|
| 单指轻点 | 移动鼠标位置但不点击 |
| 单指按住并移动 | 持续移动鼠标位置但不点击 |
| 单指双击 | 回车键 |
| 单指长按 | ESC键 |
| 单指上下左右滑动 | 上下左右方向键 |
| 双指双击 | CTRL键 |
| 双指双击并按住 | 长按CTRL键 |
| 双指向左滑动 | 将上一次TTS朗读的内容复制到剪贴板 |
| 双指向右滑动 | 将上一次TTS朗读的内容追加到剪贴板 |
| 双指向下滑动 | ESC键 |

## Switch 无障碍手势

无障碍版 Switch 在正常手柄操作之外叠加触摸手势（掌机模式）：

| 手势 | 功能 |
|---|---|
| 单指上下左右滑动 | 方向键 |
| 单指轻点 | 移动鼠标位置但不点击 |
| 单指按住并移动 | 持续移动鼠标位置但不点击（探索模式） |
| 单指双击 | 确认 |
| 单指按住 0.5 秒 | 取消 |
| 双指双击 | 快进（CTRL） |
| 双指双击并按住 | 长按快进 |
| 双指向左滑动 | 复制上次朗读文本 |
| 双指向右滑动 | 追加复制上次朗读文本 |
| 双指向下滑动 | 取消（ESC） |

手势只向共享输入队列提交语义动作，由引擎统一朗读与反馈；平台层不保存可复制文本、不伪造按键事件。音效复用 SDL2 通道（`enter.wav`、`menu.wav`、`select.wav`，桌面同款 2 倍增益），震动按下表：

| 语义 | 音效 | 震动 |
|---|---|---|
| 进入界面 | `enter.wav` | 10ms |
| 菜单/返回 | `menu.wav` | 50ms |
| 选择/移动 | `select.wav` | 10ms |

# Android 平台

仅支持 Android 4.3 及以上的系统，如果你需要在更低版本的Android上运行，则可以使用原版PyMO，而不是使用CPyMO。

## 编译

1. cd到`cpymo-backends/android`后执行`./build-android-ffmpeg.sh`以构建FFmpeg。
2. 如果需要启用视障帮助功能，请修改`gradle.properties`中的`ENABLE_TEXT_EXTRACT`和`ENABLE_TEXT_EXTRACT_ANDROID_ACCESSIBILITY`属性为`true`.
3. 使用Android Studio打开`cpymo-backends/android`即可构建APK。

## 启动

1. 安装CPyMO，并在“设置 - 应用 - CPyMO”中允许其一切权限。
1. 在绝对路径`/sdcard/pymogames/`或`/storage/emulated/0/pymogames/`中放置`default.ttf`和游戏文件夹。
1. 启动CPyMO。

# Universal Windows Platform 平台

最低支持Windows 10 (10.0.10240.0)。

## 编译

前置条件：

* 已经安装vcpkg，并安装以下包：
  * ffmpeg:x86-uwp
  * ffmpeg:x64-uwp
  * ffmpeg:arm-uwp
* 已经安装Visual Studio，并安装以下组件：
  * 使用C++的通用Windows平台开发

使用Visual Studio 2022打开解决方案`cpymo-backends/sdl2/uwp/CPyMO.sln`即可编译。

## 启动

你的游戏需要放置在文件夹`%LOCALAPPDATA%\Packages\7062935b-c643-4df5-97d1-2744bf120181_*\LocalState`中。

其中\*的部分可能会不同，找到符合这个模式的目录即可。

之后从开始菜单启动CPyMO。

# Nintendo Wii 平台

## 依赖

* devkitPro + wii dev
* wii-sdl
* wii-sdl_mixer
* wii-sdl_image
* ppc-libogg
* ppc-libvorbis
* ppc-libmodplug
* ppc-libmad
* ppc-libpng
* ppc-libjpeg
* ppc-zlib

直接使用devkitPro pacman安装即可。

## 编译

cd到`cpymo-backends/sdl1`，执行`make -j -f Makefile.Wii`即可生成dol文件。

## 启动

**你需要确保你的SD卡没有开启写保护，否则CPyMO将会在启动游戏时崩溃。**
将游戏和`default.ttf`放入SD卡的`/pymogames/`目录即可。

注意，Wii平台的游戏数据包需要经过pymo-convert转换为wii目标才可正常运行，也可直接使用s60v5数据包。

如果你使用Dolphin模拟器，则需要将“图形” - “修正” - “纹理缓存”的“精确度”选项设置为“安全”，否则会导致画面刷新卡顿。

*由于Wii平台处理器特殊，所以全局存档中关于CG开启状况、已读对话状况等与Hash Flags相关的数据在移动到其他平台时将会丢失。*

## 为Wii平台适配游戏

如果你需要为Wii适配PyMO游戏，那么建议你使用以下参数：

* 分辨率：640x480
* 音频格式：16bit, 22050Hz, ogg
* 背景格式：jpg
* 其他图片：带透明通道的png，不要使用额外的mask灰阶图片
* platform参数：pygame
* 不支持视频

# 使用CPyMO开发新游戏

我们推荐你使用[YukimiScript](https://github.com/Strrationalism/YukimiScript)作为开发语言，当然也可以使用传统PyMO游戏的开发方式。

[CPyMO-YukimiScript-Template](https://github.com/Strrationalism/CPyMO-YukimiScript-Template)是一套使用YukimiScript语言和Pipe构建系统的CPyMO项目模板，我们建议你基于它来开发游戏。

本文档仓库根的 [`CPyMO 指令参考.md`](CPyMO%20%E6%8C%87%E4%BB%A4%E5%8F%82%E8%80%83.md) 逐条列出引擎实际支持的全部脚本命令，每条同时给出 PyMO（`#命令`）与 YukimiScript（`@命令`）两种写法。

从目录结构、`gameconfig.txt` 到第一个能跑的游戏，看 [`CPyMO 开发与移植指南.md`](CPyMO%20%E5%BC%80%E5%8F%91%E4%B8%8E%E7%A7%BB%E6%A4%8D%E6%8C%87%E5%8D%97.md)。接手别人的老 PyMO 游戏时先读它的第 9 节（移植）。

除此之外，我们建议你使用以下格式：

* 分辨率：CPyMO没有分辨率限制，你可以根据自己的需要选择分辨率
* 音频：ogg，48000Hz，16bit signed
  * 注：CPyMO仅保证wav和ogg两种格式在所有平台上都可识别。
* 视频：mp4
  * 注：CPyMO不保证所有平台都可以播放视频。
* 图片：png

如果你需要生成特定于平台的包，你可以先创建发布包，然后再使用pymo-convert工具将其转换为各个平台上通用的包。

# 将CPyMO移植到其他平台

CPyMO由一套完全跨平台的通用代码和适配于多平台的“后端”组成。

通用代码放在`cpymo`文件夹中，后端放在`cpymo-backends`文件夹中。

其中`cpymo-backends/include`中的代码规定了每个后端都应当实现的接口。

## 通用部分

### 调试

* 使用宏`DEBUG`即可在支持调试的平台上启动调试模式。
* 使用宏`LEAKCHECK`即可在支持进行内存泄漏检测的平台上执行内存泄漏检测。

### 存档系统

* 使用宏`DISABLE_AUTOSAVE`可将自动存档槽位变换为手动存档槽位，并禁用自动存档功能。

### 音频系统

使用宏`DISABLE_FFMPEG_AUDIO`可关闭音频播放器对FFmpeg的依赖，你需要替换成自己的音频系统实现。

使用宏`DISABLE_AUDIO`可完全关闭音频系统。

### 视频播放器

使用宏`DISABLE_FFMPEG_MOVIE`可关闭视频播放器对FFmpeg的依赖，你可以替换为自己的`error_t cpymo_movie_play(cpymo_engine * e, cpymo_str videoname)`函数进行视频播放。

使用宏`DISABLE_MOVIE`可完全关闭视频播放功能。

### 禁用蒙版图转场效果

使用宏`DISABLE_MASKTRANS`即可将所有的蒙版图转场效果替换为普通的渐入渐出效果。

### 低帧率模式

某些设备可能刷新屏幕会造成闪烁，需要尽可能减少屏幕刷新，这时可定义LOW_FRAME_RATE宏来启用低帧率模式，它将关闭动画效果并显著减少刷新次数。

### 解除stb依赖

某些平台上不能运行stb库（如Sony PSP），可定义以下宏来分别禁用stb依赖：

* `DISABLE_STB_IMAGE`

### 限制窗口大小到屏幕大小

如果窗口大小太大超出屏幕范围，可定义宏`LIMIT_WINDOW_SIZE_TO_SCREEN`使游戏窗口超出屏幕大小时直接创建最大化的游戏窗口。

但是你需要重新实现一些函数来加载图片。

目前只有SDL2具有其他的图片加载实现，参见“SDL2后端 - 替换stb库”。

注意，定义此宏后，album功能将不能产生album UI图像。

### 解除FFmpeg依赖

某些平台上FFmpeg难以编译，同时定义`DISABLE_FFMPEG_AUDIO`和`DISABLE_FFMPEG_MOVIE`即可彻底对解除FFmpeg的依赖，并替换为你的音频视频后端。

如果你只想解除FFmpeg依赖，并且不想提供后端，则可通过同时定义`DISABLE_AUDIO`和`DISABLE_MOVIE`来彻底关闭音频和视频播放器支持。

### 如果在不支持半透明方块填充的平台上

可以定义`DISABLE_HIGHLIGHT_SQUARE`宏以禁用对选项高亮的半透明方块填充，如CG上的高亮方块。

### 如果FFmpeg不能识别媒体文件的路径

定义`DONT_PASS_PATH_TO_FFMPEG`宏即可禁止FFmpeg使用路径来识别媒体文件，而是使用Stream Reader来读取文件，但这样做性能更差。

## SDL2后端

SDL2后端在目录`cpymo-backends/sdl2`中。

### 强制居中

某些平台不能使用SDL自带的居中功能，则可以在定义了`SCREEN_WIDTH`宏的情况下来启用`ENABLE_SCREEN_FORCE_CENTERED`宏来强制居中屏幕。

### 禁用鼠标

某些平台上没有鼠标和触摸屏，使用`DISABLE_MOUSE`宏即可禁用鼠标。

### 替换stb库

定义以下宏可以取消对stb_truetype的依赖：

* `DISABLE_STB_TRUETYPE`

定义以下宏可以使用SDL2库来替代上述stb库的功能：

* `ENABLE_SDL2_IMAGE`
  * 使用该宏，所有加载像素数据的API都将失效。
* `ENABLE_SDL2_TTF`
  * 改宏可定义为0~3之间的一个数字，数字越高质量越好性能越低

### SDL2_mixer音频后端

如果你想解除FFmpeg依赖后依然可以播放音频，可以考虑启动SDL2_mixer音频后端支持。
SDL2_mixer音频后端可能无法播放mp3格式的语音和音效。

启用SDL2_mixer音频后端之前，必须禁用FFmpeg视频播放器：

* 定义`DISABLE_FFMPEG_MOVIE`来替换为自己的视频播放后端
* 或者定义`DISABLE_MOVIE`彻底关闭视频播放器功能

之后：

1. 定义`DISABLE_FFMPEG_AUDIO`关闭FFmpeg音频依赖
2. 定义`ENABLE_SDL2_MIXER_AUDIO_BACKEND`启用SDL2_Mixer音频后端。

如果你的设备上SDL_mixer中`Mix_Music`不能正常工作，则可以使用`DISABLE_SDL2_MIXER_MUSIC`宏将其替换为使用`Mix_Chunk`来播放BGM。

你可以定义以下宏来改变SDL2_Mixer后端的音频参数：

* 采样率`SDL2_MIXER_AUDIO_BACKEND_FREQ`
* 音频缓存大小`SDL2_MIXER_AUDIO_BACKEND_CHUNK_SIZE`
* 音频格式`SDL2_MIXER_AUDIO_FORMAT`，此格式与SDL2_Mixer文档中所述的音频格式宏一致。

### 全屏切换

定义宏`ENABLE_ALT_ENTER_FULLSCREEN`可启用按下Alt+Enter键切换全屏的功能。

### 游戏选择器

使用宏`USE_GAME_SELECTOR`可启用游戏选择器。
一旦使用游戏选择器：

* 你需要修改`main.c`中的`static char *get_last_selected_game_dir()`以获取上一次启动的游戏。
* 你需要修改`main.c`中的`cpymo_game_selector_item *get_game_list()`以获取游戏列表。
* 你需要定义宏`SCREEN_WIDTH`和`SCREEN_HEIGHT`来定义屏幕宽度和高度。
* 你需要定义以下宏以布局游戏选择器UI：
  * `GAME_SELECTOR_FONTSIZE`
  * `GAME_SELECTOR_EMPTY_MSG_FONTSIZE`
  * `GAME_SELECTOR_COUNT_PER_SCREEN`
* 定义宏`GAME_SELECTOR_DIR`以游戏选择目录。

### 加载系统字体

定位到`cpymo_backend_font.c`中的函数`error_t cpymo_backend_font_init(const char *gamedir)`，向此函数添加用于加载系统字体的代码。

定义`TEXT_LINE_Y_OFFSET`即可调整字体行Y坐标偏移量。
定义`TEXT_CHARACTER_W_SCALE`即可调整字体宽度倍数。

### 选择帧缓存格式

定义`FRAMEBUFFER_PIXELFORMAT`为需要使用的SDL2像素格式，即可使用对应的像素格式作为帧缓存格式。

### 禁用图片组件缩放

有些平台可能不支持图片组件的缩放，定义`DISABLE_IMAGE_SCALING`宏即可阻止使用图片组件缩放行为。

### 从文件包中流式加载图片

流式加载图片的性能在不同平台上可能会有不同表现，如果某些设备需要占用更小的内存空间或流式加载图片更快，可定义宏`STREAMING_LOAD_IMAGE`来流式加载图片。

### 垂直同步

使用`DISABLE_VSYNC`宏即可禁用垂直同步并以最高可能的帧率运行。

### 低质量的rule图过场

定义宏`LOW_QUALITY_MASKTRANS`即可使用低质量但性能更高的rule图过场动画。

## SDL 1.2后端

该后端用于兼容较为老旧的平台，位于`cpymo-backends/sdl1`中。

SDL 1.2的Alpha混合与缩放功能受限，将不会支持已有透明图层的Alpha变化，同时也禁用了右键菜单的背景缩放功能。

此外，SDL 1.2后端使用了SDL2后端的`cpymo_backend_font.c`和`cpymo_backend_save.c`。

### 桌面版本 (Windows 95/98/Me/2000/XP, Unix)

这里的产生的版本支持较旧的Windows和Unix-like操作系统。

如果你使用Windows，那么你将只能使用msys2和mingw来编译。

你可以使用以下环境变量来修改开关：

* `USE_FFMPEG`，此变量为1时将会连接到FFmpeg库，并启用FFmpeg音视频支持。
* 当`USE_FFMPEG`不为1时，若`USE_SDL_MIXER`为1将连接到`SDL_mixer`，仅启动受限的音频支持。
* 若`ENABLE_EXIT_CONFIRM`环境变量为1，则会在退出游戏时询问是否要退出。
* 可以使用`SDL`环境变量传入使用自定义`SDL`二进制库目录，如果不传入则使用系统安装的库。
* 设置`DEBUG`为1时，将会启动调试信息。
* 设置`LEAKCHECK`为1时，将会启动stb_leakcheck进行内存泄漏检查。
* 设置`DISABLE_AUDIO`为1时，将会禁止音频和视频文件的播放。

之后在`cpymo-backends/sdl1`中执行`make`即可编译。

在Windows上，如果你要使用MSYS2进行编译，那么你可能需要以下DLL：

* avcodec-58.dll
* avformat-58.dll
* avutil-56.dll
* libwinpthread-1.dll
* SDL.dll
* swresample-3.dll

### 使用宏适配目标系统

* 画面
  * `FAST_FILL_RECT`定义后，填充矩形时将禁用Alpha混合并提升性能。
  * `SCREEN_BPP`可以定义为8、16、24、32以选择游戏画面的位深度（可选）。
  * `SCREEN_WIDTH`将设置游戏起始画面宽度，如果你使用了游戏选择器，则必须定义此项，并且必须和`SCREEN_HEIGHT`一起定义。
  * `SCREEN_HEIGHT`将设置游戏起始画面高度，如果你使用了游戏选择器，则必须定义此项，并且必须和`SCREEN_WIDTH`一起定义。
  * `SCREEN_FLAGS`可定义`SDL_SetVideoMode`的`flags`参数。
  * `SCREEN_RESIZABLE`定义时，将允许调整游戏窗口大小。
  * `TOGGLE_FULLSCREEN`定义时，将允许用户通过`Alt+Enter`键切换全屏。
  * `REDRAW_WHAT_EVER`定义时，将会不断刷新屏幕，忽略CPyMO的按需刷新功能。
  * `FONT_RENDER_QUALITY`宏可定义为0~3之间的一个值，该值越大，质量越好，该值越小，性能越好。
* FFmpeg支持的音频系统
  * `DEFAULT_CHANNELS`将设置默认音频输出通道数。
  * `DEFAULT_FREQ`将设置默认音频输出的频率。
  * `DEFAULT_SAMPLES`将设置默认缓冲区大小（以采样为单位）。
* `ENABLE_SDL_MIXER_AUDIO_BACKEND`宏将启用SDL_Mixer音频后端，在这之前需要先定义`DISABLE_FFMPEG_AUDIO`。
  * `SDL_MIXER_FREQ`将设置音频的默认输出频率（可选）。
  * `SDL_MIXER_CHANNELS`将设置音频默认输出的通道数（可选）。
  * `SDL_MIXER_CHUNKSIZE`将设置缓冲区大小（可选）。
* `LOAD_GAME_ICON`定义时，将加载游戏图标，此项目与`USE_GAME_SELECTOR`冲突。
* 游戏选择器宏与SDL2后端一致
  * 扩展：定义`GAME_SELECTOR_RESET_SCREEN_SIZE_AFTER_START_GAME`后将允许在启动游戏后重设游戏画面大小。

## Software Backend

这是CPyMO软件渲染器的实现，如果你需要在不依赖外部组件的情况下进行渲染，可以将这里的代码与你的适配代码一起编译。

你只需要创建`cpymo_backend_software_context`并使用`cpymo_backend_software_set_context`将它设置为当前渲染上下文即可将RGB24缓冲区渲染到指定的内存区域。

详细例子可参考`CPyMO ASCII Art`。

### CPyMO ASCII ART

这是一个CPyMO变种，没有音频和视频播放器支持，它将会在控制台上输出画面，Just for fun!

它依赖于Software Backend。

### 编译

如果你需要编译到Windows，那么你应该使用`MinGW`和`MSYS2`来构建它。

cd到`cpymo-backends/ascii-art`，执行`make`或`mingw32-make`即可生成可执行文件。

### 启动

参见“CPyMO 桌面平台”的启动方式。

注意：**光敏性癫痫患者请不要使用该版本。**
注意：Windows上控制台输出效率较低，帧率可能会很差，建议使用Linux或macOS来执行该程序。

CPyMO ASCII ART仅支持键盘操作：

* WSAD为方向键
* J或空格为确认
* K为取消
* L为快进

## CPyMO Text

这是一个CPyMO变种，仅在控制台上输出游戏文本，它在`cpymo-backends/text`内。

关于编译和启动，均与CPyMO ASCII ART相同。

# 工具

## cpymo-tool

该工具用于开发PyMO游戏，与原版PyMO工具完全兼容，它提供以下功能：

* PyMO数据包打包
* PyMO数据包解包
* 游戏图片缩放
* 制作精灵集
* 生成相册UI缓存图
* 删除游戏中不使用的文件
* 将游戏转换到另外的平台

启动此程序即可看到详细用法。

### 构建cpymo-tool

你可以选择以下三种方式之一来构建cpymo-tool：

1. 直接使用CMake构建整个项目。
2. 使用GNU Make在`cpymo-tool`目录中执行`make`命令。
2. 使用Microsoft NMake在`cpymo-tool`目录中执行`nmake -f Makefile.Win32`命令构建。

## pymo2ykm

该工具用于将PyMO脚本语言编译到[YukimiScript](github.com/Strrationalism/YukimiScript)语言。

## libpymo

用于将PyMO API公开到[YukimiScript](github.com/Strrationalism/YukimiScript)语言中，
使得YukimiScript语言可以访问PyMO/CPyMO引擎的各项功能。

### 启用方式

Lua 脚本层默认关闭（Feature Level 0）。开启需要同时给出三个编译选项：

- GNU Make：`make LUA=1`，已支持的后端为 `sdl1`、`ascii-art`、`sdl2`（含 `Makefile.Emscripten`）
- CMake：`cmake -DENABLE_LUA=ON ...`
- 等价的手工组合：`-DCPYMO_FEATURE_LEVEL=1 -DLINK_WITH_ONELUA -I<仓库根>/lua`

Lua 5.4 源码就在仓库的 `lua/` 目录，`LINK_WITH_ONELUA` 直接编译其中的单文件 `onelua.c`，不需要外部 liblua。

Level 1 与两种后端配置互斥，会在 `cpymo/cpymo_prelude.h` 的预处理期直接 `#error`：

- text 后端固定 `-DLOW_FRAME_RATE`
- PSV 后端固定 `-DDISABLE_AUTOSAVE`

3DS、Wii、Switch、PSP、Android、UWP 后端没有接入这套开关，保持 Feature Level 0。

各功能级别的完整规划见 [`CPyMO HD.md`](CPyMO%20HD.md)。

# 关于“Song of PyMO”

此乐曲在支持启动音乐的平台作为CPyMO的启动音乐使用，为CPyMO软件的一部分。
乐谱文件可使用Muse Score 4打开。

当前的落地方式：

* **PSP**：音乐以 `SND0` 区段打进 `EBOOT.PBP`（`cpymo-backends/sdl2/psp-snd0.at3`），由系统在 XMB 中播放。
* **Nintendo 3DS**：由 HOME 菜单播放 banner 内的音乐，程序内不重复播放。
* **SDL2 后端（桌面端 / Switch / iOS）**：启动进入游戏选择器后从头播放一次、不循环；选中游戏进入后立即停止，避免压住游戏开场音乐；直接拉起单一游戏的构建不播放。音频取随包分发的 `startup.wav`（由 `psp-snd0.at3` 转码而来，22050Hz 单声道）。

作曲：许兴逸

# 贡献者

* PyMO原作者
  * chen_xin_ming
* CPyMO主要作者
  * 许兴逸
* Android无障碍
  * 小涂
* 协助
  * 守望
  * heiyu04
* 调试设备提供
  * Sony PSP - 白若秋
  * Sony PS Vita - 福星老师
  * Nintendo Wii - 开心豆
* 测试
  * 幻世
  * °SARTINCE。
  * 卢毅
  * benhonjen
  * 镜面倾斜
  * 七月缘
  * __
  * 约汉
  
# PyMO & CPyMO QQ交流群

如果您对 PyMO & CPyMO 感兴趣，欢迎加入 PyMO & CPyMO 的 QQ 交流群：1013078231。

# 赞助

如果您有兴趣推动本软件的发展，可以对我们进行赞助。

## 弦语蝶梦独立游戏工作室 开源软件

您可以在爱发电对我们进行赞助：

<https://afdian.net/order/create?user_id=4ffe65ae104a11ec9bdf52540025c377>

## 帮助我们移植到更多平台

如果您有兴趣帮助我们移植到更多平台，您可以考虑向本软件主要作者许兴逸以借用的形式寄送您需要移植CPyMO的设备。
我们将会评估该平台是否适用CPyMO，在移植和测试工作完成后，该设备将会被退还。

我们无意于为私人开发的硬件平台进行移植，您所提供的设备必须是在市场上占有一定份额的平台。

详细信息您可以联系QQ853974536（许兴逸）

如果您有兴趣，您可以直接向仓库推送支持平台的pull request，但我们不会接受：

* 移植到私人开发的硬件平台的补丁
* 含有AGPL不兼容的代码的补丁
* 导致CPyMO与PyMO不再兼容的补丁
* 代码与文字说明不符合的补丁
* 其他有争议的内容
