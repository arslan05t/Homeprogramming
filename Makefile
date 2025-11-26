CXX = g++

CXXFLAGS = -std=c++17 -Wall -Wextra -O2

TARGET = rational_demo

OBJS = main.o rational_int.o

HEADERS = rational_int.h

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean
