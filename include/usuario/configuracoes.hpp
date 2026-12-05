#ifndef CONFIGURACOES_HPP
#define CONFIGURACOES_HPP

/* Gerencia as preferências de sistema do perfil (ex: exibição de alertas).
 * Interações no Diagrama:
 * - Composição 1:1 mantida dentro da classe Jogador.
 */
class Configuracoes {
private:
    int _idConfiguracoes;
    bool _notificacoes;
    static int _proximoId;

public:
    Configuracoes();
    ~Configuracoes();

    static int gerarId();
    int getIdConfiguracoes() const;

    // Habilita a exibição de pop-ups e alertas no console
    void ativarNotif();

    // Silencia os alertas durante o uso
    void desativarNotif();

    bool getNotificacoes() const;
};

#endif