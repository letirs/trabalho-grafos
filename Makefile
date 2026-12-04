CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude
TARGET = grafos
SOURCES = $(wildcard src/*.cpp)
HEADERS = $(wildcard include/*.h)

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean

test:
	$(CXX) $(CXXFLAGS) testes/teste_verificador.cpp src/verificador.cpp src/grafo.cpp src/leitor.cpp -o teste_verificador
	./teste_verificador

.PHONY: test
