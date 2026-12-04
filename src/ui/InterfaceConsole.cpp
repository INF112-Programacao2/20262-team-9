#include "../../include/ui/InterfaceConsole.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace {
std::string formatarMoeda(double valor) {
    std::ostringstream oss;
    oss << "R$ " << std::fixed << std::setprecision(2) << valor;
    return oss.str();
}

std::string formatarDecimal(double valor, int casas = 1) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(casas) << valor;
    return oss.str();
}

float lerp(float a, float b, float t) {
    return a + (b - a) * std::min(1.f, std::max(0.f, t));
}

struct ItemBarraSuperior {
    std::string id;
    std::string rotulo;
};

const std::vector<ItemBarraSuperior> ITENS_TOPBAR = {
    {"NOTIF", "Notificacoes"},
    {"AMIGOS", "Amigos"},
    {"MENSAGENS", "Mensagens"},
    {"LOJA", "Loja Digital"},
    {"TROFEUS", "Trofeus"},
    {"PERFIL", "Perfil"},
    {"CONFIG", "Configuracoes"},
    {"ENERGIA", "Energia"}
};
} // namespace

InterfaceConsole::InterfaceConsole(Loja& loja, std::vector<Usuario*>& usuarios)
    : _loja(loja),
      _usuarios(usuarios),
      _usuarioLogado(nullptr),
      _telaAtual(TelaConsole::BOOT),
      _telaDestinoSplash(TelaConsole::HOME),
      _splashCor(sf::Color(37, 99, 235)),
      _splashProgresso(0.f),
      _areaFoco(AreaFoco::CARROSSEL),
      _indiceTopBar(3),
      _indiceHoverTopBar(-1),
      _indiceCarrossel(0),
      _scrollCarrosselAtual(0.f),
      _menuRapidoAberto(false),
      _somAtivo(true),
      _mousePos(0.f, 0.f),
      _toastAtivo(false),
      _tempoToast(0.f),
      _toastOffsetX(-400.f),
      _naveX(640.f),
      _navePontos(0),
      _naveVidas(3),
      _spawnAsteroideTimer(0.f),
      _naveGameOver(false),
      _reflexoAcertos(0),
      _reflexoTempoRestante(20.f),
      _reflexoAtivo(false),
      _reflexoFinalizado(false),
      _alvoX(640.f),
      _alvoY(380.f),
      _cobraDir(1, 0),
      _cobraProxDir(1, 0),
      _cobraComida(15, 10),
      _cobraPontos(0),
      _cobraTimer(0.f),
      _cobraGameOver(false) {

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

#if SFML_MAJOR_VER >= 3
    _window.create(sf::VideoMode({1280, 720}), "Console OS - Sistema Dinamico", sf::Style::Titlebar | sf::Style::Close);
    _fonteCarregada = _fonte.openFromFile("assets/fonts/font.ttf");
    if (!_fonteCarregada) {
        _fonteCarregada = _fonte.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
    }
#else
    _window.create(sf::VideoMode(1280, 720), "Console OS - Sistema Dinamico", sf::Style::Titlebar | sf::Style::Close);
    _fonteCarregada = _fonte.loadFromFile("assets/fonts/font.ttf");
    if (!_fonteCarregada) {
        _fonteCarregada = _fonte.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
    }
#endif
    _window.setFramerateLimit(60);
    inicializarParticulas();
    _notificacoes.push_back({"Sistema Atualizado", "Software do console versao 11.50 pronto para uso.", "Agora"});
    _mensagens.push_back({"Lucas_BR99", "Bora bater o recorde na Aventura Espacial?", "14:22"});
    _mensagens.push_back({"Mariana_Gamer", "Acabei de desbloquear um trofeu no Desafio de Reflexo!", "15:05"});
}

void InterfaceConsole::inicializarParticulas() {
    _particulas.clear();
    for (int i = 0; i < 45; ++i) {
        ParticulaFundo p;
        p.x = static_cast<float>(std::rand() % 1280);
        p.y = static_cast<float>(std::rand() % 720);
        p.raio = 0.8f + static_cast<float>(std::rand() % 22) / 10.f;
        p.vx = (static_cast<float>(std::rand() % 100) - 50.f) * 0.005f;
        p.vy = -0.10f - static_cast<float>(std::rand() % 25) * 0.01f;
        p.alpha = static_cast<std::uint8_t>(55 + std::rand() % 115);
        _particulas.push_back(p);
    }
}

sf::Color InterfaceConsole::getCorFundoTopo() const {
    if (_usuarioLogado) {
        std::string cor = _usuarioLogado->getTema().getCorDetalhe();
        if (cor == "Vermelho") return sf::Color(36, 4, 12);
        if (cor == "Roxo") return sf::Color(22, 6, 46);
        if (cor == "Dourado" || cor == "Preto") return sf::Color(9, 9, 13);
        if (cor == "Verde") return sf::Color(4, 28, 22);
    }
    return sf::Color(3, 18, 54);
}

sf::Color InterfaceConsole::getCorFundoBase() const {
    if (_usuarioLogado) {
        std::string cor = _usuarioLogado->getTema().getCorDetalhe();
        if (cor == "Vermelho") return sf::Color(127, 17, 37);
        if (cor == "Roxo") return sf::Color(76, 29, 149);
        if (cor == "Dourado" || cor == "Preto") return sf::Color(42, 33, 12);
        if (cor == "Verde") return sf::Color(12, 85, 65);
    }
    return sf::Color(10, 58, 138);
}

sf::Color InterfaceConsole::getCorOnda() const {
    if (_usuarioLogado) {
        std::string cor = _usuarioLogado->getTema().getCorDetalhe();
        if (cor == "Vermelho") return sf::Color(248, 113, 113, 38);
        if (cor == "Roxo") return sf::Color(192, 132, 252, 38);
        if (cor == "Dourado" || cor == "Preto") return sf::Color(250, 204, 21, 32);
        if (cor == "Verde") return sf::Color(52, 211, 153, 38);
    }
    return sf::Color(96, 165, 250, 42);
}

sf::Color InterfaceConsole::getCorDestaque() const {
    if (_usuarioLogado) {
        std::string cor = _usuarioLogado->getTema().getCorDetalhe();
        if (cor == "Vermelho") return sf::Color(239, 68, 68);
        if (cor == "Roxo") return sf::Color(168, 85, 247);
        if (cor == "Dourado" || cor == "Preto") return sf::Color(234, 179, 8);
        if (cor == "Verde") return sf::Color(16, 185, 129);
    }
    return sf::Color(59, 130, 246);
}

sf::Color InterfaceConsole::getCorVidro() const {
    return sf::Color(8, 20, 48, 205);
}

std::string InterfaceConsole::obterHorarioAtual() const {
    std::time_t t = std::time(nullptr);
    std::tm* agora = std::localtime(&t);
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << agora->tm_hour << ":"
        << std::setfill('0') << std::setw(2) << agora->tm_min;
    return oss.str();
}

void InterfaceConsole::desenharGradienteVertical(float x, float y, float w, float h, sf::Color topo, sf::Color base) {
    sf::VertexArray grad(sf::PrimitiveType::TriangleStrip, 4);
#if SFML_MAJOR_VER >= 3
    grad[0] = {{x, y}, topo};
    grad[1] = {{x + w, y}, topo};
    grad[2] = {{x, y + h}, base};
    grad[3] = {{x + w, y + h}, base};
#else
    grad[0] = sf::Vertex(sf::Vector2f(x, y), topo);
    grad[1] = sf::Vertex(sf::Vector2f(x + w, y), topo);
    grad[2] = sf::Vertex(sf::Vector2f(x, y + h), base);
    grad[3] = sf::Vertex(sf::Vector2f(x + w, y + h), base);
#endif
    _window.draw(grad);
}

void InterfaceConsole::renderizarFundoDinamico(float tempo) {
    desenharGradienteVertical(0.f, 0.f, 1280.f, 720.f, getCorFundoTopo(), getCorFundoBase());

    sf::Color corOnda = getCorOnda();
    const int segmentos = 72;
    const float passoX = 1280.f / segmentos;

    for (int camada = 0; camada < 3; ++camada) {
        sf::VertexArray onda(sf::PrimitiveType::TriangleStrip, (segmentos + 1) * 2);
        float baseY = 325.f + camada * 80.f;
        float amp = 42.f + camada * 14.f;
        float vel = 1.0f + camada * 0.35f;

        for (int i = 0; i <= segmentos; ++i) {
            float x = i * passoX;
            float y = baseY + std::sin(x * 0.0032f + tempo * vel + camada * 1.7f) * amp
                            + std::cos(x * 0.0018f - tempo * 0.7f + camada) * 26.f;
#if SFML_MAJOR_VER >= 3
            onda[i * 2] = {{x, y}, corOnda};
            onda[i * 2 + 1] = {{x, 720.f}, sf::Color(corOnda.r, corOnda.g, corOnda.b, 6)};
#else
            onda[i * 2] = sf::Vertex(sf::Vector2f(x, y), corOnda);
            onda[i * 2 + 1] = sf::Vertex(sf::Vector2f(x, 720.f), sf::Color(corOnda.r, corOnda.g, corOnda.b, 6));
#endif
        }
        _window.draw(onda);
    }

    for (auto& p : _particulas) {
        p.x += p.vx;
        p.y += p.vy;
        if (p.y < -5.f) { p.y = 725.f; p.x = static_cast<float>(std::rand() % 1280); }
        if (p.x < -5.f) p.x = 1285.f;
        if (p.x > 1285.f) p.x = -5.f;

        sf::CircleShape dot(p.raio);
#if SFML_MAJOR_VER >= 3
        dot.setPosition({p.x, p.y});
#else
        dot.setPosition(p.x, p.y);
#endif
        dot.setFillColor(sf::Color(205, 228, 255, p.alpha));
        _window.draw(dot);
    }
}

void InterfaceConsole::registrarBotao(float x, float y, float w, float h, const std::string& acao, int idAlvo) {
#if SFML_MAJOR_VER >= 3
    _botoesFrame.push_back({sf::FloatRect({x, y}, {w, h}), acao, idAlvo});
#else
    _botoesFrame.push_back({sf::FloatRect(x, y, w, h), acao, idAlvo});
#endif
}

bool InterfaceConsole::mouseSobre(float x, float y, float w, float h) const {
    return _mousePos.x >= x && _mousePos.x <= (x + w) && _mousePos.y >= y && _mousePos.y <= (y + h);
}

void InterfaceConsole::desenharCaixa(float x, float y, float w, float h, sf::Color preenchimento, sf::Color borda, float espessuraBorda) {
#if SFML_MAJOR_VER >= 3
    sf::RectangleShape rect({w, h});
    rect.setPosition({x, y});
#else
    sf::RectangleShape rect(sf::Vector2f(w, h));
    rect.setPosition(x, y);
#endif
    rect.setFillColor(preenchimento);
    if (espessuraBorda > 0.f) {
        rect.setOutlineColor(borda);
        rect.setOutlineThickness(espessuraBorda);
    }
    _window.draw(rect);
}

void InterfaceConsole::desenharCaixaArredondada(float x, float y, float w, float h, float raio, sf::Color preenchimento, sf::Color borda, float espessuraBorda) {
    float r = std::min(raio, std::min(w * 0.5f, h * 0.5f));
    if (r <= 1.f) {
        desenharCaixa(x, y, w, h, preenchimento, borda, espessuraBorda);
        return;
    }

    const int pontosPorCanto = 8;
    sf::ConvexShape shape(pontosPorCanto * 4);
    const float pi = 3.14159265f;

    auto preencherCanto = [&](int idxCanto, float cx, float cy, float angInicial) {
        for (int i = 0; i < pontosPorCanto; ++i) {
            float ang = angInicial + (pi * 0.5f) * (static_cast<float>(i) / (pontosPorCanto - 1));
            float px = cx + std::cos(ang) * r;
            float py = cy + std::sin(ang) * r;
#if SFML_MAJOR_VER >= 3
            shape.setPoint(idxCanto * pontosPorCanto + i, {px, py});
#else
            shape.setPoint(idxCanto * pontosPorCanto + i, sf::Vector2f(px, py));
#endif
        }
    };

    preencherCanto(0, x + w - r, y + r, -pi * 0.5f);
    preencherCanto(1, x + w - r, y + h - r, 0.f);
    preencherCanto(2, x + r, y + h - r, pi * 0.5f);
    preencherCanto(3, x + r, y + r, pi);

    shape.setFillColor(preenchimento);
    if (espessuraBorda > 0.f) {
        shape.setOutlineColor(borda);
        shape.setOutlineThickness(espessuraBorda);
    }
    _window.draw(shape);
}

void InterfaceConsole::desenharTexto(const std::string& str, float x, float y, unsigned int tamanho, sf::Color cor, bool negrito) {
    if (!_fonteCarregada) return;
#if SFML_MAJOR_VER >= 3
    sf::Text txt(_fonte, str, tamanho);
    txt.setPosition({x, y});
#else
    sf::Text txt;
    txt.setFont(_fonte);
    txt.setString(str);
    txt.setCharacterSize(tamanho);
    txt.setPosition(x, y);
#endif
    txt.setFillColor(cor);
    if (negrito) txt.setStyle(sf::Text::Bold);
    _window.draw(txt);
}

void InterfaceConsole::desenharTextoCentralizado(const std::string& str, float centerX, float y, unsigned int tamanho, sf::Color cor, bool negrito) {
    if (!_fonteCarregada) return;
#if SFML_MAJOR_VER >= 3
    sf::Text txt(_fonte, str, tamanho);
    if (negrito) txt.setStyle(sf::Text::Bold);
    sf::FloatRect bounds = txt.getLocalBounds();
    txt.setPosition({centerX - (bounds.size.x * 0.5f), y});
#else
    sf::Text txt;
    txt.setFont(_fonte);
    txt.setString(str);
    txt.setCharacterSize(tamanho);
    if (negrito) txt.setStyle(sf::Text::Bold);
    sf::FloatRect bounds = txt.getLocalBounds();
    txt.setPosition(centerX - (bounds.width * 0.5f), y);
#endif
    txt.setFillColor(cor);
    _window.draw(txt);
}

void InterfaceConsole::desenharBotao(float x, float y, float w, float h, const std::string& rotulo, sf::Color corFundo, const std::string& acao, int idAlvo, sf::Color corTexto, bool foco) {
    bool hover = mouseSobre(x, y, w, h);
    sf::Color fundoReal = hover ? sf::Color(std::min(255, corFundo.r + 22), std::min(255, corFundo.g + 22), std::min(255, corFundo.b + 28), std::min(255, corFundo.a + 35)) : corFundo;
    sf::Color borda = (foco || hover) ? sf::Color::White : sf::Color(255, 255, 255, 80);
    float esp = (foco || hover) ? 2.2f : 1.2f;
    desenharCaixaArredondada(x, y, w, h, 12.f, fundoReal, borda, esp);
    desenharTextoCentralizado(rotulo, x + (w * 0.5f), y + (h * 0.27f), 14, corTexto, true);
    registrarBotao(x, y, w, h, acao, idAlvo);
}

void InterfaceConsole::desenharIconeTopBar(const std::string& id, float cx, float cy, sf::Color cor) {
    if (id == "NOTIF") {
        sf::CircleShape topo(5.5f);
#if SFML_MAJOR_VER >= 3
        topo.setPosition({cx - 5.5f, cy - 8.f});
#else
        topo.setPosition(cx - 5.5f, cy - 8.f);
#endif
        topo.setFillColor(cor);
        _window.draw(topo);
        desenharCaixa(cx - 7.5f, cy - 2.f, 15.f, 7.f, cor);
        desenharCaixa(cx - 9.5f, cy + 5.f, 19.f, 2.5f, cor);
    } else if (id == "AMIGOS") {
        sf::CircleShape c1(4.2f);
        sf::CircleShape c2(3.6f);
#if SFML_MAJOR_VER >= 3
        c1.setPosition({cx - 8.f, cy - 8.f});
        c2.setPosition({cx + 1.f, cy - 6.f});
#else
        c1.setPosition(cx - 8.f, cy - 8.f);
        c2.setPosition(cx + 1.f, cy - 6.f);
#endif
        c1.setFillColor(cor);
        c2.setFillColor(sf::Color(cor.r, cor.g, cor.b, 190));
        _window.draw(c1);
        _window.draw(c2);
        desenharCaixaArredondada(cx - 10.f, cy + 2.f, 13.f, 7.f, 3.f, cor);
        desenharCaixaArredondada(cx + 1.f, cy + 3.f, 10.f, 6.f, 3.f, sf::Color(cor.r, cor.g, cor.b, 190));
    } else if (id == "MENSAGENS") {
        desenharCaixaArredondada(cx - 9.f, cy - 7.f, 18.f, 12.f, 4.f, cor);
        sf::ConvexShape ponta(3);
#if SFML_MAJOR_VER >= 3
        ponta.setPoint(0, {cx - 4.f, cy + 5.f});
        ponta.setPoint(1, {cx + 1.f, cy + 5.f});
        ponta.setPoint(2, {cx - 5.f, cy + 9.f});
#else
        ponta.setPoint(0, sf::Vector2f(cx - 4.f, cy + 5.f));
        ponta.setPoint(1, sf::Vector2f(cx + 1.f, cy + 5.f));
        ponta.setPoint(2, sf::Vector2f(cx - 5.f, cy + 9.f));
#endif
        ponta.setFillColor(cor);
        _window.draw(ponta);
    } else if (id == "LOJA") {
        desenharCaixaArredondada(cx - 8.f, cy - 4.f, 16.f, 13.f, 3.f, cor);
        sf::CircleShape alca(4.5f);
#if SFML_MAJOR_VER >= 3
        alca.setPosition({cx - 4.5f, cy - 9.f});
#else
        alca.setPosition(cx - 4.5f, cy - 9.f);
#endif
        alca.setFillColor(sf::Color::Transparent);
        alca.setOutlineThickness(1.8f);
        alca.setOutlineColor(cor);
        _window.draw(alca);
    } else if (id == "TROFEUS") {
        desenharCaixaArredondada(cx - 7.f, cy - 8.f, 14.f, 10.f, 4.f, sf::Color(250, 204, 21));
        desenharCaixa(cx - 2.f, cy + 2.f, 4.f, 5.f, sf::Color(250, 204, 21));
        desenharCaixa(cx - 6.f, cy + 7.f, 12.f, 2.5f, sf::Color(250, 204, 21));
    } else if (id == "PERFIL") {
        sf::CircleShape cabeca(5.f);
#if SFML_MAJOR_VER >= 3
        cabeca.setPosition({cx - 5.f, cy - 9.f});
#else
        cabeca.setPosition(cx - 5.f, cy - 9.f);
#endif
        cabeca.setFillColor(cor);
        _window.draw(cabeca);
        desenharCaixaArredondada(cx - 9.f, cy + 2.f, 18.f, 8.f, 4.f, cor);
    } else if (id == "CONFIG") {
        sf::CircleShape eng(6.5f);
#if SFML_MAJOR_VER >= 3
        eng.setPosition({cx - 6.5f, cy - 6.5f});
#else
        eng.setPosition(cx - 6.5f, cy - 6.5f);
#endif
        eng.setFillColor(sf::Color::Transparent);
        eng.setOutlineThickness(2.8f);
        eng.setOutlineColor(cor);
        _window.draw(eng);
    } else if (id == "ENERGIA") {
        sf::CircleShape anel(7.5f);
#if SFML_MAJOR_VER >= 3
        anel.setPosition({cx - 7.5f, cy - 7.5f});
#else
        anel.setPosition(cx - 7.5f, cy - 7.5f);
#endif
        anel.setFillColor(sf::Color::Transparent);
        anel.setOutlineThickness(2.2f);
        anel.setOutlineColor(sf::Color(251, 146, 60));
        _window.draw(anel);
        desenharCaixa(cx - 1.2f, cy - 10.f, 2.4f, 8.f, sf::Color(251, 146, 60));
    }
}

void InterfaceConsole::dispararToast(const std::string& categoria, const std::string& titulo, const std::string& subtitulo) {
    _toastAtivo = true;
    _toastCategoria = categoria;
    _toastTitulo = titulo;
    _toastSubtitulo = subtitulo;
    _tempoToast = 4.4f;
    _toastOffsetX = -390.f;
    _notificacoes.insert(_notificacoes.begin(), {titulo, subtitulo, obterHorarioAtual()});
}

void InterfaceConsole::iniciarComSplash(const std::string& titulo, sf::Color cor, TelaConsole destino) {
    _splashTitulo = titulo;
    _splashCor = cor;
    _telaDestinoSplash = destino;
    _splashProgresso = 0.f;
    _telaAtual = TelaConsole::SPLASH;
}

void InterfaceConsole::executar() {
    sf::Clock relogioDt;
    while (_window.isOpen()) {
        float dt = relogioDt.restart().asSeconds();
        if (dt > 0.1f) dt = 0.1f;
        float tempo = _relogioAnimacao.getElapsedTime().asSeconds();

        processarEventos();
        _botoesFrame.clear();

        if (_telaAtual == TelaConsole::DESLIGADO) {
            renderizarDesligado();
        } else if (_telaAtual == TelaConsole::REPOUSO) {
            renderizarRepouso(tempo);
        } else {
            renderizarFundoDinamico(tempo);

            if (_telaAtual == TelaConsole::BOOT) {
                renderizarBoot(tempo);
            } else if (_telaAtual == TelaConsole::LOGIN || _usuarioLogado == nullptr) {
                renderizarLogin();
            } else if (_telaAtual == TelaConsole::SPLASH) {
                renderizarSplash(dt);
            } else {
                renderizarBarraSuperior();
                if (_telaAtual == TelaConsole::HOME) {
                    renderizarHome(dt);
                } else if (_telaAtual == TelaConsole::MODAL_LOJA) {
                    renderizarModalLoja();
                } else if (_telaAtual == TelaConsole::MODAL_PERFIL) {
                    renderizarModalPerfil();
                } else if (_telaAtual == TelaConsole::MODAL_AMIGOS) {
                    renderizarModalAmigos();
                } else if (_telaAtual == TelaConsole::MODAL_MENSAGENS) {
                    renderizarModalMensagens();
                } else if (_telaAtual == TelaConsole::MODAL_TROFEUS) {
                    renderizarModalTrofeus();
                } else if (_telaAtual == TelaConsole::MODAL_CONFIG) {
                    renderizarModalConfig();
                } else if (_telaAtual == TelaConsole::MODAL_NOTIF) {
                    renderizarModalNotificacoes();
                } else if (_telaAtual == TelaConsole::MODAL_ENERGIA) {
                    renderizarModalEnergia();
                } else if (_telaAtual == TelaConsole::MINIJOGO_NAVE) {
                    renderizarMiniJogoNave(dt);
                } else if (_telaAtual == TelaConsole::MINIJOGO_REFLEXO) {
                    renderizarMiniJogoReflexo(dt);
                } else if (_telaAtual == TelaConsole::MINIJOGO_COBRINHA) {
                    renderizarMiniJogoCobrinha(dt);
                }

                renderizarBarraInferior();

                if (_menuRapidoAberto) {
                    renderizarMenuRapido();
                }
            }
        }

        renderizarToast(dt);
        _window.display();
    }
}

void InterfaceConsole::processarEventos() {
#if SFML_MAJOR_VER >= 3
    while (const auto event = _window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _window.close();
        } else if (const auto* move = event->getIf<sf::Event::MouseMoved>()) {
            _mousePos = {static_cast<float>(move->position.x), static_cast<float>(move->position.y)};
        } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            tratarTecla(key->code);
        } else if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouse->button == sf::Mouse::Button::Left) {
                tratarClique(static_cast<float>(mouse->position.x), static_cast<float>(mouse->position.y));
            }
        }
    }
#else
    sf::Event event;
    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            _window.close();
        } else if (event.type == sf::Event::MouseMoved) {
            _mousePos = sf::Vector2f(static_cast<float>(event.mouseMove.x), static_cast<float>(event.mouseMove.y));
        } else if (event.type == sf::Event::KeyPressed) {
            tratarTecla(event.key.code);
        } else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            tratarClique(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));
        }
    }
#endif
}

void InterfaceConsole::tratarTecla(sf::Keyboard::Key tecla) {
    if (tecla == sf::Keyboard::Key::M && _usuarioLogado && _telaAtual != TelaConsole::REPOUSO && _telaAtual != TelaConsole::DESLIGADO && _telaAtual != TelaConsole::SPLASH) {
        _menuRapidoAberto = !_menuRapidoAberto;
        return;
    }

    if (_menuRapidoAberto) {
        if (tecla == sf::Keyboard::Key::Escape) _menuRapidoAberto = false;
        return;
    }

    if (_telaAtual == TelaConsole::BOOT) {
        if (tecla == sf::Keyboard::Key::Enter || tecla == sf::Keyboard::Key::Space) {
            _telaAtual = TelaConsole::LOGIN;
        }
        return;
    }

    if (_telaAtual == TelaConsole::LOGIN) {
        if ((tecla == sf::Keyboard::Key::Enter || tecla == sf::Keyboard::Key::Space) && !_usuarios.empty()) {
            executarAcao("LOGIN", _usuarios[0]->getIdUsuario());
        }
        return;
    }

    if (_telaAtual == TelaConsole::MINIJOGO_NAVE) {
        if (tecla == sf::Keyboard::Key::Escape) {
            _telaAtual = TelaConsole::HOME;
        } else if (tecla == sf::Keyboard::Key::Space && !_naveGameOver) {
            _tiros.push_back({_naveX, 550.f});
        } else if (tecla == sf::Keyboard::Key::R && _naveGameOver) {
            iniciarMiniJogoNave();
        }
        return;
    }

    if (_telaAtual == TelaConsole::MINIJOGO_COBRINHA) {
        if (tecla == sf::Keyboard::Key::Escape) {
            _telaAtual = TelaConsole::HOME;
        } else if ((tecla == sf::Keyboard::Key::Up || tecla == sf::Keyboard::Key::W) && _cobraDir.y != 1) {
            _cobraProxDir = {0, -1};
        } else if ((tecla == sf::Keyboard::Key::Down || tecla == sf::Keyboard::Key::S) && _cobraDir.y != -1) {
            _cobraProxDir = {0, 1};
        } else if ((tecla == sf::Keyboard::Key::Left || tecla == sf::Keyboard::Key::A) && _cobraDir.x != 1) {
            _cobraProxDir = {-1, 0};
        } else if ((tecla == sf::Keyboard::Key::Right || tecla == sf::Keyboard::Key::D) && _cobraDir.x != -1) {
            _cobraProxDir = {1, 0};
        } else if (tecla == sf::Keyboard::Key::R && _cobraGameOver) {
            iniciarMiniJogoCobrinha();
        }
        return;
    }

    if (_telaAtual != TelaConsole::HOME && _telaAtual != TelaConsole::REPOUSO && _telaAtual != TelaConsole::DESLIGADO && _telaAtual != TelaConsole::SPLASH) {
        if (tecla == sf::Keyboard::Key::Escape) {
            _telaAtual = TelaConsole::HOME;
        }
        return;
    }

    if (_telaAtual == TelaConsole::HOME) {
        int totalCards = 6; // 3 mini-jogos + Loja + Trofeus + Configuracoes
        if (Jogador* j = dynamic_cast<Jogador*>(_usuarioLogado)) {
            totalCards += static_cast<int>(j->getBiblioteca().getJogosAdquiridos().size());
        }

        if (tecla == sf::Keyboard::Key::Up) {
            _areaFoco = AreaFoco::TOPBAR;
        } else if (tecla == sf::Keyboard::Key::Down) {
            _areaFoco = AreaFoco::CARROSSEL;
        } else if (tecla == sf::Keyboard::Key::Left) {
            if (_areaFoco == AreaFoco::TOPBAR) {
                _indiceTopBar = (_indiceTopBar - 1 + static_cast<int>(ITENS_TOPBAR.size())) % static_cast<int>(ITENS_TOPBAR.size());
            } else {
                _indiceCarrossel = (_indiceCarrossel - 1 + totalCards) % totalCards;
            }
        } else if (tecla == sf::Keyboard::Key::Right) {
            if (_areaFoco == AreaFoco::TOPBAR) {
                _indiceTopBar = (_indiceTopBar + 1) % static_cast<int>(ITENS_TOPBAR.size());
            } else {
                _indiceCarrossel = (_indiceCarrossel + 1) % totalCards;
            }
        } else if (tecla == sf::Keyboard::Key::Enter) {
            if (_areaFoco == AreaFoco::TOPBAR) {
                executarAcao("TOP_" + ITENS_TOPBAR[_indiceTopBar].id, _indiceTopBar);
            } else {
                executarAcao("ATIVAR_CARD", _indiceCarrossel);
            }
        } else if (tecla == sf::Keyboard::Key::Escape) {
            _areaFoco = AreaFoco::CARROSSEL;
        }
    }
}

void InterfaceConsole::tratarClique(float mx, float my) {
    if (_telaAtual == TelaConsole::MINIJOGO_NAVE && !_naveGameOver && my > 160.f && my < 625.f) {
        _tiros.push_back({_naveX, 550.f});
    }

    // Itera de tras para frente para respeitar camadas superiores (ex: Menu Rapido)
    for (int i = static_cast<int>(_botoesFrame.size()) - 1; i >= 0; --i) {
        const auto& btn = _botoesFrame[i];
#if SFML_MAJOR_VER >= 3
        if (btn.area.contains({mx, my})) {
#else
        if (btn.area.contains(mx, my)) {
#endif
            executarAcao(btn.acao, btn.idAlvo);
            break;
        }
    }
}

void InterfaceConsole::executarAcao(const std::string& acao, int idAlvo) {
    if (acao == "IR_LOGIN") {
        _telaAtual = TelaConsole::LOGIN;
    } else if (acao == "LOGIN") {
        for (Usuario* u : _usuarios) {
            if (u->getIdUsuario() == idAlvo) {
                _usuarioLogado = u;
                _telaAtual = TelaConsole::HOME;
                _areaFoco = AreaFoco::CARROSSEL;
                _indiceCarrossel = 0;
                _menuRapidoAberto = false;
                dispararToast("TROFEU BRONZE CONQUISTADO!", "Bem-vindo ao Sistema", "Sessao iniciada como " + u->getNome());
                return;
            }
        }
    } else if (acao == "VOLTAR_HOME") {
        _telaAtual = TelaConsole::HOME;
        _menuRapidoAberto = false;
    } else if (acao == "TOGGLE_MENU_RAPIDO") {
        _menuRapidoAberto = !_menuRapidoAberto;
    } else if (acao == "TOGGLE_SOM") {
        _somAtivo = !_somAtivo;
    } else if (acao == "TOP_LOJA") {
        _menuRapidoAberto = false;
        _telaAtual = TelaConsole::MODAL_LOJA;
    } else if (acao == "TOP_TROFEUS") {
        _menuRapidoAberto = false;
        _telaAtual = TelaConsole::MODAL_TROFEUS;
    } else if (acao == "TOP_PERFIL") {
        _menuRapidoAberto = false;
        _telaAtual = TelaConsole::MODAL_PERFIL;
    } else if (acao == "TOP_AMIGOS") {
        _menuRapidoAberto = false;
        _telaAtual = TelaConsole::MODAL_AMIGOS;
    } else if (acao == "TOP_MENSAGENS") {
        _menuRapidoAberto = false;
        _telaAtual = TelaConsole::MODAL_MENSAGENS;
    } else if (acao == "TOP_NOTIF") {
        _menuRapidoAberto = false;
        _telaAtual = TelaConsole::MODAL_NOTIF;
    } else if (acao == "TOP_CONFIG") {
        _menuRapidoAberto = false;
        _telaAtual = TelaConsole::MODAL_CONFIG;
    } else if (acao == "TOP_ENERGIA") {
        _menuRapidoAberto = false;
        _telaAtual = TelaConsole::MODAL_ENERGIA;
    } else if (acao == "MODO_REPOUSO") {
        _menuRapidoAberto = false;
        _telaAtual = TelaConsole::REPOUSO;
    } else if (acao == "ACORDAR") {
        _telaAtual = TelaConsole::HOME;
    } else if (acao == "DESLIGAR") {
        _menuRapidoAberto = false;
        _telaAtual = TelaConsole::DESLIGADO;
    } else if (acao == "LIGAR") {
        _telaAtual = TelaConsole::BOOT;
    } else if (acao == "LOGOUT") {
        _menuRapidoAberto = false;
        _usuarioLogado = nullptr;
        _telaAtual = TelaConsole::LOGIN;
    } else if (acao == "REINICIAR_NAVE") {
        iniciarMiniJogoNave();
    } else if (acao == "INICIAR_REFLEXO") {
        iniciarMiniJogoReflexo();
    } else if (acao == "ACERTAR_ALVO") {
        if (_reflexoAtivo) {
            _reflexoAcertos++;
            _alvoX = 160.f + static_cast<float>(std::rand() % 960);
            _alvoY = 210.f + static_cast<float>(std::rand() % 360);
            if (_reflexoAcertos == 15) {
                dispararToast("TROFEU PRATA CONQUISTADO!", "Reflexos de Raio", "15 alvos acertados no desafio!");
            }
        }
    } else if (acao == "REINICIAR_COBRINHA") {
        iniciarMiniJogoCobrinha();
    } else if (acao == "SELECIONAR_CARD") {
        if (_indiceCarrossel == idAlvo && _areaFoco == AreaFoco::CARROSSEL) {
            executarAcao("ATIVAR_CARD", idAlvo);
        } else {
            _areaFoco = AreaFoco::CARROSSEL;
            _indiceCarrossel = idAlvo;
        }
    } else if (acao == "ATIVAR_CARD") {
        Jogador* j = dynamic_cast<Jogador*>(_usuarioLogado);
        int qtdJogos = j ? static_cast<int>(j->getBiblioteca().getJogosAdquiridos().size()) : 0;

        if (idAlvo < qtdJogos && j) {
            Item* item = j->getBiblioteca().getJogosAdquiridos()[idAlvo];
            const auto& inst = j->getBiblioteca().getJogosInstalados();
            bool estaInstalado = std::find(inst.begin(), inst.end(), item) != inst.end();

            if (!estaInstalado) {
                if (j->getBiblioteca().instalar(item)) {
                    dispararToast("INSTALACAO CONCLUIDA", item->getNome(), "Pronto para jogar no seu carrossel.");
                } else {
                    dispararToast("ARMAZENAMENTO CHEIO", "Espaco Insuficiente", "Desinstale algum jogo nas Configuracoes.");
                }
            } else {
                if (item->executar()) {
                    dispararToast("APLICATIVO INICIADO", item->getNome(), "Executando titulo da biblioteca...");
                } else {
                    dispararToast("MIDIA FISICA", item->getNome(), "Insira o disco do jogo no leitor.");
                }
            }
        } else {
            int idxSistema = idAlvo - qtdJogos;
            if (idxSistema == 0) iniciarComSplash("Aventura Espacial", sf::Color(29, 78, 216), TelaConsole::MINIJOGO_NAVE);
            else if (idxSistema == 1) iniciarComSplash("Desafio de Reflexo", sf::Color(234, 88, 12), TelaConsole::MINIJOGO_REFLEXO);
            else if (idxSistema == 2) iniciarComSplash("Jogo da Cobrinha Retro", sf::Color(5, 150, 105), TelaConsole::MINIJOGO_COBRINHA);
            else if (idxSistema == 3) _telaAtual = TelaConsole::MODAL_LOJA;
            else if (idxSistema == 4) _telaAtual = TelaConsole::MODAL_TROFEUS;
            else _telaAtual = TelaConsole::MODAL_CONFIG;
        }
    } else if (acao == "COMPRAR") {
        Jogador* j = dynamic_cast<Jogador*>(_usuarioLogado);
        if (!j) {
            dispararToast("ACESSO RESTRITO", "Conta de Estudio", "Estudios publicadores nao compram jogos.");
            return;
        }
        for (Item* item : _loja.getCatalogo()) {
            if (item->getIdItem() == idAlvo) {
                if (j->getBiblioteca().possui(item)) {
                    dispararToast("JA ADQUIRIDO", item->getNome(), "Este titulo ja consta na sua biblioteca.");
                } else if (j->comprarJogo(item)) {
                    j->getBiblioteca().instalar(item);
                    dispararToast("TROFEU BRONZE CONQUISTADO!", "Cacador de Ofertas", item->getNome() + " instalado no carrossel!");
                } else {
                    dispararToast("SALDO INSUFICIENTE", "Carteira Digital", "Adicione creditos na aba Perfil.");
                }
                return;
            }
        }
    } else if (acao == "DESINSTALAR") {
        Jogador* j = dynamic_cast<Jogador*>(_usuarioLogado);
        if (!j) return;
        for (Item* item : j->getBiblioteca().getJogosAdquiridos()) {
            if (item->getIdItem() == idAlvo) {
                j->getBiblioteca().desinstalar(item);
                dispararToast("ARMAZENAMENTO", "Jogo Desinstalado", "Espaco liberado no SSD do sistema.");
                return;
            }
        }
    } else if (acao == "INSTALAR") {
        Jogador* j = dynamic_cast<Jogador*>(_usuarioLogado);
        if (!j) return;
        for (Item* item : j->getBiblioteca().getJogosAdquiridos()) {
            if (item->getIdItem() == idAlvo) {
                if (j->getBiblioteca().instalar(item)) {
                    dispararToast("DOWNLOAD CONCLUIDO", item->getNome(), "Instalado com sucesso.");
                } else {
                    dispararToast("FALHA NA INSTALACAO", "SSD Sem Espaco", "Libere espaco para instalar.");
                }
                return;
            }
        }
    } else if (acao == "ADD_SALDO") {
        if (Jogador* j = dynamic_cast<Jogador*>(_usuarioLogado)) {
            j->addSaldo(100.0);
            dispararToast("CARTEIRA ATUALIZADA", "+ R$ 100,00", "Creditos adicionados a sua conta.");
        }
    } else if (acao == "ENVIAR_MSG_RAPIDA") {
        _mensagens.push_back({_usuarioLogado->getNome(), "Bora jogar uma partida agora!", obterHorarioAtual()});
        dispararToast("MENSAGEM ENVIADA", "Chat de Grupo", "Convite rapido enviado aos amigos.");
    } else if (acao == "TROCAR_TEMA") {
        if (_usuarioLogado) {
            std::string atual = _usuarioLogado->getTema().getCorDetalhe();
            std::string proximo = "Azul";
            if (atual == "Azul") proximo = "Vermelho";
            else if (atual == "Vermelho") proximo = "Roxo";
            else if (atual == "Roxo") proximo = "Dourado";
            else if (atual == "Dourado") proximo = "Verde";
            _usuarioLogado->getTema().mudarCor(proximo);
            dispararToast("TROFEU BRONZE CONQUISTADO!", "Personalizador", "Tema alterado para " + proximo + ".");
        }
    }
}

void InterfaceConsole::renderizarBoot(float tempo) {
    desenharCaixa(0.f, 0.f, 1280.f, 720.f, sf::Color(1, 6, 19, 215));

    float pulso = 150.f + std::sin(tempo * 3.2f) * 90.f;
    float cx = 640.f;
    float cy = 245.f;

    sf::CircleShape halo(58.f);
#if SFML_MAJOR_VER >= 3
    halo.setPosition({cx - 58.f, cy - 58.f});
#else
    halo.setPosition(cx - 58.f, cy - 58.f);
#endif
    halo.setFillColor(sf::Color(30, 58, 138, 65));
    halo.setOutlineThickness(2.5f);
    halo.setOutlineColor(sf::Color(96, 165, 250, static_cast<std::uint8_t>(pulso)));
    _window.draw(halo);

    sf::CircleShape nucleo(26.f);
#if SFML_MAJOR_VER >= 3
    nucleo.setPosition({cx - 26.f, cy - 26.f});
#else
    nucleo.setPosition(cx - 26.f, cy - 26.f);
#endif
    nucleo.setFillColor(sf::Color::Transparent);
    nucleo.setOutlineThickness(3.f);
    nucleo.setOutlineColor(sf::Color::White);
    _window.draw(nucleo);

    desenharTextoCentralizado("CONSOLE  OS", cx, 330.f, 34, sf::Color::White, true);
    desenharTextoCentralizado("SISTEMA OPERACIONAL DINAMICO", cx, 380.f, 13, sf::Color(147, 197, 253), true);

    desenharBotao(465.f, 445.f, 350.f, 48.f, "Pressione ENTER ou clique para iniciar", sf::Color(255, 255, 255, 26), "IR_LOGIN", -1, sf::Color::White, true);
}

void InterfaceConsole::renderizarLogin() {
    desenharCaixa(0.f, 0.f, 1280.f, 720.f, sf::Color(2, 8, 24, 175));
    desenharTextoCentralizado("BEM-VINDO AO SISTEMA", 640.f, 115.f, 13, sf::Color(147, 197, 253), true);
    desenharTextoCentralizado("Quem esta usando este controle?", 640.f, 145.f, 28, sf::Color::White, false);

    float larguraCard = 230.f;
    float espaco = 32.f;
    float totalW = _usuarios.size() * larguraCard + (_usuarios.empty() ? 0 : (_usuarios.size() - 1) * espaco);
    float startX = (1280.f - totalW) * 0.5f;

    for (size_t i = 0; i < _usuarios.size(); ++i) {
        Usuario* u = _usuarios[i];
        float x = startX + i * (larguraCard + espaco);
        float y = 230.f;
        bool hover = mouseSobre(x, y, larguraCard, 265.f);

        desenharCaixaArredondada(x, y, larguraCard, 265.f, 20.f,
                                 hover ? sf::Color(255, 255, 255, 38) : sf::Color(255, 255, 255, 22),
                                 hover ? sf::Color::White : sf::Color(255, 255, 255, 180), 2.f);

        sf::CircleShape avatar(42.f);
#if SFML_MAJOR_VER >= 3
        avatar.setPosition({x + (larguraCard * 0.5f) - 42.f, y + 32.f});
#else
        avatar.setPosition(x + (larguraCard * 0.5f) - 42.f, y + 32.f);
#endif
        avatar.setFillColor(sf::Color(59, 130, 246));
        avatar.setOutlineThickness(2.f);
        avatar.setOutlineColor(sf::Color(255, 255, 255, 200));
        _window.draw(avatar);

        std::string inicial = u->getNome().empty() ? "U" : u->getNome().substr(0, 1);
        desenharTextoCentralizado(inicial, x + (larguraCard * 0.5f), y + 54.f, 28, sf::Color::White, true);
        desenharTextoCentralizado(u->getNome(), x + (larguraCard * 0.5f), y + 134.f, 18, sf::Color::White, true);

        if (Jogador* j = dynamic_cast<Jogador*>(u)) {
            std::string sub = std::to_string(j->getTrofeus().size()) + " Trofeus  |  " + formatarMoeda(j->getSaldo());
            desenharTextoCentralizado(sub, x + (larguraCard * 0.5f), y + 164.f, 12, sf::Color(191, 219, 254));
        } else {
            desenharTextoCentralizado("Estudio Publicador", x + (larguraCard * 0.5f), y + 164.f, 12, sf::Color(191, 219, 254));
        }

        desenharBotao(x + 35.f, y + 205.f, larguraCard - 70.f, 38.f, "Entrar", sf::Color(59, 130, 246), "LOGIN", u->getIdUsuario());
    }
}

void InterfaceConsole::renderizarBarraSuperior() {
    sf::CircleShape avatar(19.f);
#if SFML_MAJOR_VER >= 3
    avatar.setPosition({42.f, 22.f});
#else
    avatar.setPosition(42.f, 22.f);
#endif
    avatar.setFillColor(getCorDestaque());
    avatar.setOutlineThickness(1.5f);
    avatar.setOutlineColor(sf::Color(255, 255, 255, 210));
    _window.draw(avatar);

    std::string inicial = _usuarioLogado->getNome().empty() ? "J" : _usuarioLogado->getNome().substr(0, 1);
    desenharTextoCentralizado(inicial, 61.f, 30.f, 16, sf::Color::White, true);

    desenharTexto(_usuarioLogado->getNome(), 92.f, 20.f, 15, sf::Color::White, true);

    sf::CircleShape onlineDot(4.f);
#if SFML_MAJOR_VER >= 3
    onlineDot.setPosition({93.f, 44.f});
#else
    onlineDot.setPosition(93.f, 44.f);
#endif
    onlineDot.setFillColor(sf::Color(52, 211, 153));
    _window.draw(onlineDot);
    desenharTexto("Online", 104.f, 39.f, 12, sf::Color(191, 219, 254));

    _indiceHoverTopBar = -1;
    float startX = 365.f;
    for (size_t i = 0; i < ITENS_TOPBAR.size(); ++i) {
        float x = startX + i * 62.f;
        float cx = x + 22.f;
        float cy = 40.f;
        bool hover = mouseSobre(x, 18.f, 44.f, 44.f);
        if (hover) _indiceHoverTopBar = static_cast<int>(i);
        bool focado = (_areaFoco == AreaFoco::TOPBAR && _indiceTopBar == static_cast<int>(i)) || hover;

        sf::CircleShape circ(22.f);
#if SFML_MAJOR_VER >= 3
        circ.setPosition({x, 18.f});
#else
        circ.setPosition(x, 18.f);
#endif
        circ.setFillColor(focado ? sf::Color(255, 255, 255, 55) : sf::Color(255, 255, 255, 20));
        circ.setOutlineThickness(focado ? 2.f : 1.f);
        circ.setOutlineColor(focado ? sf::Color::White : sf::Color(255, 255, 255, 45));
        _window.draw(circ);

        desenharIconeTopBar(ITENS_TOPBAR[i].id, cx, cy, sf::Color::White);

        // Badge numerico de notificacoes
        if (ITENS_TOPBAR[i].id == "NOTIF" && !_notificacoes.empty()) {
            sf::CircleShape badge(8.f);
#if SFML_MAJOR_VER >= 3
            badge.setPosition({x + 30.f, 15.f});
#else
            badge.setPosition(x + 30.f, 15.f);
#endif
            badge.setFillColor(sf::Color(59, 130, 246));
            _window.draw(badge);
            desenharTextoCentralizado(std::to_string(std::min<size_t>(9, _notificacoes.size())), x + 38.f, 16.f, 10, sf::Color::White, true);
        }

        registrarBotao(x, 18.f, 44.f, 44.f, "TOP_" + ITENS_TOPBAR[i].id, static_cast<int>(i));

        if (focado) {
            desenharTextoCentralizado(ITENS_TOPBAR[i].rotulo, cx, 69.f, 13, sf::Color(219, 234, 254), true);
        }
    }

    // Direita: Saldo + Botao Som + Relogio Digital
    if (Jogador* j = dynamic_cast<Jogador*>(_usuarioLogado)) {
        desenharCaixaArredondada(925.f, 24.f, 135.f, 32.f, 10.f, sf::Color(255, 255, 255, 18), sf::Color(255, 255, 255, 45), 1.f);
        desenharTextoCentralizado(formatarMoeda(j->getSaldo()), 992.f, 31.f, 13, sf::Color(110, 231, 183), true);
    }

    desenharBotao(1072.f, 24.f, 76.f, 32.f, _somAtivo ? "SOM ON" : "MUDO",
                  _somAtivo ? sf::Color(59, 130, 246, 90) : sf::Color(255, 255, 255, 20), "TOGGLE_SOM", -1, sf::Color::White);

    desenharTexto(obterHorarioAtual(), 1165.f, 24.f, 23, sf::Color::White, false);
}

void InterfaceConsole::renderizarSplash(float dt) {
    _splashProgresso += dt * 1.4f;
    if (_splashProgresso >= 1.f) {
        if (_telaDestinoSplash == TelaConsole::MINIJOGO_NAVE) iniciarMiniJogoNave();
        else if (_telaDestinoSplash == TelaConsole::MINIJOGO_REFLEXO) iniciarMiniJogoReflexo();
        else if (_telaDestinoSplash == TelaConsole::MINIJOGO_COBRINHA) iniciarMiniJogoCobrinha();
        else _telaAtual = _telaDestinoSplash;
        return;
    }

    desenharCaixa(0.f, 0.f, 1280.f, 720.f, sf::Color(2, 8, 23, 245));
    desenharCaixaArredondada(576.f, 195.f, 128.f, 128.f, 28.f, _splashCor, sf::Color(255, 255, 255, 90), 2.f);
    std::string letra = _splashTitulo.empty() ? "G" : _splashTitulo.substr(0, 1);
    desenharTextoCentralizado(letra, 640.f, 232.f, 44, sf::Color::White, true);

    desenharTextoCentralizado(_splashTitulo, 640.f, 350.f, 28, sf::Color::White, true);
    desenharTextoCentralizado("Iniciando aplicativo...", 640.f, 392.f, 14, sf::Color(147, 197, 253));

    desenharCaixaArredondada(490.f, 435.f, 300.f, 8.f, 4.f, sf::Color(255, 255, 255, 35));
    desenharCaixaArredondada(490.f, 435.f, std::max(8.f, 300.f * _splashProgresso), 8.f, 4.f, sf::Color(96, 165, 250));
}

void InterfaceConsole::renderizarHome(float dt) {
    Jogador* jogador = dynamic_cast<Jogador*>(_usuarioLogado);
    std::vector<Item*> jogos;
    if (jogador) {
        jogos = jogador->getBiblioteca().getJogosAdquiridos();
    }

    struct CardHome {
        std::string titulo;
        std::string badge;
        std::string descricao;
        sf::Color corTopo;
        bool prontoParaIniciar;
    };

    std::vector<CardHome> cards;
    for (Item* item : jogos) {
        const auto& inst = jogador->getBiblioteca().getJogosInstalados();
        bool instalado = std::find(inst.begin(), inst.end(), item) != inst.end();
        cards.push_back({
            item->getNome(),
            instalado ? "JOGO" : "DISPONIVEL",
            "Genero: " + item->getGenero() + "  |  Armazenamento: " + formatarDecimal(item->getArmazenamento()) +
                " GB  |  Nota Media: " + formatarDecimal(item->calcularMedia()) + "/5.0",
            sf::Color(37, 99, 235),
            instalado
        });
    }

    cards.push_back({
        "Aventura Espacial",
        "MINI-JOGO",
        "Pilote sua nave, destrua asteroides com laser (Espaco/Clique) e desbloqueie trofeus galacticos.",
        sf::Color(29, 78, 216),
        true
    });
    cards.push_back({
        "Desafio de Reflexo",
        "MINI-JOGO",
        "Teste sua velocidade! Acerte o maximo de alvos luminosos em 20 segundos.",
        sf::Color(234, 88, 12),
        true
    });
    cards.push_back({
        "Jogo da Cobrinha Retro",
        "MINI-JOGO",
        "O classico arcade! Controle a cobra com as setas, colete energia e nao bata nas paredes.",
        sf::Color(5, 150, 105),
        true
    });
    cards.push_back({
        "Loja Digital",
        "LOJA",
        "Explore e adquira novos jogos para adicionar diretamente ao seu carrossel principal.",
        sf::Color(2, 132, 199),
        true
    });
    cards.push_back({
        "Trofeus",
        "CONQUISTAS",
        "Acompanhe seu progresso de Bronze, Prata, Ouro e Platina no sistema.",
        sf::Color(217, 119, 6),
        true
    });
    cards.push_back({
        "Configuracoes",
        "SISTEMA",
        "Personalize o tema dinamico, gerencie o armazenamento SSD e alterne de perfil.",
        sf::Color(71, 85, 105),
        true
    });

    if (_escalaCard.size() != cards.size()) {
        _escalaCard.assign(cards.size(), 0.f);
    }
    if (_indiceCarrossel >= static_cast<int>(cards.size())) {
        _indiceCarrossel = 0;
    }

    float targetScroll = std::max(0.f, (_indiceCarrossel - 2) * 194.f);
    _scrollCarrosselAtual = lerp(_scrollCarrosselAtual, targetScroll, dt * 10.f);

    float xCursor = 76.f - _scrollCarrosselAtual;
    for (size_t i = 0; i < cards.size(); ++i) {
        bool focado = (_areaFoco == AreaFoco::CARROSSEL && _indiceCarrossel == static_cast<int>(i));
        float alvoEscala = focado ? 1.f : 0.f;
        _escalaCard[i] = lerp(_escalaCard[i], alvoEscala, dt * 12.f);

        float w = 172.f + _escalaCard[i] * 36.f;
        float h = 172.f + _escalaCard[i] * 36.f;
        float y = 200.f - _escalaCard[i] * 24.f;

        if (xCursor + w > 20.f && xCursor < 1260.f) {
            if (focado) {
                desenharCaixaArredondada(xCursor - 5.f, y - 5.f, w + 10.f, h + 10.f, 22.f, sf::Color(96, 165, 250, 60));
            }

            sf::Color borda = focado ? sf::Color::White : sf::Color(255, 255, 255, 55);
            float espBorda = focado ? 3.f : 1.5f;
            desenharCaixaArredondada(xCursor, y, w, h, 20.f, cards[i].corTopo, borda, espBorda);

            // Brilho especular superior esquerdo estilo PS4
            sf::CircleShape brilho(w * 0.38f);
#if SFML_MAJOR_VER >= 3
            brilho.setPosition({xCursor + 10.f, y + 8.f});
#else
            brilho.setPosition(xCursor + 10.f, y + 8.f);
#endif
            brilho.setFillColor(sf::Color(255, 255, 255, 24));
            _window.draw(brilho);

            // Faixa inferior escura para contraste do titulo
            desenharCaixaArredondada(xCursor + 2.f, y + h - 52.f, w - 4.f, 50.f, 18.f, sf::Color(5, 10, 24, 155));

            // Badge superior direito
            desenharCaixaArredondada(xCursor + w - 92.f, y + 12.f, 80.f, 22.f, 8.f, sf::Color(0, 0, 0, 115));
            desenharTextoCentralizado(cards[i].badge, xCursor + w - 52.f, y + 16.f, 10, sf::Color(219, 234, 254), true);

            // Emblema central
            float rEmb = 24.f + _escalaCard[i] * 4.f;
            sf::CircleShape emblema(rEmb);
#if SFML_MAJOR_VER >= 3
            emblema.setPosition({xCursor + (w * 0.5f) - rEmb, y + (h * 0.41f) - rEmb});
#else
            emblema.setPosition(xCursor + (w * 0.5f) - rEmb, y + (h * 0.41f) - rEmb);
#endif
            emblema.setFillColor(sf::Color(255, 255, 255, 32));
            emblema.setOutlineThickness(1.5f);
            emblema.setOutlineColor(sf::Color(255, 255, 255, 130));
            _window.draw(emblema);

            std::string letra = cards[i].titulo.empty() ? "G" : cards[i].titulo.substr(0, 1);
            desenharTextoCentralizado(letra, xCursor + (w * 0.5f), y + (h * 0.41f) - 13.f, 22, sf::Color::White, true);

            desenharTexto(cards[i].titulo, xCursor + 14.f, y + h - 36.f, focado ? 15 : 13, sf::Color::White, true);
            registrarBotao(xCursor, y, w, h, "SELECIONAR_CARD", static_cast<int>(i));
        }

        xCursor += w + 22.f;
    }

    // Painel de Detalhes estilo ps4-glass
    const CardHome& sel = cards[_indiceCarrossel];
    desenharCaixaArredondada(76.f, 442.f, 1128.f, 124.f, 20.f, getCorVidro(), sf::Color(255, 255, 255, 55), 1.2f);

    desenharCaixaArredondada(104.f, 462.f, 96.f, 24.f, 8.f, sf::Color(59, 130, 246, 75), sf::Color(96, 165, 250, 110), 1.f);
    desenharTextoCentralizado(sel.badge, 152.f, 467.f, 11, sf::Color(191, 219, 254), true);

    desenharTexto(sel.titulo, 214.f, 458.f, 24, sf::Color::White, true);
    desenharTexto(sel.descricao, 104.f, 504.f, 14, sf::Color(203, 213, 225));

    std::string rotuloBotao = sel.prontoParaIniciar ? "Iniciar" : "Instalar";
    desenharBotao(1005.f, 480.f, 170.f, 48.f, rotuloBotao, sf::Color::White, "ATIVAR_CARD", _indiceCarrossel, sf::Color(15, 23, 42));
}

// =========================================================
// MINI-JOGO 1: AVENTURA ESPACIAL
// =========================================================
void InterfaceConsole::iniciarMiniJogoNave() {
    _telaAtual = TelaConsole::MINIJOGO_NAVE;
    _naveX = 640.f;
    _navePontos = 0;
    _naveVidas = 3;
    _spawnAsteroideTimer = 0.f;
    _naveGameOver = false;
    _tiros.clear();
    _asteroides.clear();
}

void InterfaceConsole::renderizarMiniJogoNave(float dt) {
    desenharCaixaArredondada(60.f, 92.f, 1160.f, 560.f, 20.f, sf::Color(3, 7, 18, 240), sf::Color(255, 255, 255, 65), 1.5f);
    desenharTexto("AVENTURA ESPACIAL", 90.f, 112.f, 20, sf::Color::White, true);
    desenharTexto("Setas / A-D: Mover   |   Espaco / Clique: Atirar", 330.f, 117.f, 13, sf::Color(147, 197, 253));

    desenharTexto("Pontos: " + std::to_string(_navePontos), 780.f, 114.f, 16, sf::Color(110, 231, 183), true);
    desenharTexto("Vidas: " + std::to_string(_naveVidas), 930.f, 114.f, 16, sf::Color(251, 113, 133), true);
    desenharBotao(1065.f, 108.f, 125.f, 36.f, "Voltar (ESC)", sf::Color(255, 255, 255, 30), "VOLTAR_HOME");

    desenharCaixa(90.f, 160.f, 1100.f, 465.f, sf::Color(2, 6, 23), sf::Color(255, 255, 255, 30), 1.f);

    if (!_naveGameOver) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
            _naveX -= 460.f * dt;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
            _naveX += 460.f * dt;
        }
        _naveX = std::max(125.f, std::min(1155.f, _naveX));

        _spawnAsteroideTimer += dt;
        if (_spawnAsteroideTimer > 0.55f) {
            _spawnAsteroideTimer = 0.f;
            float ax = 130.f + static_cast<float>(std::rand() % 1020);
            float ar = 15.f + static_cast<float>(std::rand() % 14);
            float avy = 140.f + static_cast<float>(std::rand() % 110) + std::min(180.f, _navePontos * 0.5f);
            _asteroides.push_back({ax, 175.f, ar, avy});
        }

        for (auto& t : _tiros) t.y -= 620.f * dt;
        _tiros.erase(std::remove_if(_tiros.begin(), _tiros.end(), [](const TiroMiniJogo& t) { return t.y < 165.f; }), _tiros.end());

        for (int i = static_cast<int>(_asteroides.size()) - 1; i >= 0; --i) {
            _asteroides[i].y += _asteroides[i].vy * dt;
            bool atingido = false;

            for (int j = static_cast<int>(_tiros.size()) - 1; j >= 0; --j) {
                float dx = _asteroides[i].x - _tiros[j].x;
                float dy = _asteroides[i].y - _tiros[j].y;
                if (std::hypot(dx, dy) < _asteroides[i].raio + 8.f) {
                    _tiros.erase(_tiros.begin() + j);
                    _asteroides.erase(_asteroides.begin() + i);
                    _navePontos += 20;
                    if (_navePontos == 100) {
                        dispararToast("TROFEU BRONZE CONQUISTADO!", "Piloto Estelar", "100 pontos na Aventura Espacial!");
                    } else if (_navePontos == 300) {
                        dispararToast("TROFEU OURO CONQUISTADO!", "As da Galaxia", "300 pontos na Aventura Espacial!");
                    }
                    atingido = true;
                    break;
                }
            }
            if (atingido) continue;

            float dxNave = _asteroides[i].x - _naveX;
            float dyNave = _asteroides[i].y - 585.f;
            if (std::hypot(dxNave, dyNave) < _asteroides[i].raio + 18.f || _asteroides[i].y > 615.f) {
                _asteroides.erase(_asteroides.begin() + i);
                _naveVidas--;
                if (_naveVidas <= 0) _naveGameOver = true;
            }
        }
    }

    sf::ConvexShape nave(4);
#if SFML_MAJOR_VER >= 3
    nave.setPoint(0, {_naveX, 565.f});
    nave.setPoint(1, {_naveX + 20.f, 602.f});
    nave.setPoint(2, {_naveX, 594.f});
    nave.setPoint(3, {_naveX - 20.f, 602.f});
#else
    nave.setPoint(0, sf::Vector2f(_naveX, 565.f));
    nave.setPoint(1, sf::Vector2f(_naveX + 20.f, 602.f));
    nave.setPoint(2, sf::Vector2f(_naveX, 594.f));
    nave.setPoint(3, sf::Vector2f(_naveX - 20.f, 602.f));
#endif
    nave.setFillColor(sf::Color(56, 189, 248));
    _window.draw(nave);

    for (const auto& t : _tiros) {
        desenharCaixa(t.x - 2.f, t.y - 12.f, 4.f, 14.f, sf::Color(253, 224, 71));
    }

    for (const auto& a : _asteroides) {
        sf::CircleShape ast(a.raio);
#if SFML_MAJOR_VER >= 3
        ast.setPosition({a.x - a.raio, a.y - a.raio});
#else
        ast.setPosition(a.x - a.raio, a.y - a.raio);
#endif
        ast.setFillColor(sf::Color(100, 116, 139));
        ast.setOutlineThickness(2.f);
        ast.setOutlineColor(sf::Color(203, 213, 225));
        _window.draw(ast);
    }

    if (_naveGameOver) {
        desenharCaixaArredondada(420.f, 290.f, 440.f, 190.f, 18.f, sf::Color(8, 20, 48, 245), sf::Color(251, 113, 133), 2.f);
        desenharTextoCentralizado("FIM DE JOGO", 640.f, 315.f, 26, sf::Color(251, 113, 133), true);
        desenharTextoCentralizado("Pontuacao Final: " + std::to_string(_navePontos), 640.f, 360.f, 16, sf::Color::White);
        desenharBotao(540.f, 410.f, 200.f, 44.f, "Jogar Novamente", sf::Color(59, 130, 246), "REINICIAR_NAVE");
    }
}

// =========================================================
// MINI-JOGO 2: DESAFIO DE REFLEXO
// =========================================================
void InterfaceConsole::iniciarMiniJogoReflexo() {
    _telaAtual = TelaConsole::MINIJOGO_REFLEXO;
    _reflexoAcertos = 0;
    _reflexoTempoRestante = 20.f;
    _reflexoAtivo = true;
    _reflexoFinalizado = false;
    _alvoX = 640.f;
    _alvoY = 380.f;
}

void InterfaceConsole::renderizarMiniJogoReflexo(float dt) {
    desenharCaixaArredondada(60.f, 92.f, 1160.f, 560.f, 20.f, sf::Color(3, 7, 18, 240), sf::Color(255, 255, 255, 65), 1.5f);
    desenharTexto("DESAFIO DE REFLEXO", 90.f, 112.f, 20, sf::Color::White, true);
    desenharTexto("Clique nos alvos luminosos o mais rapido possivel!", 340.f, 117.f, 13, sf::Color(253, 186, 116));

    desenharTexto("Acertos: " + std::to_string(_reflexoAcertos), 770.f, 114.f, 16, sf::Color(110, 231, 183), true);
    desenharTexto("Tempo: " + formatarDecimal(std::max(0.f, _reflexoTempoRestante), 1) + "s", 915.f, 114.f, 16, sf::Color(253, 224, 71), true);
    desenharBotao(1065.f, 108.f, 125.f, 36.f, "Voltar (ESC)", sf::Color(255, 255, 255, 30), "VOLTAR_HOME");

    desenharCaixa(90.f, 160.f, 1100.f, 465.f, sf::Color(2, 6, 23), sf::Color(255, 255, 255, 30), 1.f);

    if (_reflexoAtivo) {
        _reflexoTempoRestante -= dt;
        if (_reflexoTempoRestante <= 0.f) {
            _reflexoTempoRestante = 0.f;
            _reflexoAtivo = false;
            _reflexoFinalizado = true;
        } else {
            float r = 32.f;
            sf::CircleShape alvo(r);
#if SFML_MAJOR_VER >= 3
            alvo.setPosition({_alvoX - r, _alvoY - r});
#else
            alvo.setPosition(_alvoX - r, _alvoY - r);
#endif
            alvo.setFillColor(sf::Color(234, 88, 12));
            alvo.setOutlineThickness(3.f);
            alvo.setOutlineColor(sf::Color::White);
            _window.draw(alvo);
            desenharTextoCentralizado("ALVO", _alvoX, _alvoY - 8.f, 12, sf::Color::White, true);
            registrarBotao(_alvoX - r, _alvoY - r, r * 2.f, r * 2.f, "ACERTAR_ALVO");
        }
    }

    if (_reflexoFinalizado) {
        desenharCaixaArredondada(410.f, 285.f, 460.f, 200.f, 18.f, sf::Color(8, 20, 48, 245), sf::Color(251, 146, 60), 2.f);
        desenharTextoCentralizado("TEMPO ESGOTADO!", 640.f, 310.f, 25, sf::Color(253, 186, 116), true);
        desenharTextoCentralizado("Voce acertou " + std::to_string(_reflexoAcertos) + " alvos em 20 segundos.", 640.f, 355.f, 15, sf::Color::White);
        desenharBotao(540.f, 415.f, 200.f, 44.f, "Tentar Novamente", sf::Color(234, 88, 12), "INICIAR_REFLEXO");
    }
}

// =========================================================
// MINI-JOGO 3: COBRINHA RETRO
// =========================================================
void InterfaceConsole::iniciarMiniJogoCobrinha() {
    _telaAtual = TelaConsole::MINIJOGO_COBRINHA;
    _cobraCorpo = {{12, 10}, {11, 10}, {10, 10}};
    _cobraDir = {1, 0};
    _cobraProxDir = {1, 0};
    _cobraComida = {18, 10};
    _cobraPontos = 0;
    _cobraTimer = 0.f;
    _cobraGameOver = false;
}

void InterfaceConsole::renderizarMiniJogoCobrinha(float dt) {
    desenharCaixaArredondada(60.f, 92.f, 1160.f, 560.f, 20.f, sf::Color(3, 7, 18, 240), sf::Color(255, 255, 255, 65), 1.5f);
    desenharTexto("JOGO DA COBRINHA RETRO", 90.f, 112.f, 20, sf::Color::White, true);
    desenharTexto("Setas / WASD: Guiar a cobra", 385.f, 117.f, 13, sf::Color(110, 231, 183));
    desenharTexto("Pontos: " + std::to_string(_cobraPontos), 850.f, 114.f, 16, sf::Color(110, 231, 183), true);
    desenharBotao(1065.f, 108.f, 125.f, 36.f, "Voltar (ESC)", sf::Color(255, 255, 255, 30), "VOLTAR_HOME");

    const int cols = 26;
    const int rows = 18;
    const float cell = 24.f;
    const float gridW = cols * cell;
    const float gridH = rows * cell;
    const float gx = (1280.f - gridW) * 0.5f;
    const float gy = 175.f;

    desenharCaixa(gx, gy, gridW, gridH, sf::Color(2, 6, 23), sf::Color(255, 255, 255, 40), 1.5f);

    if (!_cobraGameOver) {
        _cobraTimer += dt;
        if (_cobraTimer >= 0.11f) {
            _cobraTimer = 0.f;
            _cobraDir = _cobraProxDir;
            sf::Vector2i novaCabeca(_cobraCorpo[0].x + _cobraDir.x, _cobraCorpo[0].y + _cobraDir.y);

            bool bateu = (novaCabeca.x < 0 || novaCabeca.x >= cols || novaCabeca.y < 0 || novaCabeca.y >= rows);
            for (const auto& seg : _cobraCorpo) {
                if (seg == novaCabeca) bateu = true;
            }

            if (bateu) {
                _cobraGameOver = true;
            } else {
                _cobraCorpo.insert(_cobraCorpo.begin(), novaCabeca);
                if (novaCabeca == _cobraComida) {
                    _cobraPontos += 10;
                    _cobraComida = {std::rand() % cols, std::rand() % rows};
                    if (_cobraPontos == 80) {
                        dispararToast("TROFEU PRATA CONQUISTADO!", "Mestre da Serpente", "80 pontos no Jogo da Cobrinha!");
                    }
                } else {
                    _cobraCorpo.pop_back();
                }
            }
        }
    }

    // Desenha comida
    sf::CircleShape fruta(cell * 0.38f);
#if SFML_MAJOR_VER >= 3
    fruta.setPosition({gx + _cobraComida.x * cell + 3.f, gy + _cobraComida.y * cell + 3.f});
#else
    fruta.setPosition(gx + _cobraComida.x * cell + 3.f, gy + _cobraComida.y * cell + 3.f);
#endif
    fruta.setFillColor(sf::Color(244, 63, 94));
    _window.draw(fruta);

    // Desenha cobra
    for (size_t i = 0; i < _cobraCorpo.size(); ++i) {
        sf::Color corSeg = (i == 0) ? sf::Color(52, 211, 153) : sf::Color(16, 185, 129);
        desenharCaixaArredondada(gx + _cobraCorpo[i].x * cell + 1.f, gy + _cobraCorpo[i].y * cell + 1.f, cell - 2.f, cell - 2.f, 5.f, corSeg);
    }

    if (_cobraGameOver) {
        desenharCaixaArredondada(430.f, 290.f, 420.f, 185.f, 18.f, sf::Color(8, 20, 48, 245), sf::Color(251, 113, 133), 2.f);
        desenharTextoCentralizado("FIM DE JOGO", 640.f, 312.f, 25, sf::Color(251, 113, 133), true);
        desenharTextoCentralizado("Pontuacao Final: " + std::to_string(_cobraPontos), 640.f, 355.f, 16, sf::Color::White);
        desenharBotao(540.f, 405.f, 200.f, 44.f, "Jogar Novamente", sf::Color(16, 185, 129), "REINICIAR_COBRINHA");
    }
}

void InterfaceConsole::renderizarModalLoja() {
    desenharCaixaArredondada(60.f, 95.f, 1160.f, 555.f, 22.f, getCorVidro(), sf::Color(255, 255, 255, 55), 1.5f);
    desenharTexto("LOJA DIGITAL", 90.f, 118.f, 24, sf::Color::White, true);
    desenharTexto("Adquira jogos para instalar automaticamente no seu carrossel principal", 90.f, 150.f, 14, sf::Color(147, 197, 253));
    desenharBotao(1065.f, 116.f, 125.f, 38.f, "Voltar (ESC)", sf::Color(255, 255, 255, 30), "VOLTAR_HOME");

    Jogador* jogador = dynamic_cast<Jogador*>(_usuarioLogado);
    float x = 90.f;
    for (Item* item : _loja.getCatalogo()) {
        desenharCaixaArredondada(x, 195.f, 350.f, 415.f, 18.f, sf::Color(255, 255, 255, 16), sf::Color(255, 255, 255, 45), 1.f);
        desenharCaixaArredondada(x + 20.f, 215.f, 310.f, 135.f, 14.f, getCorDestaque());
        desenharTextoCentralizado(item->getGenero(), x + 175.f, 272.f, 16, sf::Color::White, true);

        desenharTexto(item->getNome(), x + 20.f, 370.f, 18, sf::Color::White, true);
        desenharTexto("Tamanho: " + formatarDecimal(item->getArmazenamento()) + " GB", x + 20.f, 405.f, 14, sf::Color(203, 213, 225));
        desenharTexto("Avaliacao: " + formatarDecimal(item->calcularMedia()) + " / 5.0", x + 20.f, 430.f, 14, sf::Color(203, 213, 225));
        desenharTexto(formatarMoeda(item->getPreco()), x + 20.f, 475.f, 20, sf::Color(110, 231, 183), true);

        bool possui = (jogador && jogador->getBiblioteca().possui(item));
        if (possui) {
            desenharBotao(x + 20.f, 535.f, 310.f, 44.f, "Instalado no Carrossel", sf::Color(16, 185, 129, 100), "COMPRAR", item->getIdItem());
        } else {
            desenharBotao(x + 20.f, 535.f, 310.f, 44.f, "Comprar e Baixar", getCorDestaque(), "COMPRAR", item->getIdItem());
        }
        x += 375.f;
    }
}

void InterfaceConsole::renderizarModalPerfil() {
    desenharCaixaArredondada(60.f, 95.f, 1160.f, 555.f, 22.f, getCorVidro(), sf::Color(255, 255, 255, 55), 1.5f);
    desenharTexto("PERFIL DO JOGADOR", 90.f, 118.f, 24, sf::Color::White, true);
    desenharBotao(1065.f, 116.f, 125.f, 38.f, "Voltar (ESC)", sf::Color(255, 255, 255, 30), "VOLTAR_HOME");

    desenharTexto("Nome: " + _usuarioLogado->getNome(), 90.f, 185.f, 18, sf::Color::White, true);
    desenharTexto("ID Online: @" + _usuarioLogado->getUsername(), 90.f, 218.f, 15, sf::Color(147, 197, 253));

    if (Jogador* j = dynamic_cast<Jogador*>(_usuarioLogado)) {
        desenharTexto("Saldo na Carteira: " + formatarMoeda(j->getSaldo()), 90.f, 265.f, 18, sf::Color(110, 231, 183), true);
        desenharBotao(90.f, 305.f, 240.f, 42.f, "+ Adicionar R$ 100,00", sf::Color(16, 185, 129), "ADD_SALDO");
    }
}

void InterfaceConsole::renderizarModalAmigos() {
    desenharCaixaArredondada(60.f, 95.f, 1160.f, 555.f, 22.f, getCorVidro(), sf::Color(255, 255, 255, 55), 1.5f);
    desenharTexto("AMIGOS ONLINE", 90.f, 118.f, 24, sf::Color::White, true);
    desenharBotao(1065.f, 116.f, 125.f, 38.f, "Voltar (ESC)", sf::Color(255, 255, 255, 30), "VOLTAR_HOME");

    Jogador* j = dynamic_cast<Jogador*>(_usuarioLogado);
    if (!j || j->getAmigos().empty()) {
        desenharTexto("Nenhum amigo adicionado ainda.", 90.f, 195.f, 16, sf::Color(203, 213, 225));
        return;
    }

    float y = 185.f;
    for (Jogador* amigo : j->getAmigos()) {
        desenharCaixaArredondada(90.f, y, 1100.f, 62.f, 14.f, sf::Color(255, 255, 255, 18));
        sf::CircleShape dot(5.f);
#if SFML_MAJOR_VER >= 3
        dot.setPosition({114.f, y + 26.f});
#else
        dot.setPosition(114.f, y + 26.f);
#endif
        dot.setFillColor(sf::Color(52, 211, 153));
        _window.draw(dot);
        desenharTexto(amigo->getNome() + " (@" + amigo->getUsername() + ")  -  Online", 132.f, y + 20.f, 16, sf::Color::White);
        desenharBotao(1020.f, y + 13.f, 150.f, 36.f, "Convidar", getCorDestaque(), "ENVIAR_MSG_RAPIDA");
        y += 74.f;
    }
}

void InterfaceConsole::renderizarModalMensagens() {
    desenharCaixaArredondada(60.f, 95.f, 1160.f, 555.f, 22.f, getCorVidro(), sf::Color(255, 255, 255, 55), 1.5f);
    desenharTexto("MENSAGENS E GRUPOS", 90.f, 118.f, 24, sf::Color::White, true);
    desenharBotao(1065.f, 116.f, 125.f, 38.f, "Voltar (ESC)", sf::Color(255, 255, 255, 30), "VOLTAR_HOME");

    float y = 185.f;
    for (size_t i = 0; i < std::min<size_t>(4, _mensagens.size()); ++i) {
        desenharCaixaArredondada(90.f, y, 1100.f, 68.f, 14.f, sf::Color(255, 255, 255, 18));
        desenharTexto(_mensagens[i].remetente, 115.f, y + 12.f, 13, sf::Color(147, 197, 253), true);
        desenharTexto(_mensagens[i].texto, 115.f, y + 34.f, 15, sf::Color::White);
        desenharTexto(_mensagens[i].horario, 1110.f, y + 22.f, 12, sf::Color(148, 163, 184));
        y += 78.f;
    }

    desenharBotao(90.f, 520.f, 290.f, 44.f, "Enviar Convite Rapido de Jogo", getCorDestaque(), "ENVIAR_MSG_RAPIDA");
}

void InterfaceConsole::renderizarModalTrofeus() {
    desenharCaixaArredondada(60.f, 95.f, 1160.f, 555.f, 22.f, getCorVidro(), sf::Color(255, 255, 255, 55), 1.5f);
    desenharTexto("TROFEUS E CONQUISTAS", 90.f, 118.f, 24, sf::Color::White, true);
    desenharBotao(1065.f, 116.f, 125.f, 38.f, "Voltar (ESC)", sf::Color(255, 255, 255, 30), "VOLTAR_HOME");

    Jogador* j = dynamic_cast<Jogador*>(_usuarioLogado);
    if (!j || j->getTrofeus().empty()) {
        desenharTexto("Nenhum trofeu da conta desbloqueado ainda. Jogue os mini-jogos ou compre na Loja!", 90.f, 200.f, 16, sf::Color(203, 213, 225));
        return;
    }

    float y = 185.f;
    for (const auto& t : j->getTrofeus()) {
        desenharCaixaArredondada(90.f, y, 1100.f, 64.f, 14.f, sf::Color(255, 255, 255, 18));
        desenharTexto(t.getNome() + "  -  " + t.getDescricao(), 115.f, y + 20.f, 16, sf::Color(253, 224, 71), true);
        y += 76.f;
    }
}

void InterfaceConsole::renderizarModalConfig() {
    desenharCaixaArredondada(60.f, 95.f, 1160.f, 555.f, 22.f, getCorVidro(), sf::Color(255, 255, 255, 55), 1.5f);
    desenharTexto("CONFIGURACOES DO SISTEMA", 90.f, 118.f, 24, sf::Color::White, true);
    desenharBotao(1065.f, 116.f, 125.f, 38.f, "Voltar (ESC)", sf::Color(255, 255, 255, 30), "VOLTAR_HOME");

    desenharTexto("Tema Dinamico Atual: " + _usuarioLogado->getTema().getCorDetalhe(), 90.f, 190.f, 18, sf::Color::White, true);
    desenharBotao(90.f, 230.f, 270.f, 44.f, "Alternar Tema Dinamico", getCorDestaque(), "TROCAR_TEMA");

    if (Jogador* j = dynamic_cast<Jogador*>(_usuarioLogado)) {
        Biblioteca& bib = j->getBiblioteca();
        std::string ssd = "Armazenamento do Sistema: " + formatarDecimal(bib.getEspacoUsado()) +
                          " GB / " + formatarDecimal(Biblioteca::CAPACIDADE_GB) + " GB";
        desenharTexto(ssd, 90.f, 315.f, 18, sf::Color::White, true);

        float prop = static_cast<float>(bib.getEspacoUsado() / Biblioteca::CAPACIDADE_GB);
        if (prop > 1.f) prop = 1.f;
        desenharCaixaArredondada(90.f, 352.f, 520.f, 18.f, 9.f, sf::Color(255, 255, 255, 30));
        desenharCaixaArredondada(90.f, 352.f, std::max(18.f, 520.f * prop), 18.f, 9.f, getCorDestaque());

        float y = 400.f;
        const auto& inst = bib.getJogosInstalados();
        for (Item* item : bib.getJogosAdquiridos()) {
            bool instalado = std::find(inst.begin(), inst.end(), item) != inst.end();
            desenharTexto(item->getNome() + " (" + formatarDecimal(item->getArmazenamento()) + " GB)", 90.f, y + 8.f, 15, sf::Color(226, 232, 240));
            if (instalado) {
                desenharBotao(450.f, y, 160.f, 34.f, "Desinstalar", sf::Color(225, 29, 72), "DESINSTALAR", item->getIdItem());
            } else {
                desenharBotao(450.f, y, 160.f, 34.f, "Instalar", getCorDestaque(), "INSTALAR", item->getIdItem());
            }
            y += 44.f;
        }
    }

    desenharBotao(90.f, 580.f, 220.f, 42.f, "Trocar de Usuario", sf::Color(255, 255, 255, 30), "LOGOUT");
}

void InterfaceConsole::renderizarModalNotificacoes() {
    desenharCaixaArredondada(60.f, 95.f, 1160.f, 555.f, 22.f, getCorVidro(), sf::Color(255, 255, 255, 55), 1.5f);
    desenharTexto("NOTIFICACOES DO SISTEMA", 90.f, 118.f, 24, sf::Color::White, true);
    desenharBotao(1065.f, 116.f, 125.f, 38.f, "Voltar (ESC)", sf::Color(255, 255, 255, 30), "VOLTAR_HOME");

    float y = 185.f;
    for (size_t i = 0; i < std::min<size_t>(5, _notificacoes.size()); ++i) {
        desenharCaixaArredondada(90.f, y, 1100.f, 64.f, 14.f, sf::Color(255, 255, 255, 18));
        desenharTexto(_notificacoes[i].titulo + "  -  " + _notificacoes[i].descricao, 115.f, y + 20.f, 15, sf::Color::White);
        desenharTexto(_notificacoes[i].horario, 1110.f, y + 21.f, 13, sf::Color(148, 163, 184));
        y += 76.f;
    }
}

void InterfaceConsole::renderizarModalEnergia() {
    desenharCaixaArredondada(60.f, 95.f, 1160.f, 555.f, 22.f, getCorVidro(), sf::Color(255, 255, 255, 55), 1.5f);
    desenharTexto("OPCOES DE ENERGIA", 90.f, 118.f, 24, sf::Color::White, true);
    desenharBotao(1065.f, 116.f, 125.f, 38.f, "Voltar (ESC)", sf::Color(255, 255, 255, 30), "VOLTAR_HOME");

    desenharBotao(390.f, 260.f, 500.f, 64.f, "Entrar no Modo de Repouso (Luz Laranja Pulsante)", sf::Color(217, 119, 6, 110), "MODO_REPOUSO");
    desenharBotao(390.f, 350.f, 500.f, 64.f, "Desligar o Console Completamente", sf::Color(225, 29, 72, 110), "DESLIGAR");
}

void InterfaceConsole::renderizarMenuRapido() {
    desenharCaixa(0.f, 0.f, 1280.f, 720.f, sf::Color(0, 0, 0, 145));
    desenharCaixa(0.f, 0.f, 340.f, 720.f, sf::Color(8, 20, 48, 245), sf::Color(255, 255, 255, 65), 1.f);

    desenharTexto("Menu Rapido", 28.f, 32.f, 22, sf::Color::White, true);
    desenharBotao(280.f, 28.f, 38.f, 34.f, "X", sf::Color(255, 255, 255, 30), "TOGGLE_MENU_RAPIDO");

    desenharBotao(28.f, 95.f, 284.f, 44.f, _somAtivo ? "Efeitos Sonoros: Ligado" : "Efeitos Sonoros: Mudo", sf::Color(255, 255, 255, 22), "TOGGLE_SOM");
    desenharBotao(28.f, 152.f, 284.f, 44.f, "Trocar Tema Dinamico", sf::Color(255, 255, 255, 22), "TROCAR_TEMA");
    desenharBotao(28.f, 209.f, 284.f, 44.f, "Ver Trofeus", sf::Color(255, 255, 255, 22), "TOP_TROFEUS");
    desenharBotao(28.f, 266.f, 284.f, 44.f, "Configuracoes", sf::Color(255, 255, 255, 22), "TOP_CONFIG");
    desenharBotao(28.f, 323.f, 284.f, 44.f, "Trocar Usuario", sf::Color(255, 255, 255, 22), "LOGOUT");

    desenharBotao(28.f, 415.f, 284.f, 44.f, "Entrar no Modo de Repouso", sf::Color(217, 119, 6, 100), "MODO_REPOUSO");
    desenharBotao(28.f, 472.f, 284.f, 44.f, "Desligar Console", sf::Color(225, 29, 72, 100), "DESLIGAR");
}

void InterfaceConsole::renderizarRepouso(float tempo) {
    desenharCaixa(0.f, 0.f, 1280.f, 720.f, sf::Color(2, 4, 10));
    float pulso = 130.f + std::sin(tempo * 2.4f) * 110.f;
    desenharCaixaArredondada(520.f, 275.f, 240.f, 7.f, 3.5f, sf::Color(249, 115, 22, static_cast<std::uint8_t>(pulso)));

    desenharTextoCentralizado("MODO DE REPOUSO", 640.f, 310.f, 22, sf::Color(254, 215, 170), true);
    desenharTextoCentralizado("O estado da sua sessao permanece salvo em espera.", 640.f, 348.f, 14, sf::Color(148, 163, 184));
    desenharBotao(525.f, 405.f, 230.f, 44.f, "Acordar Sistema", sf::Color(249, 115, 22, 95), "ACORDAR");
}

void InterfaceConsole::renderizarDesligado() {
    desenharCaixa(0.f, 0.f, 1280.f, 720.f, sf::Color::Black);
    desenharBotao(545.f, 325.f, 190.f, 52.f, "Ligar Sistema", sf::Color(30, 41, 59), "LIGAR");
    desenharTextoCentralizado("SISTEMA DESLIGADO", 640.f, 395.f, 13, sf::Color(100, 116, 139), true);
}

void InterfaceConsole::renderizarBarraInferior() {
    desenharGradienteVertical(0.f, 668.f, 1280.f, 52.f, sf::Color(0, 0, 0, 0), sf::Color(0, 0, 0, 145));
    desenharBotao(42.f, 678.f, 175.f, 34.f, "[M] Menu Rapido", sf::Color(255, 255, 255, 22), "TOGGLE_MENU_RAPIDO");
    desenharTexto("Setas: Navegar     |     [X] Enter: Selecionar     |     [O] ESC: Voltar", 730.f, 687.f, 13, sf::Color(226, 232, 240));
}

void InterfaceConsole::renderizarToast(float dt) {
    if (!_toastAtivo) return;
    _tempoToast -= dt;
    if (_tempoToast <= 0.f) {
        _toastAtivo = false;
        return;
    }

    float alvoX = (_tempoToast > 0.5f) ? 28.f : -390.f;
    _toastOffsetX = lerp(_toastOffsetX, alvoX, dt * 10.f);

    desenharCaixaArredondada(_toastOffsetX, 24.f, 360.f, 74.f, 16.f, sf::Color(8, 20, 48, 245), sf::Color(250, 204, 21), 2.f);
    desenharTexto(_toastCategoria, _toastOffsetX + 18.f, 31.f, 10, sf::Color(253, 224, 71), true);
    desenharTexto(_toastTitulo, _toastOffsetX + 18.f, 47.f, 14, sf::Color::White, true);
    desenharTexto(_toastSubtitulo, _toastOffsetX + 18.f, 67.f, 12, sf::Color(203, 213, 225));
}