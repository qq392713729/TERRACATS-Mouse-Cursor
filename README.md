# TERRACATS Mouse Cursor

两只跟着鼠标跑的 Windows 桌面猫猫。单击托盘图标可以在凯尔希和 M3 之间切换，右键可调速度、大小、播放动作或退出。

[下载 Windows x64 免安装版 v1.1](https://terraup.cn/theme/downloads/TerraCats-1.1.exe) · [支持 Cat Cursor 原作者 Bitan](https://www.catcursor.space/)

[![凯尔希与 M3 的 25 组动作对照图](Desktop/actions.webp)](Desktop/actions.webp)

每格左侧是凯尔希，右侧是 M3。点击图片可放大查看全部 25 组动作。

TERRAUP 制作的《明日方舟》非官方同人项目。猫猫绘制在透明桌面窗口中，保留系统鼠标箭头。程序通过 Windows Raw Input 接收鼠标事件。当前下载版未做数字签名。

## 试试这些互动

- 滚动滚轮让猫猫翻滚，按住左键拖动可推动绿色结晶。
- 连续快速点击五次看看 M3 的委屈表情，再把鼠标慢慢移到它的额头。
- 右键托盘图标，在悠闲、标准、敏捷、紧跟四档速度中选择，默认为标准。更多操作见「互动指南」。

## 从源码构建

在 Windows x64 上安装 Python 3、PowerShell 和支持 C++20 的 MinGW-w64，确保命令行能找到 python、g++、windres。在仓库根目录执行下列命令。

```powershell
.\Desktop\build.ps1
```

生成的单文件程序位于 `Desktop/v1.1/TerraCats.exe`。构建脚本从两个角色目录提取绘制代码，生成模型和图标，并把上游许可嵌入程序。修改角色时请保留两个目录中共享的姿势、画布和动作头文件一致。

## 测试

构建成功后，在仓库根目录执行以下命令。第一项检测四档速度与追赶逻辑，第二项检测互动状态并生成[四组动作测试图](Desktop/desktop.png)。

```powershell
Set-Location Desktop
g++ -std=c++20 -O1 -static speeds.cpp -o speeds.exe -lgdi32 -luser32 -lshell32 -lshcore
.\speeds.exe
g++ -std=c++20 -O1 -static verify.cpp -o verify.exe -lgdiplus -lgdi32 -luser32 -lshell32 -lshcore
.\verify.exe
```

## 生成动作图鉴

完成构建后，在 Desktop 目录运行以下命令。图鉴使用程序内的绘制代码，每组动作选取同一时刻的两只猫。最后一步使用 FFmpeg 压缩为首页预览图。

```powershell
g++ -std=c++20 -O1 -static gallery.cpp -o gallery.exe -lgdiplus -lgdi32 -luser32 -lshell32 -lshcore
.\gallery.exe
ffmpeg -i actions.png -quality 92 -compression_level 6 -y actions.webp
```

## 开源来源与致谢 / Credits

- **直接代码来源** — [Nemo-TuTu/CatCursor-Native，提交 84467856](https://github.com/Nemo-TuTu/CatCursor-Native/tree/844678560cafa62d45fc230e05d22f03d658f1c9)。两个角色目录中的画布、姿势、动作和猫咪骨架基于该项目的 canvas2d.h、cat_pose.h、cat_clips.h 和 cat_rig.h，角色造型在此基础上修改。保留 [Native MIT 许可原文](M3/LICENSE)。
- **上游项目** — [SpaceX-Vision/CatCursor](https://github.com/SpaceX-Vision/CatCursor)。Native 在项目说明中列为架构和交互灵感来源，TERRACATS 也参考了其互动表现。保留 [上游 MIT 许可原文](M3/LICENSE-upstream.txt)。
- **原作与创意** — 感谢 [Bitan (@bitan_builds)](https://x.com/bitan_builds) 创作 [Cat Cursor](https://www.catcursor.space/)。喜欢这个创意的朋友可以前往官网购买正版，支持原作者。

TERRAUP 的改动包括两只同人猫猫的造型、Windows 桌面跟随和托盘菜单、互动情绪、四档动态追赶及结晶滚动效果。TERRACATS 与 Bitan 及《明日方舟》官方均无隶属关系。以上 MIT 声明仅说明对应上游代码的许可，不代表原作商业软件、美术、角色或其他第三方内容获得同一授权。TERRAUP 新增部分暂未另行授予开源许可。
