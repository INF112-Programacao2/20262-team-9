#include "../../include/loja/cartao.hpp"
#include <string>
#include <vector>

int Cartao::_proximoId = 1;

int Cartao::gerarId() {
    return _proximoId++;
}

// Armazena os dados do cartão.
Cartao::Cartao(std::string numero, std::string titular)
:_idCartao(gerarId()), _numero(numero), _titular(titular){}
Cartao::~Cartao(){}

int Cartao::getIdCartao() const {
    return _idCartao;
}

// Retorna o número do cartão.
std::string Cartao::getNumero()const {
    return _numero;
}
// Retorna o nome do titular.
std::string Cartao::getTitular()const {
    return _titular;
}