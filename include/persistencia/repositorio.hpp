#ifndef REPOSITORIO_HPP
#define REPOSITORIO_HPP

#include <memory>
#include <string>
#include <vector>
#include "../item/item.hpp"
#include "../loja/loja.hpp"
#include "../usuario/usuario.hpp"

class Desenvolvedor;

/* Guarda e recupera os jogos e os dados dos jogadores em arquivos de texto.
 * - É dona dos Item criados (deve viver mais que a Loja e os usuários).
 * - jogos.txt: jogos, troféus e avaliações.
 * - jogadores.txt: saldo, gêneros favoritos, amigos, troféus e biblioteca.
 */
class Repositorio {
private:
    std::string _pasta;
    std::vector<std::unique_ptr<Item>> _jogos;
    bool _carregado;

    void carregarJogos(const std::vector<std::unique_ptr<Usuario>>& usuarios, Loja& loja);
    void carregarJogadores(const std::vector<std::unique_ptr<Usuario>>& usuarios, const Loja& loja);
    bool salvarJogos(const Loja& loja) const;
    bool salvarJogadores(const std::vector<std::unique_ptr<Usuario>>& usuarios) const;

public:
    explicit Repositorio(std::string pasta = "arquivosInformacoes");

    // Chamar uma vez, depois de carregar os usuários.
    // Lança runtime_error se um arquivo existir e não puder ser lido (não sobrescreva nesse caso)
    void carregar(const std::vector<std::unique_ptr<Usuario>>& usuarios, Loja& loja);

    // Retorna false se não conseguir gravar. Guarda a versão anterior em .bak
    bool salvar(const std::vector<std::unique_ptr<Usuario>>& usuarios, const Loja& loja) const;

    // Cria o jogo, coloca na loja e publica no desenvolvedor.
    // Lança invalid_argument para dados inválidos ou texto com ponto e vírgula
    Item* cadastrarJogo(Loja& loja, Desenvolvedor* dev, bool jogavel, const std::string& nome,
                        double armazenamento, const std::string& genero, double preco, int faixaEtaria,
                        const std::string& descricao = "", const std::string& imagem = "");
};

#endif
