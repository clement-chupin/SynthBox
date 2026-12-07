#!/bin/bash
# GrvEP Simulator build script
set -e
cd "$(dirname "$0")"
# ./build.sh hwv2 [cmake args]: the simulator as the HWV2 board (GRV-mini), in build_hwv2/ (structure/HWV2_PLAN.md, phase 1b)
DIR=build; HW=OFF
if [ "$1" = "hwv2" ]; then DIR=build_hwv2; HW=ON; shift; fi
mkdir -p $DIR
cd $DIR
cmake .. -DCMAKE_BUILD_TYPE=Debug -DGRVEP_HWV2=$HW "$@"
make -j$(nproc)
echo ""
echo "Build done: $DIR/grvep_sim"
echo "Run with:  ./$DIR/grvep_sim   (from your desktop session)"
