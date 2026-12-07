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
        auto jogo = std::make_unique<CliqueBobo>(id, dev, nome, armazenamento, genero, preco, faixaEtaria);
        jogo->adicionarTrofeu(Trofeu("Primeiro Clique", "Venca o Clique Bobo", "vencer"));
        jogo->adicionarTrofeu(Trofeu("Dedo Veloz", "Venca em ate 5 segundos", "rapido"));
        jogo->adicionarTrofeu(Trofeu("Mira Perfeita", "Venca sem nenhum erro", "sem_erro"));
        return jogo;
    }
    if (chave == "monstro bobo") {
        auto jogo = std::make_unique<MonstroBobo>(id, dev, nome, armazenamento, genero, preco, faixaEtaria);
        jogo->adicionarTrofeu(Trofeu("Cacador de Monstros", "Derrote o Monstro Bobo", "vencer"));
        jogo->adicionarTrofeu(Trofeu("Sem Curativos", "Venca sem usar cura", "sem_cura"));
        jogo->adicionarTrofeu(Trofeu("Sobrevivente", "Venca com 15 PV ou mais", "vida_alta"));
        jogo->adicionarTrofeu(Trofeu("Muralha", "Venca defendendo 2 vezes ou mais", "defensor"));
        return jogo;
    }
    return std::make_unique<JogoJogavel>(id, dev, nome, armazenamento, genero, preco, faixaEtaria);
}
