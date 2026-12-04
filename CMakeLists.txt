cmake_minimum_required(VERSION 3.16)
project(simuladorConsole)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(executavel
    main.cpp
    src/ui/InterfaceConsole.cpp
    src/item/item.cpp
    src/item/jogojogavel.cpp
    src/item/jogomidia.cpp
    src/loja/biblioteca.cpp
    src/loja/cartao.cpp
    src/loja/loja.cpp
    src/social/avaliacao.cpp
    src/social/emprestimo.cpp
    src/social/notificacao.cpp
    src/social/pedidoAmizade.cpp
    src/social/trofeu.cpp
    src/usuario/configuracoes.cpp
    src/usuario/desenvolvedor.cpp
    src/usuario/jogador.cpp
    src/usuario/tema.cpp
    src/usuario/usuario.cpp
)

target_include_directories(executavel PUBLIC
    include/item
    include/loja
    include/social
    include/usuario
    include/ui
)

# 1. Tenta localizar SFML 3 ou SFML 2.5+ ja instalada no sistema
find_package(SFML 3 COMPONENTS Graphics Window System QUIET)
if(NOT SFML_FOUND)
    find_package(SFML 2.5 COMPONENTS graphics window system QUIET)
endif()

if(SFML_FOUND)
    message(STATUS "SFML local encontrada (versao ${SFML_VERSION}). Pulando download.")
    set(DETECTED_SFML_MAJOR ${SFML_VERSION_MAJOR})
    if(SFML_VERSION_MAJOR EQUAL 3)
        target_link_libraries(executavel PRIVATE SFML::Graphics SFML::Window SFML::System)
    else()
        target_link_libraries(executavel PRIVATE sfml-graphics sfml-window sfml-system)
    endif()
else()
    # 2. Fallback: baixa e compila a SFML 3.1.0 caso nao exista no sistema
    message(STATUS "SFML local nao encontrada. Baixando SFML 3.1.0 via FetchContent...")
    include(FetchContent)
    set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.1.0
        GIT_SHALLOW ON
    )
    FetchContent_MakeAvailable(SFML)
    set(DETECTED_SFML_MAJOR 3)
    target_link_libraries(executavel PRIVATE SFML::Graphics SFML::Window SFML::System)
endif()

# Exporta a versao principal para o codigo C++ (#if SFML_MAJOR_VER >= 3)
target_compile_definitions(executavel PRIVATE SFML_MAJOR_VER=${DETECTED_SFML_MAJOR})

# Copia a pasta assets (fontes) para a pasta de build automaticamente
if(EXISTS "${CMAKE_SOURCE_DIR}/assets")
    file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})
endif()

if(MINGW)
    target_link_options(executavel PRIVATE -static-libgcc -static-libstdc++)
endif()

if(MSVC)
    target_compile_options(executavel PRIVATE /W4)
else()
    target_compile_options(executavel PRIVATE -Wall -Wextra)
endif()