#ifndef REPOSITORIO_HPP
#define REPOSITORIO_HPP

#include <memory>
#include <string>
#include <vector>
#include "../item/item.hpp"
#include "../loja/loja.hpp"
#include "../usuario/usuario.hpp"
#include "../social/emprestimo.hpp"

class Desenvolvedor;

/* Guarda e recupera os jogos e os dados dos jogadores em arquivos de texto.
 * - E dona dos Item criados (deve viver mais que a Loja e os usuarios).
 * - jogos.txt: jogos, trofeus e avaliacoes.
 * - jogadores.txt: saldo, generos favoritos, amigos, trofeus e biblioteca.
 * - personalizacao.txt: fonte, cores e notificacoes de cada usuario (editados na GUI).
 */
class Repositorio {
private:
    std::string _pasta;
    std::vector<std::unique_ptr<Item>> _jogos;
    bool _carregado;

    void carregarJogos(const std::vector<std::unique_ptr<Usuario>>& usuarios, Loja& loja);
    void carregarJogadores(const std::vector<std::unique_ptr<Usuario>>& usuarios, const Loja& loja);
    void carregarPersonalizacao(const std::vector<std::unique_ptr<Usuario>>& usuarios);
    bool salvarJogos(const Loja& loja) const;
    bool salvarJogadores(const std::vector<std::unique_ptr<Usuario>>& usuarios) const;
    bool salvarPersonalizacao(const std::vector<std::unique_ptr<Usuario>>& usuarios) const;

public:
    explicit Repositorio(std::string pasta = "arquivosInformacoes");

    // Chamar uma vez, depois de carregar os usuarios.
    // Lanca runtime_error se um arquivo existir e nao puder ser lido (nao sobrescreva nesse caso)
    void carregar(const std::vector<std::unique_ptr<Usuario>>& usuarios, Loja& loja);

    // Retorna false se nao conseguir gravar. Guarda a versao anterior em .bak
    bool salvar(const std::vector<std::unique_ptr<Usuario>>& usuarios, const Loja& loja) const;
    void carregarEmprestimos(const std::vector<std::unique_ptr<Usuario>>& usuarios, const Loja& loja,
                             std::vector<std::unique_ptr<Emprestimo>>& emprestimos) const;
    bool salvarEmprestimos(const std::vector<std::unique_ptr<Emprestimo>>& emprestimos) const;
    // Acrescenta uma conta nova ao final de usuarios.txt (mesmo formato usado no cadastro do menu)
    bool anexarUsuario(int id, const std::string& tipo, const std::string& nome,
                       const std::string& username, const std::string& senha) const;

    // Cria uma midia nao jogavel, coloca na loja e publica no desenvolvedor.
    // Lanca invalid_argument para dados invalidos ou texto com ponto e virgula
    Item* cadastrarJogo(Loja& loja, Desenvolvedor* dev, const std::string& nome,
                        double armazenamento, const std::string& genero, double preco, int faixaEtaria,
                        const std::string& descricao = "", const std::string& imagem = "");
};

#endif