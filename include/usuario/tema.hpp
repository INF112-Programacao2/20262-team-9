#ifndef TEMA_HPP
#define TEMA_HPP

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

public:
    Tema(int id = 1, std::string fonte = "Default", std::string cor = "Azul", std::string audios = "Padrao");
    ~Tema() = default;

    // Altera a fonte de texto da interface visual
    void mudarFonte(const std::string& novaFonte);
    // Altera a cor de destaque da interface gráfica
    void mudarCor(const std::string& novaCor);
    // Atualiza o conjunto de efeitos sonoros de navegação
    void mudarEstSons(const std::string& novoEstilo);

    int getIdTema() const;
    std::string getFonte() const;
    std::string getCorDetalhe() const;
    std::string getAudios() const;

    static const std::vector<std::string>& fontesDisponiveis();
    static bool fonteValida(const std::string& fonte);

    static const std::vector<std::string>& audiosDisponiveis();
    static bool audioValida(const std::string& audio);

};

#endif