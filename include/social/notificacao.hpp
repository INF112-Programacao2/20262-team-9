#ifndef NOTIFICACAO_HPP
#define NOTIFICACAO_HPP

#include <string>
#include <ctime>

/* Armazena mensagens do sistema, convites de amizade e conquistas.
 * Interações no Diagrama:
 * - Associação 0..* com a caixa de notificações do Jogador.
 */
class Notificacao {
private:
    int _idNotificacao;
    std::string _mensagem;
    std::tm _dataHora;
    bool _lida;
    static int _proximoId;

public:
    Notificacao(std::string mensagem);
    ~Notificacao();

    static int gerarId();
    int getIdNotificacao() const;

    // Altera o estado da notificação para visualizada
    void marcarComoLida();

    std::string getMensagem() const;

    bool isLida() const;
};

#endif