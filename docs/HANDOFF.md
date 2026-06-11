# TinyFarm 交接文档（模块 C/D 实施指南）

> 写给后续接手的开发会话。架构与接口已由前期设计定型，**请按本文步骤填充实现，
> 不要改动已定型的接口签名与数据结构**；确有必要改动时先向用户说明理由。

## 0. 当前状态（2026-06-11）

- ✅ 模块 A：素材接入（瓦片地图 + LPC 玩家行走动画），commit `e20baf3`
- ✅ 模块 B：农耕循环（锄/种/浇/收 + 三作物），commit `dfbe1b5`
- ✅ 模块 C：游戏时间**已全部完成并接入**——按天生长（浇水后跨天进阶）、
  四季显示、K 键睡觉跳天；用户已确认一天=120秒、要睡觉键
- ✅ 模块 D 技术部分：收获进背包（farm 的 s_harvest 已删除）、金币、
  ui_draw 文本 HUD 已替换 debug HUD；`make test` 逻辑回归 38 项全过
- ⬜ 模块 D 剩余：**出售 / 买种子 / 图形化 UI**（本文档 §4，
  开工前先问用户 §4.1 的方向问题）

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

## 4. 模块 D：UI 与经济（剩余：出售/买种子/图形化 UI）

✅ 已完成的技术部分：收获经 `farm_interact(..., Inventory *inv, ...)` 进背包；
金币（PLAYER_START_COINS=50）；`ui_draw` 文本 HUD（日期/金币/种子/背包）。
价格数据已备好：`CropDef.sell_price/seed_price`（卖 12/30/55，买 5/12/20）。

### 4.1 先问用户的方向问题（AskUserQuestion）

1. **出售方式**：(a) 出售箱（走到箱子旁按键全卖，星露谷式）；
   (b) 按键直接全卖（最简）；(c) NPC 商店（建议留到 NPC 模块）。
2. **UI 风格**：`sucai/farm/` 有现成 UI 图标（coin/hoe/watering_can/menu_bar 等，
   均为 ~200px 高清卡通风格，**与 LPC 像素风不一致**）——用它们缩小绘制、
   还是先用 raylib 画简约色块边框（与像素风更搭）？需用户拍板。
3. 买种子是否本期做？做的话种子是否限量（播种扣库存）？

### 4.2 实施步骤

1. **出售**（按用户所选方式）：金币结算统一为
   `inventory_remove_crop + inventory_add_coins(n * crop_get_def(t)->sell_price)`。
   出售箱方案：types.h 不需要新结构，map 上定一个箱子格（先用常量坐标），
   farm_interact 之前判断目标格是否箱子。
2. **买种子**（若做）：`inventory_spend_coins(inv, seed_price)`，
   播种前校验；UI 显示种子持有数。
3. **图形化 UI**（若用户选图标方案）：素材从 `sucai/farm/` 复制到
   `assets/ui/`（路径加进 asset_paths.h + AssetId），用 DrawTextureEx 缩放绘制。
   注意 `sucai/` 素材来源/许可未考证，发布前需确认（LPC 素材已有 CREDITS 文件）。

### 4.3 验收标准

- 出售后背包清空、金币按价目增加；（若做）买种子扣金币、金币不足拒绝。
- `make` 零警告；`make test` 全过且为出售/买种子补测试用例；
  commit + 向用户汇报 + 更新本文档 §0。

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
