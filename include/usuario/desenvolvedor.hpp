#ifndef DESENVOLVEDOR_HPP
#define DESENVOLVEDOR_HPP

#include <string>
#include <vector>
#include "usuario.hpp"
#include "../item/item.hpp"

/* Subclasse de Usuario referente a estúdios/criadores de jogos.
- Interações no Diagrama:
- - Herda de Usuario (repassando id, nome, username e senha).
- - Publica e gerencia seus objetos Item na Loja.
 */
class Desenvolvedor : public Usuario {
private:
    std::vector<Item*> _jogosPublicados;

public:
    Desenvolvedor(std::string nome, std::string username, std::string senha);
    ~Desenvolvedor() override;

    // Insere um novo jogo no catálogo público da Loja
    void publicarJogo(Item* jogo);

    // Retira um jogo de circulação do catálogo da Loja
    void removerJogo(Item* jogo);

    // Só alteram jogos publicados por este desenvolvedor (false se não for dele).
    // Lançam invalid_argument para jogo vazio ou valor inválido
    bool alterarPreco(Item* jogo, double novoPreco);
    bool alterarTamanho(Item* jogo, double novoTamanho);

    const std::vector<Item*>& getJogosPublicados() const;

    // ***  POLIMOSFISMO  ***
    void jogar() override;
};

#endif