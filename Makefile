# Build:  make        Run:  ./hospital        Clean:  make clean
CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
SRC      = $(wildcard src/*.cpp)

hospital: $(SRC) $(wildcard src/*.h)
	$(CXX) $(CXXFLAGS) -o hospital $(SRC)

clean:
	rm -f hospital hospital.exe
