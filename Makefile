.PHONY: help

all: receiver sender benchmark # Build all targets

help: # Show help for each of the Makefile recipes.
	@printf "\n"
	@grep -E '^[a-z].*:.*'  Makefile | while read -r l; do printf "\033[1;32m$$(echo $$l | cut -f 1 -d':')\033[00m:$$(echo $$l | cut -f 2- -d'#')\n"; done
	@printf "\n"

receiver: src/receiver.cpp # Build the receiver executable
	g++ -std=c++20 -o build/receiver src/receiver.cpp -lrt

sender: src/sender.cpp # Build the sender executable
	g++ -std=c++20 -o build/sender src/sender.cpp -lrt

benchmark: benchmarking/bench_receiver.cpp benchmarking/bench_sender.cpp
	g++ -std=c++20 -o build/bench_receiver benchmarking/bench_receiver.cpp -lrt
	g++ -std=c++20 -o build/bench_sender benchmarking/bench_sender.cpp -lrt

clean: # Delete all builded files
	rm -rf build/
	mkdir -p build
