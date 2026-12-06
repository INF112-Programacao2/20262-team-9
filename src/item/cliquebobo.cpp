#include "../../include/item/cliquebobo.hpp"
#include <iostream>
#include <string>

// Meta de cliques para vencer
static const int META_CLIQUES = 10;

bool CliqueBobo::executar() {
    _venceu = false;
    int cliques = 0;
    std::cout << "== Clique Bobo ==\nMeta: " << META_CLIQUES
              << " cliques. Digite 'c' para clicar ou 's' para sair." << std::endl;

    if (isAutomatico()) {
        // Headless: nao le o teclado; simula os cliques necessarios
        cliques = META_CLIQUES;
        std::cout << "(simulacao) " << cliques << " cliques dados." << std::endl;
    } else {
        std::string acao;
        while (cliques < META_CLIQUES) {
            std::cout << "Cliques: " << cliques << "/" << META_CLIQUES << " > " << std::flush;
            // Entrada encerrada ou 's': o jogador desistiu
            if (!(std::cin >> acao) || acao == "s" || acao == "S") {
                break;
            }
            if (acao == "c" || acao == "C") {
                cliques++;
            } else {
                std::cout << "Use 'c' para clicar ou 's' para sair." << std::endl;
            }
        }
    }

    _venceu = (cliques >= META_CLIQUES);
    std::cout << (_venceu ? "Voce venceu o Clique Bobo!" : "Partida encerrada sem vencer.") << std::endl;
    return true;  // a sessao rodou (vitoria ou nao)
}
