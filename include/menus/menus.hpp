#ifndef MENUS_HPP
#define MENUS_HPP

#include <memory>
#include <vector>
#include "../loja/loja.hpp"
#include "../persistencia/repositorio.hpp"
#include "../social/emprestimo.hpp"
#include "../usuario/usuario.hpp"

class Jogador;
class Desenvolvedor;

// Tudo o que os menus precisam compartilhar
struct ContextoMenus {
    std::vector<std::unique_ptr<Usuario>>& usuarios;
    Loja& loja;
    Repositorio& repositorio;
    std::vector<std::unique_ptr<Emprestimo>> emprestimos;
};

// Menus do jogador (opcoes 1 a 7 do menu principal)
void menuLoja(Jogador& jogador, ContextoMenus& ctx);
void menuBiblioteca(Jogador& jogador, ContextoMenus& ctx);
void menuJogar(Jogador& jogador, ContextoMenus& ctx);
void menuAmigos(Jogador& jogador, ContextoMenus& ctx);
void menuTrofeus(Jogador& jogador, ContextoMenus& ctx);
void menuRecomendacoes(Jogador& jogador, ContextoMenus& ctx);
void menuSaldo(Jogador& jogador);

// Personalizacao (fonte, cores, sons) e configuracoes (notificacoes) ficam so na interface grafica.

// Menus do desenvolvedor
void menuCadastrarJogo(Desenvolvedor& dev, ContextoMenus& ctx);
void menuGerenciarJogos(Desenvolvedor& dev);
void menuAvaliacoes(Desenvolvedor& dev);

#endif
