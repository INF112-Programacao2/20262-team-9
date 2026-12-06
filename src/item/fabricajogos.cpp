#include "../../include/item/fabricajogos.hpp"
#include "../../include/item/cliquebobo.hpp"
#include "../../include/item/monstrobobo.hpp"
#include <algorithm>
#include <cctype>

// Nome em minusculas para comparar sem diferenciar maiusculas
static std::string minusculas(std::string texto) {
    std::transform(texto.begin(), texto.end(), texto.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return texto;
}

std::unique_ptr<Item> criarJogoJogavel(int id, Desenvolvedor* dev, const std::string& nome,
                                       double armazenamento, const std::string& genero,
                                       double preco, int faixaEtaria) {
    const std::string chave = minusculas(nome);
    if (chave == "clique bobo") {
        return std::make_unique<CliqueBobo>(id, dev, nome, armazenamento, genero, preco, faixaEtaria);
    }
    if (chave == "monstro bobo") {
        return std::make_unique<MonstroBobo>(id, dev, nome, armazenamento, genero, preco, faixaEtaria);
    }
    return std::make_unique<JogoJogavel>(id, dev, nome, armazenamento, genero, preco, faixaEtaria);
}
