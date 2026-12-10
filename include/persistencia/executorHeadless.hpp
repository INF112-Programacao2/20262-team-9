#ifndef EXECUTORHEADLESS_HPP
#define EXECUTORHEADLESS_HPP

#include <map>
#include <memory>
#include <string>
#include <vector>
#include "emprestimo.hpp"
#include "loja.hpp"
#include "repositorio.hpp"
#include "usuario.hpp"

class Jogador;
class Desenvolvedor;

// Modo headless: le comandos de um arquivo de texto, executa cada um
// sobre o sistema e escreve o resultado de cada comando em um arquivo de saida.
//
// Formato do arquivo de entrada:
//   - linhas vazias e linhas iniciadas por '#' sao ignoradas
//   - os argumentos sao separados por espaco
//   - em nomes e comentarios, use '_' no lugar de espaco (ex.: Clique_Bobo)
//   - um jogo pode ser indicado pelo ID ou pelo nome
class ExecutorLote {
private:
    // Args[0] e o nome do comando; os demais sao os argumentos
    using Args = std::vector<std::string>;
    // Ponteiro para funcao-membro que trata um comando e devolve a mensagem de sucesso
    using Tratador = std::string (ExecutorLote::*)(const Args&);

    std::vector<std::unique_ptr<Usuario>>& _usuarios;  // usuarios do sistema
    Loja& _loja;                                       // catalogo de jogos
    Repositorio& _repositorio;                         // cadastro/persistencia de jogos
    std::vector<std::unique_ptr<Emprestimo>> _emprestimos;  // emprestimos criados no lote
    std::map<std::string, Tratador> _comandos;         // tabela: nome do comando -> tratador

    // Contas criadas no lote que ainda nao foram gravadas em usuarios.txt
    struct UsuarioNovo { int id; std::string tipo, nome, username, senha; };
    std::vector<UsuarioNovo> _novosUsuarios;
    bool _persistir = true;                            // false = nao grava nada em arquivo

    // Grava usuarios, jogos, jogadores, personalizacao e emprestimos; false se algo falhar
    bool persistir();

    //auxiliares de busca e validacao
    Jogador* buscarJogador(const std::string& username) const;
    Desenvolvedor* buscarDesenvolvedor(const std::string& username) const;
    Item* buscarJogo(const std::string& referencia) const;
    void exigirArgs(const Args& a, std::size_t quantidade, const std::string& uso) const;
    bool usernameExiste(const std::string& username) const;

    //um tratador por comando
    std::string criarJogador(const Args& a);
    std::string criarDesenvolvedor(const Args& a);
    std::string adicionarSaldo(const Args& a);
    std::string cadastrarJogo(const Args& a);
    std::string comprar(const Args& a);
    std::string instalar(const Args& a);
    std::string desinstalar(const Args& a);
    std::string jogar(const Args& a);
    std::string avaliar(const Args& a);
    std::string solicitarAmizade(const Args& a);
    std::string aceitarAmizade(const Args& a);
    std::string emprestar(const Args& a);
    std::string devolver(const Args& a);
    std::string listarLoja(const Args& a);
    std::string recomendar(const Args& a);
    std::string salvar(const Args& a);

    // Executa uma linha e devolve a mensagem de sucesso,lanca excecao em caso de erro
    std::string processarLinha(const std::string& linha);
    // Escreve no fim da saida o estado de cada jogador
    void escreverEstadoFinal(std::ostream& saida) const;

public:
    ExecutorLote(std::vector<std::unique_ptr<Usuario>>& usuarios, Loja& loja, Repositorio& repositorio);

    // Liga/desliga a gravacao nos arquivos de persistencia ao final do lote (padrao: liga)
    void setPersistir(bool persistir) { _persistir = persistir; }

    // Executa o arquivo de entrada e grava o relatorio no arquivo de saida.
    // Ao final, o estado resultante e gravado nos arquivos de persistencia.
    // Retorna 0 se o lote rodou e gravou, e 1 se um arquivo nao abriu ou a gravacao falhou.
    int executar(const std::string& arquivoEntrada, const std::string& arquivoSaida);
};

#endif
