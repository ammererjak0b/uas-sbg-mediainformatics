CXX ?= g++

CXXFLAGS += -c -Wall `pkg-config --cflags opencv4`
LDFLAGS += `pkg-config --libs opencv4`

LAB =
NUM =
TASK = a

SRC = $(wildcard *.cpp)
HDR = $(wildcard *.hpp)
EXE = $(addprefix $(LAB)$(NUM), $(SRC:.cpp=.exe))

all: $(EXE)

Debug: CXXFLAGS += -g
Debug: $(LAB)$(NUM)$(TASK).exe

Release: $(LAB)$(NUM)$(TASK).exe

$(LAB)$(NUM)%.exe: %.o
	$(CXX) $< -o $@ $(LDFLAGS)

%.o: %.cpp $(HDR)
	$(CXX) $< -o $@ $(CXXFLAGS)

clean:
	rm -f $(EXE)
