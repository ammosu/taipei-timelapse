# 臺北時光機

以 C++20、Vulkan 1.3 和 Xlib 重建臺北府城北門、臺北大巨蛋、臺北表演藝術中心。需要 CMake、g++、glslc、Vulkan、Xlib、FreeType、libpng 開發檔，以及系統的 Noto Sans / Serif CJK 字型。在專案根目錄執行下列指令。

```sh
cmake -S . -B build
cmake --build build -j3
./build/taipei --size 1920x1080
```

## 操作

| 按鍵 | 功能 |
| --- | --- |
| 1、2、3 | 依序切換北門、大巨蛋、北藝中心 |
| C | 循環切換對照街景、空拍、另一個地面視角，並回到預設鏡位 |
| 逗號、句點 | 往前回溯、往後推進。按住可連續調整，Shift 加速 |
| 空白鍵、Home、End | 播放或暫停、回起點、到終點。也能拖曳底部時間軸 |
| WASD、Q、E | 飛行、下降、上升。Shift 加速 |
| 滑鼠拖曳、方向鍵 | 左右轉頭、抬頭低頭 |
| Esc | 離開 |

小數年按該年的實際天數換算。北門從 1895 年開始，大巨蛋和北藝中心從 2009 年開始。播放與序列採分段變速，北門特別放慢 2016 年 2 月 7 至 13 日的拆橋過程。完整播放約 44 秒。自由飛行時鏡頭不隨日期重設。

## 不開視窗輸出

```sh
./build/taipei --shot beimen 2016.1079235 streetview out/demo.png --size 1920x1080
./build/taipei --shot dome 2017.905 aerial out/roof.png --ssaa
./build/taipei --shot tpac 2014.65616 street out/globe.png --ssaa
./build/taipei --sequence beimen 1 3 out/test --size 960x540
```

`--sequence` 依序接地點、秒數、每秒影格數、輸出資料夾，從 `000000.png` 起以緩慢移動的空拍鏡頭走完整條時間軸。固定種子與取樣時間。在相同環境可重現。預設 1920 × 1080。`--clean` 隱藏圖說，`--ssaa` 以兩倍寬高渲染，四個樣本合成一個輸出像素。

`out/final/` 有 43 個日期的街景和空拍，另選 11 張地面視角，合計 97 張。北門含拆橋七天各一天。`out/compare/` 有 20 張同月對照，左側是私人參考街景，右側是本機生成的畫面。僅供本機檢查，請勿公開或散布街景。街景僅記載月份時，模擬時刻取當月 15 日中午。

以下指令可重建成品與比對圖。輔助腳本需要 Python 3 和 Pillow。批次清單每行依序填地點、小數年、鏡位和不含空白的輸出路徑。

```sh
python3 -B tools/finals.py > build/finals
./build/taipei --batch build/finals --ssaa
python3 tools/previews.py
python3 tools/views.py list beimen dome tpac > build/compare
./build/taipei --batch build/compare --size 3128x1230 --clean
python3 tools/views.py join beimen dome tpac
```

## 驗證

先看 `out/overview.jpg`，由上至下為北門、大巨蛋和北藝中心，每列從左至右按日期排列。三處都在 RTX 4090 上試跑過三格序列。北門重跑的三格逐一比對相同，2016 年 2 月 9 日的單張與同設定批次輸出也相同。Xlib 視窗已做啟動與自動關閉測試，未逐鍵實測。

下列測試不需 GPU，在 134 個時間點檢查幾何與三個鏡位的數值。請在專案根目錄用 zsh 或 bash 執行。

```sh
g++ -std=c++20 -O2 -Isrc tests/geometry.cpp src/{scene,context,props,beimen,dome,tpac}.cpp $(pkg-config --cflags --libs freetype2) -o build/geometry-test
./build/geometry-test
```

## 依據與簡化

- `data/*.plan` 是 © OpenStreetMap contributors 依 ODbL 授權的現況平面座標、樓層和車道資料，由 `tools/plan.py` 轉出。每公尺一個世界座標單位，X 向東，Y 向北，Z 向上。程式從執行檔同層讀取 SPIR-V，從上一層的 `data/` 讀取平面。建置、執行和輸出成品都不需讀取 `ref/`。照片只用於人工校準和獨立比對。
- 北門本體約 15 × 11.3 公尺，依平面旋轉約 15 度。城牆退縮、古街廓、橋梁曲線、支線、拆除分段及機具位置依照片推估。2009 和 2014 年在橋上，2012 年在橋下。2024 年底開始呈現整修鷹架。
- 大巨蛋以約 227 × 169 公尺橢圓為基準，頂部約 64 公尺。雙層鋼管、白色底層和鈦板分別排程。2015 年至 2017 年中保留中央覆板。鋼管分格、看臺、商場轉折與附屬大樓細節均為近似。
- 北藝中心依旋轉後的平面建模。主體約 74 × 59 公尺，高約 56 公尺，含屋突約 62 公尺。球體直徑約 40 公尺。網架、劇場、鋁板接縫、玻璃與劍潭站拉索均按影像估算。2016 年 11 月到 2017 年 8 月暫停施工。第四處選做的北流未製作。
- 照片間的施工順序與個別構件日期是插值推估。街景以現有全景圖匹配，原始相機位置、畸變、光線與天氣無法完全重現。外圍街廓、招牌、人物和交通簡化，車輛不模擬車流，無可辨識人臉或車牌。室內未完整重建，穿過外牆會看到簡化結構。
- 幾何與材質由程式產生。使用方向光、程序天空、4096² 陰影貼圖、螢幕空間環境遮蔽與色調映射。玻璃和金屬使用近似環境反射。Xlib 互動視窗顯示 Vulkan 離屏畫面。複雜場景在連續調整時間時會重建網格，速度受 CPU 和顯示環境影響。
