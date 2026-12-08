#include "../../include/item/item.hpp"
#include "../../include/social/avaliacao.hpp"
#include "../../include/usuario/jogador.hpp"
#include <iostream>
#include <stdexcept>

int Item::_proximoId = 1;

int Item::gerarId() {
    return _proximoId++;
}

int Item::atribuirId(int id) {
    if (id <= 0) {
        return gerarId();
    }
    if (id >= _proximoId) {
        _proximoId = id + 1;
    }
    return id;
}

// Inicializa os dados do item e define seu estado inicial de empréstimo.
Item::Item(int id, Desenvolvedor* dev, std::string nome, double armazenamento,
           std::string genero, double preco, int faixaEtaria)
    : idItem(atribuirId(id)), dev(dev), nome(nome), armazenamento(armazenamento), genero(genero),
      preco(preco), faixaEtaria(faixaEtaria), emprestado(false) {
    if (idItem <= 0) {
        throw std::invalid_argument("Identificador do jogo invalido.");
    }
    if (dev == nullptr) {
        throw std::invalid_argument("O jogo precisa de um desenvolvedor.");
    }
    if (nome.empty()) {
        throw std::invalid_argument("O nome do jogo nao pode estar vazio.");
    }
    if (genero.empty()) {
        throw std::invalid_argument("O genero do jogo nao pode estar vazio.");
    }
    if (!(armazenamento > 0)) {
        throw std::invalid_argument("O tamanho do jogo deve ser maior que zero.");
    }
    if (!(preco >= 0)) {
        throw std::invalid_argument("O preco nao pode ser negativo.");
    }
    if (faixaEtaria < 0) {
        throw std::invalid_argument("A faixa etaria nao pode ser negativa.");
    }
}

Item::~Item() {
    for (Avaliacao* av : avaliacoes) {
        delete av;
    }
}

// Exibe as avaliações associadas ao item.
void Item::mostrarAvaliacao() const {
    if (avaliacoes.empty()) {
        std::cout << nome << " ainda nao tem avaliacoes." << std::endl;
        return;
    }
    std::cout << "Avaliacoes de " << nome << " (media " << calcularMedia() << "):" << std::endl;
    for (const Avaliacao* av : avaliacoes) {
        Jogador* autor = av->getAutor();
        std::cout << "- " << (autor ? autor->getNome() : "Anonimo") << " | nota "
                  << av->getNota() << ": " << av->getComentario() << std::endl;
    }
}

// Adiciona uma avaliação ao item.
void Item::adicionarAvaliacao(Avaliacao* av) {
    if (av == nullptr) {
        throw std::invalid_argument("A avaliacao nao pode estar vazia");
    }
    for (Avaliacao* existente : avaliacoes) {
        if (existente == av) {
            return;
        }
    }
    avaliacoes.push_back(av);
}

// Calcula a média das avaliações do item.
double Item::calcularMedia() const {
    if (avaliacoes.empty()) {
        return 0.0;
    }
    double soma = 0.0;
    for (const Avaliacao* av : avaliacoes) {
        soma += av->getNota();
    }
    return soma / avaliacoes.size();
}

void Item::adicionarTrofeu(const Trofeu& trofeu) {
    // Ignora repetidos: o mesmo trofeu pode vir da fabrica e do jogos.txt
    for (const Trofeu& t : listaTrofeus) {
        if (t.getNome() == trofeu.getNome()) return;
    }
    listaTrofeus.push_back(trofeu);
}
