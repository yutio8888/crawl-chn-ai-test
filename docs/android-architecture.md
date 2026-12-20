# Android 触控界面架构与验证

本文是 Android 版触控交互、生命周期处理和测试入口的当前参考。构建、签名、CI APK
与部署见 [build-workflow.md](build-workflow.md)；SDK/NDK 准备见
`crawl-ref/docs/develop/android.txt`；正式发布门禁见
[release-workflow.md](release-workflow.md)。问题状态以 GitHub Issues 为准，本文不记录
进度或计数。以下源码路径均相对 `crawl-ref/source/`，Java 路径相对
`android-project/app/src/main/java/`。

## 设计约束

- 复用现有机制：不新增持久控件配置系统、PocketZot 式分页或通用宏层；扩展现有
  输入描述符、命令抽屉和 `test_android_quickbar.py`。
- Java 不复制游戏规则，也不从 UI 线程改动游戏状态；抽屉命令经
  `encode_command_as_key()` 回到原生命令分派，不可用动作由命令本身反馈。
- 新增原生代码放在 `#ifdef __ANDROID__` 内，桌面端行为不变。
- 空间不足时减少直接槽位并加入“更多”，不新增行、不缩小字体。
- 存档、放弃等破坏性操作只经原生 `GameMenu`，保留原有确认。
- 各 Activity 默认跟随系统方向，启动器保存的方向偏好即时生效。辅助页面通过
  `AuxiliaryPage` 避让两侧系统栏和刘海，横屏时在安全区内居中，最大宽度为 640dp。
  游戏横屏时弹窗和抽屉裁剪到地牢内容区，遮罩延伸至两侧 HUD。横屏可用高度达到
  600dp 时，常规弹窗以 640dp 为目标宽度上限，完整地图仍使用整个内容区。

## 输入上下文与描述符

`ui.h` 定义跨 JNI 共享的枚举，数值与 `DCSSKeyboard.java` 一致，只能追加：

- `ui::InputContext`：`GAME`、`NAVIGATION`、`TEXT`、`NUMBER`。`input_context()`
  依次检查顶层 `TextInputScope`、获得焦点且接受文本/数字的控件、是否存在顶层布局，
  最后以 `MOUSE_MODE_COMMAND` 判定 `GAME`。
- `ui::InputScreen`（仅 Android）：标识当前页面类型，供 Java 按
  (screen, slot, key) 解析标签。
- `InputDescriptor` 包含上下文、页面和六个 `InputAction {label, key}`。`key == 0`
  表示空槽；标签为空时由 Java 资源解析。页面描述符中槽 0 为确认、槽 1 为取消；
  `GAME` 描述符六槽都是命令。

`InputActionScope` 与 `TextInputScope` 是 RAII 作用域：只有属于当前 `top_layout()`
的最内层作用域发布动作，TEXT/NUMBER 上下文不发布，因此未登记的嵌套弹窗不会继承
底层页面的动作。动作超过直接槽位时 `spill_input_actions()` 把最后一槽改为“更多”；
`UIRoot` 拦截 `INPUT_MORE_KEY` 并显示原生 `show_more_actions_popup()`，所选键经
`macro_buf_add` 进入输入队列。“更多”弹窗保留调用页的六槽，但不继承其溢出列表，
避免递归打开。

没有作用域时，`GAME` 行固定为休息、饮用、阅读、射击、施法、能力；每个槽发送该命令
当前生效的第一个可打印键位，因此跟随用户键位映射，未绑定的命令留空。

### JNI 通道

- `SDLWrapper::wait_event()` 每次等待时调用 `jni_input_context()`；该函数按完整描述符
  去重后调用 `SDLActivity.jniInputContext`。Activity 重建时 `nativeResetInputContext()`
  置位并推送 expose 事件，使原生侧重新发布。进入地牢时，`_post_init()` 在首帧前
  主动发布命令上下文，紧凑键盘完成测量后，游戏线程取回布局并刷新地牢尺寸。
- Java 在 UI 线程更新键盘。可打印字符与 Enter/Esc/Tab 走 `InputConnection`；负值键
  只允许 `CK_LEFT`、`CK_RIGHT` 与 `CK_F10`（“更多”），经 `nativeKeyboardKey` 进入 SDL
  事件队列。新增控制键应优先走原生弹窗，而不是扩大该白名单。
- 其他通道：`nativeCommitUtf8`（完整 UTF-8 输入法提交）、`nativeTouchScroll`、
  `nativeRequestRedraw`、显示密度与阅读字号查询。

## 屏幕键盘

启动器键盘模式为：0 关闭、1 经典、2 透明、3 系统输入法、4 紧凑（手机默认）。模式
0 与 3 不显示情境行。

紧凑键盘（`android-project/app/src/main/res/layout/keyboard_mobile.xml`）为八方向盘加游戏动作区，下方是六个情境槽：

- 中心键在 `GAME` 中发送 `.`（`CMD_WAIT`，单回合等待），其他上下文发送数字盘 5；
  休息（`CMD_REST`）位于情境槽 0。等待与休息不可互相替代。
- 探索键在非 `GAME` 上下文变为确认；自动战斗、自动射击（`p` / `CMD_AUTOFIRE`）、背包、
  拾取、菜单键在非 `GAME` 中隐藏但保留网格位置。自动战斗与自动射击均支持长按连发，
  离开 `GAME`、点击情境动作键或释放当前连发按键本身即停止（释放旧键时校验所有权）。
- 菜单键发送 F1；在紧凑布局的 `GAME` 中由 `tilesdl.cc` 拦截并打开命令抽屉。
- 横屏双翼的右翼首行由背包、拾取平分，第二行等宽排列探索、自动战斗、自动射击。
  两个战斗键的中文标签固定分成两行，每行两字。第三、四行显示情境槽。离开 `GAME`
  后，紧凑右翼首行留空，第二行左列的确定键紧邻下方情境行。
- 横屏双翼的左侧键盘键单击打开完整键盘，长按临时收起双翼，点击左下角的半透明
  键盘按钮恢复。外接键盘输入不改变双翼状态。模式 0 下两侧 HUD 使用整个安全区高度。
  手动收起时，左侧 HUD 底部为恢复按钮留出 48dp，右侧仍使用完整高度。
- 按根布局安全区宽高重测键盘。横屏双翼无法留出完整视野时切回底部六槽停靠，
  与旋回竖屏一样解除临时收起。停靠时取紧凑与完整布局的较大高度，情境标签过长时
  拆为两行三列。按键目标至少为 48dp，极矮的分屏窗口会限制行高以保留游戏画面。
- TEXT/NUMBER 上下文自动显示完整键盘（TEXT 为字母布局，NUMBER 为带小数点和回车键的
  数字布局），槽 0–2 变为确认、取消和临时系统输入法；临时系统输入法不改变已保存的
  键盘模式，离开文本上下文即结束。NUMBER 使用带小数的数字输入类型。横屏完整键盘
  为原生提示和输入行预留 80dp，其余高度由四行按键和可见的输入法工具栏平分行高上限。
- 模式 1/2 在 `GAME` 中显示完整键盘，在菜单等 NAVIGATION 上下文切换为方向盘加情境行。
  手动切换到完整键盘在上下文变化间保持，但不跨 Activity 重建持久化。
- **Polished Crawl 语义视觉主题**：键盘面板使用暗石背景与古金顶线（`drawable/kb_panel_bg.xml`），按键按
  功能分为中性石板、方向盘、探索（青绿）、战斗（砖红）、法术/能力/模式（靛紫）与
  青铜交互/确认六组圆角渐变 `drawable/kb_btn_*.xml`（按下高亮古金边框）；`DCSSKeyboard`
  通过纯函数 `semanticGroupForContextKey()` 在 `setInputContext()` 中按页面、槽位与键值
  动态着色，并在透明模式（`transparentMode`）下跳过覆写以保留 `transparent_button`。
  原生 Android 侧同步在 `#ifdef __ANDROID__` 下统一了紧凑状态栏底色与顶边古金分隔线、
  快捷行深色底色与顶边分隔线、消息历史按钮、菜单选中/悬停高亮及弹窗内底色。

## 顶栏、抽屉与快捷栏

- `AndroidPortraitLayoutPolicy`（`layout-policy.cc`）使用竖屏地图置顶叠层布局，自上而下
  依次为地牢地图、消息浮层、紧凑状态栏（带对称内边距）与可选法术/能力快捷行（紧贴虚拟键盘
  上方），配合底部弹窗替代旧的竖屏 `TabbedRegion`（#9）。
- 点击 HUD 状态灯打开状态详情抽屉（所选状态优先）；状态行末的“全部状态”按钮打开完整
  列表；点击 HUD 其他位置打开命令抽屉。抽屉用模态遮罩，Esc/返回或点外部关闭。
- 命令抽屉（`topbar-drawer.cc` 的 `show_topbar_command_menu`）是单一滚动列表，按
  战斗与物品、探索与地图、角色与信息、系统四组排列，另有“全部法术”“全部能力”分区。
  不可用条目灰显并在点击时说明原因；长按显示详情。法术和能力在抽屉关闭后才执行。
- 底部快捷栏为一行 48dp 图标（格高上限为 `max(tile_sidebar_pixels, m_windowsz.y / 6)`），
  在仍能容纳可读完整视野（每格不小于 `min(configured, 14)` 游戏像素）时保留，在过矮的
  横屏或分屏窗口中自动隐藏；绘制 Android 专属深色背景与顶边分隔线，在法术与能力之间平衡
  分配，溢出时最后一格打开抽屉中的完整列表。消息区有 48dp 的消息历史按钮。
- **竖屏地牢角标浮层**（仅 `#ifdef __ANDROID__`，位于 `tilesdl.cc` 的
  `render_android_hud_overlays()` 与 `handle_android_hud_overlay_mouse()`，顶部对齐地牢视口
  起点 `dgn_top = 0`，处于 `SDLActivity` 保留的刘海安全区内；不修改
  `do_layout()` 的 `ENV_SHOW_DIAMETER` 视口计算，在无足够空间或右侧标签面板打开时自动隐藏）：
  - **左上角小地图**（`m_region_android_map`）：与 `m_region_map` 同步地牢格数据，点击打开
    完整地图（`CMD_DISPLAY_MAP`），长按（右键事件）折叠为不小于 48dp 的“地图”标签，再次点击展开。
  - **视野怪物紧凑条**（`m_region_android_mon`）：紧邻小地图右侧，仅在视野内有可见怪物时
    按实际数量包裹渲染并响应点击/长按查看，无可见怪物时完全隐藏。
  - **脚下情境交互胶囊**：紧贴消息区上方左下角（与右下角消息历史按钮互不重叠，不小于 48dp），
    按祭坛 → 商店/传送门/上下楼梯 → 脚下物品的优先级显示对应 `android command menu|*` 本地化标签，
    点击直接派发对应命令，空地自动隐藏。

## 列表与表格菜单

可选择的 `Menu` 在 Android 上是触控行：阅读字号（`msg_font`）、48dp 最小行高、保留全部
折行（`UIMenu::uses_touch_rows()`）。多行触控行的热键与名称首行对齐，图标与文字块顶部对齐。
桌面端的定宽表格（法术库/记忆、施法、能力）在 Android 上不使用 `MF_NO_WRAP_ROWS`
（以 `MF_TABLE_ROWS` 表示），而由 `touch_table_row()` 生成“名称行 + 带标签明细行”，标签与
值以不换行空格相连，窄屏只在字段之间折行；标题不再带列头。仍保留 CRT 定宽行的只有列很短的
牌组菜单。新增表格菜单应沿用同一方式，而不是依赖 80 列 CRT 文本。

## 原生页面动作

菜单、物品/法术/地形/神祇描述、瞄准、地图、确认提示、`--more--`、喊叫、图层、
使用物品、商店、旅行、箭袋、技能以及施法/能力文字回退提示都登记了页面动作；当前登记点可用
`git grep -n -E 'InputActionScope|keyboard_actions' -- crawl-ref/source` 查找。Android
默认开启 `spell_menu`（与 `prompt_menu`、`ability_menu` 一致）；升级属性加点、装备栏满
替换、哥萨戈祝福/商人选择、尼姆雷斯三选一抽牌、未知神祇的褪色祭坛以及惠普利亚卡纳先祖性别提示在
Android 上均以原生触控 `Menu` 呈现。菜单子类通过
`keyboard_screen()`、`keyboard_actions()`、`keyboard_more()` 提供动作，分类菜单在情境槽中
提供上一类/下一类；没有专属按键的菜单保持空行。瞄准页的“更多”包含终点确认、强制动作等
高级操作；地图页的“更多”包含排除区域和路径点，其中排除半径用 `TextInputScope(true)`
展开数字键盘，路径点用 `TextInputScope` 展开输入键盘。技能页设置目标时先列出常用预设、“自定义目标……”与“清除目标”；自定义经
`msgwin_get_line` 的数字弹窗输入不超过 27.0、最多一位小数的值（0 清除），无效输入原样保留并
提示重填。目标种类与桌面端相同，由 `_shown_target_is_base()` 决定基础或加成后目标。

## 字符串归属

| 文本 | 位置 |
|---|---|
| 启动器、Java 外壳、键盘与情境槽标签 | `android-project/app/src/main/res/values*/strings.xml` |
| 命令抽屉标签与摘要 | `dat/descript/commands.txt` 与 `dat/descript/zh/commands.txt` 中的 `android command menu` 键 |
| 溢出项、全部法术/状态、消息历史等原生标签 | `T_()` 与 `dat/i18n/zh/source.txt`，或命令描述数据库 |

`values-zh` 必须覆盖 `values` 的全部键，由 `test_android_quickbar.py` 检查。修改 ZH
翻译资产仍遵循 `.agents/policies/asset-ownership.md` 的单一写入者规则。

## 生命周期与稳健性

- **暂停存档**：`SDLActivity.handleNativeState()` 在 RESUMED→PAUSED 转换时调用
  `nativeSaveGame()`，它只登记请求并最多等待 2 秒，不在 UI 线程触碰游戏状态。实际
  存档由游戏线程在 `wait_event()` 或 `world_reacts()` 末尾的安全点执行；
  `_pause_save_is_safe()` 不满足（生成关卡、正在存档、进入关卡等）时跳过。宁可跳过，
  也不写出损坏存档。已知限制：`wait_event()` 可能在回合中途（如 `more()`）到达，
  保存的是该时刻的状态；存档写入失败和连续 `onPause` 重叠的处理只经代码分析，未经设备测试。
- **配置变化**：主 Activity 在进程内处理方向、屏幕尺寸、键盘、`fontScale` 和
  `uiMode` 变化。系统字号变化时，游戏线程通过已有的尺寸更新路径重算自动推导的
  消息、提示和标签字号，并刷新已打开页面的换行和布局。两次读取 rc 后均在填入默认值前
  记录自动选项，保留显式字号。游戏与辅助页面均处理 `smallestScreenSize` 和
  `screenLayout`，折叠屏开合或分屏拖拽时可原地调整布局。显示密度、语言和布局方向
  变化仍走暂停存档与 Activity 重建流程。
- **画面**：全屏保留刘海安全区（#88）；旋转后黑屏的根因（`surfaceChanged` 中的
  休眠）已移除（#91）。键盘尺寸由启动器限制在 48dp 与屏幕短边的合理比例之间，
  旧的越界值会被迁移（#89）。
- **地图缓存**：`.des` 缓存用 `file_modtime()` 打时间戳，Android 资产路径返回 APK 的
  `lastUpdateTime`，避免每次启动重建（#123）。
- **正则**：Android 使用内置 PCRE（`-DREGEX_PCRE`、共享 `libpcre.so`），不使用会崩溃的
  bionic POSIX regex；APK 由 `check_android_pcre_apk.sh` 校验。
- **启动标记**：`AndroidStartup phase=` 日志（含 `dungeon_ready`）供冒烟脚本判断启动
  进度。

## 测试与验收

### 自动检查

| 入口 | 覆盖 | 运行位置 |
|---|---|---|
| `.claude/scripts/tests/test_android_*.py` | 抽屉顺序与 TextDB 键、GAME 行、等待/休息分离、“更多”拦截与溢出、快捷栏、列表与技能页、消息/状态按钮、输入法提交、阅读字号、`values-zh` 完整性等静态与小型编译夹具检查 | `.claude/scripts/tests/run_all.sh`（CI 工具测试 job） |
| `.claude/scripts/tests/test_android_pcre_apk.sh`、`.claude/scripts/tests/test_android_topbar.sh` | PCRE 检查器与设备冒烟脚本自身的回归测试（使用伪造的 `llvm-readelf`/adb） | `.claude/scripts/tests/run_all.sh` |
| `.claude/scripts/check_android_pcre_apk.sh` | APK 的 ABI 集合、每个 ABI 的 `libmain.so`/`libpcre.so` 与 PCRE 依赖，禁止 POSIX regex 符号 | CI Android job（debug APK；release APK 仅在发布标签上） |
| Gradle `:app:testDebugUnitTest` | `app/src/test` 中的 JVM 单元测试（键盘尺寸、存储、文本编辑器、自动战斗连发） | CI Android job |

`verify_zh.sh` 的 profile 不运行 Android 测试；Android 改动应运行相关的
`test_android_*.py`，并按改动类型运行匹配的 profile。`app/src/androidTest` 中的仪器测试
需要模拟器或真机，目前不在 CI 中运行，可用 Gradle 的 `connectedDebugAndroidTest` 执行。

### 设备冒烟

`.claude/scripts/test-android-landscape.sh` 从 APK 读取应用 ID，可用 `--package` 覆盖。
无法解析时回退到 `org.develz.crawl`。脚本使用专用角色 `landtest`，检查横屏弹窗
遮罩、平板与折叠屏布局、双翼收起和恢复，并核对进程与 Activity 是否连续。

`.claude/scripts/test-android-topbar.sh` 安装 APK，经启动器进入游戏、载入首个存档并截取
HUD，同时扫描崩溃、ANR 和退出信息；选项见 `--help`。它使用固定包名
`org.develz.crawl`，`--fresh-install` 会删除该包的数据；`--build` 直接在
`.worktrees/android-tiles` 中构建，调用前应先按 [build-workflow.md](build-workflow.md)
同步该 worktree。

### 手动模拟器或真机验收

1. 在运行 Gradle 之前的同一 worktree 中执行 `make ANDROID=1 TILES=y android -j4`。若其间
   做过控制台或 `verify_zh.sh` 构建，要重新执行；否则 rltiles 数据或 `build.h` 版本可能
   是非 Tiles 构建的结果，表现为地牢和物品贴图空白，或启动时找不到数据库缓存目录后崩溃。
2. 需要与已安装的其他签名包共存时，只修改生成且被忽略的 `app/build.gradle` 中的
   `applicationId`，不要修改 `versionName`（原生缓存路径依赖它与 `build.h` 一致）。
   每次重新执行第 1 步都会从 `build.gradle.in` 重新生成该文件，需要重新修改；冒烟脚本的
   固定包名不适用于这种安装。
3. 无窗口模拟器使用 `emulator -avd <avd> -no-window -gpu swangle_indirect`；其他渲染器
   可能在载入地图贴图时无提示退出。
4. 用 `adb shell cmd locale set-app-locales <package> --user 0 --locales zh-CN` 切换应用
   语言；用 `uiautomator dump` 找到真实按钮后以 `adb shell input tap` 点击，长按用
   `input swipe X Y X Y <ms>`。日志用
   `adb logcat -s AndroidStartup:I AndroidKeyboard:V KEY:V` 同时查看启动阶段与键盘事件。
5. 窄屏检查可在启动前设置 `adb shell wm density`（密度变化会重建 Activity）；字体缩放
   现在可以在游戏中调整。
6. 验收记录写明候选提交、包名、设备或模拟器的 Android 版本与 ABI。x86_64 模拟器通过
   不代表 ARM64 真机通过；ADB 注入也不能替代真实手指的误触和人体工学检查。

## 已知遗留

- 完整键盘上带方向箭头的 `h/j/k/l` 发送字母键码，而菜单左右翻页只绑定
  `CK_LEFT`/`CK_RIGHT` 与 Tab/Shift-Tab；纯触控用户应使用紧凑方向盘或情境槽中的上一类/
  下一类。
- 横屏紧凑键盘的空间分配见 #113。
