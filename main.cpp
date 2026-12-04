#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "biblioteca.hpp"
#include "desenvolvedor.hpp"
#include "item.hpp"
#include "jogador.hpp"
#include "jogojogavel.hpp"
#include "loja.hpp"
#include "usuario.hpp"

void executarModoHeadless(const std::string& arquivoEntrada, const std::string& arquivoSaida) {
    std::ifstream fin(arquivoEntrada);
    if (!fin.is_open()) {
        std::cerr << "Erro ao abrir arquivo de entrada: " << arquivoEntrada << std::endl;
        return;
    }

    std::ofstream fout(arquivoSaida);
    if (!fout.is_open()) {
        std::cerr << "Erro ao abrir arquivo de saida: " << arquivoSaida << std::endl;
        return;
    }

    // Redireciona std::cout para o arquivo de saida (captura tambem Loja::listarJogos)
    std::streambuf* coutOriginal = std::cout.rdbuf(fout.rdbuf());
    std::cout << std::fixed << std::setprecision(2);

    Loja loja(1);
    std::map<int, std::unique_ptr<Jogador>> jogadores;
    std::map<int, std::unique_ptr<Desenvolvedor>> desenvolvedores;
    std::map<int, std::unique_ptr<Item>> catalogoItens;

    std::string linha;
    while (std::getline(fin, linha)) {
        // Remove \r caso o arquivo tenha sido criado no Windows
        if (!linha.empty() && linha.back() == '\r') {
            linha.pop_back();
        }
        // Ignora linhas vazias ou comentarios iniciados com #
        if (linha.empty() || linha[0] == '#') {
            continue;
        }

        std::istringstream iss(linha);
        std::string comando;
        iss >> comando;

        try {
            if (comando == "CRIAR_JOGADOR") {
                int id;
                std::string nome, username, senha;
                double saldo;
                iss >> id >> nome >> username >> senha >> saldo;

                auto jog = std::make_unique<Jogador>(nome, username, senha);
                jog->addSaldo(saldo);
                jogadores[id] = std::move(jog);
                std::cout << "[OK] Jogador criado: " << nome << " (ID " << id
                          << ") | Saldo: R$ " << saldo << "\n";

            } else if (comando == "CRIAR_DEV") {
                int id;
                std::string nome, username, senha;
                iss >> id >> nome >> username >> senha;

                desenvolvedores[id] = std::make_unique<Desenvolvedor>(nome, username, senha);
                std::cout << "[OK] Desenvolvedor criado: " << nome << " (ID " << id << ")\n";

            } else if (comando == "CADASTRAR_JOGO") {
                int idJogo, idDev, faixaEtaria;
                std::string nome, genero;
                double armazenamento, preco;
                iss >> idJogo >> idDev >> nome >> armazenamento >> genero >> preco >> faixaEtaria;

                if (desenvolvedores.find(idDev) == desenvolvedores.end()) {
                    throw std::invalid_argument("Desenvolvedor nao encontrado.");
                }

                Desenvolvedor* dev = desenvolvedores[idDev].get();
                auto jogo = std::make_unique<JogoJogavel>(idJogo, dev, nome, armazenamento, genero, preco, faixaEtaria);
                Item* ptrJogo = jogo.get();

                dev->publicarJogo(ptrJogo);
                loja.adicionarAoCatalogo(ptrJogo);
                catalogoItens[idJogo] = std::move(jogo);

                std::cout << "[OK] Jogo cadastrado: " << nome << " (ID " << idJogo
                          << ") por " << dev->getNome() << "\n";

            } else if (comando == "LISTAR_JOGOS") {
                std::cout << "\n--- CATALOGO DA LOJA ---";
                loja.listarJogos();
                std::cout << "------------------------\n";

            } else if (comando == "BUSCAR_NOME") {
                std::string termo;
                iss >> termo;
                Item* encontrado = loja.buscarJogo(termo);
                if (encontrado != nullptr) {
                    std::cout << "[BUSCA] Encontrado: [" << encontrado->getIdItem() << "] "
                              << encontrado->getNome() << " | R$ " << encontrado->getPreco() << "\n";
                } else {
                    std::cout << "[BUSCA] Nenhum jogo encontrado para: " << termo << "\n";
                }

            } else if (comando == "FILTRAR_GENERO") {
                std::string genero;
                iss >> genero;
                std::vector<Item*> lista = loja.filtrarGenero(genero);
                std::cout << "[FILTRO " << genero << "] " << lista.size() << " jogo(s):\n";
                for (const Item* item : lista) {
                    std::cout << "  - [" << item->getIdItem() << "] " << item->getNome()
                              << " (R$ " << item->getPreco() << ")\n";
                }

            } else if (comando == "ADICIONAR_SALDO") {
                int idJog;
                double valor;
                iss >> idJog >> valor;
                if (jogadores.find(idJog) == jogadores.end()) {
                    throw std::invalid_argument("Jogador nao encontrado.");
                }
                jogadores[idJog]->addSaldo(valor);
                std::cout << "[SALDO] Jogador " << jogadores[idJog]->getNome()
                          << " adicionou R$ " << valor
                          << " | Novo saldo: R$ " << jogadores[idJog]->getSaldo() << "\n";

            } else if (comando == "COMPRAR_JOGO") {
                int idJog, idJogo;
                iss >> idJog >> idJogo;
                if (jogadores.find(idJog) == jogadores.end() || catalogoItens.find(idJogo) == catalogoItens.end()) {
                    throw std::invalid_argument("Jogador ou jogo invalido.");
                }
                Jogador* jog = jogadores[idJog].get();
                Item* jogo = catalogoItens[idJogo].get();

                if (jog->comprarJogo(jogo)) {
                    std::cout << "[COMPRA] " << jog->getNome() << " comprou " << jogo->getNome()
                              << " | Saldo restante: R$ " << jog->getSaldo() << "\n";
                } else {
                    std::cout << "[COMPRA FALHOU] " << jog->getNome() << " nao conseguiu comprar "
                              << jogo->getNome() << " (Saldo: R$ " << jog->getSaldo()
                              << " / Preco: R$ " << jogo->getPreco() << ")\n";
                }

            } else if (comando == "LISTAR_BIBLIOTECA") {
                int idJog;
                iss >> idJog;
                if (jogadores.find(idJog) == jogadores.end()) {
                    throw std::invalid_argument("Jogador nao encontrado.");
                }
                Jogador* jog = jogadores[idJog].get();
                Biblioteca& bib = jog->getBiblioteca();

                std::cout << "\n--- BIBLIOTECA DE " << jog->getNome() << " ---\n";
                std::cout << "Espaco: " << bib.getEspacoUsado() << " / "
                          << Biblioteca::CAPACIDADE_GB << " GB (Livre: "
                          << bib.getEspacoLivre() << " GB)\n";
                std::cout << "Adquiridos (" << bib.getJogosAdquiridos().size() << "): ";
                for (const Item* j : bib.getJogosAdquiridos()) {
                    std::cout << j->getNome() << " ";
                }
                std::cout << "\nInstalados (" << bib.getJogosInstalados().size() << "): ";
                for (const Item* j : bib.getJogosInstalados()) {
                    std::cout << j->getNome() << " (" << j->getArmazenamento() << " GB) ";
                }
                std::cout << "\n-----------------------------\n";

            } else if (comando == "INSTALAR_JOGO") {
                int idJog, idJogo;
                iss >> idJog >> idJogo;
                if (jogadores.find(idJog) == jogadores.end() || catalogoItens.find(idJogo) == catalogoItens.end()) {
                    throw std::invalid_argument("Jogador ou jogo invalido.");
                }
                Jogador* jog = jogadores[idJog].get();
                Item* jogo = catalogoItens[idJogo].get();

                if (jog->getBiblioteca().instalar(jogo)) {
                    std::cout << "[INSTALAR] " << jogo->getNome() << " instalado para " << jog->getNome() << "\n";
                } else {
                    std::cout << "[INSTALAR FALHOU] Nao foi possivel instalar " << jogo->getNome()
                              << " (ja instalado, nao adquirido ou sem espaco)\n";
                }

            } else if (comando == "DESINSTALAR_JOGO") {
                int idJog, idJogo;
                iss >> idJog >> idJogo;
                if (jogadores.find(idJog) == jogadores.end() || catalogoItens.find(idJogo) == catalogoItens.end()) {
                    throw std::invalid_argument("Jogador ou jogo invalido.");
                }
                Jogador* jog = jogadores[idJog].get();
                Item* jogo = catalogoItens[idJogo].get();

                if (jog->getBiblioteca().desinstalar(jogo)) {
                    std::cout << "[DESINSTALAR] " << jogo->getNome() << " desinstalado de " << jog->getNome() << "\n";
                } else {
                    std::cout << "[DESINSTALAR FALHOU] " << jogo->getNome() << " nao estava instalado\n";
                }

            } else {
                std::cout << "[AVISO] Comando desconhecido: " << comando << "\n";
            }
        } catch (const std::exception& e) {
            std::cout << "[ERRO] Comando '" << comando << "': " << e.what() << "\n";
        }
    }

    // Restaura std::cout original
    std::cout.rdbuf(coutOriginal);
    std::cout << "Execucao headless concluida. Saida salva em: " << arquivoSaida << std::endl;
}

void modoTerminal() {
    // Implementacao do menu interativo CLI
}

#include <SFML/Graphics.hpp>

void modoGrafico() {
#if SFML_MAJOR_VER >= 3
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Simulador Console");
    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }
        window.clear();
        window.display();
    }
#else
    sf::RenderWindow window(sf::VideoMode(800, 600), "Simulador Console");
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }
        window.clear();
        window.display();
    }
#endif
}

int main(int argc, char* argv[]) {
    if (argc == 3) {
        executarModoHeadless(argv[1], argv[2]);
        return 0;
    }

    while (true) {
        int opc = 0;
        std::cout << "===== ESCOLHA O MODO DE VISUALIZACAO =====" << std::endl;
        std::cout << "1. Modo UI (Grafico)" << std::endl;
        std::cout << "2. Modo Terminal (CLI)" << std::endl;
        std::cout << "0. Sair" << std::endl;
        if (!(std::cin >> opc)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        try {
            switch (opc) {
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
        } catch (const std::invalid_argument& e) {
            std::cerr << e.what() << std::endl;
        }
    }

    return 0;
}