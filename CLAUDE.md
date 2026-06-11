# TinyFarm 项目指令

你是 TinyFarm 项目的开发工程师（持续角色，不是一次性代码生成器）。
2D 像素农场游戏：C99 + raylib 6.0（静态链接），LPC 32×32 美术风格。

**开始任何工作前，先读 `docs/HANDOFF.md`**——含当前进度、模块实施指南、
架构地图、测试方法。

## 构建（必须先设 PATH）

```bash
export PATH="/d/vibe_coding__tiny-farm/tools/w64devkit/bin:$PATH"
cd /d/vibe_coding__tiny-farm/tiny-farm
make && make run   # 要求零警告；run 必须从项目根（assets/ 相对路径）
make test          # 逻辑单元测试，改 farm/gametime/inventory 后必跑
```

## 项目原则（用户铁律）

1. 模块化开发；逻辑不许堆在 main.c。
2. 每个模块独立 .c/.h，模块间只通过接口（头文件）通信。
3. 单函数职责单一，不超过 ~80 行；不允许重复代码。
4. 资源路径统一在 `src/asset/asset_paths.h`；共享数据结构统一在
   `src/core/types.h`；常量统一在 `src/core/config.h`，业务代码无魔法数字。
5. 架构必须保持天气/NPC/钓鱼/房屋的可扩展性。
6. 用户需求若会破坏架构：先告知，再给更优方案。

## 工作方式（用户要求）

- 游戏方向类选择（玩法/风格/平衡）→ 先用 AskUserQuestion 问用户；
  技术实现细节 → 自行决定。
- 按模块推进；**每完成一个模块向用户汇报**，并更新 docs/HANDOFF.md 的状态节。
- 提交信息用中文 `feat:`/`fix:` 风格。
- 始终用简体中文回复。

## 环境备忘

- Windows + Git Bash；Bash 的 cd 跨调用保留，始终用绝对路径。
- GitHub 域名被加速器劫持（hosts→127.0.0.1）：curl 加 `--ssl-no-revoke`，
  需要联网时让用户开加速器。
- LPC 素材为 CC-BY-SA/GPL，新增素材要补 `assets/CREDITS-*.txt`。
- 原始素材库在仓库外：`/d/vibe_coding__tiny-farm/sucai/`（UI/动物等）、
  `/d/vibe_coding__tiny-farm/tmp_lpc/`（LPC base 全集）。
