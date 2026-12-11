CXX ?= g++

CXXFLAGS += -c -Wall `pkg-config --cflags opencv4`
LDFLAGS += `pkg-config --libs opencv4`

# needed for create_zip.sh
LAB =
NUM =

SRC = $(wildcard *.cpp)
HDR = $(wildcard *.hpp)
EXE = $(addprefix $(LAB)$(NUM), $(SRC:.cpp=.exe))

all: $(EXE)

$(LAB)$(NUM)%.exe: %.o
	$(CXX) $< -o $@ $(LDFLAGS)

%.o: %.cpp $(HDR)
	$(CXX) $< -o $@ $(CXXFLAGS)

clean:
	rm -f $(EXE)
