# 台北時光機

拖動時間軸，看台北的三個地方怎麼變成今天的樣子。**畫面全部由 C++20＋Vulkan 程式即時算出來**：沒有遊戲引擎，也沒有下載任何 3D 模型或貼圖，建築、車、樹、材質都在程式碼裡生成。

程式由 GPT-6.3 Astra 透過 Codex CLI 撰寫，跑了三輪、每輪約 1 小時。人負責出題和挑毛病，資料整理、需求撰寫與驗收由 Claude Code 協助。完整流程寫在 **[docs/PROCESS.md](docs/PROCESS.md)**，每輪的改善、退步與失敗嘗試記在 **[docs/ROUNDS.md](docs/ROUNDS.md)**。

**[▶ 直接在瀏覽器看](https://ammosu.github.io/taipei-timelapse/)**：拖時間軸就能看，手機也可以。這是預先算好的固定視角，想自由飛行請自己編譯。

![三個地點的歷年畫面](docs/media/overview.jpg)

## 三個地點

| 北門 1895–2025 | 大巨蛋 2009–2024 | 北藝中心 2009–2022 |
|---|---|---|
| ![北門](docs/media/beimen.gif) | ![大巨蛋](docs/media/dome.gif) | ![北藝中心](docs/media/tpac.gif) |
| 城牆拆除、高架橋緊貼城門、七天拆橋、廣場完工、整修鷹架 | 空地、鋼構與吊車、停工、屋頂鋪設、完工 | 舊市場、鋼骨與球體骨架、鷹架、外牆、完工 |

施工不是整棟模型淡入淡出，而是每根鋼管、每片屋頂、每段橋面都有自己的開始和結束日期。

完整影片（1080p、各 44 秒）放在 [Releases](../../releases)。

## 三輪的差別

同樣的日期與鏡位，由左到右是第 1、2、3 輪：

![三輪並排](docs/media/rounds.jpg)

## 建置與執行

需要 Linux（X11 或 XWayland）、支援 Vulkan 1.3 的顯示卡、CMake、g++、glslc、Vulkan／Xlib／FreeType／libpng 開發檔，以及 Noto Sans CJK、Noto Serif CJK 字型。只在 Ubuntu 26.04＋RTX 4090 測試過。

```bash
cmake -S . -B build
cmake --build build -j
./build/taipei --size 1920x1080
```

視窗上有按鈕可以直接點，第一次打開會顯示操作說明：

![操作介面](docs/media/ui.jpg)

| 按鍵 | 功能 |
|---|---|
| `1` `2` `3` | 北門、大巨蛋、北藝中心 |
| 空白鍵 | 播放／暫停 |
| `,` `.` | 時間往前／往後，也可拖曳底部時間軸 |
| `C` | 切換街景、空拍、地面視角 |
| `W` `A` `S` `D`、`Q` `E` | 飛行、下降／上升 |
| 滑鼠拖曳、方向鍵 | 轉頭 |
| `H` | 開關操作說明 |
| `Tab` | 隱藏／顯示按鈕 |
| `Esc` | 離開 |

不開視窗也能輸出單張或逐格影像：

```bash
./build/taipei --shot beimen 2016.1079 aerial beimen.png --ssaa
./build/taipei --sequence dome 44 30 frames/dome --ssaa
```

其他指令、效能數字和測試方法見 [NOTES.md](NOTES.md)。

## 哪些是真的，哪些是推估

**有依據**：主要建築的平面尺寸來自 OpenStreetMap，重要年代有文獻或照片可查，各時期外觀對照了維基共享資源的照片和 Google 街景歷史影像。

**推估的**：兩張照片之間的施工順序與速度、部分建築高度、周邊街廓的立面，還有車流與行人。招牌只用圖案、地名和「停車場」這類一般用字，不是當年的真實招牌。這是示意作品，不能當史料或工程資料引用。

**已知的不足**：整體仍看得出是 3D 模型，人物與近看的植物最明顯；遠處立面會重複；部分年代的街屋與車群會整批切換；北藝中心的細節可能閃動；北門影片拆橋後段，右側有吊臂擋住一部分畫面。

## 檔案導覽

| 路徑 | 內容 |
|---|---|
| [docs/PROCESS.md](docs/PROCESS.md) | 從找照片到三輪製作、驗收的完整流程 |
| [docs/ROUNDS.md](docs/ROUNDS.md)、[docs/round3-log.md](docs/round3-log.md) | 每輪成果比較、第 3 輪 AI 自己寫的工作紀錄 |
| [docs/SITES.md](docs/SITES.md) | 交給 AI 的地點事實表 |
| [docs/SOURCES.md](docs/SOURCES.md) | 參考照片的出處與授權 |
| [prompt.txt](prompt.txt)、[prompt2.txt](prompt2.txt)、[prompt3.txt](prompt3.txt)、[AGENTS.md](AGENTS.md) | 三輪的需求與環境說明原文 |
| `src/`、`shaders/`、`data/`、`tests/`、`tools/` | 程式、著色器、平面資料、測試、輔助腳本 |

## 授權

- 程式碼與文件：MIT，見 [LICENSE](LICENSE)
- `data/*.plan`：© OpenStreetMap contributors，[ODbL](https://opendatacommons.org/licenses/odbl/)
- 參考照片與街景截圖沒有收進 repo，各自的授權見 [docs/SOURCES.md](docs/SOURCES.md)
