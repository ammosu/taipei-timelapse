#!/usr/bin/env bash
# 啟動 codex（gpt-6.3-astra，持續模式 persistent），1 小時（硬上限 65 分）。用法：./run.sh [輪次]
set -euo pipefail
cd "$(dirname "$0")"
n="${1:-1}"
codex=~/.codex/packages/app-server-daemon/releases/0.177.4-x86_64-unknown-linux-musl/bin/codex
mkdir -p logs out/progress out/compare out/final
date -Is > STARTED_AT
systemd-run --user --collect --unit="tptime-r$n" -p MemoryMax=16G -p RuntimeMaxSec=65min \
  --setenv=PATH="$PATH" --setenv=DISPLAY="${DISPLAY:-:0}" --setenv=XAUTHORITY="${XAUTHORITY:-}" \
  --setenv=VK_DRIVER_FILES=/usr/share/vulkan/icd.d/nvidia_icd.json \
  -p WorkingDirectory="$PWD" -p StandardInput=file:"$PWD/prompt.txt" \
  -p StandardOutput=file:"$PWD/logs/run$n.jsonl" -p StandardError=file:"$PWD/logs/run$n.err" \
  -- "$codex" exec --approve-for-me -m gpt-6.3-astra -c model_reasoning_effort=persistent \
     -C "$PWD" --json -o "$PWD/logs/last$n.md" -
