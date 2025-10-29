CXX = g++

CXXFLAGS = -Wall

OBJECTS = Lab9.o
TARGET = prog

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

Lab9.o: Lab9.cpp
	$(CXX) $(CXXFLAGS) -c Lab9.cpp

clean:
	rm -f $(OBJECTS) $(TARGET)