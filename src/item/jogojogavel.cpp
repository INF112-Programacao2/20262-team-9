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

// Executa o jogo digital instalado.
bool JogoJogavel::executar(){
    // Jogo generico (sem regras proprias): jogar uma sessao conta como vitoria
    std::cout << "Carregando " << nome << "..." << std::endl;
    _venceu = true;
    return true;
}