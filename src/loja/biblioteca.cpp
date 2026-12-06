#include "../../include/loja/biblioteca.hpp"
#include <algorithm>
#include <stdexcept>
#include <vector>

int Biblioteca::_proximoId = 1;

static bool contem(const std::vector<Item*>& lista, const Item* jogo) {
    return std::find(lista.begin(), lista.end(), jogo) != lista.end();
}

static void tirar(std::vector<Item*>& lista, const Item* jogo) {
    lista.erase(std::remove(lista.begin(), lista.end(), jogo), lista.end());
}

bool Biblioteca::falhar(const std::string& motivo) {
    _ultimoErro = motivo;
    return false;
}

const std::string& Biblioteca::getUltimoErro() const {
    return _ultimoErro;
}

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
    if (jogo == nullptr) {
        throw std::invalid_argument("O jogo nao pode estar vazio");
    }
    if (!possui(jogo)) {
        return falhar("Voce nao possui esse jogo.");
    }
    if (estaCedido(jogo)) {
        return falhar("Esse jogo esta emprestado.");
    }
    if (contem(_jogosInstalados, jogo)) {
        return falhar("O jogo ja esta instalado.");
    }
    if (jogo->getArmazenamento() > getEspacoLivre()) {
        return falhar("Espaco insuficiente no armazenamento.");
    }
    _jogosInstalados.push_back(jogo);
    _ultimoErro.clear();
    return true;
}

// Remove a instalação sem remover o jogo da biblioteca.
bool Biblioteca::desinstalar(Item* jogo) {
    if (jogo == nullptr) {
        throw std::invalid_argument("O jogo nao pode estar vazio");
    }
    if (!contem(_jogosInstalados, jogo)) {
        return falhar("O jogo nao esta instalado.");
    }
    tirar(_jogosInstalados, jogo);
    _ultimoErro.clear();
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

bool Biblioteca::estaCedido(const Item* jogo) const {
    return contem(_jogosCedidos, jogo);
}

bool Biblioteca::foiRecebido(const Item* jogo) const {
    return contem(_jogosRecebidos, jogo);
}

// Só cede jogo próprio, que não esteja cedido nem seja emprestado de outro
bool Biblioteca::ceder(Item* jogo) {
    if (jogo == nullptr) {
        throw std::invalid_argument("O jogo nao pode estar vazio");
    }
    if (!possui(jogo)) {
        return falhar("O jogador nao possui esse jogo.");
    }
    if (estaCedido(jogo)) {
        return falhar("Esse jogo ja esta emprestado.");
    }
    if (foiRecebido(jogo)) {
        return falhar("Um jogo recebido por emprestimo nao pode ser emprestado.");
    }
    tirar(_jogosInstalados, jogo);
    _jogosCedidos.push_back(jogo);
    return true;
}

void Biblioteca::retomar(Item* jogo) {
    tirar(_jogosCedidos, jogo);
}

bool Biblioteca::receberEmprestado(Item* jogo) {
    if (jogo == nullptr) {
        throw std::invalid_argument("O jogo nao pode estar vazio");
    }
    if (possui(jogo)) {
        return falhar("O receptor ja possui esse jogo.");
    }
    _jogosAdquiridos.push_back(jogo);
    _jogosRecebidos.push_back(jogo);
    return true;
}

bool Biblioteca::removerJogo(Item* jogo) {
    if (!possui(jogo)) {
        return false;
    }
    tirar(_jogosInstalados, jogo);
    tirar(_jogosAdquiridos, jogo);
    tirar(_jogosCedidos, jogo);
    tirar(_jogosRecebidos, jogo);
    return true;
}
