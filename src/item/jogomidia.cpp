#include "../../include/item/jogomidia.hpp"
#include <chrono>
#include <string>
#include <iostream>
#include <thread>

JogoMidia::JogoMidia(int id, Desenvolvedor* dev, std::string nome, double armazenamento,
std::string genero, double preco, int faixaEtaria)
:Item(id, dev, nome, armazenamento, genero, preco, faixaEtaria){}

// Esse tipo de jogo não pode ser jogado.
bool JogoMidia::executar(){
    std::cout << "Carregando " << nome << "..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(800));
    std::cout << "Jogando " << nome << "..." << std::endl;
    return false;
}