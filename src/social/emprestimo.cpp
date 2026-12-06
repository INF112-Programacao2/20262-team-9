#include "../../include/social/emprestimo.hpp"
#include "../../include/item/item.hpp"
#include "../../include/usuario/jogador.hpp"
#include <string>
#include <vector>

int Emprestimo::_proximoId = 1;

Emprestimo::Emprestimo(Item* jogo, Jogador* dono, Jogador* receptor, std::tm inicio, std::tm fim)
:_idEmprestimo(gerarId()), _jogoEmprestado(jogo), _donojogador(dono), _receptor(receptor), _dataInicio(inicio), _dataFim(fim), _ativo(false){}
Emprestimo::~Emprestimo(){}

int Emprestimo::gerarId() {
    return _proximoId++;
}

int Emprestimo::getIdEmprestimo() const {
    return _idEmprestimo;
}

// Inicia o empréstimo do jogo para o jogador receptor.
bool Emprestimo::emprestar(){
    // Nao pode iniciar duas vezes nem com dados invalidos
    if (_ativo || _jogoEmprestado == nullptr || _donojogador == nullptr ||
        _receptor == nullptr || _donojogador == _receptor) {
        return false;
    }
    Biblioteca& bibDono = _donojogador->getBiblioteca();
    Biblioteca& bibReceptor = _receptor->getBiblioteca();
    // O dono precisa possuir o jogo e ele nao pode estar ja emprestado
    if (!bibDono.possui(_jogoEmprestado) || bibDono.estaCedido(_jogoEmprestado)) {
        return false;
    }
    // Primeiro o receptor recebe; se falhar, nada foi alterado no dono
    if (!bibReceptor.receberEmprestado(_jogoEmprestado)) {
        return false;
    }
    bibDono.ceder(_jogoEmprestado);       // jogo fica inacessivel para o dono
    _jogoEmprestado->setEmprestado(true); // marca o item como emprestado
    _ativo = true;
    return true;
}
    
// Finaliza o empréstimo e devolve o jogo ao proprietário.
bool Emprestimo::devolver(){
    if (!_ativo) {
        return false; // nao ha emprestimo em andamento
    }
    _receptor->getBiblioteca().removerJogo(_jogoEmprestado); // receptor perde o acesso
    _donojogador->getBiblioteca().retomar(_jogoEmprestado);  // dono volta a ter o jogo
    _jogoEmprestado->setEmprestado(false);
    _ativo = false;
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