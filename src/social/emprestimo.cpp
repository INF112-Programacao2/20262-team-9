#include "../../include/social/emprestimo.hpp"
#include "../../include/item/item.hpp"
#include "../../include/loja/biblioteca.hpp"
#include "../../include/social/notificacao.hpp"
#include "../../include/usuario/jogador.hpp"
#include <algorithm>

Emprestimo::Emprestimo(Item* jogo, Jogador* dono, Jogador* receptor, std::tm inicio, std::tm fim)
    : _jogoEmprestado(jogo), _donojogador(dono), _receptor(receptor), _dataInicio(inicio), _dataFim(fim) {}

Emprestimo::~Emprestimo() {}

// Inicia o empréstimo do jogo para o jogador receptor.
bool Emprestimo::emprestar() {
    // 1. Valida se os ponteiros existem e se não está emprestando para si mesmo
    if (_jogoEmprestado == nullptr || _donojogador == nullptr || _receptor == nullptr || _donojogador == _receptor) {
        return false;
    }

    // 2. Verifica se o jogo já está emprestado, se o dono realmente o possui e se o receptor ainda não tem
    if (_jogoEmprestado->isEmprestado() ||
        !_donojogador->getBiblioteca().possui(_jogoEmprestado) ||
        _receptor->getBiblioteca().possui(_jogoEmprestado)) {
        return false;
    }

    // 3. Exige que dono e receptor sejam amigos
    const auto& amigos = _donojogador->getAmigos();
    if (std::find(amigos.begin(), amigos.end(), _receptor) == amigos.end()) {
        return false;
    }

    // 4. Efetiva o empréstimo: desinstala do dono (caso esteja instalado), marca como emprestado e libera ao receptor
    _donojogador->getBiblioteca().desinstalar(_jogoEmprestado);
    _jogoEmprestado->setEmprestado(true);
    _receptor->getBiblioteca().adicionarJogo(_jogoEmprestado);

    // 5. Envia notificações aos envolvidos
    _receptor->receberNotif(Notificacao(_donojogador->getNome() + " emprestou o jogo " + _jogoEmprestado->getNome() + " para voce."));
    _donojogador->receberNotif(Notificacao("Voce emprestou " + _jogoEmprestado->getNome() + " para " + _receptor->getNome() + "."));

    return true;
}

// Finaliza o empréstimo e devolve o jogo ao proprietário.
bool Emprestimo::devolver() {
    if (_jogoEmprestado == nullptr || _donojogador == nullptr || _receptor == nullptr) {
        return false;
    }

    // Só pode devolver se o jogo estiver marcado como emprestado
    if (!_jogoEmprestado->isEmprestado()) {
        return false;
    }

    // Remove o jogo da biblioteca do receptor (e libera espaço no SSD caso estivesse instalado)
    _receptor->getBiblioteca().removerJogo(_jogoEmprestado);
    _jogoEmprestado->setEmprestado(false);

    // Notifica ambos os jogadores
    _donojogador->receberNotif(Notificacao(_receptor->getNome() + " devolveu o jogo " + _jogoEmprestado->getNome() + "."));
    _receptor->receberNotif(Notificacao("Voce devolveu o jogo " + _jogoEmprestado->getNome() + " para " + _donojogador->getNome() + "."));

    return true;
}

// Retorna o jogo associado ao empréstimo.
Item* Emprestimo::getJogoEmprestado() const {
    return _jogoEmprestado;
}

// Retorna o proprietário original do jogo.
Jogador* Emprestimo::getDono() const {
    return _donojogador;
}

// Retorna o jogador que recebeu o empréstimo.
Jogador* Emprestimo::getReceptor() const {
    return _receptor;
}