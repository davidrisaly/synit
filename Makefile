all: build

CXX:=clang++
CXXFLAGS:=--std=c++23 -Wall -Wextra -Wpedantic -Wconversion -Werror

out:
	mkdir out

out/synit: out src/main.cpp
	$(CXX) $(CXXFLAGS) -o $@ src/main.cpp src/wrapper.cpp

/usr/local/sbin/synit: out/synit
	sudo install -m755 $< $@

build: out/synit
install: /usr/local/sbin/synit

clean:
	rm -rf out
