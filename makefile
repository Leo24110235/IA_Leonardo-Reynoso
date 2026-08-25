# Compilador y banderas
CXX = C:/MinGW/bin/g++.exe
CXXFLAGS = -std=c++17 -I"SFML/include"

# Librerías de SFML
LDFLAGS = -L"SFML/lib" -lsfml-graphics -lsfml-window -lsfml-system

# Archivos del proyecto
SRC = tamagotchi.cpp Pokegotchi.cpp GestorGuardado.cpp DiagramaEstados.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = tamagotchi.exe

# Regla por defecto (se ejecuta al escribir 'make' o 'mingw32-make')
all: $(TARGET)

# Compila el ejecutable
$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(LDFLAGS)

# Regla para compilar cada archivo .cpp a .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Regla para compilar Y ejecutar directamente ('make run')
run: all
	./$(TARGET)

# Limpieza de archivos compilados ('make clean')
clean:
	del /f /q *.o *.gch $(TARGET)