#!/bin/bash
mkdir -p build

make benchmark

chmod +x scripts/run_min.sh scripts/run_avg.sh scripts/run_max.sh 

source scripts/run_min.sh
source scripts/run_avg.sh
source scripts/run_max.sh
