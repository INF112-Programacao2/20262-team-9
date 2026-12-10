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
#include "loja.hpp"
#include "repositorio.hpp"
#include "executorHeadless.hpp"
#include "menus/menus.hpp"
#include "menus/interfaceGrafica.hpp"
#include <vector>

//carrega os usuarios do arquivo de texto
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
        // Arquivos salvos no Windows (CRLF) deixam um '\r' no fim da linha ao rodar no Linux
        if (!linha.empty() && linha.back() == '\r')
        {
            linha.pop_back();
        }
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

//login, modifica a variavel passada como referencia para apontar pra usuario logado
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

    //find procura o caractere ; e o npos e o retorno quando nao encontrou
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

    std::cout << "Conta criada com sucesso." << std::endl;
    usuarios.push_back(std::move(novoUsuario));
}

// Grava jogos, jogadores e biblioteca em arquivo; avisa se algo falhar
void salvarDados(ContextoMenus& ctx)
{
    if (!ctx.repositorio.salvar(ctx.usuarios, ctx.loja) || !ctx.repositorio.salvarEmprestimos(ctx.emprestimos))
    {
        std::cerr << "Aviso: nao foi possivel salvar todos os dados." << std::endl;
    }
}

// Menu principal do modo terminal: login/cadastro e, depois, os menus de cada tipo de usuario
void modoTerminal(ContextoMenus& ctx)
{
    Usuario* usuarioLogado = nullptr;

    while (true)
    {
        int opc = 0;
        const bool usuarioEstaLogado = usuarioLogado != nullptr && usuarioLogado->isLogado();

        if (usuarioEstaLogado)
        {
            const bool ehJogador = usuarioLogado->getTipoUsuario() == TipoUsuario::Jogador;

            std::cout << "===== SESSAO INICIADA =====" << std::endl;
            std::cout << "Logado como " << usuarioLogado->getNome()
                      << " (@" << usuarioLogado->getUsername() << ")" << std::endl;

            if (ehJogador)
            {
                std::cout << "1. Loja\n"
                             "2. Biblioteca\n"
                             "3. Jogar\n"
                             "4. Amigos e emprestimos\n"
                             "5. Trofeus\n"
                             "6. Recomendacoes\n"
                             "7. Saldo e pagamentos\n"
                             "8. Personalizacao e configuracoes\n"
                             "9. Sair da conta\n"
                             "0. Voltar ao menu principal"
                          << std::endl;
            }
            else
            {
                std::cout << "1. Cadastrar/publicar jogo\n"
                             "2. Gerenciar jogos publicados\n"
                             "3. Avaliacoes dos jogos\n"
                             "4. Perfil e personalizacao\n"
                             "5. Sair da conta\n"
                             "0. Voltar ao menu principal"
                          << std::endl;
            }

            if (!(std::cin >> opc))
            {
                if (std::cin.eof())
                {
                    // entrada encerrada (ex.: redirecionada): salva e sai, senao o laco nunca termina
                    usuarioLogado->logout();
                    salvarDados(ctx);
                    return;
                }
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cerr << "Opcao invalida." << std::endl;
                continue;
            }

            if (ehJogador)
            {
                // dynamic_cast seguro: o tipo ja foi checado acima
                Jogador& jogador = *dynamic_cast<Jogador*>(usuarioLogado);
                try
                {
                    switch (opc)
                    {
                    case 0:
                        usuarioLogado->logout();
                        salvarDados(ctx);
                        return;
                    case 1:
                        menuLoja(jogador, ctx);
                        break;
                    case 2:
                        menuBiblioteca(jogador, ctx);
                        break;
                    case 3:
                        menuJogar(jogador, ctx);
                        break;
                    case 4:
                        menuAmigos(jogador, ctx);
                        break;
                    case 5:
                        menuTrofeus(jogador, ctx);
                        break;
                    case 6:
                        menuRecomendacoes(jogador, ctx);
                        break;
                    case 7:
                        menuSaldo(jogador);
                        break;
                    case 8:
                        menuPersonalizacao(jogador);
                        break;
                    case 9:
                        usuarioLogado->logout();
                        usuarioLogado = nullptr;
                        salvarDados(ctx);
                        std::cout << "Logout realizado." << std::endl;
                        break;
                    default:
                        std::cerr << "Opcao invalida." << std::endl;
                    }
                }
                catch (const ExcecaoConsole& e)
                {
                    std::cerr << "Erro: " << e.what() << std::endl;
                }
                catch (const std::exception& e)
                {
                    std::cerr << "Erro inesperado: " << e.what() << std::endl;
                }
            }
            else
            {
                Desenvolvedor& dev = *dynamic_cast<Desenvolvedor*>(usuarioLogado);
                try
                {
                    switch (opc)
                    {
                    case 0:
                        usuarioLogado->logout();
                        salvarDados(ctx);
                        return;
                    case 1:
                        menuCadastrarJogo(dev, ctx);
                        break;
                    case 2:
                        menuGerenciarJogos(dev);
                        break;
                    case 3:
                        menuAvaliacoes(dev);
                        break;
                    case 4:
                        menuPersonalizacao(dev);
                        break;
                    case 5:
                        usuarioLogado->logout();
                        usuarioLogado = nullptr;
                        salvarDados(ctx);
                        std::cout << "Logout realizado." << std::endl;
                        break;
                    default:
                        std::cerr << "Opcao invalida." << std::endl;
                    }
                }
                catch (const ExcecaoConsole& e)
                {
                    std::cerr << "Erro: " << e.what() << std::endl;
                }
                catch (const std::exception& e)
                {
                    std::cerr << "Erro inesperado: " << e.what() << std::endl;
                }
            }
        }
        else
        {
            std::cout << "===== BEM VINDO AO CONSOLE! =====" << std::endl;
            std::cout << "1. Logar\n2. Criar Conta\n0. Voltar" << std::endl;

            if (!(std::cin >> opc))
            {
                if (std::cin.eof())
                {
                    return;
                }
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cerr << "Opcao invalida." << std::endl;
                continue;
            }

            switch (opc)
            {
            case 1:
                realizarLogin(ctx.usuarios, usuarioLogado);
                break;
            case 2:
                criarConta(ctx.usuarios);
                break;
            case 0:
                return;
            default:
                std::cerr << "Opcao invalida." << std::endl;
            }
        }
    }
}

int main(int argc, char *argv[])
{
    // Dados compartilhados pelos dois modos de operacao
    std::vector<std::unique_ptr<Usuario>> usuarios = carregarUsuarios();
    Loja loja;
    Repositorio repositorio;

    try
    {
        // Le jogos.txt e jogadores.txt (se existirem); deve vir depois de carregar os usuarios
        repositorio.carregar(usuarios, loja);
    }
    catch (const std::exception &e)
    {
        std::cerr << "Erro ao carregar os dados: " << e.what() << std::endl;
        return 1;
    }

    // Modo headless: ./executavel entrada.txt saida.txt [--sem-salvar]
    // Por padrao o estado final do lote e gravado nos arquivos de persistencia;
    // com --sem-salvar o lote roda sem alterar nenhum arquivo.
    if (argc == 3 || (argc == 4 && std::string(argv[3]) == "--sem-salvar"))
    {
        try
        {
            ExecutorLote executor(usuarios, loja, repositorio);
            executor.setPersistir(argc == 3);
            return executor.executar(argv[1], argv[2]);
        }
        catch (const std::exception &e)
        {
            std::cerr << "Erro: " << e.what() << std::endl;
            return 1;
        }
    }

    // Modo interativo
    ContextoMenus ctx{usuarios, loja, repositorio, {}};
    repositorio.carregarEmprestimos(usuarios, loja, ctx.emprestimos);

    while (true)
    {
        int opc = 0;
        std::cout << "===== ESCOLHA O MODO DE VISUALIZACAO =====" << std::endl;
        std::cout << "1. Modo UI" << std::endl;
        std::cout << "2. Modo terminal" << std::endl;
        std::cout << "0. Sair" << std::endl;

        if (!(std::cin >> opc))
        {
            if (std::cin.eof())
            {
                return 0;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cerr << "Opcao invalida." << std::endl;
            continue;
        }

        try
        {
            switch (opc)
            {
            case 1:
                modoGrafico(ctx);
                break;
            case 2:
                modoTerminal(ctx);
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

    return 0;
}
