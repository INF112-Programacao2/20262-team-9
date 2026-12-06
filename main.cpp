// #include <SFML/Graphics.hpp>
#include <fstream>
#include <iostream>
#include <limits>
#include <thread>
#include <memory>
#include <sstream>
#include <string>
#include "usuario.hpp"
#include "jogador.hpp"
#include "desenvolvedor.hpp"
#include "excecoes.hpp"
#include <vector>

std::vector<std::unique_ptr<Usuario>> carregarUsuarios()
{
    std::vector<std::unique_ptr<Usuario>> usuarios;
    std::ifstream fin("arquivosInformacoes/usuarios.txt");
    if (!fin.is_open())
    {
        std::cerr << "Nao foi possivel abrir arquivosInformacoes/usuarios.txt" << std::endl;
        return usuarios;
    }

    std::string linha;
    while (std::getline(fin, linha))
    {
        if (linha.empty() || linha[0] == '#')
        {
            continue;
        }

        std::stringstream campos(linha);
        std::string id;
        std::string tipo;
        std::string nome;
        std::string username;
        std::string senha;

        if (!std::getline(campos, id, ';') ||
            !std::getline(campos, tipo, ';') ||
            !std::getline(campos, nome, ';') ||
            !std::getline(campos, username, ';') ||
            !std::getline(campos, senha, ';') ||
            id.empty())
        {
            std::cerr << "Registro invalido em arquivosInformacoes/usuarios.txt." << std::endl;
            continue;
        }

        if (tipo == "Jogador")
        {
            usuarios.push_back(std::make_unique<Jogador>(nome, username, senha));
        }
        else if (tipo == "Desenvolvedor")
        {
            usuarios.push_back(std::make_unique<Desenvolvedor>(nome, username, senha));
        }
        else
        {
            std::cerr << "Tipo de usuario desconhecido: " << tipo << std::endl;
        }
    }

    return usuarios;
}

void realizarLogin(const std::vector<std::unique_ptr<Usuario>>& usuarios,
                   Usuario*& usuarioLogado)
{
    std::string username;
    std::string senha;
    std::cout << "Username: ";
    std::cin >> username;
    std::cout << "Senha: ";
    std::cin >> senha;

    for (const auto& usuario : usuarios)
    {
        if (usuario->getUsername() == username)
        {
            if (usuario->login(senha) && usuario->isLogado())
            {
                usuarioLogado = usuario.get();
                std::cout << "Login realizado. Bem-vindo, "
                          << usuarioLogado->getNome() << "!" << std::endl;
            }
            else
            {
                std::cerr << "Senha incorreta." << std::endl;
            }
            return;
        }
    }

    std::cerr << "Usuario nao encontrado." << std::endl;
}

void criarConta(std::vector<std::unique_ptr<Usuario>>& usuarios)
{
    int tipo = 0;
    std::cout << "1. Jogador\n2. Desenvolvedor\nTipo de conta: ";
    if (!(std::cin >> tipo) || (tipo != 1 && tipo != 2))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cerr << "Tipo de conta invalido." << std::endl;
        return;
    }

    std::string nome;
    std::string username;
    std::string senha;
    std::cout << "Nome: ";
    std::getline(std::cin >> std::ws, nome);
    std::cout << "Username: ";
    std::cin >> username;
    std::cout << "Senha: ";
    std::cin >> senha;

    if (nome.find(';') != std::string::npos ||
        username.find(';') != std::string::npos ||
        senha.find(';') != std::string::npos)
    {
        std::cerr << "Os campos nao podem conter ponto e virgula." << std::endl;
        return;
    }

    for (const auto& usuario : usuarios)
    {
        if (usuario->getUsername() == username)
        {
            std::cerr << "Esse username ja esta cadastrado." << std::endl;
            return;
        }
    }

    std::unique_ptr<Usuario> novoUsuario;
    if (tipo == 1)
    {
        novoUsuario = std::make_unique<Jogador>(nome, username, senha);
    }
    else
    {
        novoUsuario = std::make_unique<Desenvolvedor>(nome, username, senha);
    }

    std::ofstream arquivo("arquivosInformacoes/usuarios.txt", std::ios::app);
    if (!arquivo.is_open())
    {
        std::cerr << "Nao foi possivel salvar a conta." << std::endl;
        return;
    }

    const std::string tipoTexto = tipo == 1 ? "Jogador" : "Desenvolvedor";
    arquivo << '\n' << novoUsuario->getIdUsuario() << ';' << tipoTexto << ';'
            << nome << ';' << username << ';' << senha << '\n';
    arquivo.flush();
    if (!arquivo)
    {
        std::cerr << "Falha ao gravar os dados da conta." << std::endl;
        return;
    }

    std::cout << "Conta criada com sucesso. ID: "
              << novoUsuario->getIdUsuario() << std::endl;
    usuarios.push_back(std::move(novoUsuario));
}

void modoTerminal()
{
    std::vector<std::unique_ptr<Usuario>> usuarios = carregarUsuarios();
    Usuario* usuarioLogado = nullptr;

    while (true)
    {
        int opc = 0;
        if (usuarioLogado != nullptr && usuarioLogado->isLogado())
        {
            std::cout << "===== SESSAO INICIADA =====" << std::endl;
            std::cout << "Logado como " << usuarioLogado->getNome()
                      << " (@" << usuarioLogado->getUsername() << ")" << std::endl;
            std::cout << "1. Deslogar\n0. Voltar" << std::endl;
        }
        else
        {
            std::cout << "===== BEM VINDO AO CONSOLE! =====" << std::endl;
            std::cout << "1. Logar\n2. Criar Conta\n0. Voltar" << std::endl;
        }

        std::cin >> opc;

        if (usuarioLogado != nullptr && usuarioLogado->isLogado())
        {
            if (opc == 1)
            {
                usuarioLogado->logout();
                usuarioLogado = nullptr;
                std::cout << "Logout realizado." << std::endl;
            }
            else if (opc == 0)
            {
                usuarioLogado->logout();
                return;
            }
            else
            {
                std::cerr << "Opcao invalida." << std::endl;
            }
            continue;
        }

        switch (opc)
        {
        case 1:
            realizarLogin(usuarios, usuarioLogado);
            break;
        case 2:
            criarConta(usuarios);
            break;
        case 0:
            return;
        default:
            std::cerr << "Opcao invalida." << std::endl;
        }
    }
}

void modoGrafico() {}

int main(int argc, char *argv[])
{
    //std::vector<Usuario> usuarios;
    if (argc == 3)
    {
        // modo headless
    }
    else
    {
        while (true)
        {
            int opc = 0;
            std::cout << "===== ESCOLHA O MODO DE VISUALIZACAO =====" << std::endl;
            std::cout << "1. Modo UI" << std::endl;
            std::cout << "2. Modo terminal" << std::endl;
            std::cout << "0. Sair" << std::endl;

            std::cin >> opc;

            try
            {
                switch (opc)
                {
                case 1:
                    modoGrafico();
                    break;
                case 2:
                    modoTerminal();
                    break;
                case 0:
                    return 0;
                default:
                    throw std::invalid_argument("Opcao invalida.");
                }
            }
            catch (const std::invalid_argument &e)
            {
                std::cerr << e.what() << std::endl;
            }
            // Excecoes proprias (SaldoInsuficiente, MemoriaCheia...) herdam de ExcecaoConsole
            catch (const ExcecaoConsole &e)
            {
                std::cerr << "Erro: " << e.what() << std::endl;
            }
            // Rede de seguranca: qualquer outra excecao padrao tambem nao derruba o programa
            catch (const std::exception &e)
            {
                std::cerr << "Erro inesperado: " << e.what() << std::endl;
            }
        }
    }

    return 0;
}
