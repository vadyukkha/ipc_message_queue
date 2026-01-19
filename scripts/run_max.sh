#!/bin/bash
set -euo pipefail

DATA_SIZE=8192
ITERS=1000000

echo "Running benchmark:"
echo "  data size  : ${DATA_SIZE} bytes"
echo "  iterations : ${ITERS}"
echo

rm -f /dev/mqueue/mq_data /dev/mqueue/mq_ack 2>/dev/null || true

./build/bench_receiver "${DATA_SIZE}" &
RECV_PID=$!

cleanup() {
    kill "${RECV_PID}" 2>/dev/null || true
}
trap cleanup EXIT

sleep 1

./build/bench_sender "${DATA_SIZE}"

wait "${RECV_PID}"

echo
echo "Benchmark completed successfully"
