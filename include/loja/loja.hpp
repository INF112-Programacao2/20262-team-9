#ifndef LOJA_HPP
#define LOJA_HPP

#include <vector>
#include <string>
#include "item.hpp"

class Jogador; 
/* Cataloga todos os jogos disponíveis para compra e busca. 
 * Interações no Diagrama:
 * - Mantém a coleção principal de ponteiros para Item do sistema.
 * - Consultada por Jogador e atualizada por Desenvolvedor.
 */
class Loja {
private:
    int _idLoja;
    std::vector<Item*> _catalogo;
    static int _proximoId;

    static int atribuirId(int id);

public:
    Loja(int id = 0);
    ~Loja();

    static int gerarId();
    int getIdLoja() const;

    // Imprime/lista todos os itens cadastrados no catálogo
    void listarJogos() const;

    // Retorna uma lista de jogos filtrados por categoria (RPG, Ação, etc.)
    std::vector<Item*> filtrarGenero(const std::string& genero) const;

    // Realiza busca de um jogo por nome aproximado
    Item* buscarJogo(const std::string& nome) const;
    
    // Realiza busca de um jogo por ID
    Item* buscarJogo(int id) const;

    // Gera lista de sugestões baseada nos gêneros favoritos do Jogador
    std::vector<Item*> recomendar(const Jogador* jogador) const;

    void adicionarAoCatalogo(Item* jogo);
    const std::vector<Item*>& getCatalogo() const;
};

#endif