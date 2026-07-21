CXX      ?= clang++
CXXFLAGS ?= -std=c++17 -O2 -Wall
INCLUDES  = -Ivendor/nlohmann-json -Ivendor/fmt -Ivendor/cxxopts

BIN = invreport

$(BIN): src/main.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $@ $<

.PHONY: run clean
run: $(BIN)
	./$(BIN) --sort

clean:
	rm -f $(BIN)
