cmake_minimum_required(VERSION 3.16)
project(Restaurante)

set(CMAKE_CXX_STANDARD 17)

# --- CORREÇÃO DO PROBLEMA DE "MULTIPLE MAIN" ---
# Antes procurávamos em "${CMAKE_SOURCE_DIR}/*.cpp" (pegava tudo, inclusive lixo do cmake).
# Agora vamos procurar APENAS dentro da pasta src correta.

file(GLOB_RECURSE ARQUIVOS_CPP
        "${CMAKE_SOURCE_DIR}/Restaurante_Gabriel_Lemos_Trost/src/*.cpp"
        "${CMAKE_SOURCE_DIR}/Restaurante Gabriel Lemos Trost/src/*.cpp"
)
# (Coloquei as duas opções de nome de pasta - com e sem underscore - para garantir que ele ache)

# --- CONFIGURAÇÃO DOS INCLUDES ---
include_directories(${CMAKE_SOURCE_DIR})
include_directories("${CMAKE_SOURCE_DIR}/include")

# Adiciona os caminhos de include (com e sem espaços, por segurança)
include_directories("${CMAKE_SOURCE_DIR}/Restaurante_Gabriel_Lemos_Trost/include")
include_directories("${CMAKE_SOURCE_DIR}/Restaurante Gabriel Lemos Trost/include")

# --- CRIA O EXECUTÁVEL ---
add_executable(Restaurante ${ARQUIVOS_CPP})