CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic 
SRCS_GULOSO :=  $(wildcard ./src/guloso/*.cpp)
SRCS_DIVCONQ := $(wildcard ./src/divconq/*.cpp) 
.PHONY: all clean test test-guloso test-divconq test-completo

all: tp02-guloso tp02-divconq

tp02-guloso: $(SRCS_GULOSO)
	$(CXX) $(CXXFLAGS) $(SRCS_GULOSO) -o $@

tp02-divconq: $(SRCS_DIVCONQ)
	$(CXX) $(CXXFLAGS) $(SRCS_DIVCONQ) -o $@

test: test-guloso test-divconq

test-guloso: tp02-guloso
	./test.sh ./tp02-guloso 20

test-divconq: tp02-divconq
	./test.sh ./tp02-divconq 31

test-completo: all
	./test.sh ./tp02-guloso 31
	./test.sh ./tp02-divconq 31

clean:
	rm -f tp02-guloso tp02-divconq
