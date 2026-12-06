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
<<<<<<< Updated upstream
    if (jogo == nullptr) {
        throw std::invalid_argument("O jogo nao pode estar vazio");
=======
    // So pode instalar o que e seu ou o que recebeu emprestado
    if (!possui(jogo) && !foiRecebido(jogo)) {
        return falhar("O jogo nao esta na biblioteca.");
    }
    // Um jogo que o dono emprestou fica inacessivel para ele
    if (estaCedido(jogo)) {
        return falhar("O jogo esta emprestado a outro jogador.");
>>>>>>> Stashed changes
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

<<<<<<< Updated upstream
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
=======
// ---------------------------------------------------------------
// Funcoes que estavam declaradas no .hpp mas sem implementacao
// ---------------------------------------------------------------

// Guarda o motivo da falha em _ultimoErro e devolve false
bool Biblioteca::falhar(const std::string& motivo) {
    _ultimoErro = motivo;
    return false;
}

// Devolve o texto do ultimo erro ocorrido na biblioteca
const std::string& Biblioteca::getUltimoErro() const {
    return _ultimoErro;
}

// O dono empresta o jogo: ele sai do uso do dono (desinstala) e fica na lista de cedidos
bool Biblioteca::ceder(Item* jogo) {
    if (jogo == nullptr || !possui(jogo)) {
        return falhar("So e possivel emprestar um jogo que voce possui.");
    }
    if (estaCedido(jogo)) {
        return falhar("O jogo ja esta emprestado.");
    }
    desinstalar(jogo);              // dono nao joga enquanto estiver emprestado
    _jogosCedidos.push_back(jogo);  // registra que o jogo esta com outra pessoa
    return true;
}

// O dono recupera o jogo emprestado (tira da lista de cedidos)
void Biblioteca::retomar(Item* jogo) {
    auto it = std::find(_jogosCedidos.begin(), _jogosCedidos.end(), jogo);
    if (it != _jogosCedidos.end()) {
        _jogosCedidos.erase(it);
    }
}

// O receptor recebe um jogo emprestado (nao entra em "adquiridos", pois nao e dele)
bool Biblioteca::receberEmprestado(Item* jogo) {
    if (jogo == nullptr) {
        return falhar("O jogo nao pode estar vazio.");
    }
    if (possui(jogo) || foiRecebido(jogo)) {
        return falhar("Voce ja tem acesso a esse jogo.");
    }
>>>>>>> Stashed changes
    _jogosRecebidos.push_back(jogo);
    return true;
}

<<<<<<< Updated upstream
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
=======
// Remove um jogo recebido por emprestimo (devolucao): desinstala e tira da lista
bool Biblioteca::removerJogo(Item* jogo) {
    auto it = std::find(_jogosRecebidos.begin(), _jogosRecebidos.end(), jogo);
    if (it == _jogosRecebidos.end()) {
        return falhar("Esse jogo nao foi recebido por emprestimo.");
    }
    desinstalar(jogo);
    _jogosRecebidos.erase(it);
    return true;
}

// Verdadeiro se o dono emprestou este jogo para alguem
bool Biblioteca::estaCedido(const Item* jogo) const {
    return std::find(_jogosCedidos.begin(), _jogosCedidos.end(), jogo) != _jogosCedidos.end();
}

// Verdadeiro se este jogo chegou por emprestimo
bool Biblioteca::foiRecebido(const Item* jogo) const {
    return std::find(_jogosRecebidos.begin(), _jogosRecebidos.end(), jogo) != _jogosRecebidos.end();
}
>>>>>>> Stashed changes
