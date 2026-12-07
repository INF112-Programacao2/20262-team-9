#ifndef CLIQUEBOBO_HPP
#define CLIQUEBOBO_HPP

#include "jogojogavel.hpp"
#include <chrono>

// Jogo "Clique Bobo": dar 10 cliques. As regras servem ao terminal e a janela.
class CliqueBobo : public JogoJogavel {
public:
    static const int META = 10;
    using JogoJogavel::JogoJogavel;
    bool cumpriu(const std::string& objetivo) const override;
    void iniciar();
    void clicar();
    void errar() { ++_erros; }
    int getCliques() const { return _cliques; }

protected:
    bool executarPartida() override;

private:
    int _cliques = 0;
    int _erros = 0;
    double _segundos = 0;
    std::chrono::steady_clock::time_point _inicio;
};

#endif