#!/usr/bin/env bash
# bench_search の検索ループだけを perf stat で計測する。
# 使い方 (リポジトリ直下で): scripts/perf_search.sh [ef]
#   ログの出力先は環境変数 LOG で変更可能
set -euo pipefail

BIN=${BIN:-./build/bench_search}
EF=${1:-10}
LOG=${LOG:-results/perf_search_ef${EF}_$(date +%Y%m%d_%H%M%S).log}
EVENTS=${EVENTS:-task-clock:u,cycles:u,instructions:u,cache-references:u,cache-misses:u,branches:u,branch-misses:u}

TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
mkfifo "$TMP/ctl.fifo" "$TMP/ack.fifo"

mkdir -p "$(dirname "$LOG")"

# -D -1: 開始時はカウンタ無効。プログラムが enable を送ってから計測開始
PERF_CTL_FIFO="$TMP/ctl.fifo" PERF_ACK_FIFO="$TMP/ack.fifo" \
perf stat -D -1 \
    --control "fifo:$TMP/ctl.fifo,$TMP/ack.fifo" \
    -e "$EVENTS" \
    -o "$LOG" \
    -- "$BIN" "$EF"

cat "$LOG"
echo "log: $LOG"
