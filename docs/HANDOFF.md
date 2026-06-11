# TinyFarm 交接文档（模块 C/D 实施指南）

> 写给后续接手的开发会话。架构与接口已由前期设计定型，**请按本文步骤填充实现，
> 不要改动已定型的接口签名与数据结构**；确有必要改动时先向用户说明理由。

## 0. 当前状态（2026-06-11）

- ✅ 模块 A：素材接入（瓦片地图 + LPC 玩家行走动画），commit `e20baf3`
- ✅ 模块 B：农耕循环（锄/种/浇/收 + 三作物），commit `dfbe1b5`
- ✅ 模块 C：游戏时间**已全部完成并接入**——按天生长（浇水后跨天进阶）、
  四季显示、K 键睡觉跳天；用户已确认一天=120秒、要睡觉键
- ✅ 模块 D：UI 与经济**全部完成**——出售箱全卖、商店小屋买种子（取代 B 键）、
  **星露谷风格 8 格热键栏**（玩家自由决定每格放什么，1-8 键切换）；
  `make test` 95 项全过（新增 test_item_mapping）。
  用户已确认：出售箱方式、简约像素框风格、商店小屋交互。
- ✅ 模块 E：钓鱼**全部完成**——面朝水域按动作键开始；等待条/咬钩窗口/收杆；
  鱼种：鲫鱼(50%/15金)、鲤鱼(30%/35金)、鲈鱼(15%/70金)、破靴子(5%/0金)；
  鱼以 ItemType 存入热键栏，出售箱 shop_sell_all 一并出售。
- ✅ 物品栏重构（模块 F 前置）：
  - `src/item/` 新模块：ItemType↔CropType/FishType 双向映射 + item_draw_icon
  - `Inventory` 改为 8 格 `Item slots[]` + `active_slot`
  - 商店小屋建筑（cols 5-8 / rows 9-10），`TILE_BUILDING` 不可行走
  - `SAVE_VERSION=2`（旧存档自动失效）；Esc 上下文处理（商店关→退出）
- ⬜ 下一模块：**动物**（`sucai/animals/` 素材已备）或 NPC；天气/房屋须保持可扩展。

## 1. 环境与构建（每次会话必读）

```bash
# w64devkit 不在系统 PATH，编译前必须执行：
export PATH="/d/vibe_coding__tiny-farm/tools/w64devkit/bin:$PATH"
cd /d/vibe_coding__tiny-farm/tiny-farm
make        # 增量编译，要求零警告（-Wall -Wextra）
make run    # 从项目根运行（assets/ 为相对路径，不要 cd build 后运行）
make test   # 逻辑层单元测试（tests/test_logic.c，不开窗口）——
            # 改动 farm/gametime/inventory 后必跑，新逻辑要补测试用例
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

## 3. 模块 C：游戏时间（✅ 已完成）

已实现：按天生长（`farm_on_day_passed`，浇水且未成熟才长，进阶回干）、
四季（28 天/季）、K 键睡觉跳天、HUD 显示 `Day N (Season D)`。
用户已确认的方向决策：一天 = 120 秒；要睡觉键（K）。
**遗留给后续模块的扩展点**：昼夜画面变化（gametime_get_hour 已备好，留给
天气系统）；冬季禁种（留待用户提出）。

## 4. 模块 D：UI 与经济（✅ 已完成）

经济闭环已实现：金币 →(B 键买种)→ 种子 →(播种消耗)→ 作物 →(出售箱全卖)→ 金币。

- **shop/ 模块**：出售箱位于 SHIPPING_BIN_COL/ROW=(24,13)（出生点东侧草地，
  素材 assets/tiles/chest.png 取自 LPC base chests.png 左上格）；
  目标格对准箱子按动作键全卖；`shop_buy_seed` 买当前选中种子 ×1。
- **种子库存**：`Inventory.seeds[]`，开局胡萝卜种子 ×5（其余须购买）；
  `try_plant` 无种子时静默失败（玩家看种子栏 x0 自明）。
- **UI（简约像素框，用户选定）**：左上半透明面板（日期/金币/背包）+
  底部种子栏（图标取 crops.png 成熟形态，`crop_draw_icon` 等比缩放，
  金框=选中、右下角 xN=种子数）+ 浮动消息（ui_show_message，2.5 秒）。
  用户明确不用 `sucai/farm/` 卡通图标（与 LPC 像素风不搭）。
- 方向决策（用户确认）：出售箱式、简约像素框、买种子本期做。
- 已知取舍：出售箱所在格可踩过（未做碰撞），将来做建筑/家具时统一处理。

## 5. 测试与截图验证方法

**首选 `make test`**：纯逻辑改动用单元测试验证，新逻辑补用例即可，
不要依赖模拟按键。需要视觉验证时（PowerShell，从 Bash 写 .ps1 再执行，
不要内联——Git Bash 会吞 `$_`）：

- 截图：`System.Drawing` + `CopyFromScreen`；VirtualScreen 返回**逻辑像素**
  （150% DPI 下 1707×1067）。游戏窗口约在 (70,70)，玩家约在屏幕 (880,650)。
- 模拟按键：`SendKeys` **不支持** `{a down}` 按住语法；窗口需先
  `SetForegroundWindow`，但 Windows 可能拒绝后台进程抢焦点导致按键
  全部落到用户当前窗口（2026-06-11 实测发生过，还会干扰用户打字）——
  所以逻辑验证一律走 `make test`，按键模拟只在用户知情时使用。
- 像素核对：截图后用 NearestNeighbor 放大裁剪 + 32px 红色网格线标注。

## 6. 后续路线（用户已确认的方向）

模块 D 之后：动物（`sucai/animals/`）→ 钓鱼 → NPC；天气/房屋须保持可扩展。
预留的扩展缝：entity/ 放新实体；TileType 加地形；AssetId 加资源；
input 加动作语义；Season 已就绪可挂天气；`tmp_lpc/LPC Base Assets/` 还有
watergrass/bridges/mountains 等瓦片可用（CC-BY-SA，记得补 CREDITS）。

## 7. 已知小问题（可顺手修，先问用户优先级）

- 番茄列 x=544 可能实为甜椒，x=608 更像番茄（crop.c 单常量可换）。
- HUD 仅英文（raylib 默认字体无中文；如需中文要加载 CJK 字体，属 UI 模块决策）。
