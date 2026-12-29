all: build

CXX:=clang++
CXXFLAGS:=--std=c++23

out:
	mkdir out

out/synit: out src/main.cpp
	$(CXX) $(CXXFLAGS) -o $@ src/main.cpp

/usr/local/sbin/sinit: out/synit
	sudo install -m755 $@ $<

build: out/synit
install: /usr/local/sbin/sinit

clean:
	rm -rf out
