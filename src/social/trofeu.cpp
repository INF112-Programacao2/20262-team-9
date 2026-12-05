#include "../../include/social/trofeu.hpp"
#include <string>
#include <vector>

int Trofeu::_proximoId = 1;

Trofeu::Trofeu(std::string nome, std::string descricao, std::string objetivo)
: _idTrofeu(gerarId()), _nome(nome), _descricao(descricao), _objetivo(objetivo) {}
Trofeu::~Trofeu() {}

int Trofeu::gerarId() {
    return _proximoId++;
}

int Trofeu::getIdTrofeu() const {
    return _idTrofeu;
}

// Retorna o nome do troféu.
std::string Trofeu::getNome()const{
    return _nome;
}
// Retorna a descrição do troféu.
std::string Trofeu::getDescricao()const{
    return _descricao;
}

// Retorna o objetivo necessário para obter o troféu.
std::string Trofeu::getObjetivo()const{
    return _objetivo;
}