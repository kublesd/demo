一个用 Unreal Engine C++ 做的第三人称动作游戏练习项目。

这个项目主要围绕近战战斗来做，包含角色移动、攻击、闪避、武器拾取、敌人巡逻追击、资源掉落，以及简单的 Chaos 破坏效果。同时，项目也加入了开放区域探索内容，玩家可以在场景中自由移动、搜索武器并主动接敌。

## 开发环境

- Unreal Engine 5.6
- C++
- Windows
- 核心模块：Enhanced Input、UMG、AI Module、Navigation System
- 物理 / 破坏相关：Chaos、Geometry Collection、Field System
- 项目插件：Motion Warping、HairStrands

## 我做了什么

- 角色移动、视角、跳跃和战斗输入
- 武器拾取、装备和攻击逻辑
- 闪避、受击、死亡等角色状态切换
- 敌人巡逻、索敌、追击、攻击和死亡掉落
- 近战命中检测组件，处理 overlap、trace 和重复命中问题
- 双武器敌人的扩展支持
- 基于 Chaos 的可破坏物体打击效果

## 操作说明

- `WASD`：控制移动
- `鼠标`：控制视角
- `Space`：跳跃
- `Alt`：闪避
- `鼠标左键`：攻击
- `E`：与物品互动 / 拾取武器

## 怎么玩

进入场景后先探索地图，找到武器并按 `E` 进行互动。装备武器后可以用鼠标左键攻击敌人，敌人靠近时可以按 `Alt` 闪避伤害。击败敌人后可以拾取掉落的灵魂，打破罐子可以获得金币。

## 技术栈

- Unreal Engine 5
- C++
- Enhanced Input
- UMG
- AI / Navigation
- Chaos / Geometry Collection / Field System

## 项目说明

这个项目更偏动作游戏战斗系统练习，重点是把玩家战斗、敌人 AI 和近战命中检测这些核心逻辑自己实现出来。
