#include "../../include/persistencia/executorHeadless.hpp"
#include "../../include/loja/excecoes.hpp"
#include "../../include/item/item.hpp"
#include "../../include/social/avaliacao.hpp"
#include "../../include/social/pedidoAmizade.hpp"
#include "../../include/usuario/desenvolvedor.hpp"
#include "../../include/usuario/jogador.hpp"
#include "../../include/item/jogojogavel.hpp"
#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <cmath>


// Funcoes auxiliares locais que so existem neste arquivo

// Troca '_' por espaco, caso nomes e comentarios sao escritos com '_' no arquivo de entrada
static std::string comEspacos(std::string texto) {
    std::replace(texto.begin(), texto.end(), '_', ' ');
    return texto;
}

// Converte o texto para maiusculas ja que os comandos nao diferenciam maiusculas de minusculas
static std::string maiusculas(std::string texto) {
    for (char& c : texto) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return texto;
}

// Remove espacos e quebras de linha das pontas do texto
static std::string aparar(const std::string& texto) {
    std::size_t ini = texto.find_first_not_of(" \t\r\n");
    if (ini == std::string::npos) {
        return "";
    }
    std::size_t fim = texto.find_last_not_of(" \t\r\n");
    return texto.substr(ini, fim - ini + 1);
}

// Converte texto para numero decimal; lanca excecao se nao for um numero valido
static double lerDouble(const std::string& texto, const std::string& campo) {
    try {
        std::size_t usados = 0;
        double valor = std::stod(texto, &usados);
        if (usados != texto.size()) {
            throw std::invalid_argument("");
        }
        return valor;
    } catch (const std::exception&) {
        throw std::invalid_argument("Valor invalido para " + campo + ": '" + texto + "'.");
    }
}

// Converte texto para numero inteiro; lanca excecao se nao for um inteiro valido
static int lerInt(const std::string& texto, const std::string& campo) {
    try {
        std::size_t usados = 0;
        int valor = std::stoi(texto, &usados);
        if (usados != texto.size()) {
            throw std::invalid_argument("");
        }
        return valor;
    } catch (const std::exception&) {
        throw std::invalid_argument("Valor invalido para " + campo + ": '" + texto + "'.");
    }
}

// Redireciona o std::cout para um buffer enquanto o objeto existir.
// Serve para capturar o que um jogo imprime e colocar no arquivo de saida.
class CapturaCout {
private:
    std::ostringstream _buffer;
    std::streambuf* _original;
public:
    CapturaCout() : _original(std::cout.rdbuf(_buffer.rdbuf())) {}
    ~CapturaCout() { std::cout.rdbuf(_original); }  // restaura o cout mesmo se houver excecao
    std::string texto() const { return aparar(_buffer.str()); }
};

// Construtor, monta a tabela de comandos
ExecutorLote::ExecutorLote(std::vector<std::unique_ptr<Usuario>>& usuarios, Loja& loja, Repositorio& repositorio)
    : _usuarios(usuarios), _loja(loja), _repositorio(repositorio) {
    _comandos["CRIAR_JOGADOR"]     = &ExecutorLote::criarJogador;
    _comandos["CRIAR_DEV"]         = &ExecutorLote::criarDesenvolvedor;
    _comandos["ADD_SALDO"]         = &ExecutorLote::adicionarSaldo;
    _comandos["CADASTRAR_JOGO"]    = &ExecutorLote::cadastrarJogo;
    _comandos["COMPRAR"]           = &ExecutorLote::comprar;
    _comandos["INSTALAR"]          = &ExecutorLote::instalar;
    _comandos["DESINSTALAR"]       = &ExecutorLote::desinstalar;
    _comandos["JOGAR"]             = &ExecutorLote::jogar;
    _comandos["AVALIAR"]           = &ExecutorLote::avaliar;
    _comandos["SOLICITAR_AMIZADE"] = &ExecutorLote::solicitarAmizade;
    _comandos["ACEITAR_AMIZADE"]   = &ExecutorLote::aceitarAmizade;
    _comandos["EMPRESTAR"]         = &ExecutorLote::emprestar;
    _comandos["DEVOLVER"]          = &ExecutorLote::devolver;
    _comandos["LISTAR_LOJA"]       = &ExecutorLote::listarLoja;
    _comandos["RECOMENDAR"]        = &ExecutorLote::recomendar;
    _comandos["SALVAR"]            = &ExecutorLote::salvar;
}

// Buscas e validacoes

bool ExecutorLote::usernameExiste(const std::string& username) const {
    for (const auto& u : _usuarios) {
        if (u->getUsername() == username) {
            return true;
        }
    }
    return false;
}

// Procura um Jogador pelo username, dynamic_cast confirma que e mesmo um Jogador
Jogador* ExecutorLote::buscarJogador(const std::string& username) const {
    for (const auto& u : _usuarios) {
        if (u->getUsername() == username) {
            Jogador* jogador = dynamic_cast<Jogador*>(u.get());
            if (jogador == nullptr) {
                throw std::invalid_argument("'" + username + "' nao e um jogador.");
            }
            return jogador;
        }
    }
    throw std::invalid_argument("Jogador '" + username + "' nao encontrado.");
}

// Procura um Desenvolvedor pelo username
Desenvolvedor* ExecutorLote::buscarDesenvolvedor(const std::string& username) const {
    for (const auto& u : _usuarios) {
        if (u->getUsername() == username) {
            Desenvolvedor* dev = dynamic_cast<Desenvolvedor*>(u.get());
            if (dev == nullptr) {
                throw std::invalid_argument("'" + username + "' nao e um desenvolvedor.");
            }
            return dev;
        }
    }
    throw std::invalid_argument("Desenvolvedor '" + username + "' nao encontrado.");
}

// Procura um jogo na loja: se a referencia for so digitos e o ID, senao e o nome
Item* ExecutorLote::buscarJogo(const std::string& referencia) const {
    Item* jogo = nullptr;
    bool soDigitos = !referencia.empty() &&
        std::all_of(referencia.begin(), referencia.end(),
                    [](char c) { return std::isdigit(static_cast<unsigned char>(c)); });
    if (soDigitos) {
        jogo = _loja.buscarJogo(lerInt(referencia, "id do jogo"));
    } else {
        jogo = _loja.buscarJogo(comEspacos(referencia));
    }
    if (jogo == nullptr) {
        throw std::invalid_argument("Jogo '" + referencia + "' nao encontrado na loja.");
    }
    return jogo;
}

// Garante que o comando recebeu a quantidade certa de argumentos
void ExecutorLote::exigirArgs(const Args& a, std::size_t quantidade, const std::string& uso) const {
    if (a.size() != quantidade + 1) {  // +1 porque a[0] e o nome do comando
        throw std::invalid_argument("Uso: " + uso);
    }
}

// Tratadores dos comandos

// CRIAR_JOGADOR nome username senha
// ';' e o separador dos arquivos de persistencia, entao nao pode aparecer nos dados da conta
static void validarSemSeparador(const std::vector<std::string>& a) {
    for (const std::string& campo : a) {
        if (campo.find(';') != std::string::npos) {
            throw std::invalid_argument("Nao use ponto e virgula (;) nos dados da conta.");
        }
    }
}

std::string ExecutorLote::criarJogador(const Args& a) {
    exigirArgs(a, 3, "CRIAR_JOGADOR nome username senha");
    if (usernameExiste(a[2])) {
        throw std::invalid_argument("O username '" + a[2] + "' ja esta em uso.");
    }
    validarSemSeparador(a);
    _usuarios.push_back(std::make_unique<Jogador>(comEspacos(a[1]), a[2], a[3]));
    _novosUsuarios.push_back({_usuarios.back()->getIdUsuario(), "Jogador", comEspacos(a[1]), a[2], a[3]});
    return "jogador '" + a[2] + "' criado";
}

// CRIAR_DEV nome username senha
std::string ExecutorLote::criarDesenvolvedor(const Args& a) {
    exigirArgs(a, 3, "CRIAR_DEV nome username senha");
    if (usernameExiste(a[2])) {
        throw std::invalid_argument("O username '" + a[2] + "' ja esta em uso.");
    }
    validarSemSeparador(a);
    _usuarios.push_back(std::make_unique<Desenvolvedor>(comEspacos(a[1]), a[2], a[3]));
    _novosUsuarios.push_back({_usuarios.back()->getIdUsuario(), "Desenvolvedor", comEspacos(a[1]), a[2], a[3]});
    return "desenvolvedor '" + a[2] + "' criado";
}

// ADD_SALDO username valor
std::string ExecutorLote::adicionarSaldo(const Args& a) {
    exigirArgs(a, 2, "ADD_SALDO username valor");
    Jogador* jogador = buscarJogador(a[1]);
    double valor = lerDouble(a[2], "valor");
    if (!std::isfinite(valor) || valor <= 0) {   // linha alterada
        throw std::invalid_argument("O valor deve ser maior que zero.");
    }
    jogador->addSaldo(valor);
    return "saldo de " + a[1] + " = " + formatarValor(jogador->getSaldo());
}

// CADASTRAR_JOGO dev MIDIA nome armazenamentoGB genero preco faixaEtaria
std::string ExecutorLote::cadastrarJogo(const Args& a) {
    exigirArgs(a, 7, "CADASTRAR_JOGO dev MIDIA nome armazenamentoGB genero preco faixaEtaria");
    Desenvolvedor* dev = buscarDesenvolvedor(a[1]);
    std::string tipo = maiusculas(a[2]);
    if (tipo != "MIDIA") {
        throw std::invalid_argument("Desenvolvedores so podem cadastrar jogos como MIDIA (nao jogavel).");
    }
    Item* jogo = _repositorio.cadastrarJogo(_loja, dev, comEspacos(a[3]),
                                            lerDouble(a[4], "armazenamento"), comEspacos(a[5]),
                                            lerDouble(a[6], "preco"), lerInt(a[7], "faixa etaria"));
    return "jogo '" + jogo->getNome() + "' cadastrado como MIDIA nao jogavel (id " +
           std::to_string(jogo->getIdItem()) + ")";
}

// COMPRAR username jogo
std::string ExecutorLote::comprar(const Args& a) {
    exigirArgs(a, 2, "COMPRAR username jogo");
    Jogador* jogador = buscarJogador(a[1]);
    Item* jogo = buscarJogo(a[2]);
    jogador->comprarJogo(jogo);  // lanca SaldoInsuficiente ou invalid_argument se falhar
    return a[1] + " comprou '" + jogo->getNome() + "' (saldo: " + formatarValor(jogador->getSaldo()) + ")";
}

// INSTALAR username jogo
std::string ExecutorLote::instalar(const Args& a) {
    exigirArgs(a, 2, "INSTALAR username jogo");
    Jogador* jogador = buscarJogador(a[1]);
    Item* jogo = buscarJogo(a[2]);
    Biblioteca& biblioteca = jogador->getBiblioteca();
    // instalar() lanca MemoriaCheia; nos outros erros devolve false com o motivo guardado
    if (!biblioteca.instalar(jogo)) {
        throw ExcecaoConsole(biblioteca.getUltimoErro());
    }
    return "'" + jogo->getNome() + "' instalado para " + a[1] +
           " (espaco livre: " + formatarValor(biblioteca.getEspacoLivre()) + " GB)";
}

// DESINSTALAR username jogo
std::string ExecutorLote::desinstalar(const Args& a) {
    exigirArgs(a, 2, "DESINSTALAR username jogo");
    Jogador* jogador = buscarJogador(a[1]);
    Item* jogo = buscarJogo(a[2]);
    Biblioteca& biblioteca = jogador->getBiblioteca();
    if (!biblioteca.desinstalar(jogo)) {
        throw ExcecaoConsole(biblioteca.getUltimoErro());
    }
    return "'" + jogo->getNome() + "' desinstalado de " + a[1];
}

// JOGAR username jogo
std::string ExecutorLote::jogar(const Args& a) {
    exigirArgs(a, 2, "JOGAR username jogo");
    Jogador* jogador = buscarJogador(a[1]);
    Item* jogo = buscarJogo(a[2]);
    const std::vector<Item*>& instalados = jogador->getBiblioteca().getJogosInstalados();
    if (std::find(instalados.begin(), instalados.end(), jogo) == instalados.end()) {
        throw ExcecaoConsole("O jogo '" + jogo->getNome() + "' nao esta instalado.");
    }
    CapturaCout captura;                 // guarda o que o jogo imprimir
    bool executou = jogo->executar();    // polimorfismo: cada tipo de Item reage de um jeito
    std::string saidaDoJogo = captura.texto();
    if (!executou) {
        throw ExcecaoConsole(saidaDoJogo.empty() ? "O jogo nao pode ser executado." : saidaDoJogo);
    }
    return a[1] + " jogou '" + jogo->getNome() + "'" + (saidaDoJogo.empty() ? "" : ": " + saidaDoJogo);
}

// AVALIAR username jogo nota comentario
std::string ExecutorLote::avaliar(const Args& a) {
    exigirArgs(a, 4, "AVALIAR username jogo nota comentario");
    Jogador* jogador = buscarJogador(a[1]);
    Item* jogo = buscarJogo(a[2]);
    int nota = lerInt(a[3], "nota");
    if (nota < 1 || nota > 5) {
    throw std::invalid_argument("A nota deve ser de 1 a 5.");
}
    // unique_ptr evita vazamento se a biblioteca recusar; release() passa a posse ao Item
    auto avaliacao = std::make_unique<Avaliacao>(nota, comEspacos(a[4]), jogador);
    jogador->getBiblioteca().adicionarAvaliacaoJogo(jogo, avaliacao.get());
    avaliacao.release();
    return a[1] + " avaliou '" + jogo->getNome() + "' com nota " + std::to_string(nota) +
           " (media: " + formatarValor(jogo->calcularMedia()) + ")";
}

// SOLICITAR_AMIZADE remetente destinatario
std::string ExecutorLote::solicitarAmizade(const Args& a) {
    exigirArgs(a, 2, "SOLICITAR_AMIZADE remetente destinatario");
    Jogador* remetente = buscarJogador(a[1]);
    Jogador* destinatario = buscarJogador(a[2]);
    if (remetente == destinatario) {
        throw std::invalid_argument("Ninguem pode ser amigo de si mesmo.");
    }
    remetente->solicitarAmizade(destinatario);
    return a[1] + " enviou pedido de amizade para " + a[2];
}

// ACEITAR_AMIZADE destinatario remetente
std::string ExecutorLote::aceitarAmizade(const Args& a) {
    exigirArgs(a, 2, "ACEITAR_AMIZADE destinatario remetente");
    Jogador* destinatario = buscarJogador(a[1]);
    Jogador* remetente = buscarJogador(a[2]);
    // Pedido temporario apenas para identificar (remetente -> destinatario)
    PedidoAmizade pedido(remetente, destinatario);
    destinatario->aceitarAmizade(&pedido);
    // aceitarAmizade nao avisa quando nao ha pedido; confere se virou amizade
    const std::vector<Jogador*>& amigos = destinatario->getAmigos();
    if (std::find(amigos.begin(), amigos.end(), remetente) == amigos.end()) {
        throw ExcecaoConsole("Nao ha pedido de amizade pendente de " + a[2] + " para " + a[1] + ".");
    }
    return a[1] + " e " + a[2] + " agora sao amigos";
}

// EMPRESTAR dono receptor jogo dias
std::string ExecutorLote::emprestar(const Args& a) {
    exigirArgs(a, 4, "EMPRESTAR dono receptor jogo dias");
    Jogador* dono = buscarJogador(a[1]);
    Jogador* receptor = buscarJogador(a[2]);
    Item* jogo = buscarJogo(a[3]);
    int dias = lerInt(a[4], "dias");
    if (dias < 1) {
        throw std::invalid_argument("O emprestimo deve durar pelo menos 1 dia.");
    }
    // Data de inicio = agora; data de fim = agora + dias
    std::time_t agora = std::time(nullptr);
    std::time_t fim = agora + static_cast<std::time_t>(dias) * 24 * 60 * 60;
    std::tm tmInicio = *std::localtime(&agora);
    std::tm tmFim = *std::localtime(&fim);

    auto emprestimo = std::make_unique<Emprestimo>(jogo, dono, receptor, tmInicio, tmFim);
    if (!emprestimo->emprestar()) {
        throw ExcecaoConsole(emprestimo->getUltimoErro());
    }
    _emprestimos.push_back(std::move(emprestimo));  // guarda para poder devolver depois
    return a[1] + " emprestou '" + jogo->getNome() + "' para " + a[2] + " por " + std::to_string(dias) + " dia(s)";
}

// DEVOLVER receptor jogo
std::string ExecutorLote::devolver(const Args& a) {
    exigirArgs(a, 2, "DEVOLVER receptor jogo");
    Jogador* receptor = buscarJogador(a[1]);
    Item* jogo = buscarJogo(a[2]);
    // Procura o emprestimo ativo desse jogo com esse receptor
    for (auto& emprestimo : _emprestimos) {
        if (emprestimo->isAtivo() && emprestimo->getReceptor() == receptor &&
            emprestimo->getJogoEmprestado() == jogo) {
            if (!emprestimo->devolver()) {
                throw ExcecaoConsole(emprestimo->getUltimoErro());
            }
            return a[1] + " devolveu '" + jogo->getNome() + "'";
        }
    }
    throw ExcecaoConsole("Nao ha emprestimo ativo de '" + jogo->getNome() + "' para " + a[1] + ".");
}

// LISTAR_LOJA
std::string ExecutorLote::listarLoja(const Args& a) {
    exigirArgs(a, 0, "LISTAR_LOJA");
    const std::vector<Item*>& catalogo = _loja.getCatalogo();
    std::ostringstream texto;
    texto << catalogo.size() << " jogo(s) no catalogo";
    for (const Item* jogo : catalogo) {
        texto << "\n      - [" << jogo->getIdItem() << "] " << jogo->getNome() << " | " << jogo->getGenero()
              << " | R$ " << formatarValor(jogo->getPreco()) << " | " << formatarValor(jogo->getArmazenamento()) << " GB";
    }
    return texto.str();
}

// RECOMENDAR username
std::string ExecutorLote::recomendar(const Args& a) {
    exigirArgs(a, 1, "RECOMENDAR username");
    Jogador* jogador = buscarJogador(a[1]);
    std::vector<Item*> sugestoes = _loja.recomendar(jogador);
    std::ostringstream texto;
    texto << sugestoes.size() << " recomendacao(oes) para " << a[1];
    for (const Item* jogo : sugestoes) {
        texto << "\n      - [" << jogo->getIdItem() << "] " << jogo->getNome() << " (" << jogo->getGenero() << ")";
    }
    return texto.str();
}

// SALVAR, ele grava o estado atual usando o Repositorio
std::string ExecutorLote::salvar(const Args& a) {
    exigirArgs(a, 0, "SALVAR");
    if (!persistir()) {
        throw ExcecaoConsole("Falha ao salvar os dados.");
    }
    return "dados salvos";
}

// Grava tudo nos arquivos de persistencia. Contas novas vao primeiro, para que os demais
// arquivos (que citam o username) nunca referenciem uma conta que nao existe em usuarios.txt.
bool ExecutorLote::persistir() {
    bool ok = true;
    std::vector<UsuarioNovo> pendentes;
    for (const UsuarioNovo& u : _novosUsuarios) {
        if (!_repositorio.anexarUsuario(u.id, u.tipo, u.nome, u.username, u.senha)) {
            pendentes.push_back(u);  // tenta de novo no proximo salvamento
            ok = false;
        }
    }
    _novosUsuarios = pendentes;
    ok = _repositorio.salvar(_usuarios, _loja) && ok;
    ok = _repositorio.salvarEmprestimos(_emprestimos) && ok;
    return ok;
}

// Execucao do Headless

// Quebra a linha em palavras, acha o tratador do comando e o executa
std::string ExecutorLote::processarLinha(const std::string& linha) {
    std::istringstream palavras(linha);
    Args args;
    std::string palavra;
    while (palavras >> palavra) {
        args.push_back(palavra);
    }
    args[0] = maiusculas(args[0]);
    auto it = _comandos.find(args[0]);
    if (it == _comandos.end()) {
        throw std::invalid_argument("Comando desconhecido: " + args[0]);
    }
    return (this->*(it->second))(args);  // chama o tratador encontrado na tabela
}

// Escreve um resumo de cada jogador ao final do relatorio
void ExecutorLote::escreverEstadoFinal(std::ostream& saida) const {
    saida << "\n===== ESTADO FINAL =====\n";
    for (const auto& u : _usuarios) {
        const Jogador* jogador = dynamic_cast<const Jogador*>(u.get());
        if (jogador == nullptr) {
            continue;  // so jogadores tem saldo e biblioteca
        }
        Biblioteca& bib = const_cast<Jogador*>(jogador)->getBiblioteca();
        saida << jogador->getUsername() << ": saldo " << formatarValor(jogador->getSaldo())
              << " | jogos " << bib.getJogosAdquiridos().size()
              << " | instalados " << bib.getJogosInstalados().size()
              << " | amigos " << jogador->getAmigos().size()
              << " | espaco usado " << formatarValor(bib.getEspacoUsado()) << " GB\n";
    }
}

int ExecutorLote::executar(const std::string& arquivoEntrada, const std::string& arquivoSaida) {
    JogoJogavel::setModoAutomatico(true);
    std::ifstream entrada(arquivoEntrada);
    if (!entrada.is_open()) {
        std::cerr << "Nao foi possivel abrir o arquivo de entrada: " << arquivoEntrada << std::endl;
        return 1;
    }
    std::ofstream saida(arquivoSaida);
    if (!saida.is_open()) {
        std::cerr << "Nao foi possivel criar o arquivo de saida: " << arquivoSaida << std::endl;
        return 1;
    }

    saida << "===== SIMULACAO EM LOTE =====\n";
    saida << "Entrada: " << arquivoEntrada << "\n\n";

    // Restaura os emprestimos gravados antes, para que DEVOLVER/EMPRESTAR enxerguem o estado real
    _repositorio.carregarEmprestimos(_usuarios, _loja, _emprestimos);

    int executados = 0;
    int sucessos = 0;
    int erros = 0;
    int numeroLinha = 0;
    std::string linha;
    while (std::getline(entrada, linha)) {
        numeroLinha++;
        linha = aparar(linha);
        if (linha.empty() || linha[0] == '#') {
            continue;  // ignora linhas vazias e comentarios
        }
        executados++;
        saida << "[linha " << numeroLinha << "] " << linha << "\n    ";
        // Cada comando roda isolado: um erro nao interrompe o restante do lote
        try {
            // Executa primeiro e so depois escreve "OK", para nao sair "OK: ERRO: ..." se falhar
            std::string mensagem = processarLinha(linha);
            saida << "OK: " << mensagem << "\n";
            sucessos++;
        } catch (const ExcecaoConsole& e) {
            saida << "ERRO: " << e.what() << "\n";
            erros++;
        } catch (const std::exception& e) {
            saida << "ERRO: " << e.what() << "\n";
            erros++;
        }
    }

    escreverEstadoFinal(saida);
    saida << "\n===== RESUMO =====\n";
    saida << "Comandos executados: " << executados << "\n";
    saida << "Sucessos: " << sucessos << "\n";
    saida << "Erros: " << erros << "\n";

    // Persistencia: o estado resultante do lote fica gravado para as proximas execucoes
    saida << "\n===== PERSISTENCIA =====\n";
    if (!_persistir) {
        saida << "Gravacao desativada (--sem-salvar): nenhum arquivo foi alterado.\n";
        return 0;
    }
    if (persistir()) {
        saida << "Estado gravado nos arquivos de persistencia (usuarios, jogos, jogadores, emprestimos e personalizacao).\n";
        return 0;
    }
    saida << "ERRO: nao foi possivel gravar todos os arquivos de persistencia.\n";
    std::cerr << "Erro: nao foi possivel gravar todos os arquivos de persistencia." << std::endl;
    return 1;
}
