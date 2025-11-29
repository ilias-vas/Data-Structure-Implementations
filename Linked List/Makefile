CXX = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -g

GTEST_INC = /opt/homebrew/Cellar/googletest/1.16.0/include
GTEST_LIB = /opt/homebrew/Cellar/googletest/1.16.0/lib

INCLUDES = -I$(GTEST_INC)
LIBS = -L$(GTEST_LIB) -lgtest -lgtest_main -pthread

SRCS = main.cpp linkedlist.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = tests

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) $(LIBS) -o $(TARGET)

%.o: %.cpp linkedlist.hpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
