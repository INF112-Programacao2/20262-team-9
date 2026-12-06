# ============================================================
# Makefile do Simulador de Console de Videogame
# Uso:
#   make        -> compila o projeto e gera o executavel
#   make run    -> compila e executa o programa
#   make clean  -> apaga os arquivos gerados pela compilacao
# ============================================================

# Compilador
CXX      := g++
# -Wall -Wextra: mostra avisos de possiveis bugs
# -MMD -MP: gera arquivos .d para recompilar quando um .hpp muda
CXXFLAGS := -std=c++17 -Wall -Wextra -MMD -MP

# Pastas de include: permite usar #include "item.hpp" sem caminho completo
INCLUDES := -Iinclude/item -Iinclude/loja -Iinclude/social \
            -Iinclude/usuario -Iinclude/persistencia

# Nome do executavel final
TARGET := executavel

# Todos os .cpp das subpastas de src/ mais o main.cpp da raiz
SRCS := main.cpp $(wildcard src/*/*.cpp)
# Cada .cpp vira um .o dentro da pasta build/
OBJS := $(patsubst %.cpp,build/%.o,$(SRCS))
# Arquivos de dependencia gerados pelo -MMD
DEPS := $(OBJS:.o=.d)

# Alvo padrao: ao digitar apenas "make", gera o executavel
all: $(TARGET)
# Liga todos os .o para formar o executavel
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@

# Regra generica: compila cada .cpp em um .o (cria a subpasta se faltar)
build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# "make run": garante que esta compilado e executa o programa
run: $(TARGET)
	./$(TARGET)

# "make clean": remove objetos e executavel
clean:
	rm -rf build $(TARGET)

# Inclui as dependencias de cabecalho (o '-' ignora se ainda nao existem)
-include $(DEPS)

# Alvos que nao correspondem a arquivos
.PHONY: all run clean
