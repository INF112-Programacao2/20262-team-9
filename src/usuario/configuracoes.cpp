#include "../../include/usuario/configuracoes.hpp"

int Configuracoes::_proximoId = 1;

Configuracoes::Configuracoes()
    : _idConfiguracoes(gerarId()), _notificacoes(true) {}

Configuracoes::~Configuracoes(){}

int Configuracoes::gerarId() {
    return _proximoId++;
}

int Configuracoes::getIdConfiguracoes() const {
    return _idConfiguracoes;
}

void Configuracoes::ativarNotif() {
    _notificacoes = true;
}

void Configuracoes::desativarNotif() {
    _notificacoes = false;
}

bool Configuracoes::getNotificacoes() const {
    return _notificacoes;
}