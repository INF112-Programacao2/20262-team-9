#include "../../include/loja/biblioteca.hpp"
#include "../../include/loja/excecoes.hpp"
#include <algorithm>
#include <stdexcept>
#include <vector>

int Biblioteca::_proximoId = 1;

// Funcao auxiliar: verifica se o jogo esta dentro de uma lista
static bool contem(const std::vector<Item*>& lista, const Item* jogo) {
    return std::find(lista.begin(), lista.end(), jogo) != lista.end();
}

// Funcao auxiliar: remove o jogo de uma lista (nao faz nada se ele nao estiver la)
static void tirar(std::vector<Item*>& lista, const Item* jogo) {
    lista.erase(std::remove(lista.begin(), lista.end(), jogo), lista.end());
}

// Guarda o motivo da falha em _ultimoErro e devolve false
bool Biblioteca::falhar(const std::string& motivo) {
    _ultimoErro = motivo;
    return false;
}

// Devolve o texto do ultimo erro ocorrido na biblioteca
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
// Erros comuns devolvem false (motivo em getUltimoErro); falta de espaco lanca MemoriaCheia.
bool Biblioteca::instalar(Item* jogo) {
    // Jogo inexistente e erro de argumento
    if (jogo == nullptr) {
        throw std::invalid_argument("O jogo nao pode estar vazio");
    }
    // Precisa estar na biblioteca (jogos recebidos por emprestimo tambem contam como possuidos)
    if (!possui(jogo)) {
        return falhar("Voce nao possui esse jogo.");
    }
    // Um jogo que o dono emprestou fica inacessivel para ele
    if (estaCedido(jogo)) {
        return falhar("Esse jogo esta emprestado.");
    }
    // Nao instala duas vezes
    if (contem(_jogosInstalados, jogo)) {
        return falhar("O jogo ja esta instalado.");
    }
    // Sem espaco livre: lanca a excecao propria com os valores envolvidos
    if (jogo->getArmazenamento() > getEspacoLivre()) {
        throw MemoriaCheia(jogo->getArmazenamento(), getEspacoLivre());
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

// Verdadeiro se o dono emprestou este jogo para alguem
bool Biblioteca::estaCedido(const Item* jogo) const {
    return contem(_jogosCedidos, jogo);
}

// Verdadeiro se este jogo chegou por emprestimo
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
    tirar(_jogosInstalados, jogo);   // o dono nao joga enquanto o jogo estiver emprestado
    _jogosCedidos.push_back(jogo);   // registra que o jogo esta com outra pessoa
    return true;
}

// O dono recupera o jogo emprestado (tira da lista de cedidos)
void Biblioteca::retomar(Item* jogo) {
    tirar(_jogosCedidos, jogo);
}

// O receptor recebe um jogo emprestado: entra em "adquiridos" (para poder instalar)
// e tambem em "recebidos" (para saber que nao e dele de verdade)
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

// Remove o jogo de todas as listas (usado na devolucao do emprestimo)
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
