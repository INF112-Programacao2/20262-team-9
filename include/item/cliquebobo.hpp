#ifndef CLIQUEBOBO_HPP
#define CLIQUEBOBO_HPP

#include "jogojogavel.hpp"

// Jogo "Clique Bobo": o jogador precisa dar 10 cliques para vencer.
// Herda de JogoJogavel e sobrescreve executar()
class CliqueBobo : public JogoJogavel {
public:
    using JogoJogavel::JogoJogavel;  // reaproveita o construtor da classe base
    bool executar() override;
};

#endif
