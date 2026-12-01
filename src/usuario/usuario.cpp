#include <string>
#include <stdexcept>
#include "../../include/usuario/usuario.hpp"

int Usuario::_proximoId = 1;

Usuario::Usuario(std::string nome, std::string username, std::string senha, TipoUsuario tipoUsuario)
    : _idUsuario(_proximoId),
      _nome(nome),
      _username(username),
      _senha(senha),
      _logado(false),
      _tema(),
      _tipoUsuario(tipoUsuario) {
    if ( nome.empty() || username.empty() || senha.empty()) {
        throw std::invalid_argument("Dados invalidos para criacao do usuario.");
    }

    if (_idUsuario >= _proximoId) {
        _proximoId = _idUsuario + 1;
    }
}

Usuario::~Usuario() {}

int Usuario::gerarId() {
    return _proximoId++;
}

// Inicializa as estruturas do perfil no sistema
void Usuario::criarPerfil() {
    if (_idUsuario <= 0 || _nome.empty() || _username.empty() || _senha.empty()) {
        throw std::invalid_argument("Nao e possivel criar perfil com credenciais invalidas ou vazias.");
    }
    _logado = false;
    _tema = Tema();
}

// Atualiza o nome de exibição do usuário
void Usuario::alterarNome(const std::string& novoNome) {
    if (_idUsuario <= 0) {
        throw std::runtime_error("Perfil inexistente ou excluido.");
    }
    if (novoNome.empty()) {
        throw std::invalid_argument("O novo nome nao pode ser vazio.");
    }
    _nome = novoNome;
}

// Atualiza o identificador único de login (@username)
void Usuario::alterarUsername(const std::string& novoUsername) {
    if (_idUsuario <= 0) {
        throw std::runtime_error("Perfil inexistente ou excluido.");
    }
    if (novoUsername.empty()) {
        throw std::invalid_argument("O novo username nao pode ser vazio.");
    }
    _username = novoUsername;
}

// Atualiza a senha mediante validação da senha atual
bool Usuario::alterarSenha(const std::string& senhaAtual, const std::string& novaSenha) {
    if (_idUsuario <= 0 || _senha.empty()) {
        return false;
    }
    if (novaSenha.empty()) {
        throw std::invalid_argument("A nova senha nao pode ser vazia.");
    }
    if (_senha == senhaAtual) {
        _senha = novaSenha;
        return true;
    }
    return false;
}

// Remove as credenciais e dados do usuário
void Usuario::excluirPerfil() {
    _idUsuario = -1;
    _nome.clear();
    _username.clear();
    _senha.clear();
    _logado = false;
    _tema = Tema();
}

// Autentica o usuário validando a senha fornecida
bool Usuario::login(const std::string& senhaDigitada) {
    if (_idUsuario <= 0 || _username.empty() || _senha.empty()) {
        return false;
    }
    if (_senha == senhaDigitada) {
        _logado = true;
        return true;
    }
    return false;
}

// Encerra a sessão ativa do usuário
void Usuario::logout() {
    _logado = false;
}

int Usuario::getIdUsuario() const {
    return _idUsuario;
}

std::string Usuario::getNome() const {
    return _nome;
}

std::string Usuario::getUsername() const {
    return _username;
}

bool Usuario::isLogado() const {
    return _logado;
}

TipoUsuario Usuario::getTipoUsuario() const {
    return _tipoUsuario;
}

// Retorna referência ao Tema para permitir customização direta
const Tema& Usuario::getTema() const {
    return _tema;
}
Tema& Usuario::getTema() {
    return _tema;
}