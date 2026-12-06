#include "../../include/menus/interfaceGrafica.hpp"
#include "../../include/usuario/jogador.hpp"
#include "../../include/usuario/desenvolvedor.hpp"
#include "../../include/item/item.hpp"

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace {

const sf::Color FUNDO(14, 16, 27);
const sf::Color PAINEL(25, 29, 45);
const sf::Color PAINEL_CLARO(36, 42, 63);
const sf::Color AZUL(105, 119, 255);
const sf::Color TEXTO(239, 241, 250);
const sf::Color SECUNDARIO(153, 160, 183);

bool carregarFonte(sf::Font& fonte) {
    const std::vector<std::string> caminhos = {
        "assets/fonts/Inter-Regular.ttf",
        "assets/fonts/arial.ttf",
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

    enum class Tela { Login, Inicio, Loja, Biblioteca, Perfil };
    Tela tela = Tela::Login;
    Usuario* usuarioLogado = nullptr;
    Jogador* jogador = nullptr;
    std::string username;
    std::string senha;
    bool campoSenha = false;
    std::string aviso = "Entre com sua conta para continuar";
    Item* jogoSelecionado = nullptr;
    bool mostrarDetalhe = false;

    while (janela.isOpen()) {
        bool clicado = false;
        sf::Vector2f mouse = sf::Vector2f(sf::Mouse::getPosition(janela));

        while (const std::optional evento = janela.pollEvent()) {
            if (evento->is<sf::Event::Closed>()) janela.close();
            if (const auto* tecla = evento->getIf<sf::Event::KeyPressed>()) {
                if (tela == Tela::Login && tecla->code == sf::Keyboard::Key::Tab)
                    campoSenha = !campoSenha;
                if (tela == Tela::Login && tecla->code == sf::Keyboard::Key::Enter) {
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
                if (tela == Tela::Login && tecla->code == sf::Keyboard::Key::Backspace) {
                    std::string& campoAtual = campoSenha ? senha : username;
                    if (!campoAtual.empty()) campoAtual.pop_back();
                }
                if (tecla->code == sf::Keyboard::Key::Escape && mostrarDetalhe)
                    mostrarDetalhe = false;
            }
            if (const auto* texto = evento->getIf<sf::Event::TextEntered>()) {
                if (tela == Tela::Login && texto->unicode >= 32 && texto->unicode < 127) {
                    std::string& campoAtual = campoSenha ? senha : username;
                    if (campoAtual.size() < 32) campoAtual += static_cast<char>(texto->unicode);
                }
            }
            if (const auto* clique = evento->getIf<sf::Event::MouseButtonPressed>()) {
                clicado = true;
                if (tela == Tela::Login) {
                    const sf::Vector2f posicao(static_cast<float>(clique->position.x), static_cast<float>(clique->position.y));
                    if (dentro({{90.f, 434.f}, {390.f, 48.f}}, posicao)) campoSenha = false;
                    if (dentro({{90.f, 534.f}, {390.f, 48.f}}, posicao)) campoSenha = true;
                }
            }
        }

        mouse = sf::Vector2f(sf::Mouse::getPosition(janela));
        janela.clear(FUNDO);

        if (tela == Tela::Login) {
            sf::RectangleShape faixa({650.f, 800.f});
            faixa.setFillColor(sf::Color(20, 24, 40));
            faixa.setPosition({630.f, 0.f});
            janela.draw(faixa);

            desenharTexto(janela, fonte, "NEXUS", 24, 90, 64, AZUL);
            desenharTexto(janela, fonte, "SEU UNIVERSO DE JOGOS.", 34, 90, 190);
            desenharTexto(janela, fonte, "Tudo o que voce joga, em um so lugar.", 17, 90, 244, SECUNDARIO);
            desenharTexto(janela, fonte, "ACESSAR CONTA", 27, 90, 345);
            campo(janela, fonte, "USERNAME", username, 90, 410, !campoSenha);
            std::string senhaVisivel(senha.size(), '*');
            campo(janela, fonte, "SENHA  (TAB PARA ALTERNAR)", senhaVisivel, 90, 510, campoSenha);
            botao(janela, fonte, "ENTRAR", {{90.f, 625.f}, {390.f, 54.f}}, mouse, clicado, true);
            desenharTexto(janela, fonte, aviso, 14, 90, 704, aviso.find("incorretos") != std::string::npos ? sf::Color(255, 130, 130) : SECUNDARIO);

            sf::CircleShape circulo(170.f);
            circulo.setPosition({825.f, 220.f});
            circulo.setFillColor(sf::Color(34, 42, 75));
            circulo.setOutlineThickness(2.f);
            circulo.setOutlineColor(sf::Color(74, 88, 155));
            janela.draw(circulo);
            desenharTexto(janela, fonte, "PLAY", 52, 905, 345, TEXTO);
            desenharTexto(janela, fonte, "DISCOVER  /  PLAY  /  CONNECT", 14, 820, 610, SECUNDARIO);

            if (clicado && dentro({{90.f, 625.f}, {390.f, 54.f}}, mouse)) {
                usuarioLogado = nullptr;
                for (const auto& usuario : ctx.usuarios) {
                    if (usuario->getUsername() == username && usuario->login(senha)) {
                        usuarioLogado = usuario.get();
                        break;
                    }
                }
                if (usuarioLogado) {
                    jogador = dynamic_cast<Jogador*>(usuarioLogado);
                    tela = Tela::Inicio;
                    aviso = "Bem-vindo, " + usuarioLogado->getNome();
                } else aviso = "Usuario ou senha incorretos.";
            }
        } else {
            // Barra lateral
            sf::RectangleShape lateral({235.f, 800.f});
            lateral.setFillColor(sf::Color(19, 22, 35));
            janela.draw(lateral);
            desenharTexto(janela, fonte, "NEXUS", 25, 28, 35, AZUL);
            desenharTexto(janela, fonte, "GAME CONSOLE", 10, 30, 68, SECUNDARIO);

            const std::vector<std::pair<std::string, Tela>> opcoes = {
                {"Inicio", Tela::Inicio}, {"Loja", Tela::Loja},
                {"Biblioteca", Tela::Biblioteca}, {"Meu perfil", Tela::Perfil}
            };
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
                usuarioLogado = nullptr;
                jogador = nullptr;
                username.clear(); senha.clear(); tela = Tela::Login;
            }

            desenharTexto(janela, fonte,
                tela == Tela::Inicio ? "Seu espaço de jogos" :
                tela == Tela::Loja ? "Explore a loja" :
                tela == Tela::Biblioteca ? "Sua biblioteca" : "Seu perfil",
                30, 280, 45);

            if (tela == Tela::Inicio || tela == Tela::Loja || tela == Tela::Biblioteca) {
                std::vector<Item*> jogos;
                if (tela == Tela::Biblioteca && jogador)
                    jogos = jogador->getBiblioteca().getJogosAdquiridos();
                else if (tela == Tela::Inicio || tela == Tela::Loja)
                    jogos = ctx.loja.getCatalogo();

                desenharTexto(janela, fonte, tela == Tela::Biblioteca ? "JOGOS ADQUIRIDOS" : "EM DESTAQUE", 13, 282, 105, SECUNDARIO);
                const float largura = 218.f;
                const float altura = 245.f;
                for (std::size_t i = 0; i < jogos.size() && i < 8; ++i) {
                    const float x = 282.f + static_cast<float>(i % 4) * 235.f;
                    const float yy = 145.f + static_cast<float>(i / 4) * 280.f;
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
                    desenharTexto(janela, fonte, jogos[i]->getNome(), 16, x + 13.f, yy + 150.f);
                    desenharTexto(janela, fonte, jogos[i]->getGenero(), 12, x + 13.f, yy + 178.f, SECUNDARIO);
                    desenharTexto(janela, fonte, "R$ " + std::to_string(jogos[i]->getPreco()).substr(0, std::to_string(jogos[i]->getPreco()).find('.') + 3), 13, x + 13.f, yy + 210.f, AZUL);
                    if (botao(janela, fonte, "Ver detalhes", {{x + 112.f, yy + 202.f}, {94.f, 30.f}}, mouse, clicado)) {
                        jogoSelecionado = jogos[i];
                        mostrarDetalhe = true;
                    }
                }
                if (jogos.empty()) desenharTexto(janela, fonte, "Ainda nao ha jogos para mostrar.", 17, 285, 170, SECUNDARIO);
            } else if (tela == Tela::Perfil) {
                sf::RectangleShape perfil({650.f, 250.f});
                perfil.setPosition({285.f, 130.f});
                perfil.setFillColor(PAINEL);
                janela.draw(perfil);
                desenharTexto(janela, fonte, usuarioLogado->getNome(), 26, 320, 170);
                desenharTexto(janela, fonte, "@" + usuarioLogado->getUsername(), 16, 320, 215, SECUNDARIO);
                desenharTexto(janela, fonte, jogador ? "Perfil de jogador" : "Perfil de desenvolvedor", 14, 320, 270, AZUL);
                if (jogador) desenharTexto(janela, fonte, "Saldo: R$ " + std::to_string(jogador->getSaldo()), 17, 320, 315);
            }

            if (mostrarDetalhe && jogoSelecionado) {
                sf::RectangleShape fundoModal({760.f, 500.f});
                fundoModal.setPosition({360.f, 150.f});
                fundoModal.setFillColor(sf::Color(29, 34, 53));
                fundoModal.setOutlineThickness(2.f);
                fundoModal.setOutlineColor(AZUL);
                janela.draw(fundoModal);
                desenharTexto(janela, fonte, jogoSelecionado->getNome(), 28, 405, 195);
                desenharTexto(janela, fonte, jogoSelecionado->getDescricao().empty() ? "Descricao nao cadastrada." : jogoSelecionado->getDescricao(), 15, 405, 250, SECUNDARIO);
                desenharTexto(janela, fonte, "Genero: " + jogoSelecionado->getGenero(), 15, 405, 315);
                desenharTexto(janela, fonte, "Tamanho: " + std::to_string(jogoSelecionado->getArmazenamento()) + " GB", 15, 405, 345);
                desenharTexto(janela, fonte, "Preco: R$ " + std::to_string(jogoSelecionado->getPreco()), 17, 405, 390, AZUL);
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
                    if (std::find(instalados.begin(), instalados.end(), jogoSelecionado) != instalados.end()) {
                        if (botao(janela, fonte, "Jogar", {{590.f, 475.f}, {150.f, 48.f}}, mouse, clicado, true)) {
                            if (!jogoSelecionado->executar()) aviso = "Nao foi possivel iniciar o jogo.";
                        }
                    }
                }
                if (botao(janela, fonte, "Fechar", {{850.f, 570.f}, {120.f, 42.f}}, mouse, clicado)) mostrarDetalhe = false;
            }
        }
        janela.display();
    }
    if (usuarioLogado) usuarioLogado->logout();
    if (!ctx.repositorio.salvar(ctx.usuarios, ctx.loja))
        std::cerr << "Aviso: nao foi possivel salvar todos os dados.\n";
}
