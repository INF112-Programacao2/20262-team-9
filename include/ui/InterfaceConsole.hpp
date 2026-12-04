#ifndef INTERFACE_CONSOLE_HPP
#define INTERFACE_CONSOLE_HPP

#include <SFML/Graphics.hpp>
#include <cstdint>
#include <string>
#include <vector>

#include "../item/item.hpp"
#include "../loja/loja.hpp"
#include "../usuario/desenvolvedor.hpp"
#include "../usuario/jogador.hpp"
#include "../usuario/usuario.hpp"

enum class TelaConsole {
    BOOT,
    LOGIN,
    HOME,
    SPLASH,
    MODAL_LOJA,
    MODAL_PERFIL,
    MODAL_AMIGOS,
    MODAL_MENSAGENS,
    MODAL_TROFEUS,
    MODAL_CONFIG,
    MODAL_NOTIF,
    MODAL_ENERGIA,
    MINIJOGO_NAVE,
    MINIJOGO_REFLEXO,
    MINIJOGO_COBRINHA,
    REPOUSO,
    DESLIGADO
};

enum class AreaFoco {
    TOPBAR,
    CARROSSEL
};

struct BotaoUI {
    sf::FloatRect area;
    std::string acao;
    int idAlvo = -1;
};

struct ParticulaFundo {
    float x, y;
    float raio;
    float vx, vy;
    std::uint8_t alpha;
};

struct NotificacaoUI {
    std::string titulo;
    std::string descricao;
    std::string horario;
};

struct MensagemChatUI {
    std::string remetente;
    std::string texto;
    std::string horario;
};

struct AsteroideMiniJogo {
    float x, y, raio, vy;
};

struct TiroMiniJogo {
    float x, y;
};

class InterfaceConsole {
private:
    sf::RenderWindow _window;
    sf::Font _fonte;
    bool _fonteCarregada;
    sf::Clock _relogioAnimacao;

    Loja& _loja;
    std::vector<Usuario*>& _usuarios;
    Usuario* _usuarioLogado;

    TelaConsole _telaAtual;
    TelaConsole _telaDestinoSplash;
    std::string _splashTitulo;
    sf::Color _splashCor;
    float _splashProgresso;

    AreaFoco _areaFoco;
    int _indiceTopBar;
    int _indiceHoverTopBar;
    int _indiceCarrossel;
    float _scrollCarrosselAtual;
    std::vector<float> _escalaCard;
    bool _menuRapidoAberto;
    bool _somAtivo;
    sf::Vector2f _mousePos;

    std::vector<BotaoUI> _botoesFrame;
    std::vector<ParticulaFundo> _particulas;
    std::vector<NotificacaoUI> _notificacoes;
    std::vector<MensagemChatUI> _mensagens;

    // Toast animado de trofeu / sistema
    bool _toastAtivo;
    std::string _toastTitulo;
    std::string _toastSubtitulo;
    std::string _toastCategoria;
    float _tempoToast;
    float _toastOffsetX;

    // Mini-Jogo 1: Aventura Espacial
    float _naveX;
    int _navePontos;
    int _naveVidas;
    float _spawnAsteroideTimer;
    bool _naveGameOver;
    std::vector<TiroMiniJogo> _tiros;
    std::vector<AsteroideMiniJogo> _asteroides;

    // Mini-Jogo 2: Desafio de Reflexo
    int _reflexoAcertos;
    float _reflexoTempoRestante;
    bool _reflexoAtivo;
    bool _reflexoFinalizado;
    float _alvoX;
    float _alvoY;

    // Mini-Jogo 3: Cobrinha Retro
    std::vector<sf::Vector2i> _cobraCorpo;
    sf::Vector2i _cobraDir;
    sf::Vector2i _cobraProxDir;
    sf::Vector2i _cobraComida;
    int _cobraPontos;
    float _cobraTimer;
    bool _cobraGameOver;

    // Helpers de desenho vetorial e compatibilidade SFML 2 / 3
    void inicializarParticulas();
    void renderizarFundoDinamico(float tempo);
    void registrarBotao(float x, float y, float w, float h, const std::string& acao, int idAlvo = -1);
    bool mouseSobre(float x, float y, float w, float h) const;
    void desenharCaixa(float x, float y, float w, float h, sf::Color preenchimento, sf::Color borda = sf::Color::Transparent, float espessuraBorda = 0.f);
    void desenharCaixaArredondada(float x, float y, float w, float h, float raio, sf::Color preenchimento, sf::Color borda = sf::Color::Transparent, float espessuraBorda = 0.f);
    void desenharGradienteVertical(float x, float y, float w, float h, sf::Color topo, sf::Color base);
    void desenharTexto(const std::string& str, float x, float y, unsigned int tamanho, sf::Color cor, bool negrito = false);
    void desenharTextoCentralizado(const std::string& str, float centerX, float y, unsigned int tamanho, sf::Color cor, bool negrito = false);
    void desenharBotao(float x, float y, float w, float h, const std::string& rotulo, sf::Color corFundo, const std::string& acao, int idAlvo = -1, sf::Color corTexto = sf::Color::White, bool foco = false);
    void desenharIconeTopBar(const std::string& id, float cx, float cy, sf::Color cor);
    void dispararToast(const std::string& categoria, const std::string& titulo, const std::string& subtitulo);
    void iniciarComSplash(const std::string& titulo, sf::Color cor, TelaConsole destino);

    // Paleta dinamica baseada no Tema do usuario
    sf::Color getCorFundoTopo() const;
    sf::Color getCorFundoBase() const;
    sf::Color getCorOnda() const;
    sf::Color getCorDestaque() const;
    sf::Color getCorVidro() const;
    std::string obterHorarioAtual() const;

    // Loop e eventos
    void processarEventos();
    void tratarTecla(sf::Keyboard::Key tecla);
    void tratarClique(float mx, float my);
    void executarAcao(const std::string& acao, int idAlvo);

    // Telas do sistema
    void renderizarBoot(float tempo);
    void renderizarLogin();
    void renderizarBarraSuperior();
    void renderizarHome(float dt);
    void renderizarSplash(float dt);
    void renderizarModalLoja();
    void renderizarModalPerfil();
    void renderizarModalAmigos();
    void renderizarModalMensagens();
    void renderizarModalTrofeus();
    void renderizarModalConfig();
    void renderizarModalNotificacoes();
    void renderizarModalEnergia();

    void iniciarMiniJogoNave();
    void renderizarMiniJogoNave(float dt);
    void iniciarMiniJogoReflexo();
    void renderizarMiniJogoReflexo(float dt);
    void iniciarMiniJogoCobrinha();
    void renderizarMiniJogoCobrinha(float dt);

    void renderizarMenuRapido();
    void renderizarRepouso(float tempo);
    void renderizarDesligado();
    void renderizarBarraInferior();
    void renderizarToast(float dt);

public:
    InterfaceConsole(Loja& loja, std::vector<Usuario*>& usuarios);
    ~InterfaceConsole() = default;

    void executar();
};

#endif