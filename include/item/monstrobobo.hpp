#ifndef MONSTROBOBO_HPP
#define MONSTROBOBO_HPP

#include "jogojogavel.hpp"

// Jogo "Monstro Bobo": batalha por turnos contra um monstro.
// Acoes: atacar, defender (reduz o proximo dano pela metade) e curar (2 usos).
class MonstroBobo : public JogoJogavel {
public:
    using JogoJogavel::JogoJogavel;  // reaproveita o construtor da classe base
    bool executar() override;
};

#endif