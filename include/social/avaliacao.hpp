#ifndef AVALIACAO_HPP
#define AVALIACAO_HPP

#include <string>

// Declaração antecipada para evitar inclusão circular
class Jogador;

/* Registra a nota e o comentário atribuídos por um Jogador a um Item.
 * 
 * Interações no Diagrama:
 * - Associação com Jogador (autor da avaliação).
 * - Composição/Agregação 0..* pertencente a um Item.
 */
class Avaliacao {
private:
    int _idAvaliacao;
    int _nota;
    std::string _comentario;
    Jogador* _autor;
    static int _proximoId;

public:
    Avaliacao(int nota, std::string comentario, Jogador* autor);
    ~Avaliacao();

    static int gerarId();
    int getIdAvaliacao() const;
    int getNota() const;

    std::string getComentario() const;
    
    Jogador* getAutor() const;

    // Edicao da propria avaliacao (nota de 1 a 5, comentario nao vazio)
    void setNota(int nota);
    void setComentario(const std::string& comentario);
};

#endif