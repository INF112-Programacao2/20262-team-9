#include "../../include/menus/menus.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <ctime>
#include <iostream>
#include <locale>
#include <set>
#include <sstream>
#include <stdexcept>
#include "../../include/item/jogomidia.hpp"
#include "../../include/loja/excecoes.hpp"
#include "../../include/social/avaliacao.hpp"
#include "../../include/usuario/desenvolvedor.hpp"
#include "../../include/usuario/jogador.hpp"

namespace {

std::string minusculas(std::string texto) {
    for (char& c : texto) {
        c = std::tolower(static_cast<unsigned char>(c));
    }
    return texto;
}

std::string aparar(const std::string& texto) {
    const char* espacos = " \t\r\n";
    std::size_t ini = texto.find_first_not_of(espacos);
    if (ini == std::string::npos) {
        return "";
    }
    return texto.substr(ini, texto.find_last_not_of(espacos) - ini + 1);
}

bool soDigitos(const std::string& texto) {
    return !texto.empty() && std::all_of(texto.begin(), texto.end(),
        [](unsigned char c) { return std::isdigit(c); });
}

// Retorna false quando a entrada acaba
bool lerLinha(const std::string& pergunta, std::string& saida) {
    std::cout << pergunta << std::flush;
    if (!std::getline(std::cin >> std::ws, saida)) {
        return false;
    }
    saida = aparar(saida);
    return true;
}

// 0 se a entrada acabou (assim os menus fecham), -1 se nao for numero
int lerOpcao(const std::string& pergunta) {
    std::string texto;
    if (!lerLinha(pergunta, texto)) {
        return 0;
    }
    try {
        std::size_t pos = 0;
        int valor = std::stoi(texto, &pos);
        return pos == texto.size() ? valor : -1;
    } catch (const std::exception&) {
        return -1;
    }
}

bool lerNumero(const std::string& pergunta, double& valor) {
    std::string texto;
    if (!lerLinha(pergunta, texto)) {
        return false;
    }
    std::replace(texto.begin(), texto.end(), ',', '.');
    std::istringstream ss(texto);
    ss.imbue(std::locale::classic());
    return (ss >> valor) && (ss >> std::ws).eof() && std::isfinite(valor);
}

bool confirmar(const std::string& pergunta) {
    std::string texto;
    if (!lerLinha(pergunta + " (s/n): ", texto)) {
        return false;
    }
    texto = minusculas(texto);
    return texto == "s" || texto == "sim";
}

void opcaoInvalida() {
    std::cerr << "Opcao invalida." << std::endl;
}

std::string reais(double valor) {
    return "R$ " + formatarValor(valor);
}

Item* acharJogo(const std::vector<Item*>& lista, const std::string& texto) {
    if (texto.empty()) {
        return nullptr;
    }
    if (soDigitos(texto)) {
        for (Item* jogo : lista) {
            if (std::to_string(jogo->getIdItem()) == texto) {
                return jogo;
            }
        }
        return nullptr;
    }
    std::string busca = minusculas(texto);
    Item* parcial = nullptr;
    for (Item* jogo : lista) {
        std::string nome = minusculas(jogo->getNome());
        if (nome == busca) {
            return jogo;
        }
        if (parcial == nullptr && nome.find(busca) != std::string::npos) {
            parcial = jogo;
        }
    }
    return parcial;
}

// nullptr se cancelar ou nao achar; "cancelou" diz qual dos dois
Item* escolherJogo(const std::vector<Item*>& lista, const std::string& pergunta, bool* cancelou = nullptr) {
    std::string texto;
    bool saiu = !lerLinha(pergunta, texto) || texto == "0";
    if (cancelou != nullptr) {
        *cancelou = saiu;
    }
    if (saiu) {
        return nullptr;
    }
    Item* jogo = acharJogo(lista, texto);
    if (jogo == nullptr) {
        std::cerr << "Jogo nao encontrado." << std::endl;
    }
    return jogo;
}

std::string tipoDoJogo(const Item& jogo) {
    return dynamic_cast<const JogoMidia*>(&jogo) != nullptr ? "Midia (nao jogavel)" : "Jogavel";
}

void linhaJogo(const Item& jogo) {
    std::cout << "[" << jogo.getIdItem() << "] " << jogo.getNome() << " | " << jogo.getGenero()
              << " | " << reais(jogo.getPreco()) << " | " << formatarValor(jogo.getArmazenamento())
              << " GB | " << jogo.getFaixaEtaria() << "+" << std::endl;
}

void detalhes(const Item& jogo) {
    std::cout << "\n=== " << jogo.getNome() << " ===\n"
              << "Desenvolvedor: " << jogo.getDev()->getNome() << "\n"
              << "Genero: " << jogo.getGenero() << " | Tipo: " << tipoDoJogo(jogo) << "\n"
              << "Preco: " << reais(jogo.getPreco()) << " | Tamanho: "
              << formatarValor(jogo.getArmazenamento()) << " GB | Faixa etaria: "
              << jogo.getFaixaEtaria() << "+\n";
    if (!jogo.getDescricao().empty()) {
        std::cout << jogo.getDescricao() << "\n";
    }
    if (!jogo.getImagem().empty()) {
        std::cout << "Imagem: " << jogo.getImagem() << "\n";
    }
    std::cout << "Trofeus do jogo: " << jogo.getListaTrofeus().size() << std::endl;
    jogo.mostrarAvaliacao();
}

bool estaInstalado(Biblioteca& bib, const Item* jogo) {
    const auto& lista = bib.getJogosInstalados();
    return std::find(lista.begin(), lista.end(), jogo) != lista.end();
}

std::string estadoNaBiblioteca(Biblioteca& bib, const Item* jogo) {
    if (bib.estaCedido(jogo)) {
        return "emprestado a outro jogador";
    }
    std::string estado = estaInstalado(bib, jogo) ? "instalado" : "nao instalado";
    if (bib.foiRecebido(jogo)) {
        estado += ", recebido por emprestimo";
    }
    return estado;
}

std::set<std::string> generosDaLoja(const Loja& loja) {
    std::set<std::string> generos;
    for (const Item* jogo : loja.getCatalogo()) {
        generos.insert(jogo->getGenero());
    }
    return generos;
}

void comprar(Jogador& jogador, Item& jogo) {
    std::cout << jogo.getNome() << " custa " << reais(jogo.getPreco())
              << ". Seu saldo: " << reais(jogador.getSaldo()) << std::endl;
    if (!confirmar("Confirmar a compra?")) {
        std::cout << "Compra cancelada." << std::endl;
        return;
    }
    try {
        jogador.comprarJogo(&jogo);
        std::cout << "Compra realizada! Saldo atual: " << reais(jogador.getSaldo()) << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Erro: " << e.what() << std::endl;
    }
}

// Cada jogo tem seus trofeus com nome proprio
bool temTrofeu(const Jogador& jogador, const Trofeu& trofeu) {
    for (const Trofeu& t : jogador.getTrofeus()) {
        if (t.getNome() == trofeu.getNome()) {
            return true;
        }
    }
    return false;
}

// Cada partida libera o proximo trofeu do jogo que ainda nao foi conquistado
void liberarTrofeu(Jogador& jogador, const Item& jogo) {
    for (const Trofeu& trofeu : jogo.getListaTrofeus()) {
        if (!temTrofeu(jogador, trofeu)) {
            jogador.conqTrofeu(trofeu);
            jogador.receberNotif(Notificacao("Trofeu conquistado: " + trofeu.getNome()));
            std::cout << "** Trofeu conquistado: " << trofeu.getNome() << " - "
                      << trofeu.getDescricao() << " **" << std::endl;
            return;
        }
    }
    std::cout << "Voce ja conquistou todos os trofeus deste jogo." << std::endl;
}

Jogador* acharJogador(ContextoMenus& ctx, const std::string& username) {
    for (const auto& u : ctx.usuarios) {
        if (u->getUsername() == username) {
            return dynamic_cast<Jogador*>(u.get());
        }
    }
    return nullptr;
}

bool ehAmigo(const Jogador& jogador, const Jogador* outro) {
    const auto& amigos = jogador.getAmigos();
    return std::find(amigos.begin(), amigos.end(), outro) != amigos.end();
}

std::tm daquiADias(int dias) {
    std::time_t t = std::time(nullptr) + static_cast<std::time_t>(dias) * 24 * 60 * 60;
    return *std::localtime(&t);
}

int naoLidas(Jogador& jogador) {
    int total = 0;
    for (const Notificacao& n : jogador.getNotificacoes()) {
        total += n.isLida() ? 0 : 1;
    }
    return total;
}

// Mostra a lista numerada e devolve a escolha (false se cancelar ou for invalida)
bool escolherDaLista(const std::string& titulo, const std::vector<std::string>& opcoes,
                     const std::string& atual, std::string& escolha) {
    std::cout << titulo << std::endl;
    for (std::size_t i = 0; i < opcoes.size(); i++) {
        std::cout << (i + 1) << ". " << opcoes[i] << (opcoes[i] == atual ? " (atual)" : "") << std::endl;
    }
    int n = lerOpcao("Escolha (0 para cancelar): ");
    if (n == 0) {
        return false;
    }
    if (n < 1 || n > static_cast<int>(opcoes.size())) {
        opcaoInvalida();
        return false;
    }
    escolha = opcoes[n - 1];
    return true;
}

std::string mascararCartao(const std::string& numero) {
    std::string fim = numero.size() > 4 ? numero.substr(numero.size() - 4) : numero;
    return "**** **** **** " + fim;
}

// ---- loja ----

void filtrarPorGenero(ContextoMenus& ctx) {
    std::set<std::string> conjunto = generosDaLoja(ctx.loja);
    std::vector<std::string> generos(conjunto.begin(), conjunto.end());
    if (generos.empty()) {
        std::cout << "Nenhum jogo na loja." << std::endl;
        return;
    }
    std::string genero;
    if (!escolherDaLista("Generos:", generos, "", genero)) {
        return;
    }
    for (const Item* jogo : ctx.loja.filtrarGenero(genero)) {
        linhaJogo(*jogo);
    }
}

void buscarNaLoja(Jogador& jogador, ContextoMenus& ctx) {
    Item* jogo = escolherJogo(ctx.loja.getCatalogo(), "Nome ou ID do jogo (0 para cancelar): ");
    if (jogo == nullptr) {
        return;
    }
    detalhes(*jogo);
    if (!jogador.getBiblioteca().possui(jogo) && confirmar("\nComprar agora?")) {
        comprar(jogador, *jogo);
    }
}

// ---- biblioteca ----

void listarBiblioteca(Jogador& jogador) {
    Biblioteca& bib = jogador.getBiblioteca();
    if (bib.getJogosAdquiridos().empty()) {
        std::cout << "Sua biblioteca esta vazia. Visite a loja!" << std::endl;
        return;
    }
    for (const Item* jogo : bib.getJogosAdquiridos()) {
        std::cout << "[" << jogo->getIdItem() << "] " << jogo->getNome() << " | "
                  << formatarValor(jogo->getArmazenamento()) << " GB | " << tipoDoJogo(*jogo)
                  << " | " << estadoNaBiblioteca(bib, jogo) << std::endl;
    }
}

void instalarJogo(Jogador& jogador) {
    Biblioteca& bib = jogador.getBiblioteca();
    Item* jogo = escolherJogo(bib.getJogosAdquiridos(), "Nome ou ID do jogo para instalar (0 para cancelar): ");
    if (jogo == nullptr) {
        return;
    }
    try {
        if (bib.instalar(jogo)) {
            std::cout << jogo->getNome() << " instalado. Espaco livre: "
                      << formatarValor(bib.getEspacoLivre()) << " GB" << std::endl;
        } else {
            std::cerr << "Erro: " << bib.getUltimoErro() << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Erro: " << e.what() << std::endl;
    }
}

void desinstalarJogo(Jogador& jogador) {
    Biblioteca& bib = jogador.getBiblioteca();
    Item* jogo = escolherJogo(bib.getJogosInstalados(), "Nome ou ID do jogo para desinstalar (0 para cancelar): ");
    if (jogo == nullptr) {
        return;
    }
    if (bib.desinstalar(jogo)) {
        std::cout << jogo->getNome() << " desinstalado. Espaco livre: "
                  << formatarValor(bib.getEspacoLivre()) << " GB" << std::endl;
    } else {
        std::cerr << "Erro: " << bib.getUltimoErro() << std::endl;
    }
}

void avaliarJogo(Jogador& jogador) {
    Biblioteca& bib = jogador.getBiblioteca();
    Item* jogo = escolherJogo(bib.getJogosAdquiridos(), "Nome ou ID do jogo para avaliar (0 para cancelar): ");
    if (jogo == nullptr) {
        return;
    }
    for (const Avaliacao* av : jogo->getAvaliacoes()) {
        if (av->getAutor() == &jogador) {
            std::cerr << "Erro: voce ja avaliou este jogo." << std::endl;
            return;
        }
    }
    int nota = lerOpcao("Nota de 1 a 5: ");
    if (nota < 1 || nota > 5) {
        std::cerr << "Erro: a nota deve ser de 1 a 5." << std::endl;
        return;
    }
    std::string comentario;
    if (!lerLinha("Comentario: ", comentario)) {
        return;
    }
    try {
        auto avaliacao = std::make_unique<Avaliacao>(nota, comentario, &jogador);
        bib.adicionarAvaliacaoJogo(jogo, avaliacao.get());
        avaliacao.release();
        std::cout << "Avaliacao registrada. Media atual: " << formatarValor(jogo->calcularMedia()) << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Erro: " << e.what() << std::endl;
    }
}

// ---- amigos ----

void listarAmigos(Jogador& jogador) {
    if (jogador.getAmigos().empty()) {
        std::cout << "Voce ainda nao tem amigos." << std::endl;
        return;
    }
    for (const Jogador* amigo : jogador.getAmigos()) {
        std::cout << "- " << amigo->getNome() << " (@" << amigo->getUsername() << ")" << std::endl;
    }
}

void enviarPedido(Jogador& jogador, ContextoMenus& ctx) {
    std::string username;
    if (!lerLinha("Username do jogador (0 para cancelar): ", username) || username == "0") {
        return;
    }
    Jogador* alvo = acharJogador(ctx, username);
    if (alvo == nullptr) {
        std::cerr << "Erro: jogador nao encontrado." << std::endl;
        return;
    }
    if (alvo == &jogador) {
        std::cerr << "Erro: voce nao pode adicionar a si mesmo." << std::endl;
        return;
    }
    if (ehAmigo(jogador, alvo)) {
        std::cerr << "Erro: voces ja sao amigos." << std::endl;
        return;
    }
    for (PedidoAmizade& pedido : alvo->getPedidos()) {
        if (pedido.getRemetente() == &jogador) {
            std::cerr << "Erro: voce ja enviou um pedido para esse jogador." << std::endl;
            return;
        }
    }
    for (PedidoAmizade& pedido : jogador.getPedidos()) {
        if (pedido.getRemetente() == alvo) {
            std::cerr << "Erro: esse jogador ja te enviou um pedido. Veja em 'Pedidos recebidos'." << std::endl;
            return;
        }
    }
    jogador.solicitarAmizade(alvo);
    alvo->receberNotif(Notificacao(jogador.getNome() + " enviou um pedido de amizade."));
    std::cout << "Pedido enviado para " << alvo->getNome() << "." << std::endl;
}

void verPedidos(Jogador& jogador) {
    auto& pedidos = jogador.getPedidos();
    if (pedidos.empty()) {
        std::cout << "Nenhum pedido de amizade pendente." << std::endl;
        return;
    }
    for (std::size_t i = 0; i < pedidos.size(); i++) {
        Jogador* remetente = pedidos[i].getRemetente();
        std::cout << (i + 1) << ". " << remetente->getNome() << " (@" << remetente->getUsername() << ")" << std::endl;
    }
    int n = lerOpcao("Numero do pedido (0 para voltar): ");
    if (n == 0) {
        return;
    }
    if (n < 1 || n > static_cast<int>(pedidos.size())) {
        opcaoInvalida();
        return;
    }
    PedidoAmizade pedido = pedidos[n - 1];
    Jogador* remetente = pedido.getRemetente();
    if (confirmar("Aceitar " + remetente->getNome() + "?") && !ehAmigo(jogador, remetente)) {
        jogador.aceitarAmizade(&pedido);
        remetente->receberNotif(Notificacao(jogador.getNome() + " aceitou seu pedido de amizade."));
        std::cout << "Voces agora sao amigos: " << remetente->getNome() << "." << std::endl;
    } else {
        jogador.negarAmizade(&pedido);
        std::cout << "Pedido removido." << std::endl;
    }
}

void verNotificacoes(Jogador& jogador) {
    auto& caixa = jogador.getNotificacoes();
    if (caixa.empty()) {
        std::cout << "Nenhuma notificacao." << std::endl;
        return;
    }
    for (Notificacao& n : caixa) {
        std::cout << (n.isLida() ? "[lida] " : "[nova] ") << n.getMensagem() << std::endl;
        n.marcarComoLida();
    }
}

void emprestarJogo(Jogador& jogador, ContextoMenus& ctx) {
    Biblioteca& bib = jogador.getBiblioteca();
    std::vector<Item*> disponiveis;
    for (Item* jogo : bib.getJogosAdquiridos()) {
        if (!bib.estaCedido(jogo) && !bib.foiRecebido(jogo)) {
            disponiveis.push_back(jogo);
        }
    }
    if (disponiveis.empty()) {
        std::cout << "Voce nao tem jogos para emprestar." << std::endl;
        return;
    }
    if (jogador.getAmigos().empty()) {
        std::cout << "Voce ainda nao tem amigos para emprestar." << std::endl;
        return;
    }
    for (const Item* jogo : disponiveis) {
        linhaJogo(*jogo);
    }
    Item* jogo = escolherJogo(disponiveis, "Nome ou ID do jogo (0 para cancelar): ");
    if (jogo == nullptr) {
        return;
    }
    const auto& amigos = jogador.getAmigos();
    for (std::size_t i = 0; i < amigos.size(); i++) {
        std::cout << (i + 1) << ". " << amigos[i]->getNome() << " (@" << amigos[i]->getUsername() << ")" << std::endl;
    }
    int n = lerOpcao("Numero do amigo (0 para cancelar): ");
    if (n < 1 || n > static_cast<int>(amigos.size())) {
        if (n != 0) {
            opcaoInvalida();
        }
        return;
    }
    int dias = lerOpcao("Por quantos dias? ");
    if (dias < 1 || dias > 365) {
        std::cerr << "Erro: informe de 1 a 365 dias." << std::endl;
        return;
    }
    try {
        auto emprestimo = std::make_unique<Emprestimo>(jogo, &jogador, amigos[n - 1], daquiADias(0), daquiADias(dias));
        if (!emprestimo->emprestar()) {
            std::cerr << "Erro: " << emprestimo->getUltimoErro() << std::endl;
            return;
        }
        ctx.emprestimos.push_back(std::move(emprestimo));
        if (!ctx.repositorio.salvarEmprestimos(ctx.emprestimos))
            std::cerr << "Aviso: nao foi possivel salvar o emprestimo." << std::endl;
        std::cout << jogo->getNome() << " emprestado para " << amigos[n - 1]->getNome()
                  << " por " << dias << " dia(s)." << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Erro: " << e.what() << std::endl;
    }
}

void devolverJogo(Jogador& jogador, ContextoMenus& ctx) {
    std::vector<Emprestimo*> meus;
    for (const auto& emprestimo : ctx.emprestimos) {
        if (emprestimo->isAtivo() && emprestimo->getReceptor() == &jogador) {
            meus.push_back(emprestimo.get());
        }
    }
    if (meus.empty()) {
        std::cout << "Voce nao tem jogos emprestados para devolver." << std::endl;
        return;
    }
    for (std::size_t i = 0; i < meus.size(); i++) {
        std::cout << (i + 1) << ". " << meus[i]->getJogoEmprestado()->getNome()
                  << " (de " << meus[i]->getDono()->getNome() << ")" << std::endl;
    }
    int n = lerOpcao("Numero do jogo a devolver (0 para cancelar): ");
    if (n < 1 || n > static_cast<int>(meus.size())) {
        if (n != 0) {
            opcaoInvalida();
        }
        return;
    }
    if (meus[n - 1]->devolver()) {
        if (!ctx.repositorio.salvarEmprestimos(ctx.emprestimos))
            std::cerr << "Aviso: nao foi possivel atualizar emprestimos.txt." << std::endl;
        std::cout << "Jogo devolvido." << std::endl;
    } else {
        std::cerr << "Erro: " << meus[n - 1]->getUltimoErro() << std::endl;
    }
}

void meusEmprestimos(Jogador& jogador, ContextoMenus& ctx) {
    bool algum = false;
    for (const auto& emprestimo : ctx.emprestimos) {
        if (!emprestimo->isAtivo()) {
            continue;
        }
        if (emprestimo->getDono() == &jogador) {
            std::cout << "Emprestado para " << emprestimo->getReceptor()->getNome() << ": "
                      << emprestimo->getJogoEmprestado()->getNome() << std::endl;
            algum = true;
        } else if (emprestimo->getReceptor() == &jogador) {
            std::cout << "Recebido de " << emprestimo->getDono()->getNome() << ": "
                      << emprestimo->getJogoEmprestado()->getNome() << std::endl;
            algum = true;
        }
    }
    if (!algum) {
        std::cout << "Nenhum emprestimo em andamento." << std::endl;
    }
}

// ---- trofeus ----

void listarMeusTrofeus(Jogador& jogador) {
    if (jogador.getTrofeus().empty()) {
        std::cout << "Nenhum trofeu conquistado. Jogue para ganhar trofeus!" << std::endl;
        return;
    }
    for (const Trofeu& t : jogador.getTrofeus()) {
        std::cout << "- " << t.getNome() << ": " << t.getDescricao() << " (" << t.getObjetivo() << ")" << std::endl;
    }
}

void trofeusDoJogo(Jogador& jogador, ContextoMenus& ctx) {
    Item* jogo = escolherJogo(ctx.loja.getCatalogo(), "Nome ou ID do jogo (0 para cancelar): ");
    if (jogo == nullptr) {
        return;
    }
    if (jogo->getListaTrofeus().empty()) {
        std::cout << "Esse jogo nao tem trofeus." << std::endl;
        return;
    }
    for (const Trofeu& t : jogo->getListaTrofeus()) {
        std::cout << (temTrofeu(jogador, t) ? "[conquistado] " : "[bloqueado]   ")
                  << t.getNome() << " - " << t.getObjetivo() << std::endl;
    }
}

void ranking(Jogador& jogador, ContextoMenus& ctx) {
    std::vector<Jogador*> todos;
    for (const auto& u : ctx.usuarios) {
        if (Jogador* j = dynamic_cast<Jogador*>(u.get())) {
            todos.push_back(j);
        }
    }
    std::stable_sort(todos.begin(), todos.end(), [](const Jogador* a, const Jogador* b) {
        return a->getTrofeus().size() > b->getTrofeus().size();
    });
    for (std::size_t i = 0; i < todos.size(); i++) {
        std::cout << (i + 1) << ". " << todos[i]->getNome() << " (@" << todos[i]->getUsername() << ") - "
                  << todos[i]->getTrofeus().size() << " trofeu(s)" << (todos[i] == &jogador ? "  <- voce" : "")
                  << std::endl;
    }
}

// ---- recomendacoes ----

void mostrarRecomendacoes(Jogador& jogador, ContextoMenus& ctx) {
    if (jogador.getGenFav().empty()) {
        std::cout << "Escolha seus generos favoritos para receber recomendacoes." << std::endl;
        return;
    }
    bool algum = false;
    for (const Item* jogo : ctx.loja.recomendar(&jogador)) {
        if (!jogador.getBiblioteca().possui(jogo)) {
            linhaJogo(*jogo);
            algum = true;
        }
    }
    if (!algum) {
        std::cout << "Nenhuma recomendacao nova no momento." << std::endl;
    }
}

void adicionarGeneroFavorito(Jogador& jogador, ContextoMenus& ctx) {
    std::set<std::string> conjunto = generosDaLoja(ctx.loja);
    std::vector<std::string> generos(conjunto.begin(), conjunto.end());
    std::string genero;
    if (!escolherDaLista("Generos da loja:", generos, "", genero)) {
        return;
    }
    for (const std::string& fav : jogador.getGenFav()) {
        if (fav == genero) {
            std::cerr << "Erro: esse genero ja esta nos favoritos." << std::endl;
            return;
        }
    }
    jogador.addGeneroFav(genero);
    std::cout << genero << " adicionado aos favoritos." << std::endl;
}

// ---- saldo ----

void cadastrarCartao(Jogador& jogador) {
    std::string numero, titular;
    if (!lerLinha("Numero do cartao (0 para cancelar): ", numero) || numero == "0") {
        return;
    }
    numero.erase(std::remove_if(numero.begin(), numero.end(),
                 [](unsigned char c) { return c == ' ' || c == '-'; }), numero.end());
    if (!soDigitos(numero) || numero.size() < 13 || numero.size() > 19) {
        std::cerr << "Erro: numero de cartao invalido (13 a 19 digitos)." << std::endl;
        return;
    }
    for (const Cartao& c : jogador.getCartoes()) {
        if (c.getNumero() == numero) {
            std::cerr << "Erro: esse cartao ja esta cadastrado." << std::endl;
            return;
        }
    }
    if (!lerLinha("Nome do titular: ", titular) || titular.empty()) {
        std::cerr << "Erro: informe o titular." << std::endl;
        return;
    }
    jogador.addCartao(Cartao(numero, titular));
    std::cout << "Cartao cadastrado: " << mascararCartao(numero) << std::endl;
}

void listarCartoes(Jogador& jogador) {
    if (jogador.getCartoes().empty()) {
        std::cout << "Nenhum cartao cadastrado." << std::endl;
        return;
    }
    int i = 1;
    for (const Cartao& c : jogador.getCartoes()) {
        std::cout << i++ << ". " << mascararCartao(c.getNumero()) << " - " << c.getTitular() << std::endl;
    }
}

void removerCartao(Jogador& jogador) {
    if (jogador.getCartoes().empty()) {
        std::cout << "Nenhum cartao cadastrado." << std::endl;
        return;
    }
    listarCartoes(jogador);
    int n = lerOpcao("Numero do cartao a remover (0 para cancelar): ");
    if (n < 1 || n > static_cast<int>(jogador.getCartoes().size())) {
        if (n != 0) {
            opcaoInvalida();
        }
        return;
    }
    jogador.removerCartao(jogador.getCartoes()[n - 1].getNumero());
    std::cout << "Cartao removido." << std::endl;
}

void adicionarSaldo(Jogador& jogador) {
    if (jogador.getCartoes().empty()) {
        std::cout << "Voce precisa de um cartao para adicionar saldo." << std::endl;
        if (!confirmar("Cadastrar um cartao agora?")) {
            return;
        }
        cadastrarCartao(jogador);
        if (jogador.getCartoes().empty()) {
            return;
        }
    }
    listarCartoes(jogador);
    int n = lerOpcao("Pagar com qual cartao? (0 para cancelar): ");
    if (n < 1 || n > static_cast<int>(jogador.getCartoes().size())) {
        if (n != 0) {
            opcaoInvalida();
        }
        return;
    }
    double valor = 0;
    if (!lerNumero("Valor a adicionar em R$: ", valor) || valor <= 0 || valor > 100000) {
        std::cerr << "Erro: valor invalido." << std::endl;
        return;
    }
    jogador.addSaldo(valor);
    std::cout << reais(valor) << " adicionados. Saldo atual: " << reais(jogador.getSaldo()) << std::endl;
}

// ---- desenvolvedor ----

void gerenciarUmJogo(Desenvolvedor& dev, Item& jogo) {
    while (true) {
        std::cout << "\n===== " << jogo.getNome() << " =====\n"
                  << "1. Ver detalhes\n2. Alterar preco\n3. Alterar tamanho\n"
                  << "4. Alterar descricao\n5. Alterar caminho da imagem\n0. Voltar" << std::endl;
        int opcao = lerOpcao("Opcao: ");
        try {
            if (opcao == 0) {
                return;
            } else if (opcao == 1) {
                detalhes(jogo);
            } else if (opcao == 2 || opcao == 3) {
                double valor = 0;
                if (!lerNumero(opcao == 2 ? "Novo preco em R$: " : "Novo tamanho em GB: ", valor)) {
                    std::cerr << "Erro: valor invalido." << std::endl;
                    continue;
                }
                bool ok = opcao == 2 ? dev.alterarPreco(&jogo, valor) : dev.alterarTamanho(&jogo, valor);
                std::cout << (ok ? "Atualizado." : "Esse jogo nao e seu.") << std::endl;
            } else if (opcao == 4 || opcao == 5) {
                std::string texto;
                if (!lerLinha(opcao == 4 ? "Nova descricao: " : "Novo caminho da imagem: ", texto)) {
                    return;
                }
                if (texto.find(';') != std::string::npos) {
                    std::cerr << "Erro: o texto nao pode ter ponto e virgula." << std::endl;
                    continue;
                }
                if (opcao == 4) {
                    jogo.setDescricao(texto);
                } else {
                    jogo.setImagem(texto);
                }
                std::cout << "Atualizado." << std::endl;
            } else {
                opcaoInvalida();
            }
        } catch (const std::exception& e) {
            std::cerr << "Erro: " << e.what() << std::endl;
        }
    }
}

}

void menuLoja(Jogador& jogador, ContextoMenus& ctx) {
    while (true) {
        std::cout << "\n===== LOJA =====\n"
                  << "Saldo: " << reais(jogador.getSaldo()) << "\n"
                  << "1. Ver catalogo por genero\n2. Filtrar por genero\n3. Buscar jogo (nome ou ID)\n"
                  << "4. Comprar jogo\n0. Voltar" << std::endl;
        switch (lerOpcao("Opcao: ")) {
        case 0:
            return;
        case 1:
            ctx.loja.listarJogos();
            break;
        case 2:
            filtrarPorGenero(ctx);
            break;
        case 3:
            buscarNaLoja(jogador, ctx);
            break;
        case 4: {
            Item* jogo = escolherJogo(ctx.loja.getCatalogo(), "Nome ou ID do jogo (0 para cancelar): ");
            if (jogo != nullptr) {
                comprar(jogador, *jogo);
            }
            break;
        }
        default:
            opcaoInvalida();
        }
    }
}

void menuBiblioteca(Jogador& jogador, ContextoMenus&) {
    Biblioteca& bib = jogador.getBiblioteca();
    while (true) {
        std::cout << "\n===== BIBLIOTECA =====\n"
                  << "Armazenamento: " << formatarValor(bib.getEspacoUsado()) << " GB usados, "
                  << formatarValor(bib.getEspacoLivre()) << " GB livres de "
                  << formatarValor(Biblioteca::CAPACIDADE_GB) << " GB\n"
                  << "1. Listar meus jogos\n2. Instalar jogo\n3. Desinstalar jogo\n"
                  << "4. Ver detalhes de um jogo\n5. Avaliar jogo\n0. Voltar" << std::endl;
        switch (lerOpcao("Opcao: ")) {
        case 0:
            return;
        case 1:
            listarBiblioteca(jogador);
            break;
        case 2:
            instalarJogo(jogador);
            break;
        case 3:
            desinstalarJogo(jogador);
            break;
        case 4: {
            Item* jogo = escolherJogo(bib.getJogosAdquiridos(), "Nome ou ID do jogo (0 para cancelar): ");
            if (jogo != nullptr) {
                detalhes(*jogo);
            }
            break;
        }
        case 5:
            avaliarJogo(jogador);
            break;
        default:
            opcaoInvalida();
        }
    }
}

void menuJogar(Jogador& jogador, ContextoMenus&) {
    Biblioteca& bib = jogador.getBiblioteca();
    while (true) {
        if (bib.getJogosInstalados().empty()) {
            std::cout << "Nenhum jogo instalado. Instale um jogo na Biblioteca." << std::endl;
            return;
        }
        std::cout << "\n===== JOGAR =====" << std::endl;
        for (const Item* jogo : bib.getJogosInstalados()) {
            linhaJogo(*jogo);
        }
        bool cancelou = false;
        Item* jogo = escolherJogo(bib.getJogosInstalados(), "Nome ou ID do jogo (0 para voltar): ", &cancelou);
        if (cancelou) {
            return;
        }
        if (jogo != nullptr && jogo->executar()) {
            liberarTrofeu(jogador, *jogo);
        }
    }
}

void menuAmigos(Jogador& jogador, ContextoMenus& ctx) {
    while (true) {
        std::cout << "\n===== AMIGOS E EMPRESTIMOS =====" << std::endl;
        if (jogador.getConfig().getNotificacoes() && naoLidas(jogador) > 0) {
            std::cout << "Voce tem " << naoLidas(jogador) << " notificacao(oes) nova(s)." << std::endl;
        }
        std::cout << "1. Meus amigos\n2. Enviar pedido de amizade\n3. Pedidos recebidos\n"
                  << "4. Notificacoes\n5. Emprestar jogo a um amigo\n6. Devolver jogo recebido\n"
                  << "7. Meus emprestimos\n0. Voltar" << std::endl;
        switch (lerOpcao("Opcao: ")) {
        case 0:
            return;
        case 1:
            listarAmigos(jogador);
            break;
        case 2:
            enviarPedido(jogador, ctx);
            break;
        case 3:
            verPedidos(jogador);
            break;
        case 4:
            verNotificacoes(jogador);
            break;
        case 5:
            emprestarJogo(jogador, ctx);
            break;
        case 6:
            devolverJogo(jogador, ctx);
            break;
        case 7:
            meusEmprestimos(jogador, ctx);
            break;
        default:
            opcaoInvalida();
        }
    }
}

void menuTrofeus(Jogador& jogador, ContextoMenus& ctx) {
    while (true) {
        std::cout << "\n===== TROFEUS =====\n"
                  << "1. Meus trofeus\n2. Trofeus de um jogo\n3. Ranking de jogadores\n0. Voltar" << std::endl;
        switch (lerOpcao("Opcao: ")) {
        case 0:
            return;
        case 1:
            listarMeusTrofeus(jogador);
            break;
        case 2:
            trofeusDoJogo(jogador, ctx);
            break;
        case 3:
            ranking(jogador, ctx);
            break;
        default:
            opcaoInvalida();
        }
    }
}

void menuRecomendacoes(Jogador& jogador, ContextoMenus& ctx) {
    while (true) {
        std::cout << "\n===== RECOMENDACOES =====" << std::endl;
        std::cout << "Generos favoritos:";
        for (const std::string& genero : jogador.getGenFav()) {
            std::cout << " " << genero;
        }
        std::cout << (jogador.getGenFav().empty() ? " (nenhum)" : "") << "\n"
                  << "1. Ver recomendacoes\n2. Adicionar genero favorito\n3. Comprar um jogo\n0. Voltar" << std::endl;
        switch (lerOpcao("Opcao: ")) {
        case 0:
            return;
        case 1:
            mostrarRecomendacoes(jogador, ctx);
            break;
        case 2:
            adicionarGeneroFavorito(jogador, ctx);
            break;
        case 3: {
            Item* jogo = escolherJogo(ctx.loja.getCatalogo(), "Nome ou ID do jogo (0 para cancelar): ");
            if (jogo != nullptr) {
                comprar(jogador, *jogo);
            }
            break;
        }
        default:
            opcaoInvalida();
        }
    }
}

void menuSaldo(Jogador& jogador) {
    while (true) {
        std::cout << "\n===== SALDO E PAGAMENTOS =====\n"
                  << "Saldo: " << reais(jogador.getSaldo()) << "\n"
                  << "1. Adicionar saldo\n2. Cadastrar cartao\n3. Meus cartoes\n4. Remover cartao\n0. Voltar"
                  << std::endl;
        switch (lerOpcao("Opcao: ")) {
        case 0:
            return;
        case 1:
            adicionarSaldo(jogador);
            break;
        case 2:
            cadastrarCartao(jogador);
            break;
        case 3:
            listarCartoes(jogador);
            break;
        case 4:
            removerCartao(jogador);
            break;
        default:
            opcaoInvalida();
        }
    }
}

void menuPersonalizacao(Usuario& usuario) {
    Jogador* jogador = dynamic_cast<Jogador*>(&usuario);
    while (true) {
        Tema& tema = usuario.getTema();
        std::cout << "\n===== PERSONALIZACAO =====\n"
                  << "Fonte: " << tema.getFonte() << " | Cor de destaque: " << tema.getCorDetalhe()
                  << " | Sons: " << tema.getAudios() << " | Fundo: " << tema.getCorFundo() << "\n"
                  << "1. Mudar fonte\n2. Mudar cor de destaque\n3. Mudar sons\n4. Mudar cor de fundo"
                  << std::endl;
        if (jogador != nullptr) {
            std::cout << "5. Notificacoes: " << (jogador->getConfig().getNotificacoes() ? "ligadas" : "desligadas")
                      << " (alternar)" << std::endl;
        }
        std::cout << "0. Voltar" << std::endl;
        std::string escolha;
        switch (lerOpcao("Opcao: ")) {
        case 0:
            return;
        case 1:
            if (escolherDaLista("Fontes:", Tema::fontesDisponiveis(), tema.getFonte(), escolha)) {
                tema.mudarFonte(escolha);
            }
            break;
        case 2:
            if (escolherDaLista("Cores:", Tema::coresDisponiveis(), tema.getCorDetalhe(), escolha)) {
                tema.mudarCor(escolha);
            }
            break;
        case 3:
            if (escolherDaLista("Sons:", Tema::audiosDisponiveis(), tema.getAudios(), escolha)) {
                tema.mudarEstSons(escolha);
            }
            break;
        case 4:
            if (escolherDaLista("Cores de fundo:", Tema::coresFundoDisponiveis(), tema.getCorFundo(), escolha)) {
                tema.mudarCorFundo(escolha);
            }
            break;
        case 5:
            if (jogador == nullptr) {
                opcaoInvalida();
            } else if (jogador->getConfig().getNotificacoes()) {
                jogador->getConfig().desativarNotif();
            } else {
                jogador->getConfig().ativarNotif();
            }
            break;
        default:
            opcaoInvalida();
        }
    }
}

void menuCadastrarJogo(Desenvolvedor& dev, ContextoMenus& ctx) {
    std::string nome, genero, descricao, imagem;
    double tamanho = 0, preco = 0;
    if (!lerLinha("Nome do jogo (0 para cancelar): ", nome) || nome == "0") {
        return;
    }
    int tipo = lerOpcao("Tipo (1 = jogavel, 2 = midia, nao jogavel): ");
    if (tipo != 1 && tipo != 2) {
        std::cerr << "Erro: tipo invalido." << std::endl;
        return;
    }
    if (!lerNumero("Tamanho em GB: ", tamanho) || !lerLinha("Genero: ", genero) ||
        !lerNumero("Preco em R$: ", preco)) {
        std::cerr << "Erro: dado invalido." << std::endl;
        return;
    }
    int faixa = lerOpcao("Faixa etaria (0 para livre): ");
    if (faixa < 0) {
        std::cerr << "Erro: faixa etaria invalida." << std::endl;
        return;
    }
    if (!lerLinha("Descricao (- para pular): ", descricao) || !lerLinha("Caminho da imagem (- para pular): ", imagem)) {
        return;
    }
    try {
        Item* jogo = ctx.repositorio.cadastrarJogo(ctx.loja, &dev, tipo == 1, nome, tamanho, genero, preco, faixa,
                                                   descricao == "-" ? "" : descricao, imagem == "-" ? "" : imagem);
        std::cout << "Jogo cadastrado: [" << jogo->getIdItem() << "] " << jogo->getNome() << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Erro: " << e.what() << std::endl;
    }
}

void menuGerenciarJogos(Desenvolvedor& dev) {
    while (true) {
        const std::vector<Item*>& publicados = dev.getJogosPublicados();
        if (publicados.empty()) {
            std::cout << "Voce ainda nao publicou jogos." << std::endl;
            return;
        }
        std::cout << "\n===== MEUS JOGOS =====" << std::endl;
        for (const Item* jogo : publicados) {
            linhaJogo(*jogo);
        }
        bool cancelou = false;
        Item* jogo = escolherJogo(publicados, "Nome ou ID do jogo (0 para voltar): ", &cancelou);
        if (cancelou) {
            return;
        }
        if (jogo != nullptr) {
            gerenciarUmJogo(dev, *jogo);
        }
    }
}

void menuAvaliacoes(Desenvolvedor& dev) {
    if (dev.getJogosPublicados().empty()) {
        std::cout << "Voce ainda nao publicou jogos." << std::endl;
        return;
    }
    for (const Item* jogo : dev.getJogosPublicados()) {
        std::cout << "\n--- " << jogo->getNome() << " ---" << std::endl;
        jogo->mostrarAvaliacao();
    }
}
