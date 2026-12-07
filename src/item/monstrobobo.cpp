#include "../../include/item/monstrobobo.hpp"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

void MonstroBobo::iniciar() {
    _venceu = false;
    _vida = 30;
    _vidaMonstro = 20;
    _curas = 2;
    _defesas = 0;
    // Semente fixa no modo automatico: resultado sempre igual
    _sorteio.seed(isAutomatico() ? 42u : std::random_device{}());
}

std::string MonstroBobo::agir(char acao) {
    if (terminou()) return "A luta ja acabou.";
    std::string texto;
    if (acao == 'a') {
        int dano = std::uniform_int_distribution<int>(4, 7)(_sorteio);
        _vidaMonstro -= dano;
        texto = "Voce causou " + std::to_string(dano) + " de dano.";
    } else if (acao == 'd') {
        ++_defesas;
        texto = "Voce se defende.";
    } else if (acao == 'c') {
        if (_curas <= 0) return "Sem curas restantes.";
        --_curas;
        _vida = std::min(30, _vida + 8);
        texto = "Voce se curou.";
    } else {
        return "Acao invalida. Use a, d ou c.";
    }
    if (_vidaMonstro <= 0) {
        _venceu = true;
        return texto + " Voce derrotou o monstro!";
    }
    int dano = std::uniform_int_distribution<int>(3, 6)(_sorteio);
    if (acao == 'd') dano /= 2;
    _vida -= dano;
    texto += " O monstro causou " + std::to_string(dano) + " de dano.";
    if (_vida <= 0) texto += " Voce nao venceu desta vez.";
    return texto;
}

bool MonstroBobo::cumpriu(const std::string& objetivo) const {
    if (!_venceu) return false;
    if (objetivo == "sem_cura") return _curas == 2;
    if (objetivo == "vida_alta") return _vida >= 15;
    if (objetivo == "defensor") return _defesas >= 2;
    return JogoJogavel::cumpriu(objetivo);
}

bool MonstroBobo::executarPartida() {
    iniciar();
    std::cout << "== Monstro Bobo ==\nDerrote o monstro antes que ele derrote voce." << std::endl;
    while (!terminou()) {
        std::cout << "Voce: " << _vida << " PV | Monstro: " << _vidaMonstro
                  << " PV | [a]tacar [d]efender [c]urar(" << _curas << "): " << std::flush;
        char acao = '?';
        if (isAutomatico()) {
            acao = (_vida <= 10 && _curas > 0) ? 'c' : 'a';
            std::cout << acao << std::endl;
        } else {
            std::string entrada;
            if (!(std::cin >> entrada)) break;
            if (entrada.size() == 1) acao = static_cast<char>(std::tolower(static_cast<unsigned char>(entrada[0])));
        }
        std::cout << agir(acao) << std::endl;
    }
    return true;
}
