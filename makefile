# Compiler and flags
CXX     = g++
CXXFLAGS = -Wall -Wextra -std=c++11

# Target executable
TARGET = proj4.x

# Default rule
all: $(TARGET)

# Link step
$(TARGET): proj4_driver.o
	$(CXX) $(CXXFLAGS) -o $(TARGET) proj4_driver.o

# Compile step
proj4_driver.o: proj4_driver.cpp bst.h bst.hpp
	$(CXX) $(CXXFLAGS) -c proj4_driver.cpp

# Utility targets
clean:
	rm -f *.o $(TARGET)