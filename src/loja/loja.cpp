#include "../../include/loja/loja.hpp"
#include "../../include/usuario/jogador.hpp"
#include <cctype>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

static std::string minusculas(std::string texto) {
    for (char& c : texto) {
        c = std::tolower(static_cast<unsigned char>(c));
    }
    return texto;
}

int Loja::_proximoId = 1;

int Loja::gerarId() {
    return _proximoId++;
}

int Loja::atribuirId(int id) {
    if (id <= 0) {
        return gerarId();
    }
    if (id >= _proximoId) {
        _proximoId = id + 1;
    }
    return id;
}

Loja::Loja(int id): _idLoja(atribuirId(id)){}
Loja::~Loja(){}

int Loja::getIdLoja() const {
    return _idLoja;
}

// Lista os itens disponíveis no catálogo.
void Loja::listarJogos() const {
    if (_catalogo.empty()) {
        std::cout << "Nenhum jogo na loja." << std::endl;
        return;
    }

    std::map<std::string, std::vector<Item*>> porGenero;
    for (Item* jogo : _catalogo) {
        porGenero[jogo->getGenero()].push_back(jogo);
    }

    std::ostringstream saida;
    saida << std::fixed << std::setprecision(2);
    for (const auto& grupo : porGenero) {
        saida << "\n== " << grupo.first << " ==\n";
        for (const Item* jogo : grupo.second) {
            saida << "[" << jogo->getIdItem() << "] " << jogo->getNome()
                  << " | R$ " << jogo->getPreco()
                  << " | " << jogo->getArmazenamento() << " GB"
                  << " | " << jogo->getFaixaEtaria() << "+\n";
        }
    }
    std::cout << saida.str() << std::flush;
}

// Retorna os itens que correspondem ao gênero informado.
std::vector<Item*> Loja::filtrarGenero(const std::string& genero) const {
    std::vector<Item*> encontrados;
    for (Item* jogo : _catalogo) {
        if (minusculas(jogo->getGenero()) == minusculas(genero)) {
            encontrados.push_back(jogo);
        }
    }
    return encontrados;
}

// Busca um item pelo nome.
Item* Loja::buscarJogo(const std::string& nome) const {
    if (nome.empty()) {
        return nullptr;
    }
    std::string busca = minusculas(nome);
    Item* parcial = nullptr;
    for (Item* jogo : _catalogo) {
        std::string atual = minusculas(jogo->getNome());
        if (atual == busca) {
            return jogo;
        }
        if (parcial == nullptr && atual.find(busca) != std::string::npos) {
            parcial = jogo;
        }
    }
    return parcial;
}

// Busca um item pelo ID.
Item* Loja::buscarJogo(int id) const {
    for (Item* jogo : _catalogo) {
        if (jogo->getIdItem() == id) {
            return jogo;
        }
    }
    return nullptr;
}

// Recomenda itens ao jogador.
std::vector<Item*> Loja::recomendar(const Jogador* jogador) const {
    std::vector<Item*> sugestoes;
    if (jogador == nullptr) {
        return sugestoes;
    }
    for (Item* jogo : _catalogo) {
        for (const std::string& genero : jogador->getGenFav()) {
            if (minusculas(jogo->getGenero()) == minusculas(genero)) {
                sugestoes.push_back(jogo);
                break;
            }
        }
    }
    return sugestoes;
}

// Adiciona um item ao catálogo.
void Loja::adicionarAoCatalogo(Item* jogo) {
    if (jogo == nullptr) {
        throw std::invalid_argument("O jogo nao pode estar vazio");
    }
    for (Item* existente : _catalogo) {
        if (existente->getIdItem() == jogo->getIdItem()) {
            return;
        }
    }
    _catalogo.push_back(jogo);
}

const std::vector<Item*>& Loja::getCatalogo() const{
    return _catalogo;
}
