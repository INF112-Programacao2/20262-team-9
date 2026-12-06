#include "../../include/item/monstrobobo.hpp"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <random>
#include <string>

bool MonstroBobo::executar() {
    _venceu = false;
    int vidaJogador = 30;
    int vidaMonstro = 20;
    int curas = 2;
    bool desistiu = false;

    // No modo automatico a semente e fixa, entao o resultado e sempre o mesmo
    std::mt19937 sorteio(isAutomatico() ? 42u : std::random_device{}());
    std::uniform_int_distribution<int> danoJogador(4, 7);
    std::uniform_int_distribution<int> danoMonstro(3, 6);

    std::cout << "== Monstro Bobo ==\nDerrote o monstro antes que ele derrote voce." << std::endl;

    while (vidaJogador > 0 && vidaMonstro > 0) {
        std::cout << "Voce: " << vidaJogador << " PV | Monstro: " << vidaMonstro
                  << " PV | [a]tacar [d]efender [c]urar(" << curas << "): " << std::flush;
        char acao = '?';
        if (isAutomatico()) {
            // Estrategia simples: cura se a vida estiver baixa, senao ataca
            acao = (vidaJogador <= 10 && curas > 0) ? 'c' : 'a';
            std::cout << acao << std::endl;
        } else {
            std::string entrada;
            if (!(std::cin >> entrada)) {  // entrada encerrada: sai da luta
                desistiu = true;
                break;
            }
            if (entrada.size() == 1) {
                acao = static_cast<char>(std::tolower(static_cast<unsigned char>(entrada[0])));
            }
        }

        bool defendendo = false;
        if (acao == 'a') {
            int dano = danoJogador(sorteio);
            vidaMonstro -= dano;
            std::cout << "Voce causou " << dano << " de dano." << std::endl;
        } else if (acao == 'd') {
            defendendo = true;
            std::cout << "Voce se defende." << std::endl;
        } else if (acao == 'c') {
            if (curas <= 0) {
                std::cout << "Sem curas restantes." << std::endl;
                continue;  // acao invalida nao gasta o turno
            }
            curas--;
            vidaJogador = std::min(30, vidaJogador + 8);
            std::cout << "Voce se curou." << std::endl;
        } else {
            std::cout << "Acao invalida. Use a, d ou c." << std::endl;
            continue;  // acao invalida nao gasta o turno
        }

        if (vidaMonstro <= 0) {
            break;  // monstro derrotado, nao contra-ataca
        }
        int dano = danoMonstro(sorteio);
        if (defendendo) {
            dano /= 2;
        }
        vidaJogador -= dano;
        std::cout << "O monstro causou " << dano << " de dano." << std::endl;
    }

    _venceu = !desistiu && vidaMonstro <= 0 && vidaJogador > 0;
    std::cout << (_venceu ? "Voce derrotou o monstro!" : "Voce nao venceu desta vez.") << std::endl;
    return true;
}