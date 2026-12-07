#include "../../include/item/cliquebobo.hpp"
#include <iostream>
#include <string>

void CliqueBobo::iniciar() {
    _venceu = false;
    _cliques = _erros = 0;
    _segundos = 0;
}

void CliqueBobo::clicar() {
    if (_venceu) return;
    // O cronometro comeca no primeiro clique
    if (_cliques == 0) _inicio = std::chrono::steady_clock::now();
    if (++_cliques >= META) {
        _segundos = std::chrono::duration<double>(std::chrono::steady_clock::now() - _inicio).count();
        _venceu = true;
    }
}

bool CliqueBobo::cumpriu(const std::string& objetivo) const {
    if (!_venceu) return false;
    if (objetivo == "rapido") return _segundos <= 5.0;
    if (objetivo == "sem_erro") return _erros == 0;
    return JogoJogavel::cumpriu(objetivo);
}

bool CliqueBobo::executarPartida() {
    iniciar();
    std::cout << "== Clique Bobo ==\nMeta: " << META
              << " cliques. Digite 'c' para clicar ou 's' para sair." << std::endl;
    if (isAutomatico()) {
        while (!_venceu) clicar();
        std::cout << "(simulacao) " << _cliques << " cliques dados." << std::endl;
    } else {
        std::string acao;
        while (!_venceu) {
            std::cout << "Cliques: " << _cliques << "/" << META << " > " << std::flush;
            if (!(std::cin >> acao) || acao == "s" || acao == "S") break;
            if (acao == "c" || acao == "C") {
                clicar();
            } else {
                errar();
                std::cout << "Use 'c' para clicar ou 's' para sair." << std::endl;
            }
        }
    }
    std::cout << (_venceu ? "Voce venceu o Clique Bobo!" : "Partida encerrada sem vencer.") << std::endl;
    return true;
}
