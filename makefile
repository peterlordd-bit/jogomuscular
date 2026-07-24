CXX = g++
CXXFLAGS =
LIBS = -lallegro -lallegro_primitives -lallegro_font -lallegro_ttf -lm

TARGET = jogomuscular
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LIBS)

clean:
	rm -f $(TARGET)
