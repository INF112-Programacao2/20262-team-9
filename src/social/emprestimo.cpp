#include "../../include/social/emprestimo.hpp"
#include "../../include/item/item.hpp"
#include "../../include/usuario/jogador.hpp"
#include <stdexcept>
#include <string>

int Emprestimo::_proximoId = 1;

// Construtor: valida os dados e lanca excecao se algo estiver errado
Emprestimo::Emprestimo(Item* jogo, Jogador* dono, Jogador* receptor, std::tm inicio, std::tm fim)
:_idEmprestimo(gerarId()), _jogoEmprestado(jogo), _donojogador(dono), _receptor(receptor),
 _dataInicio(inicio), _dataFim(fim), _ativo(false) {
    // Jogo, dono e receptor sao obrigatorios
    if (jogo == nullptr || dono == nullptr || receptor == nullptr) {
        throw std::invalid_argument("Jogo, dono e receptor sao obrigatorios.");
    }
    // Ninguem pode emprestar para si mesmo
    if (dono == receptor) {
        throw std::invalid_argument("O dono e o receptor devem ser diferentes.");
    }
    // As datas precisam ser validas e o fim deve ser depois do inicio
    std::time_t t1 = std::mktime(&inicio);
    std::time_t t2 = std::mktime(&fim);
    if (t1 == -1 || t2 == -1 || t2 <= t1) {
        throw std::invalid_argument("Datas invalidas: o fim deve ser depois do inicio.");
    }
}
Emprestimo::~Emprestimo(){}

int Emprestimo::gerarId() {
    return _proximoId++;
}

// Guarda o motivo da falha e devolve false
bool Emprestimo::falhar(const std::string& motivo) {
    _ultimoErro = motivo;
    return false;
}

// Devolve o texto do ultimo erro
const std::string& Emprestimo::getUltimoErro() const {
    return _ultimoErro;
}

int Emprestimo::getIdEmprestimo() const {
    return _idEmprestimo;
}

// Inicia o empréstimo do jogo para o jogador receptor.
bool Emprestimo::emprestar() {
    // Nao pode iniciar duas vezes
    if (_ativo) {
        return falhar("Esse emprestimo ja esta ativo.");
    }
    Biblioteca& doDono = _donojogador->getBiblioteca();
    Biblioteca& doReceptor = _receptor->getBiblioteca();

    // O dono cede o jogo (a Biblioteca valida se ele possui e se ja nao esta cedido)
    if (!doDono.ceder(_jogoEmprestado)) {
        return falhar(doDono.getUltimoErro());
    }
    // O receptor recebe; se falhar, desfaz a cessao do dono
    if (!doReceptor.receberEmprestado(_jogoEmprestado)) {
        doDono.retomar(_jogoEmprestado);
        return falhar(doReceptor.getUltimoErro());
    }

    _jogoEmprestado->setEmprestado(true); // marca o item como emprestado
    _ativo = true;
    _ultimoErro.clear();
    // Avisa o receptor por notificacao
    _receptor->receberNotif(Notificacao(_donojogador->getNome() + " emprestou " +
                                        _jogoEmprestado->getNome() + " para voce."));
    return true;
}

// Finaliza o empréstimo e devolve o jogo ao proprietário.
bool Emprestimo::devolver() {
    // So devolve se houver emprestimo em andamento
    if (!_ativo) {
        return falhar("Esse emprestimo nao esta ativo.");
    }
    _receptor->getBiblioteca().removerJogo(_jogoEmprestado); // receptor perde o acesso
    _donojogador->getBiblioteca().retomar(_jogoEmprestado);  // dono volta a ter o jogo
    _jogoEmprestado->setEmprestado(false);                   // item deixa de estar emprestado
    _ativo = false;
    _ultimoErro.clear();
    // Avisa o dono por notificacao
    _donojogador->receberNotif(Notificacao(_receptor->getNome() + " devolveu " +
                                           _jogoEmprestado->getNome() + "."));
    return true;
}

// Informa se o emprestimo esta em andamento.
bool Emprestimo::isAtivo() const {
    return _ativo;
}

// Retorna o jogo associado ao empréstimo.
Item* Emprestimo::getJogoEmprestado()const{
    return _jogoEmprestado;
}
// Retorna o proprietário original do jogo.
Jogador* Emprestimo::getDono()const{
    return _donojogador;
}
// Retorna o jogador que recebeu o empréstimo.
Jogador* Emprestimo::getReceptor()const{
    return _receptor;
}