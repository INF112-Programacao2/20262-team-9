#include "../../include/social/avaliacao.hpp"
#include <stdexcept>
#include <string>
#include <vector>

int Avaliacao::_proximoId = 1;

Avaliacao::Avaliacao(int nota, std::string comentario, Jogador* autor)
    :_idAvaliacao(gerarId()), _nota(nota), _comentario(comentario), _autor(autor){}

int Avaliacao::gerarId() {
    return _proximoId++;
}

int Avaliacao::getIdAvaliacao() const {
    return _idAvaliacao;
}

Avaliacao::~Avaliacao(){}

// Retorna a nota atribuída.
int Avaliacao::getNota() const{
    return _nota;
}

// Retorna o comentário da avaliação.
std::string Avaliacao::getComentario() const{
    return _comentario;
}

// Retorna o jogador que escreveu a avaliação.
Jogador* Avaliacao::getAutor() const{
    return _autor;
}

// Altera a nota (1 a 5).
void Avaliacao::setNota(int nota) {
    if (nota < 1 || nota > 5) {
        throw std::invalid_argument("A nota deve estar entre 1 e 5.");
    }
    _nota = nota;
}

// Altera o comentario (nao pode ficar vazio).
void Avaliacao::setComentario(const std::string& comentario) {
    if (comentario.empty()) {
        throw std::invalid_argument("O comentario nao pode estar vazio.");
    }
    _comentario = comentario;
}
