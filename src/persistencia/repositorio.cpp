#include "../../include/persistencia/repositorio.hpp"
#include "../../include/item/jogojogavel.hpp"
#include "../../include/item/jogomidia.hpp"
#include "../../include/social/avaliacao.hpp"
#include "../../include/usuario/desenvolvedor.hpp"
#include "../../include/usuario/jogador.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <locale>
#include <map>
#include <sstream>
#include <stdexcept>
#include <ctime>
#include "../../include/item/fabricajogos.hpp"
#include "../../include/usuario/jogador.hpp"

namespace {

using Usuarios = std::vector<std::unique_ptr<Usuario>>;
using Campos = std::vector<std::string>;

Campos dividir(const std::string& linha) {
    Campos campos;
    std::string atual;
    std::stringstream ss(linha);
    while (std::getline(ss, atual, ';')) {
        campos.push_back(atual);
    }
    if (!linha.empty() && linha.back() == ';') {
        campos.push_back("");
    }
    return campos;
}

std::string limpar(std::string texto) {
    for (char& c : texto) {
        if (c == ';') c = ',';
        if (c == '\n' || c == '\r') c = ' ';
    }
    return texto;
}

bool temSeparador(const std::string& texto) {
    return texto.find_first_of(";\r\n") != std::string::npos;
}

template <typename T>
bool lerNumero(const std::string& texto, T& saida) {
    std::istringstream ss(texto);
    ss.imbue(std::locale::classic());
    return (ss >> saida) && (ss >> std::ws).eof();
}

std::string paraTexto(double valor) {
    std::ostringstream ss;
    ss.imbue(std::locale::classic());
    ss << std::setprecision(10) << valor;
    return ss.str();
}

std::vector<std::string> lerLinhas(const std::string& caminho) {
    std::vector<std::string> linhas;
    std::error_code ec;
    if (!std::filesystem::exists(caminho, ec)) {
        return linhas;
    }
    std::ifstream fin(caminho);
    if (!std::filesystem::is_regular_file(caminho, ec) || !fin) {
        throw std::runtime_error("Nao foi possivel ler " + caminho);
    }
    std::string linha;
    while (std::getline(fin, linha)) {
        if (!linha.empty() && linha.back() == '\r') {
            linha.pop_back();
        }
        if (!linha.empty() && linha[0] != '#') {
            linhas.push_back(linha);
        }
    }
    return linhas;
}

// Copia o arquivo atual para o .bak lendo e escrevendo os bytes. Evita std::filesystem::copy_file,
// que falha em alguns MinGW/Windows mesmo com overwrite_existing. Diz o motivo se nao conseguir.
bool copiarParaBackup(const std::string& origem, const std::string& destino, std::string& motivo) {
    std::ifstream entrada(origem, std::ios::binary);
    if (!entrada) {
        motivo = "nao foi possivel ler o arquivo atual";
        return false;
    }
    std::ofstream saida(destino, std::ios::binary | std::ios::trunc);
    if (!saida) {
        motivo = "nao foi possivel criar o .bak; ele pode estar aberto em outro programa ou somente leitura";
        return false;
    }
    if (entrada.peek() != std::ifstream::traits_type::eof()) {
        saida << entrada.rdbuf();  // arquivo vazio nao tem o que copiar
    }
    saida.flush();
    if (!saida) {
        motivo = "falha ao escrever o .bak";
        return false;
    }
    return true;
}

bool gravar(const std::string& pasta, const std::string& nome, const std::string& conteudo) {
    std::error_code ec;
    std::filesystem::create_directories(pasta, ec);
    if (ec) {
        std::cerr << "Nao foi possivel criar a pasta " << pasta << ": " << ec.message() << std::endl;
        return false;
    }
    const std::string caminho = pasta + "/" + nome;
    const std::string temporario = caminho + ".tmp";
    {
        std::ofstream fout(temporario, std::ios::trunc);
        fout << conteudo;
        fout.flush();
        if (!fout) {
            std::cerr << "Nao foi possivel gravar " << caminho << std::endl;
            std::filesystem::remove(temporario, ec);
            return false;
        }
    }
    if (std::filesystem::exists(caminho, ec)) {
        std::string motivo;
        if (!copiarParaBackup(caminho, caminho + ".bak", motivo)) {
            std::cerr << "Aviso: sem copia de seguranca de " << caminho << " (" << motivo << ")" << std::endl;
        }
    }
    // No Windows, rename() nao substitui um destino existente.
    // A versao anterior ja foi copiada para .bak acima.
    if (std::filesystem::exists(caminho, ec)) {
        ec.clear();
        std::filesystem::remove(caminho, ec);
        if (ec) {
            std::cerr << "Nao foi possivel substituir " << caminho << ": " << ec.message() << std::endl;
            std::filesystem::remove(temporario, ec);
            return false;
        }
    }
    ec.clear();
    std::filesystem::rename(temporario, caminho, ec);
    if (ec) {
        std::cerr << "Nao foi possivel atualizar " << caminho << ": " << ec.message() << std::endl;
        std::filesystem::remove(temporario, ec);
        return false;
    }
    return true;
}

void avisar(const std::string& arquivo, const std::string& linha) {
    std::cerr << "Registro invalido em " << arquivo << ": " << linha << std::endl;
}

std::map<std::string, Jogador*> jogadoresPorUsername(const Usuarios& usuarios) {
    std::map<std::string, Jogador*> mapa;
    for (const auto& u : usuarios) {
        if (Jogador* j = dynamic_cast<Jogador*>(u.get())) {
            mapa[j->getUsername()] = j;
        }
    }
    return mapa;
}

}

Repositorio::Repositorio(std::string pasta) : _pasta(pasta), _carregado(false) {}

void Repositorio::carregar(const Usuarios& usuarios, Loja& loja) {
    if (_carregado) {
        return;
    }
    _carregado = true;
    carregarJogos(usuarios, loja);
    carregarJogadores(usuarios, loja);
    carregarPersonalizacao(usuarios);
}

bool Repositorio::salvar(const Usuarios& usuarios, const Loja& loja) const {
    bool jogos = salvarJogos(loja);
    bool jogadores = salvarJogadores(usuarios);
    bool personalizacao = salvarPersonalizacao(usuarios);
    return jogos && jogadores && personalizacao;
}

void Repositorio::carregarEmprestimos(const Usuarios& usuarios, const Loja& loja,
                                     std::vector<std::unique_ptr<Emprestimo>>& emprestimos) const {
    auto jogadores = jogadoresPorUsername(usuarios);
    const std::string arquivo = _pasta + "/emprestimos.txt";
    for (const std::string& linha : lerLinhas(arquivo)) {
        Campos c = dividir(linha);
        int idJogo = 0;
        if (c.size() != 3 || !lerNumero(c[0], idJogo) || !jogadores.count(c[1]) || !jogadores.count(c[2])) {
            avisar(arquivo, linha);
            continue;
        }
        Item* jogo = loja.buscarJogo(idJogo);
        if (!jogo) { avisar(arquivo, linha); continue; }
        std::time_t agora = std::time(nullptr);
        std::tm inicio = *std::localtime(&agora);
        std::tm fim = inicio;
        fim.tm_mday += 30;
        std::mktime(&fim);
        try {
            auto emprestimo = std::make_unique<Emprestimo>(jogo, jogadores[c[1]], jogadores[c[2]], inicio, fim);
            if (emprestimo->emprestar()) emprestimos.push_back(std::move(emprestimo));
            else std::cerr << "Nao foi possivel restaurar emprestimo: " << emprestimo->getUltimoErro() << std::endl;
        } catch (const std::exception& e) { std::cerr << "Emprestimo ignorado: " << e.what() << std::endl; }
    }
}

bool Repositorio::salvarEmprestimos(const std::vector<std::unique_ptr<Emprestimo>>& emprestimos) const {
    std::ostringstream saida;
    saida << "# idJogo;usernameDono;usernameReceptor\n";
    for (const auto& e : emprestimos) {
        if (!e || !e->isAtivo()) continue;
        saida << e->getJogoEmprestado()->getIdItem() << ';' << limpar(e->getDono()->getUsername())
              << ';' << limpar(e->getReceptor()->getUsername()) << '\n';
    }
    return gravar(_pasta, "emprestimos.txt", saida.str());
}

bool Repositorio::anexarUsuario(int id, const std::string& tipo, const std::string& nome,
                                const std::string& username, const std::string& senha) const {
    if (temSeparador(tipo) || temSeparador(nome) || temSeparador(username) || temSeparador(senha)) {
        return false;
    }
    std::error_code erro;
    std::filesystem::create_directories(_pasta, erro);
    std::ofstream arquivo(_pasta + "/usuarios.txt", std::ios::app);
    if (!arquivo.is_open()) {
        return false;
    }
    arquivo << '\n' << id << ';' << tipo << ';' << nome << ';' << username << ';' << senha << '\n';
    arquivo.flush();
    return static_cast<bool>(arquivo);
}

Item* Repositorio::cadastrarJogo(Loja& loja, Desenvolvedor* dev, const std::string& nome,
                                 double armazenamento, const std::string& genero, double preco, int faixaEtaria,
                                 const std::string& descricao, const std::string& imagem) {
    if (dev == nullptr) {
        throw std::invalid_argument("O desenvolvedor nao pode estar vazio.");
    }
    if (temSeparador(nome) || temSeparador(genero) || temSeparador(descricao) || temSeparador(imagem)) {
        throw std::invalid_argument("Os textos nao podem ter ponto e virgula.");
    }
    std::unique_ptr<Item> jogo = std::make_unique<JogoMidia>(
        0, dev, nome, armazenamento, genero, preco, faixaEtaria);
    Item* ponteiro = jogo.get();
    _jogos.push_back(std::move(jogo));
    loja.adicionarAoCatalogo(ponteiro);
    ponteiro->setDescricao(descricao);
    ponteiro->setImagem(imagem);
    dev->publicarJogo(ponteiro);
    return ponteiro;
}

void Repositorio::carregarJogos(const Usuarios& usuarios, Loja& loja) {
    const std::string arquivo = _pasta + "/jogos.txt";
    std::map<std::string, Desenvolvedor*> devs;
    for (const auto& u : usuarios) {
        if (Desenvolvedor* d = dynamic_cast<Desenvolvedor*>(u.get())) {
            devs[d->getUsername()] = d;
        }
    }
    auto jogadores = jogadoresPorUsername(usuarios);
    std::map<int, Item*> porId;

    for (const std::string& linha : lerLinhas(arquivo)) {
        Campos c = dividir(linha);
        try {
            if (c[0] == "J" && (c.size() == 9 || c.size() == 11)) {
                int id = 0, faixa = 0;
                double arm = 0, preco = 0;
                if (!lerNumero(c[1], id) || !lerNumero(c[5], arm) ||
                    !lerNumero(c[7], preco) || !lerNumero(c[8], faixa) || !devs.count(c[3])) {
                    avisar(arquivo, linha);
                    continue;
                }
                std::unique_ptr<Item> jogo;
                if (c[2] == "Jogavel") {
                    jogo = criarJogoJogavel(id, devs[c[3]], c[4], arm, c[6], preco, faixa);
                } else if (c[2] == "Midia") {
                    jogo = std::make_unique<JogoMidia>(id, devs[c[3]], c[4], arm, c[6], preco, faixa);
                } else {
                    avisar(arquivo, linha);
                    continue;
                }
                Item* ponteiro = jogo.get();
                _jogos.push_back(std::move(jogo));
                porId[id] = ponteiro;
                loja.adicionarAoCatalogo(ponteiro);
                devs[c[3]]->publicarJogo(ponteiro);
                if (c.size() == 11) {
                    ponteiro->setDescricao(c[9]);
                    ponteiro->setImagem(c[10]);
                }
            } else if (c[0] == "T" && c.size() == 5) {
                int id = 0;
                if (!lerNumero(c[1], id) || !porId.count(id)) {
                    avisar(arquivo, linha);
                    continue;
                }
                porId[id]->adicionarTrofeu(Trofeu(c[2], c[3], c[4]));
            } else if (c[0] == "A" && c.size() == 5) {
                int id = 0, nota = 0;
                if (!lerNumero(c[1], id) || !lerNumero(c[3], nota) || !porId.count(id)) {
                    avisar(arquivo, linha);
                    continue;
                }
                Jogador* autor = jogadores.count(c[2]) ? jogadores[c[2]] : nullptr;
                porId[id]->adicionarAvaliacao(new Avaliacao(nota, c[4], autor));
            } else {
                avisar(arquivo, linha);
            }
        } catch (const std::invalid_argument&) {
            avisar(arquivo, linha);
        }
    }
}

void Repositorio::carregarJogadores(const Usuarios& usuarios, const Loja& loja) {
    const std::string arquivo = _pasta + "/jogadores.txt";
    auto jogadores = jogadoresPorUsername(usuarios);

    for (const std::string& linha : lerLinhas(arquivo)) {
        Campos c = dividir(linha);
        if (c.size() < 3 || !jogadores.count(c[1])) {
            avisar(arquivo, linha);
            continue;
        }
        Jogador* j = jogadores[c[1]];

        if (c[0] == "S" && c.size() == 3) {
            double saldo = 0;
            if (!lerNumero(c[2], saldo) || saldo < 0) {
                avisar(arquivo, linha);
                continue;
            }
            j->addSaldo(saldo - j->getSaldo());
        } else if (c[0] == "G" && c.size() == 3) {
            const auto& favs = j->getGenFav();
            if (std::find(favs.begin(), favs.end(), c[2]) == favs.end()) {
                j->addGeneroFav(c[2]);
            }
        } else if (c[0] == "F" && c.size() == 3) {
            if (!jogadores.count(c[2])) {
                avisar(arquivo, linha);
                continue;
            }
            Jogador* amigo = jogadores[c[2]];
            const auto& amigos = j->getAmigos();
            if (std::find(amigos.begin(), amigos.end(), amigo) == amigos.end()) {
                j->addAmigo(amigo);
            }
        } else if (c[0] == "T" && c.size() == 5) {
            bool tem = false;
            for (const Trofeu& t : j->getTrofeus()) {
                tem = tem || t.getNome() == c[2];
            }
            if (!tem) {
                j->conqTrofeu(Trofeu(c[2], c[3], c[4]));
            }
        } else if (c[0] == "B" && c.size() == 4) {
            int id = 0;
            Item* jogo = nullptr;
            if (lerNumero(c[2], id)) {
                jogo = loja.buscarJogo(id);
            }
            if (jogo == nullptr || (c[3] != "0" && c[3] != "1")) {
                avisar(arquivo, linha);
                continue;
            }
            j->getBiblioteca().adicionarJogo(jogo);
            if (c[3] == "1" && !j->getBiblioteca().instalar(jogo)) {
                std::cerr << "Nao foi possivel reinstalar " << jogo->getNome() << " para "
                          << j->getUsername() << ": " << j->getBiblioteca().getUltimoErro() << std::endl;
            }
        } else {
            avisar(arquivo, linha);
        }
    }
}

bool Repositorio::salvarJogos(const Loja& loja) const {
    std::ostringstream saida;
    saida << "# J;id;tipo;desenvolvedor;nome;armazenamento;genero;preco;faixaEtaria;descricao;imagem\n"
          << "# T;idJogo;nome;descricao;objetivo\n"
          << "# A;idJogo;autor;nota;comentario\n";
    for (const Item* jogo : loja.getCatalogo()) {
        const bool midia = dynamic_cast<const JogoMidia*>(jogo) != nullptr;
        saida << "J;" << jogo->getIdItem() << ';' << (midia ? "Midia" : "Jogavel") << ';'
              << limpar(jogo->getDev()->getUsername()) << ';' << limpar(jogo->getNome()) << ';'
              << paraTexto(jogo->getArmazenamento()) << ';' << limpar(jogo->getGenero()) << ';'
              << paraTexto(jogo->getPreco()) << ';' << jogo->getFaixaEtaria() << ';'
              << limpar(jogo->getDescricao()) << ';' << limpar(jogo->getImagem()) << '\n';
        for (const Trofeu& t : jogo->getListaTrofeus()) {
            saida << "T;" << jogo->getIdItem() << ';' << limpar(t.getNome()) << ';'
                  << limpar(t.getDescricao()) << ';' << limpar(t.getObjetivo()) << '\n';
        }
        for (const Avaliacao* a : jogo->getAvaliacoes()) {
            const std::string autor = a->getAutor() ? a->getAutor()->getUsername() : "";
            saida << "A;" << jogo->getIdItem() << ';' << limpar(autor) << ';' << a->getNota() << ';'
                  << limpar(a->getComentario()) << '\n';
        }
    }
    return gravar(_pasta, "jogos.txt", saida.str());
}

bool Repositorio::salvarJogadores(const Usuarios& usuarios) const {
    std::ostringstream saida;
    saida << "# S;username;saldo\n# G;username;genero\n# F;username;amigo\n"
          << "# T;username;nome;descricao;objetivo\n# B;username;idJogo;instalado(0/1)\n";
    for (const auto& u : usuarios) {
        Jogador* j = dynamic_cast<Jogador*>(u.get());
        if (j == nullptr) {
            continue;
        }
        const std::string nome = limpar(j->getUsername());
        saida << "S;" << nome << ';' << paraTexto(j->getSaldo()) << '\n';
        for (const std::string& g : j->getGenFav()) {
            saida << "G;" << nome << ';' << limpar(g) << '\n';
        }
        for (const Jogador* amigo : j->getAmigos()) {
            saida << "F;" << nome << ';' << limpar(amigo->getUsername()) << '\n';
        }
        for (const Trofeu& t : j->getTrofeus()) {
            saida << "T;" << nome << ';' << limpar(t.getNome()) << ';'
                  << limpar(t.getDescricao()) << ';' << limpar(t.getObjetivo()) << '\n';
        }
        Biblioteca& bib = j->getBiblioteca();
        for (const Item* jogo : bib.getJogosAdquiridos()) {
            if (bib.foiRecebido(jogo)) {
                continue;
            }
            const auto& inst = bib.getJogosInstalados();
            const bool instalado = std::find(inst.begin(), inst.end(), jogo) != inst.end();
            saida << "B;" << nome << ';' << jogo->getIdItem() << ';' << (instalado ? 1 : 0) << '\n';
        }
    }
    return gravar(_pasta, "jogadores.txt", saida.str());
}

// Formato: P;username;fonte;corDestaque;corFundo;notificacoes(0/1)
// (arquivos antigos, com um campo "sons" a mais antes de notificacoes, continuam sendo lidos)
// Vale para jogadores e desenvolvedores. Valores invalidos sao ignorados pelo proprio Tema.
void Repositorio::carregarPersonalizacao(const Usuarios& usuarios) {
    const std::string arquivo = _pasta + "/personalizacao.txt";
    for (const std::string& linha : lerLinhas(arquivo)) {
        Campos c = dividir(linha);
        // Formato atual tem 6 campos; o antigo tinha 7 (com "sons" no campo 5, hoje ignorado)
        if ((c.size() != 6 && c.size() != 7) || c[0] != "P" || (c.back() != "0" && c.back() != "1")) {
            avisar(arquivo, linha);
            continue;
        }
        const std::string& notificacoesTexto = c.back();
        Usuario* alvo = nullptr;
        for (const auto& u : usuarios) {
            if (u->getUsername() == c[1]) {
                alvo = u.get();
            }
        }
        if (alvo == nullptr) {
            avisar(arquivo, linha);
            continue;
        }
        Tema& tema = alvo->getTema();
        tema.mudarFonte(c[2]);
        tema.mudarCor(c[3]);
        tema.mudarCorFundo(c[4]);
        if (Jogador* j = dynamic_cast<Jogador*>(alvo)) {
            if (notificacoesTexto == "1") j->getConfig().ativarNotif();
            else j->getConfig().desativarNotif();
        }
    }
}

bool Repositorio::salvarPersonalizacao(const Usuarios& usuarios) const {
    std::ostringstream saida;
    saida << "# P;username;fonte;corDestaque;corFundo;notificacoes(0/1)\n";
    for (const auto& u : usuarios) {
        const Tema& tema = u->getTema();
        const Jogador* j = dynamic_cast<const Jogador*>(u.get());
        const bool notificacoes = j == nullptr || j->getConfig().getNotificacoes();
        saida << "P;" << limpar(u->getUsername()) << ';' << limpar(tema.getFonte()) << ';'
              << limpar(tema.getCorDetalhe()) << ';' << limpar(tema.getCorFundo()) << ';'
              << (notificacoes ? 1 : 0) << '\n';
    }
    return gravar(_pasta, "personalizacao.txt", saida.str());
}