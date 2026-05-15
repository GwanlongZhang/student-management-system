CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
LDFLAGS = -lsqlite3

TARGET = student_manager
SRCS = main.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) students.db *.csv

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
