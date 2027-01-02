# MobaDemo

基于 **Unreal Engine 5.8 + C++ + Gameplay Ability System（GAS）** 的 MOBA 战斗原型。

项目重点不是堆砌英雄数量，而是验证一套可维护的战斗客户端架构：用**命令与持续意图分离**驱动移动、追击、普攻、打断、施法和死亡状态，通过接口将战斗决策层与 GAS、寻路移动解耦，并独立封装为插件。

- 引擎版本：UE 5.8
- 开发语言：C++ 为主，蓝图负责资产配置与伤害 GE 连线
- 演示地图：`/Game/AMoba/Maps/Test`
- 项目性质：个人独立程序作品集（模型、动画等美术资源来自 Epic Paragon 素材）

## 演示与文档

<!-- 投递前替换下面三行占位内容：建议放 60–90 秒演示视频、Win64 试玩包与架构图图片 -->
- 演示视频：[待补充：B站 / 视频链接]
- Win64 可执行包：[待补充：下载链接或说明]
- 操作演示动图：[待补充：可在此插入 docs 下的 GIF]

---

## 核心功能

### 1. 移动、追击与持续普攻闭环
- Enhanced Input 驱动右键点地移动、右键点击敌人追击普攻、`S` 停止。
- 普攻目标超出射程时自动进入 `Locomotion` 追击，进入射程后切回 `Action` 激活普攻 GA。
- 区分一次性命令（Command）与跨状态保留的持续意图（Intent）：单次出刀结束后若攻击意图仍在，会重新评估射程并继续追击或出刀；新的移动指令可取消当前动作。
- 攻击频率当前由攻击蒙太奇时长控制（攻速属性接入见“路线图”）。

### 2. 与 GAS 解耦的战斗核心插件
- `MobaCombatCore` 模块不依赖 `GameplayAbilities`，只依赖 Core / Engine / GameplayTags / NavigationSystem。
- 内置四态状态机（`Idle / Locomotion / Action / Dead`）、意图存储（`IntentStore`）与状态决策器（`Planner`），通过命令/状态/原因 GameplayTag 标识流程与拒绝原因。
- 通过三类端口隔离外部实现：
  - `IMobaCombatPort_Action`：技能与动作（由 GAS 技能基类实现）；
  - `IMobaCombatPort_Locomotion`：移动适配（默认实现基于 NavMesh 同步寻路 + 路径点跟随，带路点/终点容差与 1.5 秒无位移进展卡死检测）；
  - `IMobaCombatPort_Targeting`：射程与追击点计算（考虑双方胶囊体半径与目标存活状态）。

### 3. GAS 技能生命周期与动画事件结算
- 普攻、死亡与英雄技能统一继承自 `UMobaCombatAbility_Base`，向战斗组件回报 `Startup / Trigger / Recovery / End` 阶段事件，动作结束事件回流触发下一轮状态决策。
- 普攻与打击阶段使用 `UAbilityTask_PlayMontageAndWait` 播放蒙太奇、`UAbilityTask_WaitGameplayEvent` 监听动画通知发出的 `Combat.Events.AttackConform` GameplayEvent，再进入触发阶段，避免在 Montage 开始瞬间直接结算伤害。
- 伤害通过 `GE_ApplyDamage` 的 `SetByCaller` 传入 `max(Attack - Defence, 0)` 结算；血量归零时由 AttributeSet 广播 `OnOutOfHealth` 并请求进入 `Dead` 状态，死亡状态下拒绝除复活外的战斗指令。

### 4. 自定义 AbilityTask：Boris 冲锋打击（技能 1）
- **方向与阶段**：`Q` 朝鼠标指向的水平方向冲锋，分为 `Dash`（冲锋位移）和 `Impact`（落点打击）两段，使用独立蒙太奇。
- **动画倍率同步**：按 `蒙太奇长度 × DashSpeed / DashDistance` 动态计算冲锋蒙太奇播放倍率，使动画时长匹配位移耗时；提前命中或撞墙时不播放 Dash 中断取消逻辑，直接进入 Impact。
- **自定义位移 Task**：`UAbilityTask_BorisDash` 在 Tick 中按速度步进并执行胶囊体 `SweepMultiByChannel`，区分敌方存活单位与普通阻挡，按最早命中结果支持三种结束原因：`HitTarget`（撞敌截停）、`Blocked`（撞墙）、`ReachedDistance`（到达最大距离），带超时保护并通过完成标记保证只回调一次。
- **防重复范围结算**：冲击阶段收到 GameplayEvent 或蒙太奇完成兜底均可触发结算，但仅执行一次；仅在服务端进行球形 `OverlapMultiByChannel` 检测，过滤 `"Enemy"` 标签和存活状态，并用 `TSet` 对本次命中的目标去重。

### 5. 数据驱动初始化与 UMG 属性绑定
- `MobaData` 插件通过 DataTable（`FMobaUnitRow`）配置单位类、技能类软引用与 `bAutoActivate`，通过 CurveTable 配置属性初始值；启动时校验单位 ID 正整数且不重复、名称与类唯一、行名与单位名一致。
- 服务端一次性初始化属性默认值、补满血蓝并调用 `GiveAbility`；英雄 ASC 挂在 `PlayerState`（`Mixed` 复制模式），小兵 ASC 挂在角色自身（`Minimal` 模式）。
- 10 项属性（生命、最大生命、法力、最大法力、攻击力、防御、攻速、射程、移速、移速倍率）支持属性复制与上下限钳制，移速与移速倍率变化会同步到 `CharacterMovement->MaxWalkSpeed`。
- UMG 通过属性变更委托绑定血条/蓝条与目标状态面板；封装组件支持 ASC 尚未就绪时的挂起绑定、初始化主动推送当前值、按监听者批量解绑以及控件析构时清理句柄。

---

## 架构与调用链

```mermaid
flowchart TB
    Input["Enhanced Input<br/>右键 / S / Q"] --> PC["AMobaPlayerController"]
    PC --> CC["UMobaCombatComponent"]

    subgraph Core["MobaCombatCore（不依赖 GAS）"]
        CC --> IS["FMobaCombatIntentStore<br/>持续意图"]
        CC --> PL["FMobaCombatPlanner<br/>状态决策"]
        PL <--> SM["FMobaCombatStateMachine<br/>Idle / Locomotion / Action / Dead"]
    end

    PL -. "射程 / 追击点查询" .-> TP["IMobaCombatPort_Targeting<br/>UMobaBaseTargetingPort"]
    SM --> LP["IMobaCombatPort_Locomotion<br/>NavMesh 路点跟随"]
    CC -->|"TryActiveAction / CancelAction"| AP["IMobaCombatPort_Action<br/>UMobaCombatAbility_Base"]

    LP -->|"Arrived / Blocked 回调"| CC
    AP --> GAS["MobaCombatGAS + GAS 插件<br/>GA / GE / Montage / GameplayEvent"]
    GAS -->|"阶段与 End 事件回流"| CC

    DI["MobaData 插件<br/>DataTable + CurveTable + GiveAbility"] -. "初始化属性与注册技能" .-> GAS
    GAS -->|"Attribute Change Delegate"| UI["UMG 属性控件<br/>英雄状态 / 目标血条"]
```

### 设计取舍

1. **为什么区分命令和持续意图**：普攻不是“点一下执行一次 GA”就结束。把 `AttackTarget` 作为持续意图保留，才能在每次出刀结束和追击到达后重新检查距离，同时让移动、停止、施法等新命令自然覆盖旧意图。
2. **为什么核心层不依赖 GAS**：战斗状态推进、追击判断和移动控制属于玩法规则；GAS 是动作执行与属性结算的实现手段。通过 Action / Locomotion / Targeting 端口解耦后，核心决策逻辑不依赖具体 GA 类，也便于后续用 Fake 端口做独立逻辑测试。
3. **技能结束控制权回流**：动作切换先请求 `ActionPort` 激活 GA，再驱动状态机进入 `Action`；GA 进入 `End` 后设置延迟评估标记，在组件 Tick 中重新走 Planner 决策，避免在动画回调栈内直接重入切换状态。

---

## 模块与目录结构

| 模块 / 插件 | 类型 | 职责 |
|---|---|---|
| `Source/MobaDemo` | Runtime 主模块 | 角色与英雄/小兵基类、PlayerController 输入、ASC 宿主与生命周期、普攻射程端口实现、Boris 具体技能与自定义 AbilityTask、UMG 控件与属性绑定组件 |
| `Plugins/MobaCombatCore` → `MobaCombatCore` | Runtime 插件模块 | 命令、持续意图、四态状态机、Planner、三类解耦端口、默认寻路跟随适配器（不依赖 GAS） |
| `Plugins/MobaCombatCore` → `MobaCombatGAS` | Runtime 插件模块 | GAS 技能基类（实现 ActionPort 并暴露阶段回调）、近战普攻与死亡动作基类、自定义 ASC 雏形 |
| `Plugins/MobaCombatCore` → `MobaCombatEditor` | Editor 插件模块 | 编辑器扩展模块占位 |
| `Plugins/MobaData` | Runtime 插件 | 单位配置行结构、配置校验与查询子系统、属性 CurveTable 注册、单位初始化组件 |
| `Source/CombatLog` | Runtime 模块 | 基于 `UWorldSubsystem` 的战斗日志存储、对局归档与文本格式化（当前未接入主玩法播报） |

```text
Source/
├── MobaDemo/                  # 主项目代码（角色、输入、技能、UI、配置加载）
└── CombatLog/                 # 独立战斗日志模块
Plugins/
├── MobaCombatCore/            # 战斗决策核心 + GAS 适配层插件
└── MobaData/                  # 数据配置与单位初始化插件
Content/
└── AMoba/                     # 蓝图、GA/GE、输入映射、蒙太奇、数据表与测试地图
```

---

## 环境要求与运行

### 前置条件
- Windows 10 / 11，已安装 **Unreal Engine 5.8**。
- Visual Studio 2022（含“使用 C++ 的游戏开发”工作负载）或 JetBrains Rider。
- **Git LFS**：仓库中 `.uasset`、`.umap`、图片和音视频文件通过 LFS 管理。克隆前请执行 `git lfs install`，并确认克隆的是完整 LFS 对象而非指针文件。
- 工程已启用 `GameplayAbilities`；`ModelContextProtocol` 与 `RiderLink` 仅用于编辑器内的 AI/IDE 辅助调试，不参与核心战斗运行逻辑（本地环境没有对应插件时可临时在 `.uproject` 中禁用 `ModelContextProtocol`）。

### 外部美术素材依赖（重要）
仓库的 `.gitignore` 只跟踪 `Content/AMoba` 下的资产，**不包含** `Content/ParagonBoris` 与 `Content/ParagonMinions` 目录。角色的 SkeletalMesh 和蒙太奇引用了这些素材：

- 如需还原完整演示效果，请通过 Epic 官方渠道获取 Paragon 的 Boris 与小兵素材，放置到项目对应路径：
  - `Content/ParagonBoris`
  - `Content/ParagonMinions`
- 如果不放入上述目录，C++ 代码仍可正常编译；只需在 `/Content/AMoba` 的英雄/小兵蓝图与蒙太奇中替换成任意本地骨骼模型和动画即可测试战斗逻辑。

### 本地编译与 PIE 运行
1. 克隆仓库后确认 LFS 资源已拉取，并放置好外部 Paragon 素材（或完成模型/动画替换）。
2. 右键 `MobaDemo.uproject` → **Generate Visual Studio project files**（或在 Epic Games Launcher 中关联引擎版本后生成项目文件）。
3. 用 Visual Studio / Rider 打开解决方案，选择 **Development Editor | Win64**，构建目标 **`MobaDemoEditor`**。
4. 启动编辑器（默认打开 `/Game/AMoba/Maps/Test`），点击 **Play（PIE）** 运行。

### 操作说明

| 输入 | 行为 |
|---|---|
| 鼠标右键点击地面 | 寻路移动（生成点击位置特效），会打断当前动作 |
| 鼠标右键点击带 `"Enemy"` 标签的敌人 | 提交普攻命令；距离不足时自动追击，进入射程后持续普攻，并显示目标状态 UI |
| `S` | 停止当前移动或动作，清除持续意图回到空闲 |
| `Q`（朝鼠标方向） | 释放技能 1：向鼠标指向的水平方向冲锋，撞敌、撞墙或到达最大距离后进入范围打击 |

> 左键已预留 `Choose` 输入绑定，当前未实现额外选择逻辑。

### 打包说明（Win64 Standalone）
`UMobaGameInstance` 启动时会通过 `AssetRegistry` 扫描 `/Game/AMoba/Config/Attributes` 下的 `CurveTable` 注册属性默认表，而部分配置表没有被蓝图硬引用。打包前请在 **Project Settings → Packaging → Additional Asset Directories to Cook**（对应 `DirectoriesToAlwaysCook`）中加入：

- `/Game/AMoba/Config/Attributes`
- `/Game/AMoba/Config/Unit`

同时确认使用的 Paragon 软引用资源所在目录也被纳入 Cook，打包完成后在非编辑器环境下实际跑一遍完整操作验证。

---

## 已做的运行验证

以下为 2026-12-29 在编辑器 PIE（单实例）下，通过模拟真实 `Q` 键输入 + 运行日志/属性读取完成的人工辅助功能验收（非自动化单元测试）：

- **编译检查**：Rider 构建 `buildIsSuccess = true`，无新增编译问题；测试结束后 PIE 正常回到 `Idle`，相关日志分类无 Error。
- **技能 1 空放**：配置 `DashDistance = 600`、`DashSpeed = 1800`、Dash 蒙太奇原始长度约 `0.833s`，换算播放倍率为 `2.5`；实测约 `0.327s` 后从 Dash 切换到 Impact，位移约 600 单位。
- **提前撞敌截停**：目标放在约 350 单位处，角色因胶囊体接触在移动约 `259.4` 单位后停止并进入 Impact；目标生命 `225 → 179`（结算一次 46 点伤害），切换 Impact 时未被 Dash 中断回调误取消技能。
- **撞墙处理**：前方墙体阻挡时角色在墙前停止并正常进入 Impact 阶段，触发一次范围打击。
- **多目标去重**：范围内放置两只小兵时，各自只结算一次伤害（生命分别为 `133 → 87`、`225 → 179`），未出现 GameplayEvent 与蒙太奇完成回调叠加导致的二次伤害。

---

## 当前边界与后续路线图

这是一个持续迭代的原型，当前明确未完成的部分如下（不在简历或演示中夸大）：

- **GAS 规则补全**：接入 Cooldown GE / Cost GE（冷却与消耗），将 `AttackSpeed` 接入普攻间隔评估；完善死亡 GA 的激活表现与复活链路。
- **联机同步闭环**：代码中已具备 Server Reliable RPC、属性复制与 `LocalPredicted` 基础配置，但客户端 `ActionContext` 补触发与部分客户端动作参数同步尚未闭环；当前功能验证以单机 PIE 为主，后续做多客户端 Dedicated Server 回归。
- **阵营与 AI**：将临时的 `ActorHasTag("Enemy")` 替换为正式阵营/队伍系统；补充小兵自主索敌与 AI 控制逻辑。
- **测试与播报**：核心决策层接口已便于注入 Fake 端口，下一步补充 UE Automation Test 覆盖射程切换、移动打断、施法结束与死亡拒绝指令；将 `CombatLog` 模块接入击杀播报 UI。

---

## AI 辅助开发方式

项目在开发中使用了 Coding Agent 辅助代码编写与问题排查，采用“**人定规则与边界、AI 在约束内实现、编译与运行结果双重验收**”的流程：

1. **边界与授权约束**：通过项目级规范文档限定 AI 每次只处理一个明确目标，最小化改动范围；核心插件设为只读（AI 只能给出精确到类/函数的修改建议，由本人确认后修改核心代码），禁止擅自修改 `.uasset`、地图配置或执行 Git 提交/回退。
2. **结构化任务拆解**：向编码或只读排查子任务提供当前 `git diff` 摘要、疑似根因假设、需核对的文件/函数清单与明确的输出要求（根因、证据、最小修复建议），避免 AI 脱离上下文大范围重写；编码任务与只读审查任务分离。
3. **工具链闭环验证**：通过 RiderLink MCP 获取真实编译状态，通过 Unreal MCP 查询编辑器状态、读取分类日志、导出只读蓝图节点和布置临时测试对象，并配合 Windows 真实键鼠输入与截图核对玩法表现，而不是以“AI 说改完了”或“编译通过”作为完成标准。

---

## 第三方素材与声明

- 角色模型、骨骼动画与小兵资源来自 **Epic Games《Paragon》开放素材**，相关美术资源版权归 Epic Games 所有，仅用于个人学习与技术演示，不得用于商业项目或单独再分发。
- 地形或测试场景若包含引擎自带模板内容，版权归 Epic Games 所有。
- 插件结构、玩法规则与配置表设计由本项目独立设计，C++ 实现过程包含上述 AI 辅助编码。
