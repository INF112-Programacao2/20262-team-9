#ifndef USUARIO_HPP
#define USUARIO_HPP

#include <string>
#include "tema.hpp"

enum class TipoUsuario {
    Jogador,
    Desenvolvedor
};

/* Classe base abstrata que representa qualquer conta cadastrada no console. 
 * Interações no Diagrama:
 * - Classe pai (Herança) de Jogador e Desenvolvedor.
 * - Possui 1 objeto Tema via composição.
 */
class Usuario {
protected:
    int _idUsuario;
    std::string _nome;
    std::string _username;
    std::string _senha;
    bool _logado;
    Tema _tema;
    TipoUsuario _tipoUsuario;

private:
    static int _proximoId;

public:
    Usuario(std::string nome, std::string username, std::string senha, TipoUsuario tipoUsuario);
    virtual ~Usuario();

    static int gerarId();

    // Inicializa as estruturas do perfil no sistema
    void criarPerfil();

    // Atualiza o nome de exibição do usuário
    void alterarNome(const std::string& novoNome);

    // Atualiza o identificador único de login (@username)
    void alterarUsername(const std::string& novoUsername);

    // Atualiza a senha mediante validação da senha atual
    bool alterarSenha(const std::string& senhaAtual, const std::string& novaSenha);

    // Remove as credenciais e dados do usuário
    void excluirPerfil();

    // Autentica o usuário validando a senha fornecida
    bool login(const std::string& senhaDigitada);

    // Encerra a sessão ativa do usuário
    void logout();

    // Método virtual de execução padrão para o perfil
    // POLIMOSFISMO
    // POLIMOSFISMO
    // POLIMOSFISMO
    // POLIMOSFISMO
    virtual void jogar() = 0;

    int getIdUsuario() const;
    std::string getNome() const;
    std::string getUsername() const;
    bool isLogado() const;
    TipoUsuario getTipoUsuario() const;

    // Retorna referência ao Tema para permitir customização direta
    const Tema& getTema() const;
    Tema& getTema();
};

#endif