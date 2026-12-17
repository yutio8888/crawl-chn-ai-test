# Dungeon Crawl Stone Soup 中文版

*DCSS trunk Chinese localization and CJK Tiles support*

[![中文项目 CI](https://github.com/yutio8888/crawl-chn-ai-test/actions/workflows/ci.yml/badge.svg)](https://github.com/yutio8888/crawl-chn-ai-test/actions/workflows/ci.yml)

这是基于 Dungeon Crawl Stone Soup（DCSS）上游 `trunk`（0.35 之后开发线，当前已合入
`0.36-a0` 及后续提交）的中文本地化分支。项目同时维护
中文界面与游戏文本、TextDB 中文数据，以及 Tiles 模式下的 CJK 字宽和字体渲染。

> 上游说明见 [README.upstream.md](README.upstream.md)，上游构建细节见
> [crawl-ref/INSTALL.md](crawl-ref/INSTALL.md)。

## 版本基线与文档语境

- 游戏内容和上游代码跟进上游 `master`（`chn-trunk` 预发布开发线，当前建立在仓库中的
  annotated tag `0.36-a0` 及其后合入的上游提交之上；0.35 稳定维护线位于 `chn-0.35-base`）。
  中文翻译、i18n 适配、测试和 CJK Tiles 支持是下游改动。
- 当前检出的具体版本以 Git 为准；不要在文档中写死分支的 commit 或 `git describe` 输出。
  可用 `git merge-base --is-ancestor 0.36-a0 HEAD` 确认某个候选包含该 alpha 基线；
  trunk 预发布标签的主版本号按可达的最高上游 `X.Y-aN` annotated tag 确定（而非
  `git describe --abbrev=0`），详见 [docs/release-workflow.md](docs/release-workflow.md)。
- 正式版与 trunk 预发布标签、平台范围、自动产物门禁和人工公开条件见
  [docs/release-workflow.md](docs/release-workflow.md)。
- `crawl-ref/` 中未被本项目修改的上游文档保留上游历史版本号、旧标签和上游 `trunk` 语境；
  这些文字不是本中文分支的支持矩阵或开发状态。
- 标为“历史记录”“阶段快照”或“审查输入”的文档只保存当时证据。当前问题和进度以
  GitHub Issues 为准，当前架构、术语和流程以 `AGENTS.md` 中列出的权威文档为准；
  `docs/` 的分类索引见 [docs/README.md](docs/README.md)。

## 当前状态

项目目前已具备可持续开发和验证的完整链路：

- `source.txt`、ZH TextDB 和代码侧 `T_()` 覆盖主要界面、战斗消息、名称与描述文本；
- 显示文本与协议、存档、Lua/API 等内部英文值分离，避免翻译破坏查找和兼容性；
- Tiles 使用显示宽度感知的 CJK 网格与字体渲染，支持中英文混排；
- 控制台、Windows Tiles 和 Android 使用相互隔离的构建目录与 ccache；
- 中文静态检查、运行时测试、术语检查和候选审查均已有统一入口。

覆盖率、条目数和待办状态会持续变化，不在 README 中写死。查看当前 worktree 的中文
校验结果，请运行：

```bash
bash .claude/scripts/run_isolated.sh bash .claude/scripts/verify_zh.sh --profile translation
```

当前问题、状态和验收标准以
[GitHub Issues](https://github.com/yutio8888/crawl-chn-ai-test/issues) 为唯一来源；
使用方式和历史归档说明见 [docs/issue-tracking.md](docs/issue-tracking.md)。

## 快速开始

### 1. 获取源码与依赖

```bash
git clone --recurse-submodules https://github.com/yutio8888/crawl-chn-ai-test.git
cd crawl-chn-ai-test
```

推荐在 Ubuntu、Debian 或 WSL2 中构建。Ubuntu/Debian 的控制台版依赖可用：

```bash
sudo apt install build-essential libncursesw5-dev bison flex liblua5.4-dev \
  libsqlite3-dev libz-dev pkg-config python3-yaml binutils-gold \
  python-is-python3 ccache
```

Tiles 版还需要 SDL2、Freetype、libpng 和 MinGW 等目标相关依赖。其他发行版、macOS、
MSYS2 和 Android 的依赖说明以 [crawl-ref/INSTALL.md](crawl-ref/INSTALL.md) 为准。

中文验证工具链同时支持 Ubuntu 与 macOS 自带的 `/bin/bash`（3.2）；CI 中的工具测试
（`zh_tooling_tests`）与静态门禁（`zh_ci_gate`）仅在 `ubuntu-latest` 运行（仅
`build_macos_tiles` 使用 `macos-latest`），具体以 [.github/workflows/ci.yml](.github/workflows/ci.yml)
为准。
静态门禁需要 Python 3、Node.js，以及
`tree-sitter==0.26.0`、`tree-sitter-cpp==0.23.4`、`pyyaml`；通用脚本不要求
GNU `timeout`、`flock`、`grep -P` 或 GNU `script`。Windows、Android 和各
Tiles 构建脚本仍按目标平台安装其专用依赖。

仓库根目录的 `.python-version` 是 Python 版本的唯一来源：本地命令请通过支持
该文件的版本管理器（如 `pyenv`、`uv`）运行，或用 `python3 --version` 核对
版本一致；CI 的 setup-python 步骤读取同一文件。

### 2. 中文默认配置

中文语言、Maple Mono NF CN 字体和本地 Tiles 窗口尺寸由 C++ 提供默认值，
无需创建 `init.txt`。如需覆盖这些默认值，仍可使用本地且不提交 Git 的
`crawl-ref/source/init.txt`。

### 3. 构建并运行控制台版

```bash
bash util/build-console.sh
./crawl
```

该脚本必须从主 worktree 的 `crawl-ref/source/` 运行，并自动使用独立的控制台 ccache。
如需传递 Make 参数，可直接追加在脚本后面。

## Windows Tiles 构建与部署

Windows Tiles 使用专用的 detached worktree，避免 MinGW 对象文件污染主工作区。首次使用时，
从仓库根目录创建并初始化一次：

```bash
git worktree add .worktrees/mingw-tiles --detach HEAD
git -C .worktrees/mingw-tiles submodule update --init --recursive
```

项目不修改或扩展上游 `contrib/fonts` 子模块。中文默认部署使用仓库纳管的
`crawl-ref/source/dat/tiles/MapleMono-NF-CN-Regular.ttf`；渲染器仍支持在
`init.txt` 中配置其他 CJK 字体。

只构建 `crawl.exe`：

```bash
cd crawl-ref/source
bash util/build-tiles.sh
```

构建并部署完整可运行目录：

```bash
cd "$(git rev-parse --show-toplevel)"
bash .claude/scripts/deploy.sh
```

默认部署到仓库内已忽略的 `.artifacts/windows-tiles/`。需要固定其他位置时：

```bash
cp .dcss-paths.conf.example .dcss-paths.conf
# 在本地配置中设置 DCSS_DEPLOY_ROOT 或 DCSS_WINDOWS_DEPLOY_DIR
bash .claude/scripts/deploy.sh
```

部署脚本会验证中文配置和 Maple 字体、同步并构建专用 worktree、复制运行时数据，并清理
TextDB 缓存以确保文本更新生效。运行中的游戏应先关闭。完整说明见
[docs/build-workflow.md](docs/build-workflow.md)，渲染原理见
[docs/cjk-tiles-architecture.md](docs/cjk-tiles-architecture.md)。

## Android

Android APK 同样使用专用的 `.worktrees/android-tiles` 构建，并包含以下触控与视觉特性：

- **Polished Crawl 语义主题**：深石背景与古金分隔线，按功能分组为键盘按键动态着色（透明模式保留原样式），并同步协调原生状态栏、快捷行、消息历史按钮、菜单高亮与弹窗底色；
- **竖屏地图置顶叠层 HUD**：自上而下依次为地牢地图、消息浮层、紧凑状态栏与可选法术/能力快捷行（紧贴虚拟键盘上方），地牢角标包含可点击打开/长按折叠的角落小地图、视野附近怪物条与脚下情境交互胶囊；
- **紧凑键盘与原生触控菜单**：默认紧凑键盘提供八方向盘、游戏动作区（含支持长按连发的自动战斗与自动射击键）及六个情境槽，常用菜单与选择提示以原生触控 `Menu` 呈现。

构建、签名与部署见 [docs/build-workflow.md](docs/build-workflow.md)：稳定线正式包（`-zh` 标签）使用 `org.develz.crawl` 与固定正式签名证书；trunk 预发布包及定时/手动触发的 CI 测试包使用 `org.develz.crawl.trunk`，可与正式版并存安装（其中 CI 测试包使用独立固定测试签名以支持覆盖升级，PR 构建使用临时 debug 签名，发布标签包使用正式发布签名）。`versionCode` 来自单调递增的 `GITHUB_RUN_NUMBER`，`versionName` 与发布标签及 `build.h` 长版本一致。触控键盘、命令抽屉、生命周期处理以及模拟器/真机验证方法见 [docs/android-architecture.md](docs/android-architecture.md)。

## 如何参与开发

### 开始一个任务

1. 先阅读 [AGENTS.md](AGENTS.md)，配置与策略来源索引见 [.agents/README.md](.agents/README.md)。
2. 从仓库当前目标集成分支创建任务分支（不要依赖 README 中的静态“活跃分支”清单；若远端
   `origin/HEAD` 仍指向旧维护线，请显式指定目标集成分支）。
3. 开工前查看对应 GitHub Issue，确认验收标准、任务状态、文件所有权和已有分析。
4. 若使用 Git worktree，只能从仓库根目录创建在 `.worktrees/<name>` 下；不要让 linked
   worktree 占用集成分支。

```bash
git fetch origin
git switch -c <topic-branch> origin/HEAD
```

也可以不切换主工作区，直接从当前远端默认分支创建任务 worktree：

```bash
git fetch origin
git worktree add -b <topic-branch> .worktrees/<name> origin/HEAD
```

分支和 worktree 的完整安全约束见
[.agents/policies/worktree-policy.md](.agents/policies/worktree-policy.md)。

### 翻译或中文数据修改

术语以 [docs/glossary.md](docs/glossary.md) 为唯一当前来源；
[docs/decisions.md](docs/decisions.md) 记录裁定理由和历史。编辑前先解析本任务所需的最新
术语上下文：

```bash
bash .claude/scripts/context_resolve.sh "<任务说明>" \
  --task-type translate --files <目标文件...>
```

常见翻译资产位于：

- `crawl-ref/source/dat/i18n/zh/source.txt`：代码和数据使用的主翻译键；
- `crawl-ref/source/dat/descript/zh/`：怪物、物品、能力等描述；
- `crawl-ref/source/dat/database/zh/`：神祇对话、怪物言语和模板文本。

同一任务中的中文翻译资产必须保持单一写入者。修改完成后运行：

```bash
bash .claude/scripts/run_isolated.sh bash .claude/scripts/verify_zh.sh --profile translation
```

### C++、Lua 或 i18n 实现修改

代码侧修改应保持协议值和显示文本分离，不要翻译 JSON key、存档标识、`.des` 标签、Lua
API 值或数据库查找键。新增 `T_()` 调用时，同一任务还要补齐对应中文条目。

```bash
bash .claude/scripts/context_resolve.sh "<任务说明>" \
  --task-type code --files <目标文件...>
bash .claude/scripts/run_isolated.sh bash .claude/scripts/verify_zh.sh --profile code
```

随后按受影响目标执行一次匹配的构建或运行时测试。若一个候选同时修改代码和翻译资产，
可运行一次组合静态预检：

```bash
bash .claude/scripts/run_isolated.sh bash .claude/scripts/verify_zh.sh --profile ci
```

不要对同一个不可变候选依次重复运行 `translation`、`code` 和 `ci`。测试层级、产物位置和
运行时证据见 [docs/zh-testing.md](docs/zh-testing.md)。

### 提交与审查

提交前请确认：

- `git status --short` 只包含本任务改动；
- 已运行与改动类型匹配的验证 profile，并记录命令、退出码和警告；
- 已构建受影响目标，或说明为什么无需构建；
- 新增行为、架构约束或术语决定已经更新对应权威文档；
- 没有修改字体子模块指针，也没有提交未授权字体、`init.txt`、构建产物、缓存或部署目录；
  仓库规定的 Maple Mono NF CN 字体及其许可证除外。

翻译相关候选进入合并阶段后，先运行匹配的验证 profile，再由
`classify_reviewers.py` 路由领域审查，最后以现有 GitHub Actions CI 通过为
合并条件。详情见
[.agents/policies/review-contract.md](.agents/policies/review-contract.md)。当前 CI 配置以
[.github/workflows/ci.yml](.github/workflows/ci.yml) 为准。

## 开发约束速查

- 用 `strwidth()` 处理显示宽度，不要用字节数或 `string::size()` 对齐 CJK 文本；
- 不要对中文文本调用英文形态变化函数（例如 `conj_verb()`）；
- 不要修改兼作数据库、协议或存档键的英文 `.name` 字段；
- 格式串的参数位置、类型和复数逻辑必须与英文源文本一致；
- 运行时变量经 `T_()` 查找时，必须确保翻译数据库中存在对应键；
- `translation-pipeline` 是共享 Skill，应通过当前 runtime 的正常 Agent 工具执行；
- 构建最多使用 8 个 job；多人或多任务同时编译时使用 4 个并避免并发编译风暴。

翻译架构与安全边界的详细说明见
[docs/translation-architecture.md](docs/translation-architecture.md) 和
[.agents/policies/i18n-safety.md](.agents/policies/i18n-safety.md)。

## 项目结构

```text
.
├── AGENTS.md                         # 跨 runtime 的协作入口
├── .agents/                          # 共享 policy 与技能来源
├── .claude/scripts/                  # 验证、审查、部署和辅助脚本
├── .github/workflows/ci.yml          # 当前 CI 权威配置
├── docs/                             # 架构、术语、构建、测试与协作文档
└── crawl-ref/
    ├── INSTALL.md                    # 上游跨平台依赖与构建说明
    └── source/
        ├── *.cc, *.h                 # 游戏与 i18n 实现
        ├── dat/i18n/zh/source.txt    # 主翻译数据库
        ├── dat/descript/zh/          # 中文描述 TextDB
        ├── dat/database/zh/          # 中文运行时 TextDB
        ├── dat/tiles/MapleMono-NF-CN-Regular.ttf
        │                              # 默认中文 Tiles 字体
        └── util/build-*.sh            # 目标隔离的构建入口
```

## 相关资源

- [DCSS 上游仓库](https://github.com/crawl/crawl)
- [DCSS 官方主页](https://crawl.develz.org/)
- [DCSS 社区论坛](https://tavern.dcss.io/)
- [r/dcss](https://www.reddit.com/r/dcss/)
- Libera IRC：`#crawl`（玩家）、`#crawl-dev`（开发）

## 许可证

本项目继承上游 DCSS，采用 GPLv2+ 许可证，详见 [LICENSE](LICENSE)。上游贡献者名单见
[crawl-ref/CREDITS.txt](crawl-ref/CREDITS.txt)。

本项目不修改字体子模块。仓库随游戏分发 Maple Mono NF CN；其他第三方字体由用户自行
取得。复制或再分发字体时仍须遵守各字体许可证：

| 字体 | 本地文件名 | 许可证 |
|---|---|---|
| Maple Mono NF CN | `MapleMono-NF-CN-Regular.ttf` | SIL Open Font License 1.1；见 [许可证副本](docs/fonts/LICENSE-Maple-Mono.txt) |
| 更纱黑体（Sarasa Gothic） | `SarasaFixedSC-Regular.ttf`、`SarasaMonoSC-Regular.ttf` | SIL Open Font License 1.1；见 [许可证副本](docs/fonts/LICENSE-Sarasa-Gothic.txt) |
| DejaVu Sans / DejaVu Sans Mono | 上游字体子模块中的 DejaVu 字体文件 | Bitstream Vera 衍生许可，DejaVu 修改部分为公有领域；见 [DejaVu 官方许可证](https://dejavu-fonts.github.io/License.html) |

OFL 1.1 允许字体随软件捆绑和再分发，但字体本身及其修改版本仍须遵守 OFL 条件；用户
复制或再分发字体时，应同时保留许可证副本和版权声明。
