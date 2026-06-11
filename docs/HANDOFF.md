# TinyFarm 交接文档（模块 C/D 实施指南）

> 写给后续接手的开发会话。架构与接口已由前期设计定型，**请按本文步骤填充实现，
> 不要改动已定型的接口签名与数据结构**；确有必要改动时先向用户说明理由。

## 0. 当前状态（2026-06-11）

- ✅ 模块 A：素材接入（瓦片地图 + LPC 玩家行走动画），commit `e20baf3`
- ✅ 模块 B：农耕循环（锄/种/浇/收 + 三作物），commit `dfbe1b5`
- ✅ 模块 C/D 底层骨架：`gametime/`、`inventory/`、`ui/` 已实现并可编译，
  但**尚未接入 game.c**（游戏行为与模块 B 完成时一致）
- ⬜ 模块 C：游戏时间接入（本文档 §3）
- ⬜ 模块 D：UI 与经济（本文档 §4）

## 1. 环境与构建（每次会话必读）

```bash
# w64devkit 不在系统 PATH，编译前必须执行：
export PATH="/d/vibe_coding__tiny-farm/tools/w64devkit/bin:$PATH"
cd /d/vibe_coding__tiny-farm/tiny-farm
make        # 增量编译，要求零警告（-Wall -Wextra）
make run    # 从项目根运行（assets/ 为相对路径，不要 cd build 后运行）
make clean
```

- 平台：Windows + Git Bash；Bash 工具的 cd 会跨调用保留，**始终用绝对路径**。
- raylib 6.0 静态链接，vendored 于 `vendor/raylib/`，无需重新下载。
- GitHub 访问：hosts 被加速器劫持，curl 需 `--ssl-no-revoke`，且需用户自己打开加速器。
  原则上模块 C/D 不需要联网。

## 2. 架构地图

```
src/
  core/      config.h(全部常量) types.h(全部共享结构) game.c(主循环/状态拥有者)
  asset/     asset_paths.h(全部资源路径) asset.c(AssetId -> Texture)
  input/     input.c(输入语义抽象，业务代码禁止直接调 raylib 按键 API)
  render/    renderer.c(窗口/帧) camera.c(跟随相机) sprite.c(帧段动画)
  map/       map.c(地形瓦片/通行判定)
  entity/    player.c(移动/碰撞/朝向/目标格)
  farm/      farm.c(农田状态机/交互) crop.c(作物定义表/绘制)
  gametime/  gametime.c(天数/季节，已实现，待接入)      ← 模块 C
  inventory/ inventory.c(作物计数/金币，已实现，待接入)  ← 模块 D
  ui/        ui.c(文本版 HUD，已实现，待接入)           ← 模块 C/D
```

铁律（用户项目原则）：模块间只通过头文件接口通信；共享结构只放 `core/types.h`；
常量只放 `core/config.h`；资源路径只放 `asset/asset_paths.h`；单函数 ≤80 行；
不允许重复代码。**用户的需求若会破坏架构，先告知用户并给出更优方案。**

用户工作方式要求：**游戏方向类选择必须先问用户**（用 AskUserQuestion）；
技术实现自行决定；按模块推进，**每完成一个模块要向用户汇报**。

## 3. 模块 C：游戏时间（预计改动 ~6 个文件）

目标：作物从"实时秒生长"改为"按天生长"——浇水后过夜（跨天）进阶一个阶段。

底层已就绪：`gametime/gametime.{h,c}` 完整实现（推进/季节/跳天/时刻），
`GameTime`/`Season` 在 types.h，`DAY_LENGTH_SECONDS=120`/`DAYS_PER_SEASON=28`
在 config.h，`CropDef.stage_days`（1/2/3 天）已填好。

### 3.1 先问用户的方向问题（AskUserQuestion）

1. 一个游戏日的实际时长（默认 120 秒，胡萝卜约 6 分钟成熟）是否合适？
2. 是否需要"睡觉/跳过当天"按键（gametime_skip_to_next_day 已备好）？
3. 是否要昼夜画面变化（傍晚变暗）？建议本期不做、留到天气系统。
4. 冬季是否禁止种植/生长？建议本期不做差异，先把季节显示出来。

### 3.2 实施步骤

1. **game.c**：`GameState` 增加 `GameTime time;`；`game_init` 调 `gametime_init`；
   `game_update` 中：
   ```c
   int days = gametime_update(&s_game.time, dt);
   if (days > 0) farm_on_day_passed(&s_game.farm, days);
   ```
   并删除原 `farm_update(&s_game.farm, dt);` 调用。
2. **farm.c/h**：`farm_update(field, dt)` 改名为
   `void farm_on_day_passed(FarmField *field, int days);`
   逻辑：浇水且未成熟的格子 `growth += days`，达到
   `crop_get_def(type)->stage_days` 则 `stage+1, growth=0, soil=SOIL_PLOWED`。
   `FarmTile.growth` 语义从"秒"改为"已生长天数"（types.h 注释同步改）。
   同步更新 farm.h 顶部注释（删除"实时秒"段落）。
3. **crop.c/h**：删除 `CropDef.stage_seconds` 字段及定义表中对应列。
4. **HUD**：game.c 把 `draw_debug_hud` 中第一行换为显示
   `Day %d (%s %d)`（可直接抄 ui.c 的写法），或者提前接入 `ui_draw`
   （需同时接入 Inventory，见 §4.2 第 1 步；二选一，推荐先简单改文本，
   模块 D 时再统一换 ui_draw）。
5. 若用户要跳天键：input 模块加 `bool input_sleep_pressed(void);`（建议 K 键），
   game.c 按下时 `gametime_skip_to_next_day` + `farm_on_day_passed(field, 1)`。

### 3.3 验收标准

- `make` 零警告；运行后 HUD 显示天数且 120 秒后 Day+1。
- 种胡萝卜→浇水→等跨天→进阶且土壤回干；不浇水跨天不生长。
- 三作物成熟所需天数 = stage_days × 3（胡萝卜 3 天、番茄 6 天、玉米 9 天）。
- 完成后：commit（中文 `feat:` 风格）、向用户汇报、更新 docs/HANDOFF.md §0。

## 4. 模块 D：UI 与经济（预计改动 ~7 个文件）

目标：收获进背包、出售换金币、买种子（可选）、HUD 图形化（可选）。
底层已就绪：`inventory/`（含金币、PLAYER_START_COINS=50）、
`CropDef.sell_price/seed_price`（12/30/55 卖、5/12/20 买）、`ui/`（文本版 HUD）。

### 4.1 先问用户的方向问题（AskUserQuestion）

1. **出售方式**：(a) 出售箱（走到箱子旁按键全卖，星露谷式）；
   (b) 按键直接全卖（最简）；(c) NPC 商店（建议留到 NPC 模块）。
2. **UI 风格**：`sucai/farm/` 有现成 UI 图标（coin/hoe/watering_can/menu_bar 等，
   均为 ~200px 高清卡通风格，**与 LPC 像素风不一致**）——用它们缩小绘制、
   还是先用 raylib 画简约色块边框（与像素风更搭）？需用户拍板。
3. 买种子是否本期做？做的话种子是否限量（播种扣库存）？

### 4.2 实施步骤

1. **收获迁移背包**：`farm_interact` 增加参数 `Inventory *inv`；
   `try_harvest` 改调 `inventory_add_crop(inv, type, 1)`；
   删除 farm.c 的 `s_harvest[]` 与 `farm_get_harvest_count`（farm.h 同步）；
   game.c：`GameState` 增加 `Inventory inventory;`，`game_init` 调
   `inventory_init`，交互调用处传 `&s_game.inventory`。
2. **接入 ui_draw**：game.c 删除 `draw_debug_hud`，`game_init/shutdown` 调
   `ui_init/ui_shutdown`，`game_draw` 在 `renderer_end_world()` 之后调
   `ui_draw(&s_game.time, &s_game.inventory, s_game.current_seed)`。
3. **出售**（按用户所选方式）：金币结算统一为
   `inventory_remove_crop + inventory_add_coins(n * crop_get_def(t)->sell_price)`。
   出售箱方案：types.h 不需要新结构，map 上定一个箱子格（先用常量坐标），
   farm_interact 之前判断目标格是否箱子。
4. **买种子**（若做）：`inventory_spend_coins(inv, seed_price)`，
   播种前校验；UI 显示种子持有数。
5. **图形化 UI**（若用户选图标方案）：素材从 `sucai/farm/` 复制到
   `assets/ui/`（路径加进 asset_paths.h + AssetId），用 DrawTextureEx 缩放绘制。
   注意 `sucai/` 素材来源/许可未考证，发布前需确认（LPC 素材已有 CREDITS 文件）。

### 4.3 验收标准

- 收获进背包（HUD 数量增加）；出售后背包清空、金币按价目增加；
  （若做）买种子扣金币、金币不足拒绝。
- `make` 零警告；commit + 向用户汇报 + 更新本文档 §0。

## 5. 测试与截图验证方法

用户通常自己开 `make run` 玩。需要自动验证时（PowerShell，从 Bash 写 .ps1 再执行，
不要内联——Git Bash 会吞 `$_`）：

- 截图：`System.Drawing` + `CopyFromScreen`；VirtualScreen 返回**逻辑像素**
  （150% DPI 下 1707×1067）。游戏窗口约在 (70,70)，玩家约在屏幕 (880,650)。
- 模拟按键：`SendKeys` **不支持** `{a down}` 按住语法；窗口需先
  `SetForegroundWindow`，且开头几个按键可能因焦点延迟丢失——重要按键发两遍。
- 像素核对：截图后用 NearestNeighbor 放大裁剪 + 32px 红色网格线标注。

## 6. 后续路线（用户已确认的方向）

模块 D 之后：动物（`sucai/animals/`）→ 钓鱼 → NPC；天气/房屋须保持可扩展。
预留的扩展缝：entity/ 放新实体；TileType 加地形；AssetId 加资源；
input 加动作语义；Season 已就绪可挂天气；`tmp_lpc/LPC Base Assets/` 还有
watergrass/bridges/mountains 等瓦片可用（CC-BY-SA，记得补 CREDITS）。

## 7. 已知小问题（可顺手修，先问用户优先级）

- 番茄列 x=544 可能实为甜椒，x=608 更像番茄（crop.c 单常量可换）。
- HUD 仅英文（raylib 默认字体无中文；如需中文要加载 CJK 字体，属 UI 模块决策）。
