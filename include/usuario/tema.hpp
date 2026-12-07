#ifndef TEMA_HPP
#define TEMA_HPP

#include <array>
#include <string>
#include <vector>

/* Representa o tema visual e auditivo de personalização do console.
 * Interações no Diagrama:
 * Composição 1:1 com a classe Usuario (cada usuário possui um Tema).
 */
class Tema {
private:
    int _idTema;
    std::string _fonte;
    std::string _corDetalhe;
    std::string _audios;
    std::string _corFundo;
    static int _proximoId;

    static int atribuirId(int id);

public:
    Tema(int id = 0, std::string fonte = "Default", std::string cor = "Azul", std::string audios = "Padrao",
    std::string corFundo= "Escuro");
    ~Tema() = default;

    static int gerarId();

    // Altera a fonte de texto da interface visual
    void mudarFonte(const std::string& novaFonte);
    // Altera a cor de destaque da interface gráfica
    void mudarCor(const std::string& novaCor);
    // Atualiza o conjunto de efeitos sonoros de navegação
    void mudarEstSons(const std::string& novoEstilo);
    //Altera a cor de destaque de fundo da interface
    void mudarCorFundo(const std::string& novaCorFundo);

    int getIdTema() const;
    std::string getFonte() const;
    std::string getCorDetalhe() const;
    std::string getAudios() const;
    std::string getCorFundo() const;

    static const std::vector<std::string>& fontesDisponiveis();
    static bool fonteValida(const std::string& fonte);

    static const std::vector<std::string>& coresDisponiveis();
    static bool corValida(const std::string& cor);
    
    static const std::vector<std::string>& audiosDisponiveis();
    static bool audioValida(const std::string& audio);

    static const std::vector<std::string>& coresFundoDisponiveis();
    static bool corFundoValida(const std::string& corFundo);

    // ---- Dados visuais usados pela interface grafica (independentes de biblioteca grafica) ----
    // Conjunto de cores (RGB) de um "tema de fundo": superficies, bordas e textos.
    struct PaletaFundo {
        std::array<int, 3> fundo;        // fundo da janela
        std::array<int, 3> painel;       // cartoes, campos e botoes
        std::array<int, 3> painelClaro;  // hover e realces suaves
        std::array<int, 3> lateral;      // barra lateral
        std::array<int, 3> borda;        // contornos e divisorias
        std::array<int, 3> texto;        // texto principal
        std::array<int, 3> secundario;   // texto secundario
    };

    // RGB da cor de destaque (nome em coresDisponiveis()); nome invalido devolve a primeira
    static std::array<int, 3> rgbCorDetalhe(const std::string& cor);
    // Paleta do fundo (nome em coresFundoDisponiveis()); nome invalido devolve a primeira
    static PaletaFundo paletaFundo(const std::string& corFundo);
    // Nome do arquivo .ttf (dentro de assets/fonts/) que corresponde a fonte escolhida
    static std::string arquivoFonte(const std::string& fonte);

};

#endif