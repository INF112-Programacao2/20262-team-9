#ifndef MONSTROBOBO_HPP
#define MONSTROBOBO_HPP

#include "jogojogavel.hpp"
#include <random>

// Jogo "Monstro Bobo": batalha por turnos. Acoes: 'a' atacar, 'd' defender, 'c' curar (2 usos).
class MonstroBobo : public JogoJogavel {
public:
    using JogoJogavel::JogoJogavel;
    bool cumpriu(const std::string& objetivo) const override;
    void iniciar();
    std::string agir(char acao); // joga um turno e devolve o que aconteceu
    bool terminou() const { return _vida <= 0 || _vidaMonstro <= 0; }
    int getVida() const { return _vida; }
    int getVidaMonstro() const { return _vidaMonstro; }
    int getCuras() const { return _curas; }

protected:
    bool executarPartida() override;

private:
    int _vida = 30;
    int _vidaMonstro = 20;
    int _curas = 2;
    int _defesas = 0;
    std::mt19937 _sorteio;
};

#endif
