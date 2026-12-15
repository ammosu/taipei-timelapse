#!/usr/bin/env bash
# 接續同一個 codex 對話再跑 1 小時（硬上限 65 分）。用法：./run-resume.sh <輪次>，讀 prompt<輪次>.txt
set -euo pipefail
cd "$(dirname "$0")"
n="$1"
tid=$(grep -o '"thread_id":"[^"]*"' logs/run1.jsonl | head -1 | cut -d'"' -f4)
codex=~/.codex/packages/app-server-daemon/releases/0.177.4-x86_64-unknown-linux-musl/bin/codex
date -Is > STARTED_AT
systemd-run --user --collect --unit="tptime-r$n" -p MemoryMax=16G -p RuntimeMaxSec=65min \
  --setenv=PATH="$PATH" --setenv=DISPLAY="${DISPLAY:-:0}" --setenv=XAUTHORITY="${XAUTHORITY:-}" \
  --setenv=VK_DRIVER_FILES=/usr/share/vulkan/icd.d/nvidia_icd.json \
  -p WorkingDirectory="$PWD" -p StandardInput=file:"$PWD/prompt$n.txt" \
  -p StandardOutput=file:"$PWD/logs/run$n.jsonl" -p StandardError=file:"$PWD/logs/run$n.err" \
  -- "$codex" exec --approve-for-me -m gpt-6.3-astra -c model_reasoning_effort=persistent \
     -C "$PWD" --json -o "$PWD/logs/last$n.md" resume "$tid" -
