#include "../../include/social/emprestimo.hpp"
#include "../../include/item/item.hpp"
#include "../../include/usuario/jogador.hpp"
#include <stdexcept>
#include <string>

int Emprestimo::_proximoId = 1;

Emprestimo::Emprestimo(Item* jogo, Jogador* dono, Jogador* receptor, std::tm inicio, std::tm fim)
:_idEmprestimo(gerarId()), _jogoEmprestado(jogo), _donojogador(dono), _receptor(receptor),
 _dataInicio(inicio), _dataFim(fim), _ativo(false) {
    if (jogo == nullptr || dono == nullptr || receptor == nullptr) {
        throw std::invalid_argument("Jogo, dono e receptor sao obrigatorios.");
    }
    if (dono == receptor) {
        throw std::invalid_argument("O dono e o receptor devem ser diferentes.");
    }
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

bool Emprestimo::falhar(const std::string& motivo) {
    _ultimoErro = motivo;
    return false;
}

const std::string& Emprestimo::getUltimoErro() const {
    return _ultimoErro;
}

int Emprestimo::getIdEmprestimo() const {
    return _idEmprestimo;
}

// Inicia o empréstimo do jogo para o jogador receptor.
bool Emprestimo::emprestar() {
    if (_ativo) {
        return falhar("Esse emprestimo ja esta ativo.");
    }
    Biblioteca& doDono = _donojogador->getBiblioteca();
    Biblioteca& doReceptor = _receptor->getBiblioteca();

    if (!doDono.ceder(_jogoEmprestado)) {
        return falhar(doDono.getUltimoErro());
    }
    if (!doReceptor.receberEmprestado(_jogoEmprestado)) {
        doDono.retomar(_jogoEmprestado);
        return falhar(doReceptor.getUltimoErro());
    }

    _ativo = true;
    _ultimoErro.clear();
    _receptor->receberNotif(Notificacao(_donojogador->getNome() + " emprestou " +
                                        _jogoEmprestado->getNome() + " para voce."));
    return true;
}

// Finaliza o empréstimo e devolve o jogo ao proprietário.
bool Emprestimo::devolver() {
    if (!_ativo) {
        return falhar("Esse emprestimo nao esta ativo.");
    }
    _receptor->getBiblioteca().removerJogo(_jogoEmprestado);
    _donojogador->getBiblioteca().retomar(_jogoEmprestado);
    _ativo = false;
    _ultimoErro.clear();
    _donojogador->receberNotif(Notificacao(_receptor->getNome() + " devolveu " +
                                           _jogoEmprestado->getNome() + "."));
    return true;
}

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
