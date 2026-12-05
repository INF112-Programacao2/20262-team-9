#ifndef CARTAO_HPP
#define CARTAO_HPP

#include <string>

/* Modela os dados de um cartão de crédito cadastrado para pagamentos. 
 * Interações no Diagrama:
 * - Associação 0..* com Jogador (um Jogador pode possuir vários cartões).
 */
class Cartao {
private:
    int _idCartao;
    std::string _numero;
    std::string _titular;
    static int _proximoId;

public:
    Cartao(std::string numero, std::string titular);
    ~Cartao();

    static int gerarId();
    int getIdCartao() const;
    std::string getNumero() const;
    std::string getTitular() const;
};

#endif