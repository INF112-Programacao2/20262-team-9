#ifndef BIBLIOTECA_HPP
#define BIBLIOTECA_HPP

#include <string>
#include <vector>
#include "item.hpp"

class Item;

/*
 * Gerencia o acervo pessoal do Jogador, separando jogos comprados e instalados.
 * 
 * Interações no Diagrama:
 * - Pertence a 1 Jogador (Composição/Agregação forte).
 * - Armazena ponteiros para objetos do tipo Item.
 */
class Biblioteca {
private:
    int _idBiblioteca;
    std::vector<Item*> _jogosAdquiridos;
    std::vector<Item*> _jogosInstalados;
    std::vector<Item*> _jogosCedidos;
    std::vector<Item*> _jogosRecebidos;
    std::string _ultimoErro;
    static int _proximoId;

    static int atribuirId(int id);
    bool falhar(const std::string& motivo);

public:
    static constexpr double CAPACIDADE_GB = 500.0;

    Biblioteca(int id = 0);
    ~Biblioteca();

    static int gerarId();

    // Aloca o jogo no espaço de armazenamento (SSD do console)
    bool instalar(Item* jogo);

    // Libera o espaço do jogo no SSD sem removê-lo dos jogos adquiridos
    bool desinstalar(Item* jogo);

    int getIdBiblioteca() const;
    const std::vector<Item*>& getJogosAdquiridos() const;
    const std::vector<Item*>& getJogosInstalados() const;
    void adicionarJogo(Item* jogo);
    void adicionarAvaliacaoJogo(Item* jogo, Avaliacao* avaliacao);

    bool possui(const Item* jogo) const;

    // Empréstimo: o dono cede o jogo, o receptor recebe
    bool ceder(Item* jogo);
    void retomar(Item* jogo);
    bool receberEmprestado(Item* jogo);
    bool removerJogo(Item* jogo);
    bool estaCedido(const Item* jogo) const;
    bool foiRecebido(const Item* jogo) const;

    // Motivo da última falha de instalar, desinstalar, ceder ou receberEmprestado
    const std::string& getUltimoErro() const;
    double getEspacoUsado() const;
    double getEspacoLivre() const;
};

#endif