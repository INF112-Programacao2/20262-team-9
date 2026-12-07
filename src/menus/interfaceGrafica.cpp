#include "../../include/menus/interfaceGrafica.hpp"
#include "../../include/usuario/jogador.hpp"
#include "../../include/usuario/desenvolvedor.hpp"
#include "../../include/item/item.hpp"
#include "../../include/social/avaliacao.hpp"
#include "../../include/item/cliquebobo.hpp"
#include "../../include/item/monstrobobo.hpp"
#include <fstream>
#include <ctime>
#include "../../include/social/emprestimo.hpp"
#include <set>

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cctype>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace {

const sf::Color FUNDO(10, 13, 24);
const sf::Color PAINEL(22, 28, 46);
const sf::Color PAINEL_CLARO(38, 48, 75);
const sf::Color AZUL(91, 145, 255);
const sf::Color TEXTO(239, 241, 250);
const sf::Color SECUNDARIO(157, 170, 196);

std::string formatarDinheiro(double valor) {
    std::ostringstream saida;
    saida << std::fixed << std::setprecision(2) << valor;
    std::string texto = saida.str();
    std::replace(texto.begin(), texto.end(), '.', ',');
    return texto;
}

bool carregarFonte(sf::Font& fonte) {
    const std::vector<std::string> caminhos = {
        "assets/fonts/Inter-Regular.ttf",
        "assets/fonts/arial.ttf",
        "assets/fonts/DejaVuSans.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
    };
    for (const auto& caminho : caminhos) {
        if (fonte.openFromFile(caminho)) return true;
    }
    return false;
}

void desenharTexto(sf::RenderWindow& janela, const sf::Font& fonte,
                   const std::string& conteudo, unsigned tamanho,
                   float x, float y, sf::Color cor = TEXTO) {
    sf::Text texto(fonte, conteudo, tamanho);
    texto.setFillColor(cor);
    texto.setPosition({x, y});
    janela.draw(texto);
}

bool dentro(const sf::FloatRect& area, sf::Vector2f ponto) {
    return area.contains(ponto);
}

bool botao(sf::RenderWindow& janela, const sf::Font& fonte,
           const std::string& texto, sf::FloatRect area,
           sf::Vector2f mouse, bool clicado, bool destaque = false) {
    const bool hover = dentro(area, mouse);
    sf::RectangleShape forma({area.size.x, area.size.y});
    forma.setPosition(area.position);
    forma.setFillColor(destaque ? (hover ? sf::Color(126, 138, 255) : AZUL)
                                : (hover ? PAINEL_CLARO : PAINEL));
    forma.setOutlineThickness(1.f);
    forma.setOutlineColor(destaque ? AZUL : sf::Color(57, 64, 87));
    janela.draw(forma);

    sf::Text rotulo(fonte, texto, 17);
    rotulo.setFillColor(TEXTO);
    const auto limites = rotulo.getLocalBounds();
    rotulo.setPosition({area.position.x + (area.size.x - limites.size.x) / 2.f,
                        area.position.y + (area.size.y - limites.size.y) / 2.f - 4.f});
    janela.draw(rotulo);
    return hover && clicado;
}

void campo(sf::RenderWindow& janela, const sf::Font& fonte,
           const std::string& titulo, const std::string& valor,
           float x, float y, bool selecionado) {
    desenharTexto(janela, fonte, titulo, 14, x, y, SECUNDARIO);
    sf::RectangleShape caixa({390.f, 48.f});
    caixa.setPosition({x, y + 24.f});
    caixa.setFillColor(PAINEL);
    caixa.setOutlineThickness(1.5f);
    caixa.setOutlineColor(selecionado ? AZUL : sf::Color(57, 64, 87));
    janela.draw(caixa);
    desenharTexto(janela, fonte, valor.empty() ? "Digite aqui..." : valor,
                  17, x + 14.f, y + 36.f, valor.empty() ? SECUNDARIO : TEXTO);
}

} // namespace

void modoGrafico(ContextoMenus& ctx) {
    sf::RenderWindow janela(sf::VideoMode({1280u, 800u}), "NEXUS | Game Console");
    janela.setFramerateLimit(60);

    sf::Font fonte;
    if (!carregarFonte(fonte)) {
        std::cerr << "Nao foi encontrada uma fonte. Coloque Inter-Regular.ttf em assets/fonts/.\n";
        return;
    }

    enum class Tela { Login, Inicio, Loja, Biblioteca, Recomendacoes, Amigos, Trofeus, Notificacoes, Carteira, Publicados, Perfil };
    Tela tela = Tela::Login;
    Usuario* usuarioLogado = nullptr;
    Jogador* jogador = nullptr;
    std::string username;
    std::string senha;
    std::string nomeCadastro;
    bool campoSenha = false;
    bool modoCadastro = false;
    bool cadastroDesenvolvedor = false;
    int campoCadastro = 0;
    std::string aviso = "Entre com sua conta para continuar";
    Item* jogoSelecionado = nullptr;
    bool mostrarDetalhe = false;
    std::string busca;
    bool campoBuscaAtivo = false;
    bool modoAvaliacao = false;
    int notaAvaliacao = 5;
    std::string comentarioAvaliacao;

    std::size_t pagina = 0;
    bool formulario = false; // cadastro de jogo pelo desenvolvedor
    std::string dados[6];
    int ativo = 0;
    int extra = 0; // 0 nada, 1 emprestar, 2 comentarios
    Item* partida = nullptr; // minigame aberto na janela
    std::string relato;
    bool premiado = false;
    Tela telaAnterior = tela;

    while (janela.isOpen()) {
        bool clicado = false;
        sf::Vector2f mouse = janela.mapPixelToCoords(sf::Mouse::getPosition(janela));

        while (const std::optional evento = janela.pollEvent()) {
            if (evento->is<sf::Event::Closed>()) janela.close();
            if (const auto* tecla = evento->getIf<sf::Event::KeyPressed>()) {
                if (modoAvaliacao) {
                    if (tecla->code == sf::Keyboard::Key::Backspace && !comentarioAvaliacao.empty()) comentarioAvaliacao.pop_back();
                    if (tecla->code == sf::Keyboard::Key::Escape) modoAvaliacao = false;
                }
                if (tela == Tela::Login && tecla->code == sf::Keyboard::Key::Tab) {
                    if (modoCadastro) campoCadastro = (campoCadastro + 1) % 3;
                    else campoSenha = !campoSenha;
                }
                if (tela == Tela::Login && !modoCadastro && tecla->code == sf::Keyboard::Key::Enter) {
                    for (const auto& usuario : ctx.usuarios) {
                        if (usuario->getUsername() == username && usuario->login(senha)) {
                            usuarioLogado = usuario.get();
                            jogador = dynamic_cast<Jogador*>(usuarioLogado);
                            tela = Tela::Inicio;
                            aviso = "Bem-vindo de volta, " + usuarioLogado->getNome() + "!";
                            break;
                        }
                    }
                    if (!usuarioLogado) aviso = "Usuario ou senha incorretos.";
                }
                if (tela == Tela::Loja && campoBuscaAtivo && tecla->code == sf::Keyboard::Key::Backspace && !busca.empty()) busca.pop_back();
                if (tela == Tela::Login && tecla->code == sf::Keyboard::Key::Backspace) {
                    std::string& campoAtual = modoCadastro
                        ? (campoCadastro == 0 ? nomeCadastro : (campoCadastro == 1 ? username : senha))
                        : (campoSenha ? senha : username);
                    if (!campoAtual.empty()) campoAtual.pop_back();
                }
                if (tecla->code == sf::Keyboard::Key::Escape && mostrarDetalhe && !modoAvaliacao) mostrarDetalhe = false;
                else if (tecla->code == sf::Keyboard::Key::Escape && tela == Tela::Loja) { busca.clear(); campoBuscaAtivo = false; }
            }
            if (const auto* texto = evento->getIf<sf::Event::TextEntered>()) {
                if (formulario) {
                    if (texto->unicode == 8 && !dados[ativo].empty()) dados[ativo].pop_back();
                    else if (texto->unicode == 9) ativo = (ativo + 1) % 6;
                    else if (texto->unicode >= 32 && texto->unicode < 127 && texto->unicode != ';' && dados[ativo].size() < 50)
                        dados[ativo] += static_cast<char>(texto->unicode);
                }
                if (modoAvaliacao && texto->unicode >= 32 && texto->unicode < 127 && comentarioAvaliacao.size() < 120)
                    comentarioAvaliacao += static_cast<char>(texto->unicode);
                if (tela == Tela::Loja && campoBuscaAtivo && texto->unicode >= 32 && texto->unicode < 127 && busca.size() < 35) busca += static_cast<char>(texto->unicode);
                if (tela == Tela::Login && texto->unicode >= 32 && texto->unicode < 127) {
                    std::string& campoAtual = modoCadastro
                        ? (campoCadastro == 0 ? nomeCadastro : (campoCadastro == 1 ? username : senha))
                        : (campoSenha ? senha : username);
                    if (campoAtual.size() < 32) campoAtual += static_cast<char>(texto->unicode);
                }
            }
            if (const auto* clique = evento->getIf<sf::Event::MouseButtonPressed>()) {
                clicado = true;
                if (tela == Tela::Loja) {
                    const sf::Vector2f pos = janela.mapPixelToCoords(clique->position);
                    campoBuscaAtivo = dentro({{790.f, 96.f}, {400.f, 42.f}}, pos);
                }
                if (tela == Tela::Login) {
                    const sf::Vector2f posicao = janela.mapPixelToCoords(clique->position);
                    if (modoCadastro) {
                        if (dentro({{90.f, 374.f}, {390.f, 48.f}}, posicao)) campoCadastro = 0;
                        if (dentro({{90.f, 464.f}, {390.f, 48.f}}, posicao)) campoCadastro = 1;
                        if (dentro({{90.f, 554.f}, {390.f, 48.f}}, posicao)) campoCadastro = 2;
                    } else {
                        if (dentro({{90.f, 434.f}, {390.f, 48.f}}, posicao)) campoSenha = false;
                        if (dentro({{90.f, 534.f}, {390.f, 48.f}}, posicao)) campoSenha = true;
                    }
                }
            }
        }

        mouse = janela.mapPixelToCoords(sf::Mouse::getPosition(janela));
        janela.clear(FUNDO);
        // Com a janela de detalhes aberta, o clique vale so para ela
        const bool cliqueModal = mostrarDetalhe && clicado;
        if (mostrarDetalhe) clicado = false;
        const bool cliquePartida = partida && (clicado || cliqueModal);
        if (partida) clicado = false;
        if (tela != telaAnterior) { pagina = 0; formulario = false; telaAnterior = tela; }
        sf::RectangleShape faixaSuperior({1280.f, 4.f});
        faixaSuperior.setFillColor(AZUL);
        janela.draw(faixaSuperior);

        if (tela == Tela::Login) {
            sf::RectangleShape faixa({650.f, 800.f});
            faixa.setFillColor(sf::Color(20, 24, 40));
            faixa.setPosition({630.f, 0.f});
            janela.draw(faixa);

            desenharTexto(janela, fonte, "NEXUS", 24, 90, 64, AZUL);
            desenharTexto(janela, fonte, "SEU UNIVERSO DE JOGOS.", 34, 90, 170);
            desenharTexto(janela, fonte, "Tudo o que voce joga, em um so lugar.", 17, 90, 224, SECUNDARIO);
            desenharTexto(janela, fonte, modoCadastro ? "CRIAR CONTA" : "ENTRAR", 27, 90, 290);

            if (modoCadastro) {
                campo(janela, fonte, "NOME DE EXIBICAO", nomeCadastro, 90, 340, campoCadastro == 0);
                campo(janela, fonte, "NOME DE USUARIO", username, 90, 430, campoCadastro == 1);
                campo(janela, fonte, "SENHA  (TAB PARA ALTERNAR)", std::string(senha.size(), '*'), 90, 520, campoCadastro == 2);
                desenharTexto(janela, fonte, cadastroDesenvolvedor ? "TIPO DE CONTA: DESENVOLVEDOR" : "TIPO DE CONTA: JOGADOR", 13, 90, 600, SECUNDARIO);
                if (botao(janela, fonte, cadastroDesenvolvedor ? "TIPO: JOGADOR" : "TIPO: DESENVOLVEDOR", {{90.f, 625.f}, {190.f, 48.f}}, mouse, clicado)) {
                    cadastroDesenvolvedor = !cadastroDesenvolvedor;
                }
                if (botao(janela, fonte, "CADASTRAR", {{290.f, 625.f}, {190.f, 48.f}}, mouse, clicado, true)) {
                    if (nomeCadastro.empty() || username.empty() || senha.empty()) {
                        aviso = "Preencha todos os campos.";
                    } else if (nomeCadastro.find(';') != std::string::npos ||
                               (username + senha).find_first_of("; ") != std::string::npos) {
                        aviso = "Nao use ; nos campos nem espaco em usuario e senha.";
                    } else {
                        bool existe = false;
                        for (const auto& conta : ctx.usuarios)
                            if (conta->getUsername() == username) existe = true;
                        if (existe) aviso = "Este nome de usuario ja esta em uso.";
                        else {
                            if (cadastroDesenvolvedor)
                                ctx.usuarios.push_back(std::make_unique<Desenvolvedor>(nomeCadastro, username, senha));
                            else
                                ctx.usuarios.push_back(std::make_unique<Jogador>(nomeCadastro, username, senha));
                            usuarioLogado = ctx.usuarios.back().get();
                            jogador = dynamic_cast<Jogador*>(usuarioLogado);
                            usuarioLogado->login(senha);
                            std::ofstream contas("arquivosInformacoes/usuarios.txt", std::ios::app);
                            contas << '\n' << usuarioLogado->getIdUsuario() << ';' << (jogador ? "Jogador" : "Desenvolvedor")
                                   << ';' << nomeCadastro << ';' << username << ';' << senha << '\n';
                            ctx.repositorio.salvar(ctx.usuarios, ctx.loja);
                            tela = Tela::Inicio;
                            aviso = "Conta criada com sucesso.";
                            modoCadastro = false;
                        }
                    }
                }
                if (botao(janela, fonte, "VOLTAR AO LOGIN", {{90.f, 690.f}, {390.f, 40.f}}, mouse, clicado)) {
                    modoCadastro = false;
                    nomeCadastro.clear(); username.clear(); senha.clear();
                }
            } else {
                campo(janela, fonte, "NOME DE USUARIO", username, 90, 410, !campoSenha);
                campo(janela, fonte, "SENHA  (TAB PARA ALTERNAR)", std::string(senha.size(), '*'), 90, 510, campoSenha);
                if (botao(janela, fonte, "ENTRAR", {{90.f, 625.f}, {190.f, 54.f}}, mouse, clicado, true)) {
                    usuarioLogado = nullptr;
                    for (const auto& conta : ctx.usuarios) {
                        if (conta->getUsername() == username && conta->login(senha)) {
                            usuarioLogado = conta.get();
                            break;
                        }
                    }
                    if (usuarioLogado) {
                        jogador = dynamic_cast<Jogador*>(usuarioLogado);
                        tela = Tela::Inicio;
                        aviso = "Bem-vindo, " + usuarioLogado->getNome();
                    } else aviso = "Nome de usuario ou senha incorretos.";
                }
                if (botao(janela, fonte, "CRIAR CONTA", {{290.f, 625.f}, {190.f, 54.f}}, mouse, clicado)) {
                    modoCadastro = true;
                    campoCadastro = 0;
                    campoSenha = false;
                }
            }
            desenharTexto(janela, fonte, aviso, 13, 90, 744,
                aviso.find("incorretos") != std::string::npos ? sf::Color(255, 130, 130) : SECUNDARIO);

            sf::CircleShape circulo(170.f);
            circulo.setPosition({825.f, 220.f});
            circulo.setFillColor(sf::Color(34, 42, 75));
            circulo.setOutlineThickness(2.f);
            circulo.setOutlineColor(sf::Color(74, 88, 155));
            janela.draw(circulo);
            desenharTexto(janela, fonte, "JOGAR", 52, 905, 345, TEXTO);
            desenharTexto(janela, fonte, "DESCUBRA  /  JOGUE  /  CONECTE-SE", 14, 820, 610, SECUNDARIO);

        } else {
            // Barra lateral
            sf::RectangleShape lateral({235.f, 800.f});
            lateral.setFillColor(sf::Color(19, 22, 35));
            janela.draw(lateral);
            desenharTexto(janela, fonte, "NEXUS", 25, 28, 35, AZUL);
            desenharTexto(janela, fonte, "CENTRAL DE JOGOS", 10, 30, 68, SECUNDARIO);

            std::vector<std::pair<std::string, Tela>> opcoes;
            opcoes.push_back({"Inicio", Tela::Inicio});
            if (jogador) {
                opcoes.push_back({"Loja", Tela::Loja});
                opcoes.push_back({"Biblioteca", Tela::Biblioteca});
                opcoes.push_back({"Recomendacoes", Tela::Recomendacoes});
                opcoes.push_back({"Amigos", Tela::Amigos});
                opcoes.push_back({"Trofeus", Tela::Trofeus});
                opcoes.push_back({"Notificacoes", Tela::Notificacoes});
                opcoes.push_back({"Carteira", Tela::Carteira});
            } else {
                opcoes.push_back({"Meus jogos", Tela::Publicados});
            }
            opcoes.push_back({"Meu perfil", Tela::Perfil});
            float y = 145.f;
            for (const auto& opcao : opcoes) {
                const bool ativo = tela == opcao.second;
                sf::FloatRect area({18.f, y}, {199.f, 48.f});
                if (botao(janela, fonte, opcao.first, area, mouse, clicado, ativo)) {
                    tela = opcao.second;
                    mostrarDetalhe = false;
                }
                y += 60.f;
            }
            desenharTexto(janela, fonte, usuarioLogado->getNome(), 14, 28, 710);
            desenharTexto(janela, fonte, "@" + usuarioLogado->getUsername(), 11, 28, 735, SECUNDARIO);
            if (botao(janela, fonte, "Sair da conta", {{18.f, 755.f}, {199.f, 34.f}}, mouse, clicado)) {
                usuarioLogado->logout();
                ctx.repositorio.salvar(ctx.usuarios, ctx.loja);
                usuarioLogado = nullptr;
                jogador = nullptr;
                username.clear(); senha.clear(); tela = Tela::Login;
                jogoSelecionado = nullptr; mostrarDetalhe = false; modoAvaliacao = false;
                busca.clear(); aviso.clear(); clicado = false; formulario = false;
                janela.display();
                continue;
            }

            desenharTexto(janela, fonte,
                tela == Tela::Inicio ? "Seu espaco de jogos" :
                tela == Tela::Loja ? "Explore a loja" :
                tela == Tela::Biblioteca ? "Sua biblioteca" :
                tela == Tela::Recomendacoes ? "Escolhas para voce" :
                tela == Tela::Amigos ? "Comunidade" :
                tela == Tela::Trofeus ? "Suas conquistas" :
                tela == Tela::Notificacoes ? "Central de notificacoes" :
                tela == Tela::Carteira ? "Sua carteira digital" :
                tela == Tela::Publicados ? "Seus jogos publicados" : "Seu perfil",
                30, 280, 45);
            sf::RectangleShape linhaTitulo({930.f, 2.f});
            linhaTitulo.setPosition({280.f, 91.f});
            linhaTitulo.setFillColor(sf::Color(48, 56, 88));
            janela.draw(linhaTitulo);
            sf::CircleShape brilho(4.f);
            brilho.setPosition({280.f, 87.f});
            brilho.setFillColor(AZUL);
            janela.draw(brilho);

            if (tela == Tela::Inicio || tela == Tela::Loja || tela == Tela::Biblioteca || tela == Tela::Recomendacoes || (tela == Tela::Publicados && jogador)) {
                std::vector<Item*> jogos;
                if (tela == Tela::Biblioteca && jogador)
                    jogos = jogador->getBiblioteca().getJogosAdquiridos();
                else if (tela == Tela::Recomendacoes && jogador)
                    jogos = ctx.loja.recomendar(jogador);
                else if (tela == Tela::Inicio || tela == Tela::Loja)
                    jogos = ctx.loja.getCatalogo();

                desenharTexto(janela, fonte,
                    tela == Tela::Biblioteca ? "JOGOS ADQUIRIDOS" :
                    tela == Tela::Recomendacoes ? "BASEADO NOS SEUS GENEROS FAVORITOS" :
                    tela == Tela::Publicados ? "PUBLICADOS POR VOCE" : "EM DESTAQUE",
                    13, 282, 105, SECUNDARIO);
                if (tela == Tela::Loja) {
                    sf::RectangleShape buscaBox({400.f, 42.f});
                    buscaBox.setPosition({790.f, 96.f});
                    buscaBox.setFillColor(PAINEL);
                    buscaBox.setOutlineThickness(1.5f);
                    buscaBox.setOutlineColor(campoBuscaAtivo ? AZUL : sf::Color(57, 64, 87));
                    janela.draw(buscaBox);
                    desenharTexto(janela, fonte, busca.empty() ? "Buscar jogo pelo nome..." : busca, 14, 805, 108, busca.empty() ? SECUNDARIO : TEXTO);
                    desenharTexto(janela, fonte, "Clique para buscar | ESC para limpar", 10, 805, 141, SECUNDARIO);
                    if (busca.empty() == false) {
                        jogos.erase(std::remove_if(jogos.begin(), jogos.end(), [&](Item* item) {
                            std::string nome = item->getNome();
                            std::string termo = busca;
                            std::transform(nome.begin(), nome.end(), nome.begin(), ::tolower);
                            std::transform(termo.begin(), termo.end(), termo.begin(), ::tolower);
                            return nome.find(termo) == std::string::npos;
                        }), jogos.end());
                    }
                }
                const float largura = 218.f;
                const float altura = 245.f;
                if (pagina * 8 >= jogos.size()) pagina = 0;
                if (pagina > 0 && botao(janela, fonte, "Anterior", {{930.f, 725.f}, {120.f, 34.f}}, mouse, clicado)) --pagina;
                if ((pagina + 1) * 8 < jogos.size() && botao(janela, fonte, "Proxima", {{1060.f, 725.f}, {120.f, 34.f}}, mouse, clicado)) ++pagina;
                for (std::size_t i = 0; i < 8 && pagina * 8 + i < jogos.size(); ++i) {
                    Item* item = jogos[pagina * 8 + i];
                    const float x = 282.f + static_cast<float>(i % 4) * 235.f;
                    const float yy = (tela == Tela::Loja ? 175.f : 145.f) + static_cast<float>(i / 4) * 280.f;
                    sf::RectangleShape cartao({largura, altura});
                    cartao.setPosition({x, yy});
                    cartao.setFillColor(PAINEL);
                    cartao.setOutlineThickness(1.f);
                    cartao.setOutlineColor(sf::Color(51, 58, 82));
                    janela.draw(cartao);
                    sf::RectangleShape capa({largura - 2.f, 135.f});
                    capa.setPosition({x + 1.f, yy + 1.f});
                    capa.setFillColor(sf::Color(42 + static_cast<int>(i * 9), 48 + static_cast<int>(i * 5), 82 + static_cast<int>(i * 7)));
                    janela.draw(capa);
                    sf::RectangleShape faixa({largura - 2.f, 4.f});
                    faixa.setPosition({x + 1.f, yy + 132.f});
                    faixa.setFillColor(i % 2 == 0 ? AZUL : sf::Color(73, 190, 181));
                    janela.draw(faixa);
                    desenharTexto(janela, fonte, item->getNome(), 16, x + 13.f, yy + 150.f);
                    desenharTexto(janela, fonte, item->getGenero(), 12, x + 13.f, yy + 178.f, SECUNDARIO);
                    desenharTexto(janela, fonte, "R$ " + formatarDinheiro(item->getPreco()), 13, x + 13.f, yy + 210.f, AZUL);
                    if (tela == Tela::Biblioteca && jogador) {
                        const auto& instalados = jogador->getBiblioteca().getJogosInstalados();
                        const bool instalado = std::find(instalados.begin(), instalados.end(), item) != instalados.end();
                        if (botao(janela, fonte, instalado ? "Remover" : "Instalar",
                                  {{x + 8.f, yy + 202.f}, {96.f, 30.f}}, mouse, clicado)) {
                            try {
                                bool ok = instalado ? jogador->getBiblioteca().desinstalar(item)
                                                    : jogador->getBiblioteca().instalar(item);
                                aviso = ok ? (instalado ? "Jogo desinstalado." : "Jogo instalado.")
                                           : jogador->getBiblioteca().getUltimoErro();
                            } catch (const std::exception& e) { aviso = e.what(); }
                        }
                    }
                    if (botao(janela, fonte, "Detalhes", {{x + 112.f, yy + 202.f}, {98.f, 30.f}}, mouse, clicado)) {
                        jogoSelecionado = item;
                        mostrarDetalhe = true;
                        extra = 0;
                        modoAvaliacao = false;
                    }
                }
                if (jogos.empty()) desenharTexto(janela, fonte, tela == Tela::Recomendacoes ? "Ainda nao ha recomendacoes. Favorite alguns generos." : "Ainda nao ha jogos para mostrar.", 17, 285, 190, SECUNDARIO);
            } else if (tela == Tela::Amigos && jogador) {
                desenharTexto(janela, fonte, "SEUS AMIGOS", 13, 285, 110, SECUNDARIO);
                float yAmigo = 145.f;
                const auto& amigos = jogador->getAmigos();
                if (amigos.empty()) desenharTexto(janela, fonte, "Voce ainda nao tem amigos.", 16, 285, yAmigo, SECUNDARIO);
                for (auto* amigo : amigos) {
                    if (!amigo) continue;
                    sf::RectangleShape linha({650.f, 54.f}); linha.setPosition({285.f, yAmigo});
                    linha.setFillColor(PAINEL); janela.draw(linha);
                    desenharTexto(janela, fonte, amigo->getNome() + "  @" + amigo->getUsername(), 15, 302, yAmigo + 16.f);
                    yAmigo += 62.f;
                }
                yAmigo += 20.f;
                desenharTexto(janela, fonte, "JOGADORES DA COMUNIDADE", 13, 285, yAmigo, SECUNDARIO);
                yAmigo += 32.f;
                for (const auto& conta : ctx.usuarios) {
                    auto* outro = dynamic_cast<Jogador*>(conta.get());
                    if (!outro || outro == jogador) continue;
                    bool jaAmigo = std::find(jogador->getAmigos().begin(), jogador->getAmigos().end(), outro) != jogador->getAmigos().end();
                    bool pedidoPendente = std::any_of(outro->getPedidos().begin(), outro->getPedidos().end(),
                        [jogador](PedidoAmizade p) { return p.getRemetente() == jogador; });
                    sf::RectangleShape linha({650.f, 50.f}); linha.setPosition({285.f, yAmigo});
                    linha.setFillColor(PAINEL); janela.draw(linha);
                    desenharTexto(janela, fonte, outro->getNome() + "  @" + outro->getUsername(), 14, 302, yAmigo + 14.f);
                    if (!jaAmigo && !pedidoPendente && botao(janela, fonte, "Adicionar", {{790.f, yAmigo + 8.f}, {125.f, 34.f}}, mouse, clicado, true)) {
                        jogador->solicitarAmizade(outro);
                        outro->receberNotif(Notificacao("Pedido de amizade de " + jogador->getNome()));
                        aviso = "Pedido de amizade enviado.";
                    } else if (jaAmigo) desenharTexto(janela, fonte, "Amigos", 13, 820, yAmigo + 16.f, AZUL);
                    else if (pedidoPendente) desenharTexto(janela, fonte, "Enviado", 13, 820, yAmigo + 16.f, SECUNDARIO);
                    yAmigo += 57.f;
                    if (yAmigo > 550.f) break;
                }
                float yPedido = 610.f;
                desenharTexto(janela, fonte, "PEDIDOS RECEBIDOS", 13, 285, yPedido, SECUNDARIO);
                yPedido += 28.f;
                auto& pedidos = jogador->getPedidos();
                for (std::size_t i = 0; i < pedidos.size() && i < 2; ++i) {
                    auto* remetente = pedidos[i].getRemetente();
                    if (!remetente) continue;
                    desenharTexto(janela, fonte, remetente->getNome(), 13, 300, yPedido + 8.f);
                    if (botao(janela, fonte, "Aceitar", {{650.f, yPedido}, {95.f, 32.f}}, mouse, clicado, true)) {
                        jogador->aceitarAmizade(&pedidos[i]); aviso = "Pedido aceito.";
                    }
                    if (botao(janela, fonte, "Recusar", {{755.f, yPedido}, {95.f, 32.f}}, mouse, clicado)) {
                        jogador->negarAmizade(&pedidos[i]); aviso = "Pedido recusado.";
                    }
                    yPedido += 38.f;
                }
            } else if (tela == Tela::Trofeus && jogador) {
                desenharTexto(janela, fonte, "CONQUISTAS DESBLOQUEADAS", 13, 285, 110, SECUNDARIO);
                const auto& ganhos = jogador->getTrofeus();
                float yTrofeu = 105.f;
                for (const Item* item : ctx.loja.getCatalogo()) {
                    for (const auto& trofeu : item->getListaTrofeus()) {
                        if (yTrofeu > 700.f) break;
                        const bool aberto = std::any_of(ganhos.begin(), ganhos.end(),
                            [&](const auto& t) { return t.getNome() == trofeu.getNome(); });
                        sf::RectangleShape cartao({865.f, 68.f}); cartao.setPosition({285.f, yTrofeu});
                        cartao.setFillColor(PAINEL); janela.draw(cartao);
                        sf::CircleShape medalha(17.f); medalha.setPosition({305.f, yTrofeu + 17.f});
                        medalha.setFillColor(aberto ? AZUL : sf::Color(70, 74, 90)); janela.draw(medalha);
                        desenharTexto(janela, fonte, trofeu.getNome() + "  (" + item->getNome() + ")", 16, 355, yTrofeu + 10.f, aberto ? TEXTO : SECUNDARIO);
                        desenharTexto(janela, fonte, trofeu.getDescricao(), 12, 355, yTrofeu + 40.f, SECUNDARIO);
                        desenharTexto(janela, fonte, aberto ? "DESBLOQUEADO" : "TRANCADO", 13, 1000, yTrofeu + 25.f, aberto ? AZUL : SECUNDARIO);
                        yTrofeu += 76.f;
                    }
                }
            } else if (tela == Tela::Notificacoes && jogador) {
                auto& notificacoes = jogador->getNotificacoes();
                std::size_t naoLidas = 0;
                for (const auto& n : notificacoes) if (!n.isLida()) ++naoLidas;
                desenharTexto(janela, fonte, "VOCE TEM " + std::to_string(naoLidas) + " NOTIFICACAO(ES) NAO LIDA(S)", 13, 285, 112, SECUNDARIO);
                if (botao(janela, fonte, "MARCAR TODAS COMO LIDAS", {{850.f, 105.f}, {300.f, 38.f}}, mouse, clicado, true)) {
                    for (auto& n : notificacoes) n.marcarComoLida();
                    ctx.repositorio.salvar(ctx.usuarios, ctx.loja);
                    aviso = "Todas as notificacoes foram marcadas como lidas.";
                }
                float yNotif = 160.f;
                for (auto& n : notificacoes) {
                    sf::RectangleShape linha({865.f, 62.f});
                    linha.setPosition({285.f, yNotif});
                    linha.setFillColor(n.isLida() ? PAINEL : sf::Color(39, 47, 75));
                    linha.setOutlineThickness(1.f);
                    linha.setOutlineColor(n.isLida() ? sf::Color(51, 58, 82) : AZUL);
                    janela.draw(linha);
                    desenharTexto(janela, fonte, n.getMensagem(), 14, 305.f, yNotif + 12.f, n.isLida() ? SECUNDARIO : TEXTO);
                    desenharTexto(janela, fonte, n.isLida() ? "LIDA" : "NAO LIDA", 10, 305.f, yNotif + 39.f, n.isLida() ? SECUNDARIO : AZUL);
                    if (!n.isLida() && botao(janela, fonte, "Marcar como lida", {{970.f, yNotif + 14.f}, {160.f, 34.f}}, mouse, clicado)) {
                        n.marcarComoLida();
                        ctx.repositorio.salvar(ctx.usuarios, ctx.loja);
                        aviso = "Notificacao marcada como lida.";
                    }
                    yNotif += 74.f;
                    if (yNotif > 700.f) break;
                }
                if (notificacoes.empty()) desenharTexto(janela, fonte, "Sua caixa de notificacoes esta vazia.", 17, 285.f, 165.f, SECUNDARIO);
            } else if (tela == Tela::Carteira && jogador) {
                sf::RectangleShape painelSaldo({865.f, 170.f});
                painelSaldo.setPosition({285.f, 135.f});
                painelSaldo.setFillColor(PAINEL);
                painelSaldo.setOutlineThickness(1.f);
                painelSaldo.setOutlineColor(sf::Color(59, 72, 112));
                janela.draw(painelSaldo);
                desenharTexto(janela, fonte, "SALDO DISPONIVEL", 13, 315.f, 165.f, SECUNDARIO);
                desenharTexto(janela, fonte, "R$ " + formatarDinheiro(jogador->getSaldo()), 38, 315.f, 200.f, AZUL);
                desenharTexto(janela, fonte, "ADICIONAR CREDITOS", 14, 285.f, 345.f, SECUNDARIO);
                desenharTexto(janela, fonte, "Escolha um valor para adicionar a sua carteira:", 13, 285.f, 375.f, SECUNDARIO);
                const int valores[] = {25, 50, 100, 200};
                for (int i = 0; i < 4; ++i) {
                    const float x = 285.f + static_cast<float>(i) * 145.f;
                    if (botao(janela, fonte, "+ R$ " + std::to_string(valores[i]), {{x, 420.f}, {130.f, 52.f}}, mouse, clicado, i == 1)) {
                        jogador->addSaldo(static_cast<double>(valores[i]));
                        ctx.repositorio.salvar(ctx.usuarios, ctx.loja);
                        aviso = "R$ " + formatarDinheiro(valores[i]) + " adicionados a carteira.";
                    }
                }
                desenharTexto(janela, fonte, "Esta e uma simulacao de carteira para o projeto. Nenhuma cobranca real e realizada.", 12, 285.f, 510.f, SECUNDARIO);
                desenharTexto(janela, fonte, "Historico de compras e pagamentos reais nao esta habilitado.", 11, 285.f, 540.f, SECUNDARIO);
            } else if (tela == Tela::Publicados && !jogador) {
                if (auto* dev = dynamic_cast<Desenvolvedor*>(usuarioLogado)) {
                    const auto& publicados = dev->getJogosPublicados();
                    desenharTexto(janela, fonte, "GERENCIE PRECO E ARMAZENAMENTO DOS SEUS JOGOS", 12, 285, 110, SECUNDARIO);
                    float y = 145.f;
                    if (!formulario && botao(janela, fonte, "+ Novo jogo", {{1010.f, 100.f}, {175.f, 36.f}}, mouse, clicado, true)) {
                        formulario = true;
                        for (auto& d : dados) d.clear();
                        ativo = 0;
                        aviso.clear();
                        clicado = false;
                    }
                    if (pagina * 5 >= publicados.size()) pagina = 0;
                    if (!formulario && pagina > 0 && botao(janela, fonte, "Anterior", {{930.f, 725.f}, {120.f, 34.f}}, mouse, clicado)) --pagina;
                    if (!formulario && (pagina + 1) * 5 < publicados.size() && botao(janela, fonte, "Proxima", {{1060.f, 725.f}, {120.f, 34.f}}, mouse, clicado)) ++pagina;
                    for (std::size_t k = pagina * 5; !formulario && k < publicados.size() && k < pagina * 5 + 5; ++k) {
                        Item* item = publicados[k];
                        if (!item) continue;
                        sf::RectangleShape linha({900.f, 100.f});
                        linha.setPosition({285.f, y}); linha.setFillColor(PAINEL); linha.setOutlineThickness(1.f); linha.setOutlineColor(sf::Color(51,58,82)); janela.draw(linha);
                        desenharTexto(janela, fonte, item->getNome(), 17, 305, y + 12.f);
                        desenharTexto(janela, fonte, "R$ " + formatarDinheiro(item->getPreco()), 13, 305, y + 48.f, AZUL);
                        desenharTexto(janela, fonte, formatarDinheiro(item->getArmazenamento()) + " GB", 13, 445, y + 48.f, SECUNDARIO);
                        if (botao(janela, fonte, "- R$ 5", {{650.f,y+30.f},{90.f,36.f}}, mouse, clicado)) {
                            try { dev->alterarPreco(item, std::max(0.0, item->getPreco()-5.0)); aviso = "Preco atualizado."; } catch (const std::exception& e) { aviso = e.what(); }
                        }
                        if (botao(janela, fonte, "+ R$ 5", {{750.f,y+30.f},{90.f,36.f}}, mouse, clicado, true)) {
                            try { dev->alterarPreco(item, item->getPreco()+5.0); aviso = "Preco atualizado."; } catch (const std::exception& e) { aviso = e.what(); }
                        }
                        if (botao(janela, fonte, "- 1 GB", {{850.f,y+30.f},{90.f,36.f}}, mouse, clicado)) {
                            try { dev->alterarTamanho(item, std::max(0.1, item->getArmazenamento()-1.0)); aviso = "Armazenamento atualizado."; } catch (const std::exception& e) { aviso = e.what(); }
                        }
                        if (botao(janela, fonte, "+ 1 GB", {{950.f,y+30.f},{90.f,36.f}}, mouse, clicado)) {
                            try { dev->alterarTamanho(item, item->getArmazenamento()+1.0); aviso = "Armazenamento atualizado."; } catch (const std::exception& e) { aviso = e.what(); }
                        }
                        y += 115.f;
                    }
                    if (!formulario && publicados.empty()) desenharTexto(janela, fonte, "Voce ainda nao publicou jogos.", 16, 285, 155, SECUNDARIO);
                    if (formulario) {
                        const char* rotulos[6] = {"Nome", "Genero", "Tamanho (GB)", "Preco (R$)", "Faixa etaria (0 = livre)", "Descricao (opcional)"};
                        for (int i = 0; i < 6; ++i) {
                            const float fy = 120.f + static_cast<float>(i) * 85.f;
                            campo(janela, fonte, rotulos[i], dados[i], 285.f, fy, ativo == i);
                            if (clicado && dentro({{285.f, fy + 24.f}, {390.f, 48.f}}, mouse)) ativo = i;
                        }
                        if (botao(janela, fonte, "Publicar", {{285.f, 660.f}, {190.f, 48.f}}, mouse, clicado, true)) {
                            try {
                                // Aceita virgula ou ponto e recusa sobras como "10abc"
                                auto numero = [](std::string t) {
                                    std::replace(t.begin(), t.end(), ',', '.');
                                    std::istringstream entrada(t);
                                    double v = 0;
                                    if (!(entrada >> v) || !(entrada >> std::ws).eof() || v < 0 || v > 1e6)
                                        throw std::invalid_argument("Tamanho, preco ou faixa invalidos.");
                                    return v;
                                };
                                if (dados[0].empty() || dados[1].empty()) throw std::invalid_argument("Preencha nome e genero.");
                                // Jogos publicados pelo desenvolvedor sao sempre nao jogaveis (midia)
                                ctx.repositorio.cadastrarJogo(ctx.loja, dev, false, dados[0], numero(dados[2]), dados[1],
                                    numero(dados[3]), static_cast<int>(numero(dados[4])), dados[5], "");
                                aviso = ctx.repositorio.salvar(ctx.usuarios, ctx.loja) ? "Jogo publicado!" : "Falha ao salvar o jogo.";
                                formulario = false;
                            } catch (const std::exception& e) { aviso = e.what(); }
                        }
                        if (botao(janela, fonte, "Cancelar", {{485.f, 660.f}, {190.f, 48.f}}, mouse, clicado)) formulario = false;
                    }
                }
            } else if (tela == Tela::Perfil) {
                sf::RectangleShape perfil({650.f, 250.f});
                perfil.setPosition({285.f, 130.f});
                perfil.setFillColor(PAINEL);
                janela.draw(perfil);
                desenharTexto(janela, fonte, usuarioLogado->getNome(), 26, 320, 170);
                desenharTexto(janela, fonte, "@" + usuarioLogado->getUsername(), 16, 320, 215, SECUNDARIO);
                desenharTexto(janela, fonte, jogador ? "Perfil de jogador" : "Perfil de desenvolvedor", 14, 320, 270, AZUL);
                if (jogador) {
                    desenharTexto(janela, fonte, "Saldo: R$ " + formatarDinheiro(jogador->getSaldo()), 17, 320, 315);
                    const auto& biblioteca = jogador->getBiblioteca();
                    const float usados = static_cast<float>(biblioteca.getEspacoUsado());
                    const float livres = static_cast<float>(biblioteca.getEspacoLivre());
                    const std::vector<std::pair<std::string, std::string>> dados = {
                        {"JOGOS", std::to_string(biblioteca.getJogosAdquiridos().size())},
                        {"INSTALADOS", std::to_string(biblioteca.getJogosInstalados().size())},
                        {"AMIGOS", std::to_string(jogador->getAmigos().size())},
                        {"TROFEUS", std::to_string(jogador->getTrofeus().size())}
                    };
                    for (std::size_t i = 0; i < dados.size(); ++i) {
                        float x = 285.f + static_cast<float>(i) * 165.f;
                        sf::RectangleShape bloco({150.f, 90.f}); bloco.setPosition({x, 410.f});
                        bloco.setFillColor(PAINEL); bloco.setOutlineThickness(1.f); bloco.setOutlineColor(sf::Color(51,58,82)); janela.draw(bloco);
                        desenharTexto(janela, fonte, dados[i].first, 10, x + 12.f, 425.f, SECUNDARIO);
                        desenharTexto(janela, fonte, dados[i].second, 25, x + 12.f, 450.f, AZUL);
                    }
                    desenharTexto(janela, fonte, "Armazenamento: " + formatarDinheiro(usados) + " GB usados  |  " +
                        formatarDinheiro(livres) + " GB livres de 500 GB", 13, 285, 525, SECUNDARIO);
                    desenharTexto(janela, fonte, "ADICIONAR GENERO FAVORITO (clique)", 13, 285, 565, SECUNDARIO);
                    std::set<std::string> generos;
                    for (const Item* i : ctx.loja.getCatalogo()) generos.insert(i->getGenero());
                    const auto& favoritos = jogador->getGenFav();
                    int posicaoGenero = 0;
                    for (const auto& genero : generos) {
                        const bool favorito = std::find(favoritos.begin(), favoritos.end(), genero) != favoritos.end();
                        const float gx = 285.f + static_cast<float>(posicaoGenero % 5) * 175.f;
                        const float gy = 590.f + static_cast<float>(posicaoGenero / 5) * 45.f;
                        ++posicaoGenero;
                        if (botao(janela, fonte, genero, {{gx, gy}, {165.f, 36.f}}, mouse, clicado, favorito) && !favorito) {
                            jogador->addGeneroFav(genero);
                            ctx.repositorio.salvar(ctx.usuarios, ctx.loja);
                            aviso = "Genero favorito adicionado.";
                        }
                    }
                } else if (auto* dev = dynamic_cast<Desenvolvedor*>(usuarioLogado)) {
                    desenharTexto(janela, fonte, "Jogos publicados: " + std::to_string(dev->getJogosPublicados().size()), 17, 320, 315, AZUL);
                }
            }

            sf::RectangleShape rodape({930.f, 1.f});
            rodape.setPosition({280.f, 765.f});
            rodape.setFillColor(sf::Color(51, 58, 82));
            janela.draw(rodape);
            if (!aviso.empty()) desenharTexto(janela, fonte, aviso, 11, 285, 773, SECUNDARIO);

            if (mostrarDetalhe && jogoSelecionado) {
                clicado = cliqueModal && !modoAvaliacao && extra == 0;
                sf::RectangleShape fundoModal({760.f, 500.f});
                fundoModal.setPosition({360.f, 150.f});
                fundoModal.setFillColor(sf::Color(29, 34, 53));
                fundoModal.setOutlineThickness(2.f);
                fundoModal.setOutlineColor(AZUL);
                janela.draw(fundoModal);
                desenharTexto(janela, fonte, jogoSelecionado->getNome(), 28, 405, 195);
                desenharTexto(janela, fonte, jogoSelecionado->getDescricao().empty() ? "Descricao nao cadastrada." : jogoSelecionado->getDescricao(), 15, 405, 250, SECUNDARIO);
                desenharTexto(janela, fonte, "Genero: " + jogoSelecionado->getGenero(), 15, 405, 315);
                desenharTexto(janela, fonte, "Tamanho: " + formatarDinheiro(jogoSelecionado->getArmazenamento()) + " GB", 15, 405, 345);
                desenharTexto(janela, fonte, "Preco: R$ " + formatarDinheiro(jogoSelecionado->getPreco()), 17, 405, 390, AZUL);
                desenharTexto(janela, fonte, "Avaliacoes: " + std::to_string(jogoSelecionado->getAvaliacoes().size()) +
                    "  |  Media: " + formatarDinheiro(jogoSelecionado->calcularMedia()), 13, 405, 425, SECUNDARIO);
                if (jogador && !jogador->getBiblioteca().possui(jogoSelecionado)) {
                    if (botao(janela, fonte, "Comprar", {{405.f, 475.f}, {160.f, 48.f}}, mouse, clicado, true)) {
                        try {
                            if (jogador->comprarJogo(jogoSelecionado)) aviso = "Compra realizada!";
                            else aviso = "Nao foi possivel concluir a compra.";
                        } catch (const std::exception& e) { aviso = e.what(); }
                    }
                } else if (jogador) {
                    desenharTexto(janela, fonte, "Voce ja possui este jogo.", 14, 405, 490, AZUL);
                    const auto& instalados = jogador->getBiblioteca().getJogosInstalados();
                    const bool instalado = std::find(instalados.begin(), instalados.end(), jogoSelecionado) != instalados.end();
                    if (botao(janela, fonte, instalado ? "Desinstalar" : "Instalar", {{590.f, 475.f}, {150.f, 48.f}}, mouse, clicado)) {
                        try {
                            bool ok = instalado ? jogador->getBiblioteca().desinstalar(jogoSelecionado)
                                                : jogador->getBiblioteca().instalar(jogoSelecionado);
                            aviso = ok ? (instalado ? "Jogo desinstalado." : "Jogo instalado.")
                                       : jogador->getBiblioteca().getUltimoErro();
                        } catch (const std::exception& e) { aviso = e.what(); }
                    }
                    if (instalado && botao(janela, fonte, "Jogar", {{755.f, 475.f}, {110.f, 48.f}}, mouse, clicado, true)) {
                        if (auto* c = dynamic_cast<CliqueBobo*>(jogoSelecionado)) { c->iniciar(); partida = c; }
                        else if (auto* m = dynamic_cast<MonstroBobo*>(jogoSelecionado)) { m->iniciar(); partida = m; }
                        else aviso = "Este jogo nao tem minigame.";
                        relato.clear();
                        premiado = false;
                        if (partida) mostrarDetalhe = false;
                    }
                }
                if (jogador && jogador->getBiblioteca().possui(jogoSelecionado)) {
                    bool jaAvaliou = false;
                    int notaJaDada = 0;
                    for (const Avaliacao* avaliacao : jogoSelecionado->getAvaliacoes()) {
                        if (avaliacao && avaliacao->getAutor() == jogador) {
                            jaAvaliou = true;
                            notaJaDada = avaliacao->getNota();
                        }
                    }
                    if (!modoAvaliacao && !jaAvaliou && botao(janela, fonte, "Avaliar jogo", {{405.f, 535.f}, {160.f, 42.f}}, mouse, clicado)) {
                        modoAvaliacao = true;
                        notaAvaliacao = 5;
                        comentarioAvaliacao.clear();
                    }
                    if (jaAvaliou) {
                        desenharTexto(janela, fonte, "Sua avaliacao: " + std::to_string(notaJaDada) + "/5", 14, 405, 545, AZUL);
                        std::string estrelasDadas;
                        for (int n = 1; n <= 5; ++n) estrelasDadas += (n <= notaJaDada ? "[*] " : "[ ] ");
                        desenharTexto(janela, fonte, estrelasDadas, 15, 405, 568, AZUL);
                    }
                }
                if (jogador && jogador->getBiblioteca().possui(jogoSelecionado)) {
                    auto& bib = jogador->getBiblioteca();
                    if (bib.foiRecebido(jogoSelecionado)) {
                        if (botao(janela, fonte, "Devolver", {{520.f, 595.f}, {150.f, 42.f}}, mouse, clicado)) {
                            for (const auto& e : ctx.emprestimos) {
                                if (!e->isAtivo() || e->getReceptor() != jogador || e->getJogoEmprestado() != jogoSelecionado) continue;
                                aviso = e->devolver() ? "Jogo devolvido." : e->getUltimoErro();
                                ctx.repositorio.salvarEmprestimos(ctx.emprestimos);
                                ctx.repositorio.salvar(ctx.usuarios, ctx.loja);
                                mostrarDetalhe = false;
                                break;
                            }
                        }
                    } else if (bib.estaCedido(jogoSelecionado)) {
                        desenharTexto(janela, fonte, "Emprestado a um amigo", 13, 505, 608, SECUNDARIO);
                    } else if (botao(janela, fonte, "Emprestar", {{520.f, 595.f}, {150.f, 42.f}}, mouse, clicado)) {
                        extra = 1;
                        clicado = false;
                    }
                }
                if (botao(janela, fonte, "Comentarios", {{685.f, 595.f}, {150.f, 42.f}}, mouse, clicado)) {
                    extra = 2;
                    clicado = false;
                }
                if (botao(janela, fonte, "Fechar", {{850.f, 570.f}, {120.f, 42.f}}, mouse, clicado)) {
                    mostrarDetalhe = false;
                    modoAvaliacao = false;
                }
                if (extra != 0) {
                    clicado = cliqueModal;
                    sf::RectangleShape painel({690.f, 420.f}); painel.setPosition({395.f, 180.f});
                    painel.setFillColor(sf::Color(22, 27, 43)); painel.setOutlineThickness(2.f);
                    painel.setOutlineColor(AZUL); janela.draw(painel);
                    float yl = 240.f;
                    if (extra == 1) {
                        desenharTexto(janela, fonte, "EMPRESTAR POR 7 DIAS PARA:", 17, 420, 200);
                        if (jogador->getAmigos().empty()) desenharTexto(janela, fonte, "Voce ainda nao tem amigos.", 14, 420, yl, SECUNDARIO);
                        for (auto* amigo : jogador->getAmigos()) {
                            if (yl > 500.f) break;
                            if (botao(janela, fonte, amigo->getNome() + "  @" + amigo->getUsername(), {{420.f, yl}, {640.f, 40.f}}, mouse, clicado)) {
                                std::time_t agora = std::time(nullptr);
                                std::tm inicio = *std::localtime(&agora);
                                std::tm fim = inicio;
                                fim.tm_mday += 7;
                                std::mktime(&fim);
                                try {
                                    auto e = std::make_unique<Emprestimo>(jogoSelecionado, jogador, amigo, inicio, fim);
                                    if (e->emprestar()) {
                                        ctx.emprestimos.push_back(std::move(e));
                                        amigo->receberNotif(Notificacao(jogador->getNome() + " emprestou " + jogoSelecionado->getNome()));
                                        ctx.repositorio.salvarEmprestimos(ctx.emprestimos);
                                        ctx.repositorio.salvar(ctx.usuarios, ctx.loja);
                                        aviso = "Jogo emprestado.";
                                        extra = 0;
                                        mostrarDetalhe = false;
                                    } else aviso = e->getUltimoErro();
                                } catch (const std::exception& erro) { aviso = erro.what(); }
                                clicado = false;
                            }
                            yl += 48.f;
                        }
                        desenharTexto(janela, fonte, aviso, 12, 420, 520, SECUNDARIO);
                    } else {
                        desenharTexto(janela, fonte, "COMENTARIOS", 17, 420, 200);
                        const auto& lista = jogoSelecionado->getAvaliacoes();
                        if (lista.empty()) desenharTexto(janela, fonte, "Ainda nao ha avaliacoes.", 14, 420, yl, SECUNDARIO);
                        // Mostra as cinco mais recentes
                        for (auto it = lista.rbegin(); it != lista.rend() && yl < 520.f; ++it, yl += 60.f) {
                            const auto* autor = (*it)->getAutor();
                            const std::string texto = (*it)->getComentario();
                            desenharTexto(janela, fonte, (autor ? autor->getNome() : std::string("Anonimo")) + "  -  " +
                                std::to_string((*it)->getNota()) + "/5", 14, 420, yl, AZUL);
                            desenharTexto(janela, fonte, texto.substr(0, 75), 12, 420, yl + 20.f);
                            if (texto.size() > 75) desenharTexto(janela, fonte, texto.substr(75), 12, 420, yl + 36.f);
                        }
                    }
                    if (botao(janela, fonte, "Voltar", {{930.f, 545.f}, {130.f, 40.f}}, mouse, clicado)) extra = 0;
                }
                if (modoAvaliacao) {
                    clicado = clicado || cliqueModal;
                    sf::RectangleShape painelAvaliacao({690.f, 230.f});
                    painelAvaliacao.setPosition({395.f, 340.f});
                    painelAvaliacao.setFillColor(sf::Color(22, 27, 43));
                    painelAvaliacao.setOutlineThickness(2.f);
                    painelAvaliacao.setOutlineColor(AZUL);
                    janela.draw(painelAvaliacao);
                    desenharTexto(janela, fonte, "AVALIE SUA EXPERIENCIA", 17, 420, 360, TEXTO);
                    desenharTexto(janela, fonte, "Escolha sua nota clicando em um dos botoes", 12, 420, 393, SECUNDARIO);
                    for (int n = 1; n <= 5; ++n) {
                        const float xNota = 420.f + static_cast<float>(n - 1) * 58.f;
                        if (botao(janela, fonte, std::to_string(n), {{xNota, 410.f}, {48.f, 38.f}}, mouse, clicado, notaAvaliacao == n))
                            notaAvaliacao = n;
                    }
                    desenharTexto(janela, fonte, "Nota selecionada: " + std::to_string(notaAvaliacao) + " de 5", 14, 730, 418, AZUL);
                    desenharTexto(janela, fonte, "Comentario (max. 120 caracteres):", 12, 420, 458, SECUNDARIO);
                    sf::RectangleShape caixaComentario({625.f, 42.f});
                    caixaComentario.setPosition({420.f, 480.f});
                    caixaComentario.setFillColor(PAINEL);
                    caixaComentario.setOutlineThickness(1.f);
                    caixaComentario.setOutlineColor(sf::Color(70, 80, 115));
                    janela.draw(caixaComentario);
                    desenharTexto(janela, fonte, comentarioAvaliacao.empty() ? "Digite seu comentario..." : comentarioAvaliacao, 13, 432, 492, comentarioAvaliacao.empty() ? SECUNDARIO : TEXTO);
                    if (botao(janela, fonte, "PUBLICAR AVALIACAO", {{420.f, 535.f}, {220.f, 38.f}}, mouse, clicado, true)) {
                        if (comentarioAvaliacao.empty()) aviso = "Escreva um comentario antes de publicar.";
                        else if (!jogador || !jogador->getBiblioteca().possui(jogoSelecionado)) {
                            aviso = "Voce precisa possuir o jogo para avaliar.";
                        } else {
                            bool jaExiste = false;
                            for (const Avaliacao* existente : jogoSelecionado->getAvaliacoes()) {
                                if (existente && existente->getAutor() == jogador) jaExiste = true;
                            }
                            if (jaExiste) {
                                aviso = "Voce ja avaliou este jogo.";
                            } else {
                                jogoSelecionado->adicionarAvaliacao(new Avaliacao(notaAvaliacao, comentarioAvaliacao, jogador));
                                if (ctx.repositorio.salvar(ctx.usuarios, ctx.loja)) {
                                    aviso = "Avaliacao salva! Nota: " + std::to_string(notaAvaliacao) + "/5.";
                                    modoAvaliacao = false;
                                } else {
                                    aviso = "Avaliacao adicionada, mas houve falha ao salvar. Verifique arquivosInformacoes.";
                                }
                            }
                        }
                    }
                    if (botao(janela, fonte, "CANCELAR", {{665.f, 535.f}, {130.f, 38.f}}, mouse, clicado)) modoAvaliacao = false;
                }
            }

            if (partida) {
                clicado = cliquePartida;
                sf::RectangleShape painel({760.f, 500.f}); painel.setPosition({360.f, 150.f});
                painel.setFillColor(sf::Color(29, 34, 53)); painel.setOutlineThickness(2.f);
                painel.setOutlineColor(AZUL); janela.draw(painel);
                desenharTexto(janela, fonte, partida->getNome(), 28, 405, 185);
                bool acabou = false;
                if (auto* c = dynamic_cast<CliqueBobo*>(partida)) {
                    desenharTexto(janela, fonte, "Cliques: " + std::to_string(c->getCliques()) + "/" + std::to_string(CliqueBobo::META), 20, 405, 250);
                    const sf::FloatRect alvo({620.f, 340.f}, {240.f, 100.f});
                    if (!c->venceuUltimaPartida()) {
                        // Clique no painel fora do alvo conta como erro
                        if (botao(janela, fonte, "CLIQUE!", alvo, mouse, clicado, true)) c->clicar();
                        else if (clicado && dentro({{360.f, 150.f}, {760.f, 400.f}}, mouse)) c->errar();
                    }
                    acabou = c->venceuUltimaPartida();
                } else if (auto* m = dynamic_cast<MonstroBobo*>(partida)) {
                    desenharTexto(janela, fonte, "Voce: " + std::to_string(std::max(0, m->getVida())) + " PV   |   Monstro: " +
                        std::to_string(std::max(0, m->getVidaMonstro())) + " PV", 20, 405, 250);
                    if (!m->terminou()) {
                        if (botao(janela, fonte, "Atacar", {{405.f, 400.f}, {180.f, 52.f}}, mouse, clicado, true)) relato = m->agir('a');
                        if (botao(janela, fonte, "Defender", {{600.f, 400.f}, {180.f, 52.f}}, mouse, clicado)) relato = m->agir('d');
                        if (botao(janela, fonte, "Curar (" + std::to_string(m->getCuras()) + ")", {{795.f, 400.f}, {180.f, 52.f}}, mouse, clicado)) relato = m->agir('c');
                    }
                    desenharTexto(janela, fonte, relato, 13, 405, 300, SECUNDARIO);
                    acabou = m->terminou();
                }
                if (acabou && !premiado) {
                    premiado = true;
                    const auto novos = jogador->premiar(*partida);
                    aviso = "Partida encerrada.";
                    for (const auto& nome : novos) aviso += " Trofeu: " + nome + ".";
                    ctx.repositorio.salvar(ctx.usuarios, ctx.loja);
                }
                if (acabou) desenharTexto(janela, fonte, aviso, 13, 405, 500, AZUL);
                if (botao(janela, fonte, "Fechar", {{960.f, 580.f}, {130.f, 44.f}}, mouse, clicado)) partida = nullptr;
            }
        }
        janela.display();
    }
    if (usuarioLogado) usuarioLogado->logout();
    if (!ctx.repositorio.salvar(ctx.usuarios, ctx.loja) || !ctx.repositorio.salvarEmprestimos(ctx.emprestimos))
        std::cerr << "Aviso: nao foi possivel salvar todos os dados.\n";
}