#include <algorithm>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "../../include/ui/InterfaceConsole.hpp"
#include "include/item/item.hpp"
#include "include/item/jogojogavel.hpp"
#include "include/item/jogomidia.hpp"
#include "include/loja/biblioteca.hpp"
#include "include/loja/cartao.hpp"
#include "include/loja/loja.hpp"
#include "include/social/avaliacao.hpp"
#include "include/social/emprestimo.hpp"
#include "include/social/notificacao.hpp"
#include "include/social/pedidoAmizade.hpp"
#include "include/social/trofeu.hpp"
#include "include/usuario/desenvolvedor.hpp"
#include "include/usuario/jogador.hpp"
#include "include/usuario/usuario.hpp"

// Substitui underscores (_) por espacos para permitir textos multi-palavra no arquivo
static std::string formatarTexto(std::string texto) {
    std::replace(texto.begin(), texto.end(), '_', ' ');
    return texto;
}

void executarModoHeadless(const std::string& caminhoEntrada, const std::string& caminhoSaida) {
    std::ifstream in(caminhoEntrada);
    if (!in.is_open()) {
        std::cerr << "Erro ao abrir arquivo de entrada: " << caminhoEntrada << std::endl;
        return;
    }

    std::ofstream out(caminhoSaida);
    if (!out.is_open()) {
        std::cerr << "Erro ao criar arquivo de saida: " << caminhoSaida << std::endl;
        return;
    }

    out << std::fixed << std::setprecision(2);
    out << "=========================================================\n";
    out << "   SIMULADOR DE CONSOLE DE VIDEOGAMES - RELATORIO BATCH  \n";
    out << "=========================================================\n\n";

    Loja loja;
    std::vector<Jogador*> jogadores;
    std::vector<Desenvolvedor*> devs;
    std::vector<Item*> jogosCadastrados;
    std::vector<PedidoAmizade*> pedidosAmizade;
    std::vector<Emprestimo*> emprestimos;

    auto buscarJogador = [&](int id) -> Jogador* {
        for (auto* j : jogadores) {
            if (j->getIdUsuario() == id) return j;
        }
        return nullptr;
    };

    auto buscarDev = [&](int id) -> Desenvolvedor* {
        for (auto* d : devs) {
            if (d->getIdUsuario() == id) return d;
        }
        return nullptr;
    };

    auto buscarJogo = [&](int id) -> Item* {
        for (auto* item : jogosCadastrados) {
            if (item->getIdItem() == id) return item;
        }
        return nullptr;
    };

    std::string linha;
    int numeroLinha = 0;

    while (std::getline(in, linha)) {
        numeroLinha++;
        if (linha.empty() || linha[0] == '#') continue;

        std::istringstream iss(linha);
        std::string comando;
        iss >> comando;
        if (comando.empty()) continue;

        if (comando == "CRIAR_JOGADOR") {
            std::string nome, username, senha;
            double saldo = 0.0;
            if (iss >> nome >> username >> senha >> saldo) {
                auto* j = new Jogador(formatarTexto(nome), username, senha);
                if (saldo > 0.0) {
                    j->addSaldo(saldo);
                }
                jogadores.push_back(j);
                out << "[OK] Jogador criado [ID " << j->getIdUsuario() << "]: "
                    << j->getNome() << " (@" << j->getUsername()
                    << ") | Saldo: R$ " << j->getSaldo() << "\n";
            } else {
                out << "[ERRO L" << numeroLinha << "] Sintaxe: CRIAR_JOGADOR <nome> <username> <senha> <saldo>\n";
            }

        } else if (comando == "CRIAR_DEV") {
            std::string nome, username, senha;
            if (iss >> nome >> username >> senha) {
                auto* d = new Desenvolvedor(formatarTexto(nome), username, senha);
                devs.push_back(d);
                out << "[OK] Desenvolvedor criado [ID " << d->getIdUsuario() << "]: "
                    << d->getNome() << " (@" << d->getUsername() << ")\n";
            } else {
                out << "[ERRO L" << numeroLinha << "] Sintaxe: CRIAR_DEV <nome> <username> <senha>\n";
            }

        } else if (comando == "CADASTRAR_JOGO") {
            int idJogo, idDev, classificacao;
            std::string titulo, genero, tipoMidia = "DIGITAL";
            double tamanhoGB, preco;
            if (iss >> idJogo >> idDev >> titulo >> tamanhoGB >> genero >> preco >> classificacao) {
                iss >> tipoMidia; // opcional: DIGITAL (padrao) ou FISICA
                Desenvolvedor* dev = buscarDev(idDev);
                if (!dev) {
                    out << "[ERRO L" << numeroLinha << "] Desenvolvedor ID " << idDev << " nao encontrado.\n";
                } else if (buscarJogo(idJogo)) {
                    out << "[ERRO L" << numeroLinha << "] Jogo ID " << idJogo << " ja cadastrado.\n";
                } else {
                    std::string tituloFmt = formatarTexto(titulo);
                    std::string generoFmt = formatarTexto(genero);
                    Item* jogo = nullptr;
                    if (tipoMidia == "FISICA") {
                        jogo = new JogoMidia(idJogo, dev, tituloFmt, tamanhoGB, generoFmt, preco, classificacao);
                    } else {
                        jogo = new JogoJogavel(idJogo, dev, tituloFmt, tamanhoGB, generoFmt, preco, classificacao);
                    }
                    jogosCadastrados.push_back(jogo);
                    dev->publicarJogo(jogo);
                    loja.adicionarAoCatalogo(jogo);
                    out << "[OK] Jogo [" << tipoMidia << "] cadastrado: " << tituloFmt
                        << " (ID " << idJogo << ", R$ " << preco << ", " << tamanhoGB
                        << " GB) por " << dev->getNome() << "\n";
                }
            } else {
                out << "[ERRO L" << numeroLinha << "] Sintaxe: CADASTRAR_JOGO <idJogo> <idDev> <titulo> <tamanhoGB> <genero> <preco> <classificacao> [DIGITAL|FISICA]\n";
            }

        } else if (comando == "CADASTRAR_CARTAO") {
            int idJogador;
            std::string numero, titular;
            if (iss >> idJogador >> numero >> titular) {
                Jogador* j = buscarJogador(idJogador);
                if (!j) {
                    out << "[ERRO L" << numeroLinha << "] Jogador ID " << idJogador << " nao encontrado.\n";
                } else {
                    Cartao c(numero, formatarTexto(titular));
                    j->addCartao(c);
                    std::string finalNum = numero.size() >= 4 ? numero.substr(numero.size() - 4) : numero;
                    out << "[OK] Cartao final " << finalNum << " vinculado a " << j->getNome() << "\n";
                }
            } else {
                out << "[ERRO L" << numeroLinha << "] Sintaxe: CADASTRAR_CARTAO <idJogador> <numero> <titular>\n";
            }

        } else if (comando == "ADICIONAR_SALDO") {
            int idJogador;
            double valor;
            if (iss >> idJogador >> valor) {
                Jogador* j = buscarJogador(idJogador);
                if (!j) {
                    out << "[ERRO L" << numeroLinha << "] Jogador ID " << idJogador << " nao encontrado.\n";
                } else if (valor <= 0.0) {
                    out << "[ERRO L" << numeroLinha << "] Valor de recarga deve ser positivo.\n";
                } else {
                    j->addSaldo(valor);
                    out << "[OK] Saldo de " << j->getNome() << " atualizado para R$ " << j->getSaldo() << "\n";
                }
            }

        } else if (comando == "ADD_GENERO_FAV") {
            int idJogador;
            std::string genero;
            if (iss >> idJogador >> genero) {
                Jogador* j = buscarJogador(idJogador);
                if (!j) {
                    out << "[ERRO L" << numeroLinha << "] Jogador ID " << idJogador << " nao encontrado.\n";
                } else {
                    std::string genFmt = formatarTexto(genero);
                    j->addGeneroFav(genFmt);
                    out << "[OK] Genero favorito \"" << genFmt << "\" adicionado para " << j->getNome() << "\n";
                }
            }

        } else if (comando == "LISTAR_JOGOS") {
            out << "--- CATALOGO DA LOJA (" << loja.getCatalogo().size() << " item(ns)) ---\n";
            for (const auto* item : loja.getCatalogo()) {
                out << "  * [" << item->getIdItem() << "] " << item->getNome()
                    << " | Genero: " << item->getGenero()
                    << " | Preco: R$ " << item->getPreco()
                    << " | Nota Media: " << item->calcularMedia()
                    << (item->isEmprestado() ? " [EMPRESTADO]" : "") << "\n";
            }

        } else if (comando == "BUSCAR_NOME") {
            std::string termo;
            if (iss >> termo) {
                std::string termoFmt = formatarTexto(termo);
                Item* encontrado = loja.buscarJogo(termoFmt);
                if (encontrado) {
                    out << "--- BUSCA POR NOME: \"" << termoFmt << "\" ---\n";
                    out << "  * [" << encontrado->getIdItem() << "] " << encontrado->getNome()
                        << " - R$ " << encontrado->getPreco() << "\n";
                } else {
                    out << "--- BUSCA POR NOME: \"" << termoFmt << "\" (nenhum encontrado) ---\n";
                }
            }

        } else if (comando == "FILTRAR_GENERO") {
            std::string genero;
            if (iss >> genero) {
                std::string generoFmt = formatarTexto(genero);
                auto resultados = loja.filtrarGenero(generoFmt);
                out << "--- FILTRO POR GENERO: \"" << generoFmt << "\" (" << resultados.size() << " encontrado(s)) ---\n";
                for (const auto* item : resultados) {
                    out << "  * [" << item->getIdItem() << "] " << item->getNome()
                        << " - R$ " << item->getPreco() << "\n";
                }
            }

        } else if (comando == "RECOMENDAR") {
            int idJogador;
            if (iss >> idJogador) {
                Jogador* j = buscarJogador(idJogador);
                if (!j) {
                    out << "[ERRO L" << numeroLinha << "] Jogador ID " << idJogador << " nao encontrado.\n";
                } else {
                    auto recs = loja.recomendar(j);
                    out << "--- RECOMENDACOES PARA " << j->getNome() << " (" << recs.size() << " jogo(s)) ---\n";
                    for (const auto* item : recs) {
                        out << "  * [" << item->getIdItem() << "] " << item->getNome()
                            << " (" << item->getGenero() << ") - R$ " << item->getPreco() << "\n";
                    }
                }
            }

        } else if (comando == "COMPRAR_JOGO") {
            int idJogador, idJogo;
            if (iss >> idJogador >> idJogo) {
                Jogador* j = buscarJogador(idJogador);
                Item* jogo = buscarJogo(idJogo);
                if (!j || !jogo) {
                    out << "[ERRO L" << numeroLinha << "] Jogador ou jogo inexistente.\n";
                } else if (j->getBiblioteca().possui(jogo)) {
                    out << "[AVISO] " << j->getNome() << " ja possui " << jogo->getNome() << ".\n";
                } else if (j->comprarJogo(jogo)) {
                    out << "[OK] " << j->getNome() << " comprou " << jogo->getNome()
                        << " | Saldo restante: R$ " << j->getSaldo() << "\n";
                } else {
                    out << "[FALHA] Compra negada para " << j->getNome() << " em " << jogo->getNome()
                        << " (Saldo atual: R$ " << j->getSaldo() << " | Preco: R$ " << jogo->getPreco() << ")\n";
                }
            }

        } else if (comando == "INSTALAR_JOGO") {
            int idJogador, idJogo;
            if (iss >> idJogador >> idJogo) {
                Jogador* j = buscarJogador(idJogador);
                Item* jogo = buscarJogo(idJogo);
                if (!j || !jogo) {
                    out << "[ERRO L" << numeroLinha << "] Jogador ou jogo inexistente.\n";
                } else if (j->getBiblioteca().instalar(jogo)) {
                    out << "[OK] " << jogo->getNome() << " instalado para " << j->getNome()
                        << " | SSD usado: " << j->getBiblioteca().getEspacoUsado()
                        << "/" << Biblioteca::CAPACIDADE_GB << " GB\n";
                } else {
                    out << "[FALHA] Nao foi possivel instalar " << jogo->getNome()
                        << " (nao adquirido, ja instalado ou sem espaco em disco).\n";
                }
            }

        } else if (comando == "DESINSTALAR_JOGO") {
            int idJogador, idJogo;
            if (iss >> idJogador >> idJogo) {
                Jogador* j = buscarJogador(idJogador);
                Item* jogo = buscarJogo(idJogo);
                if (!j || !jogo) {
                    out << "[ERRO L" << numeroLinha << "] Jogador ou jogo inexistente.\n";
                } else if (j->getBiblioteca().desinstalar(jogo)) {
                    out << "[OK] " << jogo->getNome() << " desinstalado para " << j->getNome()
                        << " | SSD usado: " << j->getBiblioteca().getEspacoUsado()
                        << "/" << Biblioteca::CAPACIDADE_GB << " GB\n";
                } else {
                    out << "[FALHA] " << jogo->getNome() << " nao estava instalado.\n";
                }
            }

        } else if (comando == "EXECUTAR_JOGO") {
            int idJogador, idJogo;
            if (iss >> idJogador >> idJogo) {
                Jogador* j = buscarJogador(idJogador);
                Item* jogo = buscarJogo(idJogo);
                if (!j || !jogo) {
                    out << "[ERRO L" << numeroLinha << "] Jogador ou jogo inexistente.\n";
                } else if (!j->getBiblioteca().possui(jogo)) {
                    out << "[FALHA] " << j->getNome() << " nao possui " << jogo->getNome() << ".\n";
                } else {
                    std::streambuf* coutOriginal = std::cout.rdbuf(nullptr);
                    bool executou = jogo->executar();
                    std::cout.rdbuf(coutOriginal);

                    if (executou) {
                        out << "[OK] " << j->getNome() << " iniciou a execucao de " << jogo->getNome() << "\n";
                    } else {
                        out << "[FALHA] " << jogo->getNome() << " nao pode ser executado diretamente (midia fisica).\n";
                    }
                }
            }

        } else if (comando == "ENVIAR_AMIZADE") {
            int idRemetente, idDestinatario;
            if (iss >> idRemetente >> idDestinatario) {
                Jogador* rem = buscarJogador(idRemetente);
                Jogador* dest = buscarJogador(idDestinatario);
                if (!rem || !dest || rem == dest) {
                    out << "[ERRO L" << numeroLinha << "] Jogadores invalidos para pedido de amizade.\n";
                } else {
                    rem->solicitarAmizade(dest);
                    auto* pedido = new PedidoAmizade(rem, dest);
                    pedidosAmizade.push_back(pedido);
                    out << "[OK] Pedido de amizade enviado de " << rem->getNome() << " para " << dest->getNome() << "\n";
                }
            }

        } else if (comando == "ACEITAR_AMIZADE") {
            int idRemetente, idDestinatario;
            if (iss >> idRemetente >> idDestinatario) {
                Jogador* rem = buscarJogador(idRemetente);
                Jogador* dest = buscarJogador(idDestinatario);
                PedidoAmizade* alvo = nullptr;
                for (auto* p : pedidosAmizade) {
                    if (p->getRemetente() == rem && p->getDestinatario() == dest) {
                        alvo = p;
                        break;
                    }
                }
                if (!alvo) {
                    out << "[FALHA] Nenhum pedido de amizade encontrado entre os jogadores.\n";
                } else {
                    dest->aceitarAmizade(alvo);
                    out << "[OK] " << dest->getNome() << " e " << rem->getNome() << " agora sao amigos!\n";
                }
            }

        } else if (comando == "EMPRESTAR_JOGO") {
            int idDono, idReceptor, idJogo;
            if (iss >> idDono >> idReceptor >> idJogo) {
                Jogador* dono = buscarJogador(idDono);
                Jogador* receptor = buscarJogador(idReceptor);
                Item* jogo = buscarJogo(idJogo);
                if (!dono || !receptor || !jogo) {
                    out << "[ERRO L" << numeroLinha << "] Jogador ou jogo inexistente para emprestimo.\n";
                } else {
                    std::time_t agora = std::time(nullptr);
                    std::tm inicio = *std::localtime(&agora);
                    std::tm fim = inicio;
                    fim.tm_mday += 7;
                    auto* emp = new Emprestimo(jogo, dono, receptor, inicio, fim);
                    if (emp->emprestar()) {
                        emprestimos.push_back(emp);
                        out << "[OK] " << dono->getNome() << " emprestou " << jogo->getNome()
                            << " para " << receptor->getNome() << "\n";
                    } else {
                        delete emp;
                        out << "[FALHA] Emprestimo recusado (verifique amizade, posse do jogo ou se ja esta emprestado).\n";
                    }
                }
            }

        } else if (comando == "DEVOLVER_JOGO") {
            int idDono, idReceptor, idJogo;
            if (iss >> idDono >> idReceptor >> idJogo) {
                Jogador* dono = buscarJogador(idDono);
                Jogador* receptor = buscarJogador(idReceptor);
                Item* jogo = buscarJogo(idJogo);
                Emprestimo* alvo = nullptr;
                for (auto* e : emprestimos) {
                    if (e->getDono() == dono && e->getReceptor() == receptor && e->getJogoEmprestado() == jogo) {
                        alvo = e;
                        break;
                    }
                }
                if (alvo && alvo->devolver()) {
                    out << "[OK] " << receptor->getNome() << " devolveu " << jogo->getNome()
                        << " para " << dono->getNome() << "\n";
                } else {
                    out << "[FALHA] Nao foi possivel concluir a devolucao.\n";
                }
            }

        } else if (comando == "AVALIAR_JOGO") {
            int idJogador, idJogo, nota;
            std::string comentario;
            if (iss >> idJogador >> idJogo >> nota >> comentario) {
                Jogador* j = buscarJogador(idJogador);
                Item* jogo = buscarJogo(idJogo);
                if (!j || !jogo) {
                    out << "[ERRO L" << numeroLinha << "] Jogador ou jogo inexistente.\n";
                } else if (!j->getBiblioteca().possui(jogo)) {
                    out << "[FALHA] " << j->getNome() << " precisa possuir " << jogo->getNome() << " para avaliar.\n";
                } else {
                    std::string comFmt = formatarTexto(comentario);
                    auto* av = new Avaliacao(nota, comFmt, j);
                    jogo->adicionarAvaliacao(av);
                    out << "[OK] " << j->getNome() << " avaliou " << jogo->getNome()
                        << " com nota " << nota << "/5: \"" << comFmt << "\"\n";
                }
            }

        } else if (comando == "DESBLOQUEAR_TROFEU") {
            int idJogador, idJogo;
            std::string nomeTrofeu, descTrofeu, objetivo;
            if (iss >> idJogador >> idJogo >> nomeTrofeu >> descTrofeu >> objetivo) {
                Jogador* j = buscarJogador(idJogador);
                Item* jogo = buscarJogo(idJogo);
                if (!j || !jogo) {
                    out << "[ERRO L" << numeroLinha << "] Jogador ou jogo inexistente.\n";
                } else {
                    std::string nomeFmt = formatarTexto(nomeTrofeu);
                    std::string descFmt = formatarTexto(descTrofeu);
                    std::string objFmt = formatarTexto(objetivo);
                    Trofeu t(nomeFmt, descFmt, objFmt);
                    jogo->adicionarTrofeu(t);
                    j->conqTrofeu(t);
                    j->receberNotif(Notificacao("Trofeu desbloqueado em " + jogo->getNome() + ": " + nomeFmt));
                    out << "[OK] Trofeu \"" << nomeFmt << "\" desbloqueado por " << j->getNome() << "\n";
                }
            }

        } else if (comando == "MUDAR_TEMA") {
            int idUsuario;
            std::string corDetalhe, corFundo;
            if (iss >> idUsuario >> corDetalhe >> corFundo) {
                Usuario* u = buscarJogador(idUsuario);
                if (!u) u = buscarDev(idUsuario);
                if (!u) {
                    out << "[ERRO L" << numeroLinha << "] Usuario ID " << idUsuario << " nao encontrado.\n";
                } else {
                    u->getTema().mudarCor(corDetalhe);
                    u->getTema().mudarCorFundo(corFundo);
                    out << "[OK] Tema de " << u->getNome() << " atualizado (Detalhe: "
                        << u->getTema().getCorDetalhe() << ", Fundo: "
                        << u->getTema().getCorFundo() << ")\n";
                }
            }

        } else if (comando == "LISTAR_BIBLIOTECA") {
            int idJogador;
            if (iss >> idJogador) {
                Jogador* j = buscarJogador(idJogador);
                if (!j) {
                    out << "[ERRO L" << numeroLinha << "] Jogador ID " << idJogador << " nao encontrado.\n";
                } else {
                    const auto& instalados = j->getBiblioteca().getJogosInstalados();
                    out << "--- BIBLIOTECA DE " << j->getNome() << " ("
                        << j->getBiblioteca().getEspacoUsado() << "/"
                        << Biblioteca::CAPACIDADE_GB << " GB) ---\n";
                    for (const auto* item : j->getBiblioteca().getJogosAdquiridos()) {
                        bool inst = std::find(instalados.begin(), instalados.end(), item) != instalados.end();
                        out << "  * [" << item->getIdItem() << "] " << item->getNome()
                            << (inst ? " [INSTALADO]" : " [NAO INSTALADO]")
                            << (item->isEmprestado() ? " (Emprestado)" : "") << "\n";
                    }
                }
            }

        } else if (comando == "VER_PERFIL") {
            int idJogador;
            if (iss >> idJogador) {
                Jogador* j = buscarJogador(idJogador);
                if (!j) {
                    out << "[ERRO L" << numeroLinha << "] Jogador ID " << idJogador << " nao encontrado.\n";
                } else {
                    out << "=== PERFIL DE " << j->getNome() << " (@" << j->getUsername() << ") ===\n";
                    out << "  Saldo: R$ " << j->getSaldo()
                        << " | Jogos: " << j->getBiblioteca().getJogosAdquiridos().size()
                        << " | Amigos: " << j->getAmigos().size()
                        << " | Trofeus: " << j->getTrofeus().size()
                        << " | Tema: " << j->getTema().getCorDetalhe() << "/" << j->getTema().getCorFundo() << "\n";
                }
            }

        } else {
            out << "[ERRO L" << numeroLinha << "] Comando desconhecido: " << comando << "\n";
        }
    }

    out << "\n=========================================================\n";
    out << "                 FIM DA EXECUCAO HEADLESS                \n";
    out << "=========================================================\n";

    // Limpeza de memoria (Avaliacao* pertence ao destrutor de Item)
    for (auto* e : emprestimos) delete e;
    for (auto* p : pedidosAmizade) delete p;
    for (auto* item : jogosCadastrados) delete item;
    for (auto* j : jogadores) delete j;
    for (auto* d : devs) delete d;

    std::cout << "Execucao headless concluida. Saida salva em: " << caminhoSaida << std::endl;
}

void modoGrafico() {
    Loja loja;
    std::vector<Usuario*> usuarios;

    // 1. Cria usuarios usando os construtores reais (nome, username, senha)
    Desenvolvedor* dev = new Desenvolvedor("FromSoftware", "fromdev", "123");
    Jogador* j1 = new Jogador("Joao Silva", "jota", "123");
    j1->addSaldo(300.0);

    Jogador* j2 = new Jogador("Ana Costa", "aninha", "123");
    j2->addSaldo(250.0);

    // 2. Estabelece amizade entre j1 e j2
    j1->solicitarAmizade(j2);
    PedidoAmizade* pedido = new PedidoAmizade(j1, j2);
    j2->aceitarAmizade(pedido);

    // 3. Cria e cadastra os jogos usando as assinaturas exatas de JogoJogavel e JogoMidia
    Item* elden = new JogoJogavel(101, dev, "Elden Ring", 60.0, "RPG de Acao", 249.90, 16);
    Item* hades = new JogoJogavel(102, dev, "Hades", 15.0, "Roguelike", 73.99, 12);
    Item* ds3 = new JogoMidia(103, dev, "Dark Souls III Edicao Fisica", 25.0, "RPG de Acao", 199.90, 16);

    dev->publicarJogo(elden);
    dev->publicarJogo(hades);
    dev->publicarJogo(ds3);

    loja.adicionarAoCatalogo(elden);
    loja.adicionarAoCatalogo(hades);
    loja.adicionarAoCatalogo(ds3);

    usuarios.push_back(j1);
    usuarios.push_back(j2);
    usuarios.push_back(dev);

    InterfaceConsole ui(loja, usuarios);
    ui.executar();

    delete pedido;
    for (Usuario* u : usuarios) delete u;
    for (Item* i : loja.getCatalogo()) delete i;
}

void modoTerminal() {
    std::cout << "Modo terminal interativo selecionado." << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc == 3) {
        executarModoHeadless(argv[1], argv[2]);
        return 0;
    }

    int opcao = 0;
    std::cout << "Selecione o modo de execucao:\n";
    std::cout << "1 - Modo Grafico (SFML)\n";
    std::cout << "2 - Modo Terminal\n";
    std::cout << "Opcao: ";
    if (std::cin >> opcao) {
        if (opcao == 1) {
            modoGrafico();
        } else {
            modoTerminal();
        }
    }
    return 0;
}