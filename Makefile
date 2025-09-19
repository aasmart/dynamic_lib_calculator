CXX = g++
CXXFLAGS = -std=c++20 -g -pedantic -Wall -I headers

libobj/utils.o: impl/utils.cpp
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c -fPIC -o $@ $^

lib/libutils.so: libobj/utils.o
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -shared -o $@ $^

libobj/plugin*: plugins/plugin*
	mkdir -p libobj;
	for p in $^; do \
		p2=$${p#*/}; \
		$(CXX) $(CXXFLAGS) -fPIC -c -o libobj/$${p2%.*}.o $$p; \
	done

plugins: libobj/plugin*
	mkdir -p lib;
	for p in $^; do \
		p2=$${p#*/}; \
		$(CXX) $(CXXFLAGS) $$p -shared -o lib/lib$${p2%.*}.so; \
	done

calc: calc.cpp lib/libutils.so
	$(CXX) $(CXXFLAGS) $< -L ./lib -l:libutils.so -o $@

.PHONY: all
all: calc plugins

.PHONY: run
run:
	LD_LIBRARY_PATH=./lib ./calc

.PHONY: clean
clean:
	rm -rf lib libobj calc *.o