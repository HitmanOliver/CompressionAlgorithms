GCC = g++
FLAGS = -std=c++17 -Wall -Wextra -O2

TARGET = archiver
SRCS = main.cpp FrequencyAnalyzer.cpp PrefixTree.cpp ShannonFano.cpp Huffman.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(GCC) $(FLAGS) $(OBJS) -o $(TARGET)

%.o: %.cpp
	$(GCC) $(FLAGS) -c $< -o $@

clean-obj:
	rm -f $(OBJS)

clean:
	rm -f $(OBJS) $(TARGET) 
