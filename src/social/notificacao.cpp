#include "../../include/social/notificacao.hpp"
#include <string>
#include <ctime>
#include <vector>

int Notificacao::_proximoId = 1;

Notificacao::Notificacao(std::string mensagem):
    _idNotificacao(gerarId()), _mensagem(mensagem) {
    std::time_t tempo = std::time(NULL);
    _dataHora = *std::localtime(&tempo);
    _lida = false;
};
Notificacao::~Notificacao(){};

int Notificacao::gerarId() {
    return _proximoId++;
}

int Notificacao::getIdNotificacao() const {
    return _idNotificacao;
}

// Marca a notificação como lida.
void Notificacao::marcarComoLida(){
    _lida = true;
}

// Retorna o texto da notificação.
std::string Notificacao::getMensagem()const {
    return _mensagem;
}

// Informa se a notificação já foi lida.
bool Notificacao::isLida()const{
   return _lida;
}