#ifndef JOGOJOGAVEL_HPP
#define JOGOJOGAVEL_HPP

#include "item.hpp"

/* Subclasse de Item referente a jogos em formato digital executáveis direto do SSD.
 * Interações no Diagrama:
 * - Herda de Item.
 * - Instanciado na Biblioteca e vendido na Loja.
 */
class JogoJogavel : public Item {
public:
    JogoJogavel(int id, Desenvolvedor* dev, std::string nome, double armazenamento,
                std::string genero, double preco, int faixaEtaria);
    ~JogoJogavel() override = default;

    // Executa o fluxo comum antes da lógica específica de cada jogo.
    bool executar() final override;
    //Verdadeiro se o jogador venceu a ultima partida, so entao ganha trofeu
    bool venceuUltimaPartida() const;
    // Diz se a ultima partida cumpriu o objetivo de um trofeu
    virtual bool cumpriu(const std::string& objetivo) const { return _venceu && objetivo == "vencer"; }
    //Modo automatico: o jogo se joga sozinho, sem ler o teclado (headless)
    static void setModoAutomatico(bool ligado);
    static bool isAutomatico();

protected:
    virtual bool executarPartida();
    bool _venceu = false; // resultado da ultima partida
    static bool _automatico; // compartilhado por todos os jogos
};

#endif