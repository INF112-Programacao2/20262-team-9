#include "../../include/item/jogojogavel.hpp"
#include <string>
#include <iostream>

// Inicializa o jogo digital com os dados comuns de Item.
JogoJogavel::JogoJogavel(int id, Desenvolvedor* dev, std::string nome, double armazenamento,
std::string genero, double preco, int faixaEtaria)
:Item(id, dev, nome, armazenamento, genero, preco, faixaEtaria){}

bool JogoJogavel::_automatico = false;

void JogoJogavel::setModoAutomatico(bool ligado){ _automatico = ligado; }
bool JogoJogavel::isAutomatico(){ return _automatico; }
bool JogoJogavel::venceuUltimaPartida() const { return _venceu; }

// Mantem o fluxo comum polimorfico para todos os jogos digitais.
bool JogoJogavel::executar() {
    std::cout << "Carregando " << nome << "..." << std::endl;
    return executarPartida();
}

bool JogoJogavel::executarPartida() {
    // Jogo generico (sem regras proprias): jogar uma sessao conta como vitoria
    _venceu = true;
    return true;
}