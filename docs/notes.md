# 开发笔记

> 短期临时文档：只记录当前进度、TODO 与注意事项，不保留历史。历史变更见 `docs/CHANGELOG.md`。
> 仅作为开发草稿纸，不是永久文档，也不属于项目正式文档。

---

## 当前状态

- 主功能可用（竞赛列表、文件查看、日志、搜索、Dashboard、复盘时间轴）；爬虫双模式已建（`--contests-only` + `--submissions-only`），由自托管守护进程调度（`daemon.py`：`fire` / `sync` / `incremental` / `remind`，表达式在 `crawler/config.json` 的 `scheduled` 块）。
- **v0.3.0 已发布（2026-08-12，部署方式重构）**：静态版统一为自托管爬虫 + GitHub Pages（已删除 Actions 爬虫链路）；跨平台守护进程 `daemon.py` 替代 `server-task.sh`；fork 部署参数化（basePath / URL 常量 env 化）。服务器 + 本地 Linux 已端到端实测通过（`install` 自启 + `sync`/`fire` + 部署链路）；Windows / macOS 测试留待后续。
- **v0.3.1 已发布（2026-08-13）QQ 群分享 + QQ 群机器人 + 赛前提醒**：`qq_share.py` 扩展为完整 share 流程（生成 `qq-share.txt` → NapCat 群发文字 + `review.md` 文件 → 删除）；与 report 解耦（daemon sync/fire 在 report 成功后按 `ai_tasks.share.enabled` 单独调用）；`report.py --links` review 失败返回非零 → sync/fire 阻断（不 mark archived）。NapCat 技术路径复用 Miniese（正向 WebSocket + Bearer token + CQ 码清洗 + 频率控制），Miniese 是私聊、本项目是群聊。`qq_bot.py` 常驻轮询 NapCat 群消息，@触发指令查询（/status /upcoming /alarms /contests /review /fortune /subs /sync /help）；增量游标用消息 `time`（NapCat `message_seq` 非全局递增）。赛前提醒：planned 闹钟开始前 `qq.remind_before_minutes` 分钟（缺省 15）发 QQ 群提醒，订阅可填 `start_time`，缺省回退 `end_time - 5h`。`/fortune` 按 user_id + 北京日期确定性选择（可配 `qq.fortune_salt`）；`/subs add` 支持 `end=`/`start=` 键值语法，且恰好一个可解析为时间的裸 token 自动作为 `end_time`（时间格式 ISO 8601 北京时间，错误终止并提示）；`/subs`（add/del，改动后自动 sync）与 `/sync` 仅在 deploy 分支工作区生效，且 `plan` 校验订阅时间格式、`sync` 遇非法时间中止。
- **v0.3.2（已定稿，分支 `v0.3.2`）**：补 `docs/CHANGELOG.md` 的 `[Unreleased]`（logo / tab 标题 / /search 分页）；`/search` 按 `ITEMS_PER_PAGE` 分页；**资源保护已实现（静态版客户端加密）**——`contest.json` 的 `protected: true`（或 `protected-contests.json` 清单）标记，构建时用 `RESOURCE_PASSWORD` 派生 AES-256-GCM 密钥加密文件/元数据/复盘，浏览器 WebCrypto 解密并把密码记 `localStorage`；只保护文件内容（`public/contests` 不发布原始文件），比赛名 / 题目 / 统计等元数据公开，首页 / 搜索 / Dashboard 正常展示（首页带锁标记）。
- **v0.3.3（已定稿，分支 `v0.3.3`）爬虫测试 + 修复**：新增 pytest 测试套件（`crawler/tests/`，196 条，`requirements-dev.txt` + `pytest.ini` + CI）；修复 last-update 水位（用抓取开始时间、异常不推进）、空 `--links` 退化全量扫描、空复盘输出写坏 `review.md`、config 不可读时 plan 剪除全部闹钟、单平台构造失败中断其余平台、daemon 主循环健壮性、QOJ 时长解析、qq-bot 关键词最长匹配与同秒游标；**移除 QQ 分享文案**（只发 `review.md` 文件 + `qq-share.sent` 已发送标记）。详见 `docs/CHANGELOG.md` `[0.3.3] - 2026-10-06`。
- **v1.0.0-beta.1（进行中，分支 `v1.0.0-beta`）静态版稳定版**：新增跨平台端到端测试脚本 `crawler/scripts/e2e_test.py`（`check` / `unit` / `offline` / `live` / `service` / `events`；`.e2e/` 隔离沙箱 + 本地裸 origin，不污染真实仓库、不推送 GitHub）与测试手册 `docs/e2e-testing.md`（Linux / Windows 全链路 + 睡眠 / 休眠 / 重启 / 断网 / 进程被杀 / 断电 / 双实例 / 时区 / 长时运行）。目标：Windows / Linux 两端实测通过后发 `v1.0.0-beta.1` 预发布；动态版顺延 v1.x。已加固子进程 UTF-8 编码（Windows 中文区域）、补全 CI（爬虫 Windows 矩阵 + 前端独立工作流，Node 22）、修复 `computeContribution` 时区相关失败；Linux 端 NowCoder / HDU / QOJ 三平台 `live` 实测通过（QOJ 源码偶发 Cloudflare 挑战，已内建重试，不阻断整场）；CI 新增 `e2e-offline`（ubuntu + windows 双矩阵），并在 windows runner 暴露、修复了 cp1252 控制台下打印中文崩溃；`live --mode full` 跑通「抓取 → 复盘 → 推送」，修复 `NO_PROXY` 含 `[::1]` 时 DeepSeek 客户端构造失败；`daemon-state.json` / `alarms.json` 改原子写入；`daemon.log` 超过 10MB 轮转为 `daemon.log.1`。
- HDU / NowCoder 爬虫默认停用（`crawler/config.json` 的 `enabled` 字段控制）。
- 闹钟机制已实现（`crawler/scripts/alarm.py` + `crawler/scripts/daemon.py sync/fire`）：订阅条目可选填 `end_time`，未来比赛写闹钟表 `crawler/alarms.json`（gitignore），到点由 `fire` 爬取 + 立即生成报告；状态模型 `planned` / `pending` / `archived` / `failed`。
- `contests/` 数据目录为空（git 忽略），本地开发需先准备数据或运行爬虫；deploy 分支跟踪数据与增量状态。
- **下一版本 v0.4.0 = 动态版**（服务器 / Docker，账号系统、正式资源保护），见 `docs/roadmap.md`。

## 待办

### v0.3.2（已定稿）

- [x] CHANGELOG 补 `[Unreleased]` 改动（logo / tab 标题 / /search 分页）
- [x] `/search` 分页
- [x] 资源保护：受保护比赛（`contest.json` / 中央清单）+ 全站统一密码（`RESOURCE_PASSWORD`）+ 浏览器记住验证状态（客户端 AES-GCM 解密）
- [x] 方案 A（只保护文件内容）：文件查看器 + 复盘页加密，`public/contests` 排除原始文件；元数据公开，首页/搜索/Dashboard 正常展示
- [x] 端到端人工验收（浏览器输密码/记住状态；多浏览器、移动端）
- [x] 版本号 + CHANGELOG 定稿（`package.json` 0.3.2、`[0.3.2] - 2026-09-22`）

### v0.3.3（已定稿）

- [x] 搭建爬虫 pytest 脚手架（`crawler/requirements-dev.txt` / `crawler/pytest.ini` / `crawler/tests/`）
- [x] 纯逻辑单元测试（时间解析 / 订阅加载 / report 构建 / alarm 分类 / qq 工具 / daemon 调度 / clean-log）
- [x] 修复 last-update 水位（抓取开始时间 + 异常不推进）
- [x] 修复空 `--links` 退化全量扫描（report / qq_share）
- [x] 修复空复盘输出写坏 `review.md`（原子写入）
- [x] 修复 config 不可读时 alarm plan 剪除全部闹钟
- [x] 修复 scheduled_task 单平台构造失败中断其余平台
- [x] 修复 daemon 主循环 / `_is_due` / `ensure_deploy_branch` 健壮性
- [x] 修复 QOJ 时长解析 + 提交页当前页定位
- [x] 修复 qq-bot 自然语言关键词最长匹配
- [x] 爬虫测试 CI（`.github/workflows/crawler-tests.yml`）
- [x] 移除 QQ 分享文案，只发送 `review.md` 文件（新增 `qq-share.sent` 已发送标记，修复 `file_only` 永不触发 / 部分成功不回补）
- [x] 修复 qq-bot 同秒消息游标（`>= ` 边界秒 + message_id 去重）
- [x] 三平台抓取实测（2026-09-23，Xvfb 非 headless）：
  - **HDU cid=1230 ✅**：比赛（2026-07-23 钉耙编程（2））12 题 + 12 题面、25 条提交 + 25 份源码；状态页无分页（第一场 cid=1229 共 20 条，`&page=2` 不生效），现有"无分页则第一页处理完即完整"的逻辑正确
  - **QOJ 3588 ✅（源码偶发失败已修）**：比赛 = The 4th Universal Cup Extra Stage 5: Shenzhen，13 题 PDF 题面、50 条提交；长任务中部分提交源码被 Cloudflare 挑战页挡住（新会话重抓可成功），已加一次退避重试
  - **NowCoder ✅**：140489 该账号无提交（0 条属正确）；换 108303 = 2025牛客暑期多校训练营6 → 13 题 + 13 题面、40 条提交 + 40 份源码。登录校验误报已修（见 CHANGELOG）
- [x] 完整测试：爬虫 196 条 + 前端 33 条 + `pnpm lint` + `tsc --noEmit` + `pnpm build` 全部通过
- [x] 处理 Copilot review 4 条意见（部分平台失败退出码 / alarm 平台块畸形 / daemon last_run 畸形 / 已发送标记写盘失败），均补回归测试
- [x] 版本号 + CHANGELOG 定稿（`package.json` 0.3.3、`[0.3.3] - 2026-10-06`）

### v1.x.x（动态版）

暂时推迟，先发静态版 v1.0.0 Release.

- [ ] 同代码库 API routes / Docker 部署骨架
- [ ] GitHub OAuth + session（登录=队员）
- [ ] 个人收藏 / 稍后再做（DB）
- [ ] 正式资源保护（账号鉴权，受保护资源不进公开仓库）
- [ ] 订阅管理 UI + 精确到分钟的按 end_time 一次性调度
- [ ] 报告按需重新生成

### 后续

- [ ] Windows / macOS 守护进程实测（`daemon.py` install / run；v0.3.0 已在 Linux 实测通过）
- [x] 引入前端组件/单元测试（Vitest + React Testing Library；见 `docs/roadmap.md` 决策 #19）

## 注意事项

### 已选定的技术栈

- **UI 库**：shadcn/ui（Radix + Tailwind），新增组件通过其 CLI 或手工复制引入。
- **图标库**：lucide-react；**禁止新增 `react-icons`**。
- **前端测试**：Vitest + React Testing Library（jsdom，`vitest.config.ts` + `vitest.setup.ts`），测试文件与源码同目录 `*.test.ts(x)`，`pnpm test` 运行；服务端加密/客户端解密往返测试用 `// @vitest-environment node`。
- **爬虫测试**：pytest，测试在 `crawler/tests/`，用 `.venv/bin/python -m pytest crawler/tests` 运行（`.venv` 需装 `crawler/requirements-dev.txt`）。只测纯逻辑、不启动 Chrome / 不发网络请求；`BaseCrawler` 用 `__new__` 构造裸对象并 stub `log`。

### 构建与运行

- 生产构建要求本地存在 `contests/`；`pnpm build` / `pnpm dev` 先运行 `scripts/prepare-public-contests.mjs`（复制 `contests/` → `public/contests`，排除受保护比赛），`deploy.yml` 不再直接 `cp -r`。
- **Next 版本：`15.5.25`（稳定版）**。旧版 `15.4.2-canary.5` 的 webpack 生产构建在冷缓存下会卡死/OOM（`next build --turbopack` 能过但会强制输出生产 source map，故不采用）；升级到 15.5.25 后 `pnpm build` 正常（Node 20/22 均已验证）。注意 15.5 起 `next lint` 已标记废弃（Next 16 移除），后续可迁移到 ESLint CLI。
- `NODE_ENV=production` 时启用 `output: "export"` 与 `basePath: "/Training-Archive"`；本地开发（`pnpm dev`）使用根路径。
- **daemon 用 venv 运行**：系统 `python3` 可能缺 `dotenv`/`croniter`/`filelock`，统一用 `.venv/bin/python crawler/scripts/daemon.py ...`（`python3 -m venv .venv && .venv/bin/pip install -r crawler/requirements.txt`）。`install`/`install --system` 会把「执行 install 的 python」写进服务启动命令，务必用 `.venv/bin/python` 执行。
- **无头服务器**：user unit（默认 install）依赖登录会话；服务器用 `install --system`（系统级 systemd，`WantedBy=multi-user.target`，开机即启动，需 sudo）。

### 爬虫

- **平台启用/禁用**：`crawler/config.json` 的 `enabled` 字段（缺省 `false` 视为禁用，配置文件缺失/解析失败时全部禁用）；模板 `crawler/config.example.json`。
- **订阅条目**（`crawler/subscriptions/` 下各 `.json`）：`enabled` 为订阅级开关（缺省启用，与平台级缺省禁用不同）；按文件名排序合并、重复 `link` 去重、模板文件 `*.example.json` 跳过。
- **闹钟机制（静态版专用）**：订阅条目可选填 `end_time`（北京时间 ISO）。`daemon.py sync` 先 `plan` 分类：不填 = 历史比赛立即爬不生成报告；已过 = 立即爬 + 报告；未来 = 写闹钟表；`failed` = 输出 `RETRY` 重试一次（成功 → `archived`，失败保持 `failed`，`plan` 输出 `WARNING`；`RETRY` 第 3 列为原任务的 `end_time`，**重试成功后仅当原任务填了 `end_time` 才生成报告**）。`fire`：`due` 无到期闹钟安静退出，有则爬取（`--contests-only --links`）+ 报告 + `mark --archived`；**爬取失败 `mark --failed`**（fire 只查 `planned`，失败后不再自动重试，靠自动 `sync` 兜底）。报告条件 = 订阅填了 `end_time`（EXPIRED / RETRY / fire due），按链接反查生成（`report.py --links`），与"本次是否新建"无关。订阅修改 `end_time` → 重新安排，订阅删除 → 剪除闹钟。注意：`--links` 与 `--submissions-only` 互斥、无值报错。
- **赛前提醒（remind）**：未来比赛订阅可选填 `start_time`（未填回退 `end_time - 5h`）。`daemon.py remind` 按 `scheduled.remind`（缺省 `*/5 * * * *`）调 `alarm.py remind`：planned 且进入 `qq.remind_before_minutes`（缺省 15）窗口且未提醒 → 输出 `REMIND`，NapCat 群发成功后 `mark --reminded`（失败下轮重试）；NapCat 未配置/异常仅告警不阻断。
- **qq-bot 订阅管理 / 同步**：`/subs add <link> [end=时间] [start=时间] [备注]` 写 `crawler/subscriptions/qqbot.json`（bot 管理文件，按约定与其他订阅文件合并加载）；`end=`/`start=` 为可选键值（顺序任意、大小写不敏感，其余 token 拼为备注），时间格式 `ISO 8601 北京时间`（如 `2026-08-15T23:00:00+08:00`）；**恰好一个裸时间 token（未带 `end=` 前缀但可解析为时间）自动作为 `end_time`**（如 `2026-08-13-20:00:00+08:00`），多个裸 token 一律当备注，已有 `end=` 时裸 token 不覆盖；`/subs del <link>` 从所有订阅文件移除匹配 link；两种改动都会后台触发一次 `daemon.py sync` 并在群里回复**结构化摘要**（不再转发原始日志：待处理分类 / 爬取结果（新建/已存在/未开始）/ 复盘分享数 / 推送状态；失败时给出中止原因，如订阅时间格式错误、订阅文件格式、爬取出错、复盘失败）。**时间格式校验**：`/subs add` 时间格式错误 → 终止不写入并提示；`alarm.py plan` 发现订阅条目时间字段存在但解析失败 → 跳过该条目并输出 `[alarm] ERROR`（计入汇总行 `N invalid time`），`daemon.py sync` 收到非零返回 → 中止（不爬取不提交，避免把填错时间当 HISTORY 立即爬掉）。`/subs` 与 `/sync` 仅 `deploy` 分支工作区生效（`PROD_BRANCH` 保护，防止在非生产分支误改订阅）。`/fortune` 确定性种子 = md5(`scope:user_id:北京日期:salt`)，salt 可配 `config.json` 的 `qq.fortune_salt`（缺省固定值 `training-archive`）。
- **AI task 开关（`ai_tasks`）**：`crawler/config.json` 的 `ai_tasks.<name>.enabled` 控制（缺省 `false`，显式开启才启用）。`report` 恒开（缺省 `true`）；`share`（QQ 群分享）缺省关闭，开启后 daemon 的 sync/fire 在 report 全部成功后调用 `qq_share.py --links`。NapCat 配置在 `qq` 块（`napcat_ws_url` / `napcat_token` / `group_id`）；NapCat 未配置/连接/发送失败仅告警不阻断 daemon。
- **review 失败阻断归档**：`report.py --links` 任一应生成报告的比赛的 review 生成失败 → 返回非零，daemon sync/fire 中止（不 `mark --archived`、不提交推送，下次 sync 重试）。
- **QQ 分享只发文件**（v0.3.3）：`qq_share.py` 不再生成/群发文案（`qq-share.txt` / DeepSeek 简化版已移除），只上传 `review.md`；发送成功后在比赛文件夹写入 `qq-share.sent` 标记（`.gitignore` / `.gitignore.deploy` 均忽略），补发扫描跳过已发送与无 review 的比赛。
- **凭据**：一律走环境变量（`.env` / CI secrets），`config.json` 只放非敏感参数。本地运行爬虫/报告脚本自动加载根目录 `.env`（`load_dotenv()`，不覆盖已有变量）。
- **提交抓取截止**：非首次按全局 `last-update.json` 增量；首次抓取的新比赛以 `start_time` 为截止全量回填。QOJ 补订旧比赛需手动重置该平台 last-update 触发全量重抓。
- **`--contests-only`**：只检查订阅有没有触发，有新建比赛才回填其提交；**不推进 `last-update.json`**（已有比赛增量由每日 `--submissions-only` 负责）。若新建比赛提交回填失败（如超时），文件夹已存在，后续运行不会当新建重试，需手动处理。
- 早于比赛开始时间的提交统一丢弃（跨赛季复用题目）；staged 中此类旧提交下次运行清除。
- HDU / NowCoder 的 HTML→Markdown 依赖 **pandoc**（CI 安装 3.6.3；本地需自行安装）。
- **QOJ 有 Cloudflare Turnstile**：headless Chrome 会被拦（登录页停在 "Just a moment..."）。**默认已改为非无头**（headless 仅 `CHROME_HEADLESS=1` 显式开启）；无桌面的 Linux 用 `python3 ta.py ...` 自动 `xvfb-run -a` 包裹，或手动 `xvfb-run -a .venv/bin/python crawler/scripts/scheduled_task.py ...`。无 DISPLAY 且未显式 headless 时 Chrome 启动会直接报清晰错误提示。
- **提交记录包**：`report` 生成 review 后会在比赛目录下同步生成 `submissions.zip`（只含提交记录：`contest.json` + 过滤后的 `submissions.json` + `submissions.md` 元数据表 + 按题整理的赛内提交源码；不含题面/题解 PDF、statement、review 等资料，避免仓库膨胀）。手动补生成：`python3 ta.py pack "contests/<文件夹>"`；`--all` 对已有 review 的比赛批量补生成（`--force` 重建）。受保护比赛不生成。
- **QOJ session cookie 登录**：`.env` 里设 `QOJ_SESSION_COOKIE=<本地已登录浏览器的 __Host-UOJSESSID>`，`QOJ login()` 会在 profile 未登录时把该 cookie 注入浏览器再访问首页验证；适合登录页持续被 Cloudflare 挑战、但首页能过的场景。
- **持久化登录 / 手动登录（QOJ 被 Cloudflare 拦住时）**：爬虫默认用 `crawler/chrome-profile` 作为 Chrome 用户目录，Cookie 跨运行保留（`CHROME_PROFILE_DIR=0` 可退回临时 profile）；`QOJCrawler.login()` 先检查是否已登录，已登录直接复用。需要人工过验证时在服务器跑 `python3 ta.py login qoj`（等价于 `xvfb-run -a .venv/bin/python3 crawler/scripts/manual_login.py qoj`，`ta.py` 会自动补 xvfb）：脚本用同一 profile **直接拉起 Chrome 二进制**（不经 chromedriver/undetected_chromedriver，避免 WebDriver 自动化特征被 Cloudflare 反复挑战）并开放 `--remote-debugging-port=9222`，本机 `ssh -N -L 9222:127.0.0.1:9222 root@<服务器> -i <key>` 后，在 Chrome 打开 `chrome://inspect/#devices`，Configure 里加 `localhost:9222`，点远程页面 inspect 完成登录；脚本检测到登录成功自动退出。运行期间脚本占用 daemon 锁（定时任务自动跳过），登录态之后由 daemon 复用。
- 爬虫驱动：CI 用 `browser-actions/setup-chrome` 并通过环境变量传路径；本地需准备 `crawler/chrome-linux64` 与 `crawler/chromedriver-linux64`。
- `_get_extension_name()` 语言识别为启发式映射，未识别语言 fallback `.txt`。

### 前端

- Markdown 渲染在服务端完成（`file-viewer-markdown-wrapper.tsx`），HTML 通过 `dangerouslySetInnerHTML` 注入，依赖 `rehype-sanitize` 安全过滤。
- 数学公式：`$$\n...\n$$` 在 wrapper 中改写后再走 KaTeX 流水线；修改渲染管线时注意保持该预处理。
- **资源保护（静态版）**：密码走构建时环境变量 `RESOURCE_PASSWORD`（**不加** `NEXT_PUBLIC_` 前缀）；受保护比赛由 `contest.json` 的 `protected: true` 或 `protected-contests.json` 标记（并集）。服务端 `src/lib/resource-protection.ts` 构建时加密，客户端 `resource-protection-client.ts` + `resource-gate.tsx` 解密并记 `localStorage`。`pnpm build`/`pnpm dev` 会先跑 `scripts/prepare-public-contests.mjs`（`public/contests` 排除受保护比赛）；首页 `home-view.tsx` 只给受保护比赛加 `protected` 锁标记、`contest-table.tsx` 正常渲染（不再有 `protectedData`，避免元数据面板显示该字段）；搜索索引与 Dashboard 正常包含受保护比赛。文件查看页 / 复盘页用 `ResourceGate`，原始文件不进 `public/contests`。未配置密码时受保护页由 `protection-not-configured.tsx` 提示、不渲染内容。`localStorage` 存明文密码属过渡方案（动态版 v0.4.0 用账号鉴权）。

## 命令速查

```bash
pnpm install        # 安装前端依赖
pnpm dev            # 开发模式
pnpm build          # 生产构建（NODE_ENV=production 时导出 out/）
pnpm lint           # ESLint 检查
pnpm test           # Vitest 组件/单元测试

pip install -r crawler/requirements.txt        # 爬虫依赖
pip install -r crawler/requirements-dev.txt    # 爬虫依赖 + pytest（测试用）
python3 -m pytest crawler/tests                # 爬虫单元测试
python3 crawler/scripts/scheduled_task.py                # 默认模式：抓订阅比赛 + 全量增量提交（手动/临时）
python3 crawler/scripts/scheduled_task.py --contests-only     # 只查订阅/新建比赛（高频触发）
python3 crawler/scripts/scheduled_task.py --contests-only --links "https://qoj.ac/contest/123"  # 只抓指定订阅链接
python3 crawler/scripts/scheduled_task.py --submissions-only  # 提交增量模式（每日）
python3 crawler/scripts/report.py --links "https://qoj.ac/contest/123,https://qoj.ac/contest/456"  # 按订阅链接反查生成（daemon sync/fire 用；报告条件 = 订阅填了 end_time：EXPIRED/RETRY/fire due）
python3 crawler/scripts/report.py --from-crawl           # 手动：只对本次爬取新建的比赛生成
python3 crawler/scripts/report.py --from-crawl --links "https://qoj.ac/contest/123"  # 手动：只对本次新建中指定链接生成
python3 crawler/scripts/report.py                        # 补生成：扫描所有缺报告的已结束比赛

python3 crawler/scripts/qq_share.py --links "https://qoj.ac/contest/123"  # QQ 群分享（daemon sync/fire 用；report 成功后按 ai_tasks.share.enabled 调用）
python3 crawler/scripts/qq_share.py --from-crawl        # 手动：只对本次爬取新建的比赛分享
python3 crawler/scripts/qq_share.py <contest_folder>    # 手动：指定比赛（文件夹相对仓库根）
python3 crawler/scripts/qq_share.py                     # 补发：扫描所有未发送（缺 qq-share.sent 标记）的比赛

python3 crawler/scripts/alarm.py plan              # 扫描订阅：分类 HISTORY/EXPIRED/RETRY，写未来闹钟
python3 crawler/scripts/alarm.py due               # 列出到点的 planned 闹钟（无则空输出）
python3 crawler/scripts/alarm.py remind            # 输出进入赛前提醒窗口的 planned 闹钟（REMIND\tlink\tstart_time\tcomments）
python3 crawler/scripts/alarm.py mark <link> --archived  # 标记已处理完
python3 crawler/scripts/alarm.py mark <link> --failed    # 标记失败（下次 sync 重试）
python3 crawler/scripts/alarm.py mark <link> --reminded  # 标记赛前提醒已发送（不再重复提醒）
python3 crawler/scripts/alarm.py list              # 列出全部闹钟

python3 crawler/scripts/daemon.py run             # 主循环（前台运行；安装为服务后由系统拉起）
python3 crawler/scripts/daemon.py sync            # 同步订阅：历史/过期立即爬，未来写闹钟表（自动 + 可手动）
python3 crawler/scripts/daemon.py fire            # 闹钟到点触发（无到期安静退出）
python3 crawler/scripts/daemon.py incremental     # 提交增量同步（--submissions-only；每日）
python3 crawler/scripts/daemon.py remind          # 赛前提醒检查：planned 开始前 15 分钟发 QQ 群提醒（一次）
python3 crawler/scripts/daemon.py install         # 注册开机自启（Linux systemd / macOS launchd / Windows schtasks）
sudo .venv/bin/python crawler/scripts/daemon.py install --system  # 仅 Linux：系统级服务（开机即启动、无需登录；需 root）
python3 crawler/scripts/daemon.py uninstall       # 注销开机自启
python3 crawler/scripts/daemon.py status          # 查看状态 / 闹钟 / git / 日志
```
