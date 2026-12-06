#include "../../include/usuario/desenvolvedor.hpp"
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

Desenvolvedor::Desenvolvedor(std::string nome, std::string username, std::string senha)
    : Usuario(nome, username, senha, TipoUsuario::Desenvolvedor) {}

Desenvolvedor::~Desenvolvedor() {}

// Publica um novo jogo para o catalogo da Loja
void Desenvolvedor::publicarJogo(Item* jogo) {
    if (jogo == nullptr) {
        throw std::invalid_argument("O jogo nao pode estar vazio");
    }
    for (Item* publicado : _jogosPublicados) {
        if (publicado == jogo) {
            return; // ja esta na lista
        }
    }
    _jogosPublicados.push_back(jogo);
}

// Remove um jogo adicionado ao catalogo da Loja
void Desenvolvedor::removerJogo(Item* jogo) {
    if (jogo == nullptr) {
        throw std::invalid_argument("O jogo nao pode estar vazio");
    }
    for (auto it = _jogosPublicados.begin(); it != _jogosPublicados.end(); ++it) {
        if (*it == jogo) {
            _jogosPublicados.erase(it);
            return;
        }
    }
}

static bool eDoDev(const std::vector<Item*>& lista, const Item* jogo) {
    return jogo != nullptr && std::find(lista.begin(), lista.end(), jogo) != lista.end();
}

bool Desenvolvedor::alterarPreco(Item* jogo, double novoPreco) {
    if (jogo == nullptr) {
        throw std::invalid_argument("O jogo nao pode estar vazio");
    }
    if (!(novoPreco >= 0)) {
        throw std::invalid_argument("O preco nao pode ser negativo");
    }
    if (!eDoDev(_jogosPublicados, jogo)) {
        return false;
    }
    jogo->setPreco(novoPreco);
    return true;
}

bool Desenvolvedor::alterarTamanho(Item* jogo, double novoTamanho) {
    if (jogo == nullptr) {
        throw std::invalid_argument("O jogo nao pode estar vazio");
    }
    if (!(novoTamanho > 0)) {
        throw std::invalid_argument("O tamanho deve ser maior que zero");
    }
    if (!eDoDev(_jogosPublicados, jogo)) {
        return false;
    }
    jogo->setArmazenamento(novoTamanho);
    return true;
}

const std::vector<Item*>& Desenvolvedor::getJogosPublicados() const {
    return _jogosPublicados;
}

void Desenvolvedor::jogar() {
    std::cout << "Testando jogo publicado pelo estudio " << getNome() << "." << std::endl;
}