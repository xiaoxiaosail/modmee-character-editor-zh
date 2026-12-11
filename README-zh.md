# Modmee 角色编辑器 · 简体中文汉化版

> 这是 [Modmee/modmee-character-editor](https://github.com/Modmee/modmee-character-editor) **0.30.1** 的汉化副本。
> 原版仓库原封不动保留在 `../modmee-character-editor`，本目录是在它基础上另建的一份，只改界面文字，不改功能逻辑。

GTA VI（1.0.2.1）的游戏内角色编辑器。按 <kbd>F5</kbd>（手柄：按住 <kbd>RB</kbd> 再按方向键 <kbd>右</kbd>）即可重塑你操作的角色：
身体滑条（沿用游戏自己的命名）、体型、弹跳物理、衣服贴合、肤色、游戏原生发型、妆容、纹身、服装与珠宝，
也可以整体套用游戏里另一位成年人的外貌，甚至编辑世界中的路人。

---

## 一、先装 VISE（必须）

本模组是 VISE 插件，没有 VISE 就没有它。

1. 到 [letilav0/VISE](https://github.com/letilav0/VISE) 下载最新 Release 的 `VISE-Runner-Bundle-*-windows-x64.zip`。
2. 解压后运行 `Install-VISE.cmd`，它会自动找到你的游戏运行器目录（Larp\bin\、victory.exe 同级等）。
3. 启动游戏，等着色器编译完成。运行器 exe 旁边的 `vise.log` 里应出现
   `matched target image: build='1.0.2.1'` 和 `loaded plugin 'vise-menu.asi'`。

## 二、安装汉化版

编译出 `modmee.asi` 与 `modmee_core.dll` 后（编译方法见第五节），把它们和下列文件一起放进
**VISE 的 `plugins` 目录**（与 `vise-menu.asi` 同级）：

```
plugins\
  modmee.asi
  modmee_core.dll
  modmee_core\            （模组本体所在文件夹）
  modmee_people.txt            人物名单
  modmee_controls_default.txt  露西亚的身体滑条列表
  modmee_controls_default_072b3ff4.txt  杰森的身体滑条列表
  modmee_src_shape.txt         实测体型数据
```

> 从旧版 `lucia_mandy`（≤0.19.1）升级会自动迁移设置与存档。
> 卸载：删掉 `plugins` 里所有 `modmee*` 开头的东西即可，不留残留。

## 三、F5 面板怎么用

左侧是图标栏与分页，右侧用游戏镜头取景查看你的角色；顶栏有 **撤销 / 重做 / 重置 / 穿上 / 保存外观**。

| 分页 | 内容 |
|---|---|
| 角色 | 头像卡：露西亚、杰森、世界人物、任意人物、最近的人物、已保存角色 |
| 选择编辑对象 / 某人的外观 | 人物列表（可按性别、年龄、肤色筛选，支持搜索） |
| 面部 | 脸型滑条 |
| 他们的外观 | 给世界人物套用别人的外貌 |
| 身体 | 整体身体：身高与体格、身体脂肪、肌肉、湿身皮肤 |
| 头发与胡须 | 发型、发色（色轮，任意颜色）、胡须、眉毛、胸毛 |
| 妆容与指甲 | 妆容、指甲 |
| 纹身 | 按身体部位分类，每个部位可叠放 |
| 服装 | 按类别分页，图片卡片式衣柜 |
| 珠宝与配饰 | 帽子、眼镜、项链、手表、戒指、手套、包、护甲等 |
| 套装 | 把当前穿戴存成一套，随时再穿上 |
| 贴合、裸体与动态 | 衣服贴合度、裸体调节、胸部/臀部弹簧物理 |
| 已保存角色 | 40 个角色位、导出/导入、共享角色 |
| 设置 | 训练菜单里各扩展项作为选项行 |

常用操作：

- **悬停试穿**：鼠标停在物品卡片上就会试穿，<kbd>Enter</kbd> 保留。
- **撤销/重做**：<kbd>Ctrl+Z</kbd> / <kbd>Ctrl+Y</kbd>。一次拖动算一步。
- **搜索**：直接打字即可，<kbd>Del</kbd> 清空，<kbd>Home</kbd> 回到默认。
- **翻页**：<kbd>PgUp</kbd> / <kbd>PgDn</kbd>；关闭：<kbd>Esc</kbd> 或 <kbd>F5</kbd>。

手柄：方向键选择、拖动滑条；<kbd>A</kbd> 选定（按住滑条=回到起点）；<kbd>LB</kbd>/<kbd>RB</kbd> 翻页；
右摇杆转动/缩放；<kbd>R3</kbd> 切换视角；<kbd>B</kbd> 返回/关闭。

## 四、设置文件 `modmee.ini`

放在 VISE 的 `plugins` 文件夹，保存即生效，无需重启游戏。

| 键 | 含义 |
|---|---|
| `enabled` | 0（默认）保持露西亚原本的外观；1 让她用你选中之人的外观。F5 编辑器两种状态都能用。 |
| `source_model` | 当前套用的是谁的外观（面板和菜单会写入）。 |
| `source_clothes` | 1：连对方衣服也一起穿在露西亚身上；0（默认）保留她自己的衣柜。 |
| `body_meshes` | 仅在套用外观时有效，0 保留露西亚的身体。 |
| `shape` | 仅在套用外观时有效，0 保留露西亚的体型。 |
| `frame` | 仅在套用外观时有效，0 保留她较小的身材；1 使用对方的体型。 |
| `custom_looks` | 0：永远用对方原本的外观，忽略商店里的选择。 |
| `glasses` | 0 时该外观的墨镜不戴（面板第 1 页也有这一行）。 |
| `head_model` | 实验性「换上他人的头」：对方模型编号（面板写入；0=关闭）。 |
| `stand` | 1（默认）：比自己更高的身体用直腿站立行走；0 关闭。 |
| `dress_gate` | 1（默认）：游戏给角色换装时，外观与选择先写进它的套装再显示；0 关闭。 |
| `body_swap` | 1：异性外观整套用在对方自己的身体上（默认 0）。 |
| `hair_hit` | 1（默认）：头发的碰撞形状随身高变化，长发不会陷进高个子的肩膀。 |
| `pad` | 1（默认）：支持手柄；0 关闭。 |
| `pad_open` | 打开/关闭编辑器的按键组合，默认 `RB+RIGHT`（可写 `LB+RIGHT`；`off` 为无）。 |
| `editor_key` | 开关键，默认 `F5`（可改 F1–F24 除 F4、INSERT、HOME、END、PAUSE、SCROLLLOCK 或 0x7A 这类虚拟键码）。 |
| `add` / `remove` / `keep` / `skip` | 单个物品的名单（用日志里显示的十六进制 id）。 |

## 五、直接下成品 / 自己编译

**成品包（推荐）**：到 [Releases](https://github.com/xiaoxiaosail/modmee-character-editor-zh/releases) 下载
`ModmeeCharacterEditor-zh.zip`，解压后按第二节放进 `plugins` 即可。这个包由仓库的 GitHub Actions
在 `windows-latest` 上用 MSVC x64 自动编译，每次 push 都会重新构建。

想自己编也行。源码是 C++20 + CMake，编译产物是 `modmee.asi` + `modmee_core.dll`。需要：

1. **Visual Studio 2022**，勾选「使用 C++ 的桌面开发」工作负载（MSVC 19.44+）
2. **CMake 3.20+**
3. **VISE SDK**（VISE 仓库里的 `sdk/include`，里面有 `vise.hpp`）。本仓库已把 VISE 0.3.2 的 SDK
   头文件收录在 `third_party/vise/sdk/include`（MIT，附 LICENSE），所以用默认路径就能直接编：

```bat
cmake -S source -B build -A x64 -DVISE_SDK=third_party\vise\sdk\include
cmake --build build --config Release
```

在仓库根目录双击 `build-zh.bat` 也可以（不带参数时它默认用仓库内置的 SDK；要换 SDK 就把路径当第一个参数传入）。

产物在 `build\Release\`。CMakeLists 里已经带 `/utf-8`，中文源码可以直接编译，不需要额外设置。

## 六、遇到问题

- 提 issue 时**必须带上** `modmee.log`（在 VISE 的 `plugins` 文件夹），说明操作步骤和预期差异。
  汉化版的日志仍是英文——这是故意的，方便和上游作者对照定位问题。
- 汉化相关的问题（错字、截断、漏译）请记下来，对照 `汉化说明.md` 里的清单反馈。

## 七、许可与致谢

原项目为 **GPL-3.0-or-later**，汉化版沿用同一许可，见 `LICENSE`。
数据与研究成果来自 Z-ROX（KLVS 及贡献者）、VISE（letilav0）、Kerosene（ACDevkit）等，详见 `NOTICE*.md`。
与 Rockstar Games / Take-Two 无任何关联，不包含任何游戏文件、音频或动画。

> 汉化只改「显示的文字」，不改任何游戏数据、存档格式与逻辑。英文原版仓库保留在 `../modmee-character-editor`，
> 随时可以对照：`汉化说明.md` 里有完整的改动清单与术语表。
