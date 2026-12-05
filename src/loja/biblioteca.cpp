#include "../../include/loja/biblioteca.hpp"
#include <algorithm>
#include <stdexcept>
#include <vector>

int Biblioteca::_proximoId = 1;

int Biblioteca::gerarId() {
    return _proximoId++;
}

int Biblioteca::atribuirId(int id) {
    if (id <= 0) {
        return gerarId();
    }
    if (id >= _proximoId) {
        _proximoId = id + 1;
    }
    return id;
}

Biblioteca::Biblioteca(int id):_idBiblioteca(atribuirId(id)){}
Biblioteca::~Biblioteca(){}

// Instala um jogo adquirido.
bool Biblioteca::instalar(Item* jogo) {
    if (!possui(jogo)) {
        return false;
    }
    if (std::find(_jogosInstalados.begin(), _jogosInstalados.end(), jogo) != _jogosInstalados.end()) {
        return false;
    }
    if (jogo->getArmazenamento() > getEspacoLivre()) {
        return false;
    }
    _jogosInstalados.push_back(jogo);
    return true;
}

// Remove a instalação sem remover o jogo da biblioteca.
bool Biblioteca::desinstalar(Item* jogo) {
    auto it = std::find(_jogosInstalados.begin(), _jogosInstalados.end(), jogo);
    if (it == _jogosInstalados.end()) {
        return false;
    }
    _jogosInstalados.erase(it);
    return true;
}

int Biblioteca::getIdBiblioteca()const{
    return _idBiblioteca;
}
const std::vector<Item*>& Biblioteca::getJogosAdquiridos() const{
    return _jogosAdquiridos;
}
const std::vector<Item*>& Biblioteca::getJogosInstalados() const{
    return _jogosInstalados;
}

// Adiciona um jogo à coleção adquirida.
void Biblioteca::adicionarJogo(Item* jogo) {
    if (jogo == nullptr) {
        throw std::invalid_argument("O jogo nao pode estar vazio");
    }
    if (!possui(jogo)) {
        _jogosAdquiridos.push_back(jogo);
    }
}

// Registra uma avaliação para um jogo da biblioteca.
void Biblioteca::adicionarAvaliacaoJogo(Item* jogo, Avaliacao* avaliacao) {
    if (!possui(jogo)) {
        throw std::invalid_argument("O jogo nao esta na biblioteca");
    }
    if (avaliacao == nullptr) {
        throw std::invalid_argument("A avaliacao nao pode estar vazia");
    }
    jogo->adicionarAvaliacao(avaliacao);
}

bool Biblioteca::possui(const Item* jogo) const {
    return std::find(_jogosAdquiridos.begin(), _jogosAdquiridos.end(), jogo) != _jogosAdquiridos.end();
}

double Biblioteca::getEspacoUsado() const {
    double total = 0;
    for (const Item* jogo : _jogosInstalados) {
        total += jogo->getArmazenamento();
    }
    return total;
}

double Biblioteca::getEspacoLivre() const {
    return CAPACIDADE_GB - getEspacoUsado();
}
