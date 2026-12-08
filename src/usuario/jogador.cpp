#include "../../include/item/jogojogavel.hpp"
#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include "../../include/usuario/jogador.hpp"
#include "../../include/loja/cartao.hpp"
#include "../../include/social/avaliacao.hpp"
#include "../../include/loja/excecoes.hpp"
#include "../../include/social/notificacao.hpp"
#include "../../include/social/pedidoAmizade.hpp"

Jogador::Jogador(std::string nome, std::string username, std::string senha)
    : Usuario(nome, username, senha, TipoUsuario::Jogador){
    _saldo = 0.0;
    }

Jogador::~Jogador() {}

// Associa um novo cartão de crédito à conta
void Jogador::addCartao(const Cartao& cartao) {
    _cartoes.push_back(cartao);
}

// Descadastra um cartão a partir de seu número
void Jogador::removerCartao(const std::string& numero) {
    for (auto it = _cartoes.begin(); it != _cartoes.end(); ) {
        if (it->getNumero() == numero) {
            it = _cartoes.erase(it);
        } else {
            ++it;
        }
    }
}

// Incrementa a carteira digital com créditos em R$
void Jogador::addSaldo(double valor) {
    _saldo += valor;
}

std::vector<std::string> Jogador::premiar(const Item& jogo) {
    std::vector<std::string> novos;
    const auto* jogavel = dynamic_cast<const JogoJogavel*>(&jogo);
    if (!jogavel) return novos;
    for (const Trofeu& trofeu : jogo.getListaTrofeus()) {
        bool tem = false;
        for (const Trofeu& t : _trofeusConc) tem = tem || t.getNome() == trofeu.getNome();
        if (tem || !jogavel->cumpriu(trofeu.getObjetivo())) continue;
        conqTrofeu(trofeu);
        receberNotif(Notificacao("Trofeu conquistado: " + trofeu.getNome()));
        novos.push_back(trofeu.getNome());
    }
    return novos;
}

// Registra gêneros de preferência para motor de recomendação
void Jogador::addGeneroFav(const std::string& genero) {
    _generosFav.push_back(genero);
}

// Escreve uma avaliação para um jogo que possui
Avaliacao Jogador::avaliarJogo(int nota, const std::string& comentario) {
    Avaliacao avaliacao(nota, comentario, this);
    return avaliacao;
}

// Processa a compra de um item da Loja, debitando saldo e adicionando à Biblioteca
// Em caso de erro lanca excecao; se chegar ao fim, a compra deu certo (retorna true)
bool Jogador::comprarJogo(Item* jogo) {
    // Jogo inexistente: argumento invalido
    if (jogo == nullptr) {
        throw std::invalid_argument("O jogo nao pode estar vazio.");
    }
    // Evita cobrar duas vezes pelo mesmo jogo
    if (_biblioteca.possui(jogo)) {
        throw std::invalid_argument("Voce ja possui este jogo.");
    }
    // Saldo menor que o preco: excecao propria com os valores envolvidos
    if (_saldo < jogo->getPreco()) {
        throw SaldoInsuficiente(jogo->getPreco(), _saldo);
    }
    _saldo -= jogo->getPreco();        // debita o preco
    _biblioteca.adicionarJogo(jogo);   // coloca o jogo na biblioteca
    return true;
}

// Adiciona um troféu conquistado à coleção do perfil
void Jogador::conqTrofeu(const Trofeu& trofeu) {
    _trofeusConc.push_back(trofeu);
}

// Envia solicitação de amizade a outro Jogador
void Jogador::solicitarAmizade(Jogador* amigo) {
    if (amigo == nullptr || amigo == this) {
        return;
    }
    PedidoAmizade pedido(this, amigo);
    amigo->receberPedido(pedido);
}

// Rejeita pedido de amizade pendente
void Jogador::negarAmizade(PedidoAmizade* pedido) {
    if (pedido == nullptr) {
        return;
    }
    Jogador* remetente = pedido->getRemetente();
    Jogador* destinatario = pedido->getDestinatario();

    for (auto it = _pedidosAmizade.begin(); it != _pedidosAmizade.end(); ) {
        if (it->getRemetente() == remetente && it->getDestinatario() == destinatario) {
            it = _pedidosAmizade.erase(it);
        } else {
            ++it;
        }
    }
}

// Adiciona o jogador solicitante à lista de amigos
void Jogador::aceitarAmizade(PedidoAmizade* pedido) {
    if (pedido == nullptr) {
        return;
    }
    Jogador* remetente = pedido->getRemetente();
    Jogador* destinatario = pedido->getDestinatario();

    for (auto it = _pedidosAmizade.begin(); it != _pedidosAmizade.end(); ) {
        if (it->getRemetente() == remetente && it->getDestinatario() == destinatario) {
            if (remetente != nullptr && destinatario != nullptr) {
                remetente->addAmigo(destinatario);
                destinatario->addAmigo(remetente);
            }
            it = _pedidosAmizade.erase(it);
        } else {
            ++it;
        }
    }
}

// Exibe a lista de conquistas obtidas
void Jogador::listarTrofeu() const {
    if (_trofeusConc.empty()) {
        std::cout << "Nenhum trofeu conquistado." << std::endl;
        return;
    }
    for (const auto& trofeu : _trofeusConc) {
        std::cout << "- " << trofeu.getNome() << std::endl;
    }
}

// Recebe e adiciona uma notificação na caixa de entrada
void Jogador::receberNotif(const Notificacao& notif) {
    _caixaNotif.push_back(notif);
}

void Jogador::receberPedido(const PedidoAmizade& pedido) {
    _pedidosAmizade.push_back(pedido);
}

void Jogador::addAmigo(Jogador* amigo) {
    if (amigo != nullptr) {
        _amigos.push_back(amigo);
    }
}

double Jogador::getSaldo() const {
    return _saldo;
}

const std::vector<std::string>& Jogador::getGenFav() const{
    return _generosFav;
}

Biblioteca& Jogador::getBiblioteca() {
    return _biblioteca;
}

const std::vector<Jogador*>& Jogador::getAmigos() const {
    return _amigos;
}

const std::vector<Trofeu>& Jogador::getTrofeus() const {
    return _trofeusConc;
}

std::vector<Cartao>& Jogador::getCartoes() {
    return _cartoes;
}

Configuracoes& Jogador::getConfig() {
    return _config;
}

const Configuracoes& Jogador::getConfig() const {
    return _config;
}

std::vector<Notificacao>& Jogador::getNotificacoes() {
    return _caixaNotif;
}

std::vector<PedidoAmizade>& Jogador::getPedidos() {
    return _pedidosAmizade;
}

void Jogador::jogar() {
    std::cout << "Iniciando sessao de jogo." << std::endl;
}