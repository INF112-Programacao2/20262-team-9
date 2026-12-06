#ifndef ITEM_HPP
#define ITEM_HPP

#include <stdexcept>
#include <string>
#include <vector>
#include "../social/trofeu.hpp"

// Declarações antecipadas
class Desenvolvedor;
class Avaliacao;

/* Classe base abstrata para todos os jogos/mídias cadastrados na loja.
 * Interações no Diagrama:
 * - Classe pai (Herança) de JogoJogavel e JogoMidia.
 * - Relacionada a Desenvolvedor (autor/publicador do item).
 * - Armazena listas de Avaliacao e Trofeu.
 * - Gerenciada pela Loja e pela Biblioteca.
 */
class Item {
protected:
    int idItem;
    Desenvolvedor* dev;
    std::string nome;
    double armazenamento;
    std::string genero;
    double preco;
    int faixaEtaria;
    std::vector<Avaliacao*> avaliacoes;
    bool emprestado;
    std::vector<Trofeu> listaTrofeus;
    std::string descricao;
    std::string imagem;

private:
    static int _proximoId;
    static int atribuirId(int id);

public:
    Item(int id, Desenvolvedor* dev, std::string nome, double armazenamento,
         std::string genero, double preco, int faixaEtaria);
    virtual ~Item();

    // sem cópia, senão as avaliações seriam apagadas duas vezes
    Item(const Item&) = delete;
    Item& operator=(const Item&) = delete;

    static int gerarId();

    // Exibe no terminal/GUI todas as avaliações recebidas pelo item
    void mostrarAvaliacao() const;

    // Adiciona uma nova nota/comentário ao vetor de avaliações
    // O Item passa a ser dono do ponteiro (use new)
    void adicionarAvaliacao(Avaliacao* av);

    // Retorna a nota média baseada nas avaliações recebidas
    double calcularMedia() const;

    void adicionarTrofeu(const Trofeu& trofeu);

    // Método polimórfico abstrato: define como o jogo é inicializado
    virtual bool executar() = 0;

    int getIdItem() const {
        return idItem; 
    }
    Desenvolvedor* getDev() const {
        return dev;
    }
    const std::vector<Avaliacao*>& getAvaliacoes() const {
        return avaliacoes;
    }
    const std::vector<Trofeu>& getListaTrofeus() const {
        return listaTrofeus;
    }
    std::string getNome() const {
        return nome; 
    }
    double getArmazenamento() const { 
        return armazenamento; 
    }
    std::string getGenero() const { 
        return genero; 
    }
    double getPreco() const { 
        return preco; 
    }
    int getFaixaEtaria() const { 
        return faixaEtaria; 
    }
    bool isEmprestado() const { 
        return emprestado; 
    }

    void setEmprestado(bool valor) { 
        emprestado = valor; 
    }
    std::string getDescricao() const {
        return descricao;
    }
    // Caminho da imagem a partir da raiz do projeto (ex: assets/jogos/god_of_war.jpg)
    std::string getImagem() const {
        return imagem;
    }
    void setDescricao(const std::string& texto) {
        descricao = texto;
    }
    void setImagem(const std::string& caminho) {
        imagem = caminho;
    }
    void setPreco(double valor) {
        if (!(valor >= 0)) {
            throw std::invalid_argument("O preco nao pode ser negativo.");
        }
        preco = valor;
    }
    void setArmazenamento(double valor) {
        if (!(valor > 0)) {
            throw std::invalid_argument("O tamanho deve ser maior que zero.");
        }
        armazenamento = valor;
    }
};

#endif