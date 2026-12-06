#ifndef FABRICAJOGOS_HPP
#define FABRICAJOGOS_HPP

#include <memory>
#include <string>
#include "item.hpp"

// Fabrica de jogos jogaveis: escolhe a classe certa pelo nome do jogo.
// "Clique Bobo" -> CliqueBobo, "Monstro Bobo" -> MonstroBobo,
// qualquer outro nome -> JogoJogavel generico.
std::unique_ptr<Item> criarJogoJogavel(int id, Desenvolvedor* dev, const std::string& nome,
                                       double armazenamento, const std::string& genero,
                                       double preco, int faixaEtaria);

#endif
