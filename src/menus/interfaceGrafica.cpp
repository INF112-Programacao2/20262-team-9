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
#include <array>
#include <map>
#include "../../include/usuario/tema.hpp"

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace {

// Cores atuais da interface. Mudam quando o usuario escolhe outra cor de destaque ou de fundo
// (ver aplicarPaleta); AZUL e a cor de destaque, qualquer que seja o nome dela.
sf::Color FUNDO(10, 13, 24);
sf::Color PAINEL(22, 28, 46);
sf::Color PAINEL_CLARO(38, 48, 75);
sf::Color LATERAL(19, 22, 35);
sf::Color BORDA(57, 64, 87);
sf::Color BORDA_FORTE(59, 72, 112);
sf::Color MODAL(29, 34, 53);
sf::Color AZUL(91, 145, 255);
sf::Color AZUL_TEXTO(91, 145, 255); // destaque usado como cor de texto (garante contraste com o painel)
sf::Color AZUL_HOVER(126, 160, 255);
sf::Color DESTAQUE_2(73, 190, 181);
sf::Color TEXTO(239, 241, 250);
sf::Color SECUNDARIO(157, 170, 196);
sf::Color TEXTO_DESTAQUE(255, 255, 255);
sf::Color ERRO(255, 130, 130);

// Erros ficam marcados no texto do aviso (\x01 + numero + \x02 + mensagem) para a GUI destaca-los.
// O numero muda a cada erro, entao repetir o mesmo erro mostra o alerta de novo.
unsigned long long sequenciaErro = 0;
std::string erroGUI(const std::string& mensagem) {
    return std::string("\x01") + std::to_string(++sequenciaErro) + "\x02" + mensagem;
}
std::string umaLinha(std::string t) {
    for (std::size_t p = t.find('\n'); p != std::string::npos; p = t.find('\n', p + 3)) t.replace(p, 1, " | ");
    return t;
}
bool avisoEhErro(const std::string& aviso) { return !aviso.empty() && aviso[0] == '\x01'; }
std::string textoAviso(const std::string& aviso) {
    const std::size_t pos = aviso.find('\x02');
    return (avisoEhErro(aviso) && pos != std::string::npos) ? aviso.substr(pos + 1) : aviso;
}

// Fonte usada quando a fonte escolhida nao tem um caractere (acentos, pontuacao...)
const sf::Font* fonteReserva = nullptr;

sf::Color paraCor(const std::array<int, 3>& c) {
    return sf::Color(static_cast<std::uint8_t>(c[0]), static_cast<std::uint8_t>(c[1]), static_cast<std::uint8_t>(c[2]));
}

sf::Color misturar(sf::Color a, sf::Color b, float t) {
    auto canal = [t](std::uint8_t x, std::uint8_t y) {
        return static_cast<std::uint8_t>(x + (y - x) * t);
    };
    return sf::Color(canal(a.r, b.r), canal(a.g, b.g), canal(a.b, b.b));
}

// Luminancia relativa (WCAG), usada para escolher texto claro ou escuro sobre uma cor
float luminancia(sf::Color c) {
    auto linear = [](std::uint8_t v) {
        const float s = v / 255.f;
        return s <= 0.03928f ? s / 12.92f : std::pow((s + 0.055f) / 1.055f, 2.4f);
    };
    return 0.2126f * linear(c.r) + 0.7152f * linear(c.g) + 0.0722f * linear(c.b);
}

// Cor de texto sobre "fundo": branco (como no visual original) e, so quando o branco ficaria
// ilegivel (cores claras como dourado, verde e branco), quase preto
sf::Color textoSobre(sf::Color fundo) {
    const float lf = luminancia(fundo);
    const float comBranco = 1.05f / (lf + 0.05f);
    const float comEscuro = (lf + 0.05f) / (luminancia(sf::Color(20, 24, 36)) + 0.05f);
    return comEscuro > comBranco * 2.2f ? sf::Color(20, 24, 36) : sf::Color(255, 255, 255);
}

// Aplica a cor de destaque e a cor de fundo (nomes de Tema) a todas as cores da interface
void aplicarPaleta(const std::string& corDestaque, const std::string& corFundo) {
    const Tema::PaletaFundo p = Tema::paletaFundo(corFundo);
    FUNDO = paraCor(p.fundo);
    PAINEL = paraCor(p.painel);
    PAINEL_CLARO = paraCor(p.painelClaro);
    LATERAL = paraCor(p.lateral);
    BORDA = paraCor(p.borda);
    TEXTO = paraCor(p.texto);
    SECUNDARIO = paraCor(p.secundario);
    AZUL = paraCor(Tema::rgbCorDetalhe(corDestaque));
    AZUL_HOVER = misturar(AZUL, sf::Color::White, 0.25f);
    AZUL_TEXTO = AZUL;
    for (int passo = 0; passo < 10 && luminancia(AZUL_TEXTO) > 0.0f; ++passo) {
        const float la = std::max(luminancia(AZUL_TEXTO), luminancia(PAINEL));
        const float lb = std::min(luminancia(AZUL_TEXTO), luminancia(PAINEL));
        if ((la + 0.05f) / (lb + 0.05f) >= 3.f) break;
        AZUL_TEXTO = misturar(AZUL_TEXTO, TEXTO, 0.2f); // afasta do painel, na direcao do texto
    }
    DESTAQUE_2 = misturar(AZUL, TEXTO, 0.45f);
    TEXTO_DESTAQUE = textoSobre(AZUL);
    MODAL = misturar(PAINEL, PAINEL_CLARO, 0.5f);
    BORDA_FORTE = misturar(BORDA, AZUL, 0.25f);
    ERRO = corFundo == "Claro" ? sf::Color(190, 40, 50) : sf::Color(255, 130, 130);
}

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

// Procura o arquivo .ttf de uma fonte do tema em assets/fonts/ (ou na pasta atual)
bool carregarFontePorArquivo(sf::Font& fonte, const std::string& arquivo) {
    for (const std::string& pasta : {std::string("assets/fonts/"), std::string("")}) {
        if (fonte.openFromFile(pasta + arquivo)) return true;
    }
    return false;
}

sf::String paraSf(const std::string& texto) {
    return sf::String::fromUtf8(texto.begin(), texto.end());
}

// Desenha o texto (ou so mede a largura, se janela == nullptr) e devolve a largura.
// Os caracteres que a fonte escolhida nao tem saem na fonte reserva, em trechos seguidos.
float escreverTexto(sf::RenderWindow* janela, const sf::Font& fonte, const sf::String& conteudo,
                    unsigned tamanho, float x, float y, sf::Color cor) {
    auto fonteDe = [&](char32_t c) -> const sf::Font& {
        return (fonteReserva != nullptr && !fonte.hasGlyph(c)) ? *fonteReserva : fonte;
    };
    float xAtual = x;
    const std::size_t n = conteudo.getSize();
    std::size_t i = 0;
    while (i < n) {
        const sf::Font& usada = fonteDe(conteudo[i]);
        std::size_t j = i + 1;
        while (j < n && &fonteDe(conteudo[j]) == &usada) ++j;
        sf::Text trecho(usada, conteudo.substring(i, j - i), tamanho);
        trecho.setFillColor(cor);
        trecho.setPosition({xAtual, y});
        if (janela != nullptr) janela->draw(trecho);
        const auto& glifos = trecho.getShapedGlyphs(); // avanco = posicao do ultimo glifo + sua largura
        if (!glifos.empty()) xAtual += glifos.back().position.x + glifos.back().glyph.advance;
        i = j;
    }
    return xAtual - x;
}

void desenharTexto(sf::RenderWindow& janela, const sf::Font& fonte,
                   const std::string& conteudo, unsigned tamanho,
                   float x, float y, sf::Color cor = TEXTO) {
    escreverTexto(&janela, fonte, paraSf(conteudo), tamanho, x, y, cor == AZUL ? AZUL_TEXTO : cor);
}

// Texto centralizado dentro de uma area
void rotuloCentral(sf::RenderWindow& janela, const sf::Font& fonte, const std::string& texto,
                   sf::FloatRect area, unsigned tamanho, sf::Color cor) {
    const sf::String conteudo = paraSf(texto);
    const float largura = escreverTexto(nullptr, fonte, conteudo, tamanho, 0.f, 0.f, cor);
    const sf::FloatRect amostra = sf::Text(fonte, "Ag", tamanho).getLocalBounds();
    escreverTexto(&janela, fonte, conteudo, tamanho,
                  area.position.x + (area.size.x - largura) / 2.f,
                  area.position.y + (area.size.y - amostra.size.y) / 2.f - amostra.position.y, cor);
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
    forma.setFillColor(destaque ? (hover ? AZUL_HOVER : AZUL)
                                : (hover ? PAINEL_CLARO : PAINEL));
    forma.setOutlineThickness(1.f);
    forma.setOutlineColor(destaque ? AZUL : BORDA);
    janela.draw(forma);
    rotuloCentral(janela, fonte, texto, area, 17, destaque ? TEXTO_DESTAQUE : TEXTO);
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
    caixa.setOutlineColor(selecionado ? AZUL : BORDA);
    janela.draw(caixa);
    desenharTexto(janela, fonte, valor.empty() ? "Digite aqui..." : valor,
                  17, x + 14.f, y + 36.f, valor.empty() ? SECUNDARIO : TEXTO);
}

// Alerta de erro: faixa vermelha com sombra no topo da janela, por cima de qualquer tela
void desenharAlertaErro(sf::RenderWindow& janela, const sf::Font& fonte, const std::string& mensagem) {
    std::vector<std::string> linhas;
    std::istringstream ss(mensagem);
    for (std::string l; std::getline(ss, l);) if (!l.empty()) linhas.push_back(l);
    if (linhas.empty()) linhas.push_back(mensagem);
    const float largura = 840.f, altura = 40.f + 26.f * static_cast<float>(linhas.size());
    const float x = (1280.f - largura) / 2.f, y = 16.f;
    sf::RectangleShape sombra({largura, altura});
    sombra.setPosition({x + 4.f, y + 5.f});
    sombra.setFillColor(sf::Color(0, 0, 0, 120));
    janela.draw(sombra);
    sf::RectangleShape caixa({largura, altura});
    caixa.setPosition({x, y});
    caixa.setFillColor(sf::Color(150, 32, 44));
    caixa.setOutlineThickness(2.f);
    caixa.setOutlineColor(sf::Color(255, 140, 150));
    janela.draw(caixa);
    sf::RectangleShape faixa({9.f, altura});
    faixa.setPosition({x, y});
    faixa.setFillColor(sf::Color(255, 90, 100));
    janela.draw(faixa);
    desenharTexto(janela, fonte, linhas.size() > 1 ? "ERROS" : "ERRO", 12, x + 26.f, y + 8.f, sf::Color(255, 200, 205));
    for (std::size_t i = 0; i < linhas.size(); ++i)
        desenharTexto(janela, fonte, (linhas.size() > 1 ? "- " : "") + linhas[i], 19, x + 26.f,
                      y + 26.f + 26.f * static_cast<float>(i), sf::Color(255, 255, 255));
}

} // namespace

void modoGrafico(ContextoMenus& ctx) {
    sf::RenderWindow janela(sf::VideoMode({1280u, 800u}), "NEXUS | Game Console");
    janela.setFramerateLimit(60);

    sf::Font fonteBase; // fonte "Default": tambem serve de reserva para caracteres que as outras nao tem
    if (!carregarFonte(fonteBase)) {
        std::cerr << "Nao foi encontrada uma fonte. Coloque Inter-Regular.ttf em assets/fonts/.\n";
        return;
    }
    fonteReserva = &fonteBase;
    sf::Font fonte = fonteBase; // fonte em uso (muda conforme o tema do usuario logado)

    // Fontes do tema, carregadas sob demanda (nullptr = arquivo nao encontrado)
    std::map<std::string, std::unique_ptr<sf::Font>> fontesTema;
    auto fonteDoTema = [&](const std::string& nome) -> const sf::Font& {
        if (nome == "Default") return fonteBase;
        auto it = fontesTema.find(nome);
        if (it == fontesTema.end()) {
            auto carregada = std::make_unique<sf::Font>();
            if (!carregarFontePorArquivo(*carregada, Tema::arquivoFonte(nome))) carregada.reset();
            it = fontesTema.emplace(nome, std::move(carregada)).first;
        }
        return it->second ? *it->second : fonteBase;
    };
    // Tema aplicado na janela; o do usuario logado e aplicado a cada quadro, se for diferente
    std::string fonteAplicada = "Default", corAplicada = "Azul", fundoAplicado = "Escuro";

    enum class Tela { Login, Inicio, Loja, Biblioteca, Recomendacoes, Amigos, Trofeus, Notificacoes, Carteira, Publicados, Perfil, Configuracoes };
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
    std::string avisoMostrado;  // controla por quanto tempo o alerta de erro fica na tela
    sf::Clock relogioAviso;
    auto alertaErro = [&]() {
        if (aviso != avisoMostrado) { avisoMostrado = aviso; relogioAviso.restart(); }
        if (avisoEhErro(aviso) && relogioAviso.getElapsedTime().asSeconds() < 6.f)
            desenharAlertaErro(janela, fonte, textoAviso(aviso));
    };
    Item* jogoSelecionado = nullptr;
    bool mostrarDetalhe = false;
    std::string busca;
    bool campoBuscaAtivo = false;
    bool modoAvaliacao = false;
    bool editandoAvaliacao = false; // true = editando a avaliacao ja criada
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
                    if (tecla->code == sf::Keyboard::Key::Backspace && !comentarioAvaliacao.empty()) {
                        // apaga um caractere inteiro (seguro para UTF-8)
                        while (!comentarioAvaliacao.empty() && (static_cast<unsigned char>(comentarioAvaliacao.back()) & 0xC0) == 0x80)
                            comentarioAvaliacao.pop_back();
                        if (!comentarioAvaliacao.empty()) comentarioAvaliacao.pop_back();
                    }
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
                    if (!usuarioLogado) aviso = erroGUI("Usuario ou senha incorretos.");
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

        // Aplica o tema do usuario logado (ou o padrao, na tela de login)
        {
            const std::string fonteAlvo = usuarioLogado ? usuarioLogado->getTema().getFonte() : "Default";
            const std::string corAlvo = usuarioLogado ? usuarioLogado->getTema().getCorDetalhe() : "Azul";
            const std::string fundoAlvo = usuarioLogado ? usuarioLogado->getTema().getCorFundo() : "Escuro";
            if (fonteAlvo != fonteAplicada) {
                fonte = fonteDoTema(fonteAlvo);
                fonteAplicada = fonteAlvo;
                if (fonteAlvo != "Default" && fontesTema[fonteAlvo] == nullptr)
                    aviso = "Arquivo da fonte " + fonteAlvo + " nao encontrado em assets/fonts; usando a padrao.";
            }
            if (corAlvo != corAplicada || fundoAlvo != fundoAplicado) {
                aplicarPaleta(corAlvo, fundoAlvo);
                corAplicada = corAlvo;
                fundoAplicado = fundoAlvo;
            }
        }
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
            faixa.setFillColor(LATERAL);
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
                        aviso = erroGUI("Preencha todos os campos.");
                    } else if (nomeCadastro.find(';') != std::string::npos ||
                               (username + senha).find_first_of("; ") != std::string::npos) {
                        aviso = erroGUI("Nao use ; nos campos nem espaco em usuario e senha.");
                    } else {
                        bool existe = false;
                        for (const auto& conta : ctx.usuarios)
                            if (conta->getUsername() == username) existe = true;
                        if (existe) aviso = erroGUI("Este nome de usuario ja esta em uso.");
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
                    } else aviso = erroGUI("Nome de usuario ou senha incorretos.");
                }
                if (botao(janela, fonte, "CRIAR CONTA", {{290.f, 625.f}, {190.f, 54.f}}, mouse, clicado)) {
                    modoCadastro = true;
                    campoCadastro = 0;
                    campoSenha = false;
                }
            }
            desenharTexto(janela, fonte, textoAviso(aviso), avisoEhErro(aviso) ? 15 : 13, 90, 744,
                avisoEhErro(aviso) ? ERRO : SECUNDARIO);

            sf::CircleShape circulo(170.f);
            circulo.setPosition({825.f, 220.f});
            circulo.setFillColor(PAINEL_CLARO);
            circulo.setOutlineThickness(2.f);
            circulo.setOutlineColor(BORDA_FORTE);
            janela.draw(circulo);
            desenharTexto(janela, fonte, "JOGAR", 52, 905, 345, TEXTO);
            desenharTexto(janela, fonte, "DESCUBRA  /  JOGUE  /  CONECTE-SE", 14, 820, 610, SECUNDARIO);

        } else {
            // Barra lateral
            sf::RectangleShape lateral({235.f, 800.f});
            lateral.setFillColor(LATERAL);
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
                std::size_t naoLidasMenu = 0;
                if (jogador->getConfig().getNotificacoes())
                    for (const auto& n : jogador->getNotificacoes()) if (!n.isLida()) ++naoLidasMenu;
                opcoes.push_back({naoLidasMenu > 0 ? "Notificacoes (" + std::to_string(naoLidasMenu) + ")" : "Notificacoes",
                                  Tela::Notificacoes});
                opcoes.push_back({"Carteira", Tela::Carteira});
            } else {
                opcoes.push_back({"Meus jogos", Tela::Publicados});
            }
            opcoes.push_back({"Meu perfil", Tela::Perfil});
            opcoes.push_back({"Configuracoes", Tela::Configuracoes});
            const float passo = opcoes.size() > 9 ? 52.f : 60.f; // com 10 itens, comprime para caber
            float y = 145.f;
            for (const auto& opcao : opcoes) {
                const bool ativo = tela == opcao.second;
                sf::FloatRect area({18.f, y}, {199.f, passo - 12.f});
                if (botao(janela, fonte, opcao.first, area, mouse, clicado, ativo)) {
                    tela = opcao.second;
                    mostrarDetalhe = false;
                }
                y += passo;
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
                busca.clear(); aviso.clear(); clicado = false; formulario = false; campoSenha = false;
                alertaErro();
                janela.display();
                continue;
            }

            desenharTexto(janela, fonte,
                tela == Tela::Inicio ? "Seu painel" :
                tela == Tela::Loja ? "Explore a loja" :
                tela == Tela::Biblioteca ? "Sua biblioteca" :
                tela == Tela::Recomendacoes ? "Escolhas para voce" :
                tela == Tela::Amigos ? "Comunidade" :
                tela == Tela::Trofeus ? "Suas conquistas" :
                tela == Tela::Notificacoes ? "Central de notificacoes" :
                tela == Tela::Carteira ? "Sua carteira digital" :
                tela == Tela::Publicados ? "Seus jogos publicados" :
                tela == Tela::Configuracoes ? "Personalizacao e configuracoes" : "Seu perfil",
                30, 280, 45);
            sf::RectangleShape linhaTitulo({930.f, 2.f});
            linhaTitulo.setPosition({280.f, 91.f});
            linhaTitulo.setFillColor(BORDA);
            janela.draw(linhaTitulo);
            sf::CircleShape brilho(4.f);
            brilho.setPosition({280.f, 87.f});
            brilho.setFillColor(AZUL);
            janela.draw(brilho);

            if (tela == Tela::Loja || tela == Tela::Biblioteca || tela == Tela::Recomendacoes || (tela == Tela::Publicados && jogador)) {
                std::vector<Item*> jogos;
                if (tela == Tela::Biblioteca && jogador)
                    jogos = jogador->getBiblioteca().getJogosAdquiridos();
                else if (tela == Tela::Recomendacoes && jogador)
                    jogos = ctx.loja.recomendar(jogador);
                else if (tela == Tela::Loja)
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
                    buscaBox.setOutlineColor(campoBuscaAtivo ? AZUL : BORDA);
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
                    cartao.setOutlineColor(BORDA);
                    janela.draw(cartao);
                    sf::RectangleShape capa({largura - 2.f, 135.f});
                    capa.setPosition({x + 1.f, yy + 1.f});
                    capa.setFillColor(misturar(PAINEL_CLARO, AZUL, 0.05f + 0.04f * static_cast<float>(i)));
                    janela.draw(capa);
                    sf::RectangleShape faixa({largura - 2.f, 4.f});
                    faixa.setPosition({x + 1.f, yy + 132.f});
                    faixa.setFillColor(i % 2 == 0 ? AZUL : DESTAQUE_2);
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
                                           : erroGUI(jogador->getBiblioteca().getUltimoErro());
                            } catch (const std::exception& e) { aviso = erroGUI(e.what()); }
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
            } else if (tela == Tela::Inicio) {
                // ---------- Painel inicial (resumo pessoal; o catalogo fica na Loja) ----------
                const float largCartao = 217.f;
                auto painel = [&](float x, float y, float w, float h, sf::Color cor) {
                    sf::RectangleShape r({w, h});
                    r.setPosition({x, y});
                    r.setFillColor(cor);
                    r.setOutlineThickness(1.f);
                    r.setOutlineColor(BORDA);
                    janela.draw(r);
                };
                auto cartaoResumo = [&](int i, const std::string& rotulo, const std::string& valor, const std::string& detalhe) {
                    const float x = 280.f + static_cast<float>(i) * (largCartao + 20.f);
                    painel(x, 105.f, largCartao, 92.f, PAINEL);
                    desenharTexto(janela, fonte, rotulo, 11, x + 14.f, 113.f, SECUNDARIO);
                    desenharTexto(janela, fonte, valor, 26, x + 14.f, 130.f);
                    desenharTexto(janela, fonte, detalhe, 11, x + 14.f, 170.f, SECUNDARIO);
                };
                auto casas = [](double v, int n) {
                    std::ostringstream o;
                    o << std::fixed << std::setprecision(n) << v;
                    return o.str();
                };
                // Corta texto longo sem quebrar caracteres UTF-8
                auto cortar = [](std::string t, std::size_t n) {
                    std::replace(t.begin(), t.end(), '\n', ' ');
                    if (t.size() > n) {
                        t.resize(n - 3);
                        while (!t.empty() && (static_cast<unsigned char>(t.back()) & 0xC0) == 0x80) t.pop_back();
                        if (!t.empty() && (static_cast<unsigned char>(t.back()) & 0x80)) t.pop_back();
                        t += "...";
                    }
                    return t;
                };
                // Linha clicavel com barra colorida na lateral; devolve true se clicada
                auto linhaClicavel = [&](float x, float y, float w, const std::string& texto, sf::Color faixaCor) {
                    const sf::FloatRect area({x, y}, {w, 40.f});
                    const bool hover = dentro(area, mouse);
                    painel(x, y, w, 40.f, hover ? PAINEL_CLARO : PAINEL);
                    sf::RectangleShape faixa({5.f, 40.f});
                    faixa.setPosition({x, y});
                    faixa.setFillColor(faixaCor);
                    janela.draw(faixa);
                    desenharTexto(janela, fonte, texto, 14, x + 18.f, y + 10.f);
                    desenharTexto(janela, fonte, ">", 16, x + w - 24.f, y + 9.f, SECUNDARIO);
                    return hover && clicado;
                };

                if (jogador) {
                    auto& bib = jogador->getBiblioteca();
                    const auto& adquiridos = bib.getJogosAdquiridos();
                    const auto& instalados = bib.getJogosInstalados();
                    const double usado = bib.getEspacoUsado(), livre = bib.getEspacoLivre();
                    const double total = usado + livre;

                    cartaoResumo(0, "SALDO", "R$ " + formatarDinheiro(jogador->getSaldo()), "na carteira");
                    cartaoResumo(1, "BIBLIOTECA", std::to_string(adquiridos.size()) + (adquiridos.size() == 1 ? " jogo" : " jogos"),
                                 std::to_string(instalados.size()) + (instalados.size() == 1 ? " instalado" : " instalados"));
                    cartaoResumo(2, "ARMAZENAMENTO", casas(usado, 1) + " GB", "livre: " + casas(livre, 1) + " GB");
                    {
                        const float bx = 280.f + 2.f * (largCartao + 20.f) + 14.f;
                        sf::RectangleShape fundoBarra({largCartao - 28.f, 5.f});
                        fundoBarra.setPosition({bx, 188.f});
                        fundoBarra.setFillColor(BORDA);
                        janela.draw(fundoBarra);
                        const float fracao = total > 0 ? static_cast<float>(std::min(1.0, usado / total)) : 0.f;
                        sf::RectangleShape enchimento({(largCartao - 28.f) * fracao, 5.f});
                        enchimento.setPosition({bx, 188.f});
                        enchimento.setFillColor(fracao > 0.9f ? ERRO : AZUL);
                        janela.draw(enchimento);
                    }
                    cartaoResumo(3, "TROFEUS", std::to_string(jogador->getTrofeus().size()),
                                 std::to_string(jogador->getAmigos().size()) + (jogador->getAmigos().size() == 1 ? " amigo" : " amigos"));

                    // ---- Coluna esquerda: jogar agora ----
                    desenharTexto(janela, fonte, "JOGAR AGORA", 13, 282, 218, SECUNDARIO);
                    std::size_t mostrados = 0;
                    for (Item* item : instalados) {
                        if (!item || mostrados >= 5) break;
                        const float y = 244.f + static_cast<float>(mostrados) * 64.f;
                        painel(280.f, y, 430.f, 56.f, PAINEL);
                        desenharTexto(janela, fonte, cortar(item->getNome(), 30), 16, 294.f, y + 8.f);
                        desenharTexto(janela, fonte, item->getGenero(), 12, 294.f, y + 32.f, SECUNDARIO);
                        const bool jogavel = dynamic_cast<CliqueBobo*>(item) || dynamic_cast<MonstroBobo*>(item);
                        if (botao(janela, fonte, jogavel ? "Jogar" : "Detalhes", {{604.f, y + 10.f}, {96.f, 36.f}}, mouse, clicado, jogavel)) {
                            if (auto* c = dynamic_cast<CliqueBobo*>(item)) { c->iniciar(); partida = c; relato.clear(); premiado = false; }
                            else if (auto* m = dynamic_cast<MonstroBobo*>(item)) { m->iniciar(); partida = m; relato.clear(); premiado = false; }
                            else { jogoSelecionado = item; mostrarDetalhe = true; extra = 0; modoAvaliacao = false; }
                            clicado = false;
                        }
                        ++mostrados;
                    }
                    if (instalados.empty()) {
                        desenharTexto(janela, fonte, "Nenhum jogo instalado ainda.", 16, 282, 250.f, SECUNDARIO);
                        const bool temJogos = !adquiridos.empty();
                        if (botao(janela, fonte, temJogos ? "Ir para a Biblioteca" : "Ir para a Loja",
                                  {{280.f, 288.f}, {230.f, 42.f}}, mouse, clicado, true))
                            tela = temJogos ? Tela::Biblioteca : Tela::Loja;
                    } else if (instalados.size() > mostrados) {
                        if (botao(janela, fonte, "Ver todos (" + std::to_string(instalados.size()) + ")",
                                  {{280.f, 244.f + 5.f * 64.f + 4.f}, {200.f, 38.f}}, mouse, clicado))
                            tela = Tela::Biblioteca;
                    }

                    // ---- Coluna direita: pendencias + ultimos trofeus ----
                    struct Pendencia { std::string texto; Tela destino; Item* jogo; sf::Color cor; };
                    std::vector<Pendencia> pendencias;
                    std::size_t naoLidas = 0;
                    for (const auto& n : jogador->getNotificacoes()) if (!n.isLida()) ++naoLidas;
                    if (naoLidas > 0)
                        pendencias.push_back({std::to_string(naoLidas) + (naoLidas == 1 ? " notificacao nao lida" : " notificacoes nao lidas"),
                                              Tela::Notificacoes, nullptr, AZUL});
                    std::size_t pedidosPendentes = 0;
                    for (auto& pedido : jogador->getPedidos()) if (pedido.getRemetente()) ++pedidosPendentes;
                    if (pedidosPendentes > 0)
                        pendencias.push_back({std::to_string(pedidosPendentes) + (pedidosPendentes == 1 ? " pedido de amizade pendente" : " pedidos de amizade pendentes"),
                                              Tela::Amigos, nullptr, AZUL});
                    for (const auto& e : ctx.emprestimos) {
                        if (!e || !e->isAtivo() || !e->getJogoEmprestado()) continue;
                        if (e->getReceptor() == jogador && e->getDono())
                            pendencias.push_back({"Recebido: " + cortar(e->getJogoEmprestado()->getNome(), 22) + " (de " + cortar(e->getDono()->getNome(), 14) + ")",
                                                  Tela::Inicio, e->getJogoEmprestado(), DESTAQUE_2});
                        else if (e->getDono() == jogador && e->getReceptor())
                            pendencias.push_back({"Emprestado: " + cortar(e->getJogoEmprestado()->getNome(), 22) + " (para " + cortar(e->getReceptor()->getNome(), 14) + ")",
                                                  Tela::Inicio, e->getJogoEmprestado(), DESTAQUE_2});
                    }
                    desenharTexto(janela, fonte, "PRECISA DA SUA ATENCAO", 13, 742, 218, SECUNDARIO);
                    const std::size_t nPend = std::min<std::size_t>(pendencias.size(), 5);
                    for (std::size_t i = 0; i < nPend; ++i) {
                        const Pendencia& p = pendencias[i];
                        if (linhaClicavel(740.f, 244.f + static_cast<float>(i) * 46.f, 470.f, p.texto, p.cor)) {
                            if (p.jogo) { jogoSelecionado = p.jogo; mostrarDetalhe = true; extra = 0; modoAvaliacao = false; }
                            else tela = p.destino;
                            clicado = false;
                        }
                    }
                    if (pendencias.empty())
                        desenharTexto(janela, fonte, "Tudo em dia! Nada pendente.", 16, 742, 250.f, SECUNDARIO);
                    const float yTrofeus = 244.f + static_cast<float>(std::max<std::size_t>(nPend, 1)) * 46.f + 16.f;
                    desenharTexto(janela, fonte, "ULTIMOS TROFEUS", 13, 742, yTrofeus, SECUNDARIO);
                    const auto& ganhos = jogador->getTrofeus();
                    if (ganhos.empty())
                        desenharTexto(janela, fonte, "Nenhum trofeu ainda. Jogue para desbloquear!", 16, 742, yTrofeus + 28.f, SECUNDARIO);
                    for (std::size_t i = 0; i < ganhos.size() && i < 3; ++i) {
                        const auto& t = ganhos[ganhos.size() - 1 - i];
                        const float y = yTrofeus + 26.f + static_cast<float>(i) * 54.f;
                        painel(740.f, y, 470.f, 46.f, PAINEL);
                        sf::CircleShape medalha(10.f);
                        medalha.setPosition({756.f, y + 13.f});
                        medalha.setFillColor(AZUL);
                        janela.draw(medalha);
                        desenharTexto(janela, fonte, cortar(t.getNome(), 40), 14, 788.f, y + 6.f);
                        desenharTexto(janela, fonte, cortar(t.getDescricao(), 56), 11, 788.f, y + 26.f, SECUNDARIO);
                    }
                } else if (auto* dev = dynamic_cast<Desenvolvedor*>(usuarioLogado)) {
                    const auto& publicados = dev->getJogosPublicados();
                    std::size_t totalAv = 0;
                    double somaNotas = 0;
                    std::vector<std::pair<const Item*, const Avaliacao*>> recebidas;
                    std::vector<const Item*> semAvaliacao;
                    for (const Item* item : publicados) {
                        if (!item) continue;
                        if (item->getAvaliacoes().empty()) semAvaliacao.push_back(item);
                        for (const Avaliacao* a : item->getAvaliacoes()) {
                            if (!a) continue;
                            ++totalAv;
                            somaNotas += a->getNota();
                            recebidas.push_back({item, a});
                        }
                    }
                    cartaoResumo(0, "JOGOS PUBLICADOS", std::to_string(publicados.size()), "no catalogo");
                    cartaoResumo(1, "MEDIA DAS NOTAS", totalAv ? casas(somaNotas / static_cast<double>(totalAv), 1) : "-", "de todos os jogos");
                    cartaoResumo(2, "AVALIACOES", std::to_string(totalAv), "recebidas");
                    cartaoResumo(3, "SEM AVALIACAO", std::to_string(semAvaliacao.size()), "jogos");

                    desenharTexto(janela, fonte, "AVALIACOES RECEBIDAS", 13, 282, 218, SECUNDARIO);
                    for (std::size_t i = 0; i < recebidas.size() && i < 5; ++i) {
                        const auto& [item, a] = recebidas[recebidas.size() - 1 - i];
                        const float y = 244.f + static_cast<float>(i) * 64.f;
                        painel(280.f, y, 430.f, 56.f, PAINEL);
                        desenharTexto(janela, fonte, cortar(item->getNome(), 28) + "  -  nota " + std::to_string(a->getNota()), 15, 294.f, y + 8.f);
                        const std::string autor = a->getAutor() ? "@" + a->getAutor()->getUsername() + ": " : "";
                        desenharTexto(janela, fonte, cortar(autor + a->getComentario(), 54), 12, 294.f, y + 32.f, SECUNDARIO);
                    }
                    if (recebidas.empty())
                        desenharTexto(janela, fonte, "Seus jogos ainda nao receberam avaliacoes.", 16, 282, 250.f, SECUNDARIO);

                    desenharTexto(janela, fonte, "ACOES RAPIDAS", 13, 742, 218, SECUNDARIO);
                    if (botao(janela, fonte, "+ Publicar novo jogo", {{740.f, 244.f}, {470.f, 46.f}}, mouse, clicado, true)) {
                        tela = Tela::Publicados;
                        telaAnterior = Tela::Publicados; // evita o reset de formulario ao trocar de tela
                        formulario = true;
                        pagina = 0;
                        for (auto& d : dados) d.clear();
                        ativo = 0;
                        aviso.clear();
                        clicado = false;
                    }
                    desenharTexto(janela, fonte, "AINDA SEM AVALIACAO", 13, 742, 316, SECUNDARIO);
                    for (std::size_t i = 0; i < semAvaliacao.size() && i < 5; ++i) {
                        const float y = 340.f + static_cast<float>(i) * 46.f;
                        painel(740.f, y, 470.f, 40.f, PAINEL);
                        desenharTexto(janela, fonte, cortar(semAvaliacao[i]->getNome(), 34), 14, 758.f, y + 10.f);
                        desenharTexto(janela, fonte, "R$ " + formatarDinheiro(semAvaliacao[i]->getPreco()), 12, 1110.f, y + 12.f, AZUL);
                    }
                    if (semAvaliacao.empty())
                        desenharTexto(janela, fonte, publicados.empty() ? "Voce ainda nao publicou jogos." : "Todos os seus jogos ja tem avaliacoes.",
                                      16, 742, 346.f, SECUNDARIO);
                }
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
                        medalha.setFillColor(aberto ? AZUL : BORDA); janela.draw(medalha);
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
                    linha.setFillColor(n.isLida() ? PAINEL : PAINEL_CLARO);
                    linha.setOutlineThickness(1.f);
                    linha.setOutlineColor(n.isLida() ? BORDA : AZUL);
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
                painelSaldo.setOutlineColor(BORDA_FORTE);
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
                        linha.setPosition({285.f, y}); linha.setFillColor(PAINEL); linha.setOutlineThickness(1.f); linha.setOutlineColor(BORDA); janela.draw(linha);
                        desenharTexto(janela, fonte, item->getNome(), 17, 305, y + 12.f);
                        desenharTexto(janela, fonte, "R$ " + formatarDinheiro(item->getPreco()), 13, 305, y + 48.f, AZUL);
                        desenharTexto(janela, fonte, formatarDinheiro(item->getArmazenamento()) + " GB", 13, 445, y + 48.f, SECUNDARIO);
                        if (botao(janela, fonte, "- R$ 5", {{650.f,y+30.f},{90.f,36.f}}, mouse, clicado)) {
                            try { dev->alterarPreco(item, std::max(0.0, item->getPreco()-5.0)); aviso = "Preco atualizado."; } catch (const std::exception& e) { aviso = erroGUI(e.what()); }
                        }
                        if (botao(janela, fonte, "+ R$ 5", {{750.f,y+30.f},{90.f,36.f}}, mouse, clicado, true)) {
                            try { dev->alterarPreco(item, item->getPreco()+5.0); aviso = "Preco atualizado."; } catch (const std::exception& e) { aviso = erroGUI(e.what()); }
                        }
                        if (botao(janela, fonte, "- 1 GB", {{850.f,y+30.f},{90.f,36.f}}, mouse, clicado)) {
                            try { dev->alterarTamanho(item, std::max(0.1, item->getArmazenamento()-1.0)); aviso = "Armazenamento atualizado."; } catch (const std::exception& e) { aviso = erroGUI(e.what()); }
                        }
                        if (botao(janela, fonte, "+ 1 GB", {{950.f,y+30.f},{90.f,36.f}}, mouse, clicado)) {
                            try { dev->alterarTamanho(item, item->getArmazenamento()+1.0); aviso = "Armazenamento atualizado."; } catch (const std::exception& e) { aviso = erroGUI(e.what()); }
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
                                // Junta TODOS os erros do formulario para mostrar de uma vez
                                std::vector<std::string> erros;
                                auto lerNumero = [&](std::string t, const std::string& campo, double& v) {
                                    std::replace(t.begin(), t.end(), ',', '.');
                                    if (t.find_first_not_of(' ') == std::string::npos) {
                                        erros.push_back(campo + ": preencha este campo.");
                                        return false;
                                    }
                                    std::istringstream entrada(t);
                                    if (!(entrada >> v) || !(entrada >> std::ws).eof() || !std::isfinite(v)) {
                                        erros.push_back(campo + ": digite apenas numeros (ex.: 4.5).");
                                        return false;
                                    }
                                    if (v > 1e6) {
                                        erros.push_back(campo + ": valor muito alto (maximo 1.000.000).");
                                        return false;
                                    }
                                    return true;
                                };
                                if (dados[0].empty()) erros.push_back("Preencha o nome do jogo.");
                                if (dados[1].empty()) erros.push_back("Preencha o genero do jogo.");
                                for (int i : {0, 1, 5})
                                    if (dados[i].find(';') != std::string::npos) {
                                        erros.push_back("Nao use ponto e virgula (;) nos campos de texto.");
                                        break;
                                    }
                                double tamanho = 0, preco = 0, faixa = 0;
                                if (lerNumero(dados[2], "Tamanho", tamanho) && tamanho <= 0)
                                    erros.push_back("O tamanho deve ser maior que zero.");
                                if (lerNumero(dados[3], "Preco", preco) && preco < 0)
                                    erros.push_back("O preco nao pode ser negativo.");
                                if (lerNumero(dados[4], "Faixa etaria", faixa)) {
                                    if (faixa < 0) erros.push_back("A faixa etaria nao pode ser negativa.");
                                    else if (faixa != std::floor(faixa))
                                        erros.push_back("A faixa etaria deve ser um numero inteiro (0 = livre).");
                                }
                                if (!erros.empty()) {
                                    std::string junto;
                                    for (std::size_t i = 0; i < erros.size(); ++i) junto += (i ? "\n" : "") + erros[i];
                                    throw std::invalid_argument(junto);
                                }
                                // Jogos publicados pelo desenvolvedor sao sempre nao jogaveis (midia)
                                ctx.repositorio.cadastrarJogo(ctx.loja, dev, dados[0], tamanho, dados[1],
                                    preco, static_cast<int>(faixa), dados[5], "");
                                aviso = ctx.repositorio.salvar(ctx.usuarios, ctx.loja) ? "Jogo publicado!" : erroGUI("Falha ao salvar o jogo.");
                                formulario = false;
                            } catch (const std::exception& e) { aviso = erroGUI(e.what()); }
                        }
                        if (botao(janela, fonte, "Cancelar", {{485.f, 660.f}, {190.f, 48.f}}, mouse, clicado)) formulario = false;
                    }
                }
            } else if (tela == Tela::Configuracoes) {
                Tema& tema = usuarioLogado->getTema();
                bool mudou = false;

                // Fonte: cada botao aparece escrito na propria fonte
                desenharTexto(janela, fonte, "FONTE", 13, 285, 108, SECUNDARIO);
                const auto& fontes = Tema::fontesDisponiveis();
                for (std::size_t i = 0; i < fontes.size(); ++i) {
                    const float bx = 285.f + static_cast<float>(i % 3) * 310.f;
                    const float by = 132.f + static_cast<float>(i / 3) * 52.f;
                    const bool atual = tema.getFonte() == fontes[i];
                    if (botao(janela, fonteDoTema(fontes[i]), fontes[i], {{bx, by}, {300.f, 44.f}}, mouse, clicado, atual) && !atual) {
                        tema.mudarFonte(fontes[i]);
                        mudou = true;
                    }
                }
                desenharTexto(janela, fonteBase, "Fonte atual: " + tema.getFonte(), 12, 285, 238, SECUNDARIO);

                // Cor de destaque
                desenharTexto(janela, fonte, "COR DE DESTAQUE", 13, 285, 268, SECUNDARIO);
                const auto& cores = Tema::coresDisponiveis();
                for (std::size_t i = 0; i < cores.size(); ++i) {
                    const sf::FloatRect area({285.f + static_cast<float>(i) * 155.f, 292.f}, {145.f, 44.f});
                    const sf::Color cor = paraCor(Tema::rgbCorDetalhe(cores[i]));
                    const bool atual = tema.getCorDetalhe() == cores[i];
                    const bool hover = dentro(area, mouse);
                    sf::RectangleShape amostra({area.size.x, area.size.y});
                    amostra.setPosition(area.position);
                    amostra.setFillColor(hover ? misturar(cor, sf::Color::White, 0.2f) : cor);
                    amostra.setOutlineThickness(atual ? 3.f : 1.f);
                    amostra.setOutlineColor(atual ? TEXTO : BORDA);
                    janela.draw(amostra);
                    rotuloCentral(janela, fonte, cores[i], area, 16, textoSobre(cor));
                    if (hover && clicado && !atual) { tema.mudarCor(cores[i]); mudou = true; }
                }

                // Cor de fundo: mostra uma miniatura da paleta
                desenharTexto(janela, fonte, "COR DE FUNDO", 13, 285, 356, SECUNDARIO);
                const auto& fundos = Tema::coresFundoDisponiveis();
                for (std::size_t i = 0; i < fundos.size(); ++i) {
                    const sf::FloatRect area({285.f + static_cast<float>(i) * 155.f, 380.f}, {145.f, 64.f});
                    const Tema::PaletaFundo p = Tema::paletaFundo(fundos[i]);
                    const bool atual = tema.getCorFundo() == fundos[i];
                    const bool hover = dentro(area, mouse);
                    sf::RectangleShape miniatura({area.size.x, area.size.y});
                    miniatura.setPosition(area.position);
                    miniatura.setFillColor(paraCor(p.fundo));
                    miniatura.setOutlineThickness(atual ? 3.f : 1.f);
                    miniatura.setOutlineColor(atual ? AZUL : (hover ? TEXTO : BORDA));
                    janela.draw(miniatura);
                    sf::RectangleShape painelMini({area.size.x - 20.f, 20.f});
                    painelMini.setPosition({area.position.x + 10.f, area.position.y + 36.f});
                    painelMini.setFillColor(paraCor(p.painel));
                    painelMini.setOutlineThickness(1.f);
                    painelMini.setOutlineColor(paraCor(p.borda));
                    janela.draw(painelMini);
                    desenharTexto(janela, fonte, fundos[i], 13, area.position.x + 10.f, area.position.y + 9.f, paraCor(p.texto));
                    if (hover && clicado && !atual) { tema.mudarCorFundo(fundos[i]); mudou = true; }
                }

                // Notificacoes (so jogador) e restauracao do padrao
                desenharTexto(janela, fonte, jogador ? "NOTIFICACOES E PADROES" : "PADROES", 13, 285, 468, SECUNDARIO);
                float xBotao = 285.f;
                if (jogador) {
                    const bool ligadas = jogador->getConfig().getNotificacoes();
                    if (botao(janela, fonte, ligadas ? "Notificacoes: LIGADAS" : "Notificacoes: DESLIGADAS",
                              {{xBotao, 492.f}, {320.f, 44.f}}, mouse, clicado, ligadas)) {
                        if (ligadas) jogador->getConfig().desativarNotif();
                        else jogador->getConfig().ativarNotif();
                        mudou = true;
                    }
                    xBotao += 335.f;
                }
                if (botao(janela, fonte, "Restaurar padrao", {{xBotao, 492.f}, {240.f, 44.f}}, mouse, clicado)) {
                    tema.mudarFonte("Default");
                    tema.mudarCor("Azul");
                    tema.mudarCorFundo("Escuro");
                    if (jogador) jogador->getConfig().ativarNotif();
                    mudou = true;
                }

                if (mudou) {
                    ctx.repositorio.salvar(ctx.usuarios, ctx.loja);
                    aviso = "Personalizacao salva.";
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
                        bloco.setFillColor(PAINEL); bloco.setOutlineThickness(1.f); bloco.setOutlineColor(BORDA); janela.draw(bloco);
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
            rodape.setFillColor(BORDA);
            janela.draw(rodape);
            if (!aviso.empty()) desenharTexto(janela, fonte, umaLinha(textoAviso(aviso)), avisoEhErro(aviso) ? 13 : 11, 285, 773, avisoEhErro(aviso) ? ERRO : SECUNDARIO);

            if (mostrarDetalhe && jogoSelecionado) {
                bool avaliacaoAbertaAgora = false; // o clique que abre o formulario nao pode acionar os botoes dele
                clicado = cliqueModal && !modoAvaliacao && extra == 0;
                sf::RectangleShape fundoModal({760.f, 500.f});
                fundoModal.setPosition({360.f, 150.f});
                fundoModal.setFillColor(MODAL);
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
                            else aviso = erroGUI("Nao foi possivel concluir a compra.");
                        } catch (const std::exception& e) { aviso = erroGUI(e.what()); }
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
                                       : erroGUI(jogador->getBiblioteca().getUltimoErro());
                        } catch (const std::exception& e) { aviso = erroGUI(e.what()); }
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
                    Avaliacao* minhaAvaliacao = nullptr;
                    for (Avaliacao* avaliacao : jogoSelecionado->getAvaliacoes())
                        if (avaliacao && avaliacao->getAutor() == jogador) minhaAvaliacao = avaliacao;
                    if (!modoAvaliacao && botao(janela, fonte, minhaAvaliacao ? "Editar avaliacao" : "Avaliar jogo",
                                                {{405.f, 535.f}, {160.f, 42.f}}, mouse, clicado)) {
                        modoAvaliacao = true;
                        editandoAvaliacao = minhaAvaliacao != nullptr;
                        notaAvaliacao = minhaAvaliacao ? minhaAvaliacao->getNota() : 5;
                        comentarioAvaliacao = minhaAvaliacao ? minhaAvaliacao->getComentario() : std::string();
                        avaliacaoAbertaAgora = true;
                    }
                    if (minhaAvaliacao) {
                        desenharTexto(janela, fonte, "Sua avaliacao: " + std::to_string(minhaAvaliacao->getNota()) + "/5", 14, 580, 541, AZUL);
                        std::string estrelasDadas;
                        for (int n = 1; n <= 5; ++n) estrelasDadas += (n <= minhaAvaliacao->getNota() ? "[*] " : "[ ] ");
                        desenharTexto(janela, fonte, estrelasDadas, 15, 580, 563, AZUL);
                    }
                }
                if (jogador && jogador->getBiblioteca().possui(jogoSelecionado)) {
                    auto& bib = jogador->getBiblioteca();
                    if (bib.foiRecebido(jogoSelecionado)) {
                        if (botao(janela, fonte, "Devolver", {{520.f, 595.f}, {150.f, 42.f}}, mouse, clicado)) {
                            for (const auto& e : ctx.emprestimos) {
                                if (!e->isAtivo() || e->getReceptor() != jogador || e->getJogoEmprestado() != jogoSelecionado) continue;
                                aviso = e->devolver() ? "Jogo devolvido." : erroGUI(e->getUltimoErro());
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
                    painel.setFillColor(PAINEL); painel.setOutlineThickness(2.f);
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
                                    } else aviso = erroGUI(e->getUltimoErro());
                                } catch (const std::exception& erro) { aviso = erroGUI(erro.what()); }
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
                    clicado = (clicado || cliqueModal) && !avaliacaoAbertaAgora;
                    sf::RectangleShape painelAvaliacao({690.f, 230.f});
                    painelAvaliacao.setPosition({395.f, 340.f});
                    painelAvaliacao.setFillColor(PAINEL);
                    painelAvaliacao.setOutlineThickness(2.f);
                    painelAvaliacao.setOutlineColor(AZUL);
                    janela.draw(painelAvaliacao);
                    desenharTexto(janela, fonte, editandoAvaliacao ? "EDITAR SUA AVALIACAO" : "AVALIE SUA EXPERIENCIA", 17, 420, 360, TEXTO);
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
                    caixaComentario.setOutlineColor(BORDA_FORTE);
                    janela.draw(caixaComentario);
                    desenharTexto(janela, fonte, comentarioAvaliacao.empty() ? "Digite seu comentario..." : comentarioAvaliacao, 13, 432, 492, comentarioAvaliacao.empty() ? SECUNDARIO : TEXTO);
                    if (botao(janela, fonte, editandoAvaliacao ? "SALVAR ALTERACOES" : "PUBLICAR AVALIACAO",
                              {{420.f, 535.f}, {220.f, 38.f}}, mouse, clicado, true)) {
                        Avaliacao* existente = nullptr;
                        if (jogador)
                            for (Avaliacao* av : jogoSelecionado->getAvaliacoes())
                                if (av && av->getAutor() == jogador) existente = av;
                        if (comentarioAvaliacao.empty()) aviso = erroGUI("Escreva um comentario antes de publicar.");
                        else if (!jogador || !jogador->getBiblioteca().possui(jogoSelecionado))
                            aviso = erroGUI("Voce precisa possuir o jogo para avaliar.");
                        else if (existente && !editandoAvaliacao)
                            aviso = erroGUI("Voce ja avaliou este jogo. Use \"Editar avaliacao\".");
                        else if (existente) {
                            if (existente->getNota() == notaAvaliacao && existente->getComentario() == comentarioAvaliacao) {
                                aviso = "Nenhuma alteracao foi feita.";
                                modoAvaliacao = false;
                            } else {
                                const int notaAntiga = existente->getNota();
                                const std::string comentarioAntigo = existente->getComentario();
                                try {
                                    existente->setNota(notaAvaliacao);
                                    existente->setComentario(comentarioAvaliacao);
                                    if (ctx.repositorio.salvar(ctx.usuarios, ctx.loja)) {
                                        aviso = "Avaliacao atualizada! Nota: " + std::to_string(notaAvaliacao) + "/5.";
                                        modoAvaliacao = false;
                                    } else {
                                        existente->setNota(notaAntiga);
                                        existente->setComentario(comentarioAntigo);
                                        aviso = erroGUI("Nao foi possivel salvar a alteracao. Verifique arquivosInformacoes.");
                                    }
                                } catch (const std::exception& e) {
                                    aviso = erroGUI(e.what());
                                }
                            }
                        } else {
                            jogoSelecionado->adicionarAvaliacao(new Avaliacao(notaAvaliacao, comentarioAvaliacao, jogador));
                            if (ctx.repositorio.salvar(ctx.usuarios, ctx.loja)) {
                                aviso = "Avaliacao salva! Nota: " + std::to_string(notaAvaliacao) + "/5.";
                                modoAvaliacao = false;
                            } else {
                                aviso = erroGUI("Avaliacao adicionada, mas houve falha ao salvar. Verifique arquivosInformacoes.");
                            }
                        }
                    }
                    if (botao(janela, fonte, "CANCELAR", {{665.f, 535.f}, {130.f, 38.f}}, mouse, clicado)) modoAvaliacao = false;
                }
            }

            if (partida) {
                clicado = cliquePartida;
                sf::RectangleShape painel({760.f, 500.f}); painel.setPosition({360.f, 150.f});
                painel.setFillColor(MODAL); painel.setOutlineThickness(2.f);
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
        alertaErro();
        janela.display();
    }
    if (usuarioLogado) usuarioLogado->logout();
    if (!ctx.repositorio.salvar(ctx.usuarios, ctx.loja) || !ctx.repositorio.salvarEmprestimos(ctx.emprestimos))
        std::cerr << "Aviso: nao foi possivel salvar todos os dados.\n";
}