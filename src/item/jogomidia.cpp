#include "../../include/item/jogomidia.hpp"
#include <string>
#include <iostream>

JogoMidia::JogoMidia(int id, Desenvolvedor* dev, std::string nome, double armazenamento,
std::string genero, double preco, int faixaEtaria)
:Item(id, dev, nome, armazenamento, genero, preco, faixaEtaria){}

// Esse tipo de jogo não pode ser jogado.
bool JogoMidia::executar(){
    std::cout << nome << " nao e um jogo jogavel." << std::endl;
    return false;
}