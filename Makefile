CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = supplynet
SRC = $(wildcard src/*.cpp)

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe *.o

run: all
	./$(TARGET)
