#!/usr/bin/env bash
# 用某一輪凍結的執行檔輸出固定鏡位，供各輪並排比較。用法：tools/capture_round.sh <輪次>
set -euo pipefail
cd "$(dirname "$0")/.."
n="$1"; d="out/rounds/r$n"; mkdir -p "$d"
while read -r site year cam name; do echo "$site $year $cam $d/$name.png"; done > "$d/list.txt" <<'L'
beimen 1934.2863 street beimen_1934_street
beimen 2012.3702 streetview beimen_2012-05_streetview
beimen 2016.1079 aerial beimen_2016-02-09_aerial
beimen 2022.2014 streetview beimen_2022-03_streetview
dome 2014.2863 streetview dome_2014-04_streetview
dome 2015.9548 aerial dome_2015-12_aerial
dome 2017.9055 aerial dome_2017-11_aerial
dome 2022.7877 streetview dome_2022-10_streetview
dome 2023.9192 street dome_2023-12_street
tpac 2014.6562 street tpac_2014-08_street
tpac 2016.4536 aerial tpac_2016-06_aerial
tpac 2019.6205 streetview tpac_2019-08_streetview
tpac 2022.0397 street tpac_2022-01_street
L
"./build-r$n/taipei" --batch "$d/list.txt" --ssaa
