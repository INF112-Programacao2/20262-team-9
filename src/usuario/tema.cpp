    #include "../../include/usuario/tema.hpp"
    #include <string>
    #include <vector>
    #include <algorithm>

    const std::vector<std::string>& Tema::fontesDisponiveis(){
        static const std::vector<std::string> fontes =
        { "Default", "Comic Sans MS", 
        "Montserrat", "Space Grotesk",
        "Playfair Display", "Alfabeto Galáctico"
        };
        return fontes;
    }

    bool Tema::fonteValida(const std::string& fonte ){
        const std::vector<std::string>& fontes = fontesDisponiveis();
        return std::find(fontes.begin(), fontes.end(), fonte) != fontes.end();

    }
    const std::vector<std::string>& Tema::audiosDisponiveis(){
        static const std::vector<std::string> audios =
        {"Padrao", "Clique Tátil",
        "Pulso Digital", "Estalo Mecânico",
        "Gota Suave", "Toque Preciso", "Eco Sutil"
        };
        return audios;
    }

    bool Tema::audioValida(const std::string& audio){
        const std::vector<std::string>& audios = audiosDisponiveis();
        return std::find(audios.begin(), audios.end(), audio) != audios.end();
    }
    Tema::Tema(int id, std::string fonte, std::string cor, std::string audios)
        : _idTema(id), _fonte(fonte), _corDetalhe(cor), _audios(audios) {
        if(!fonteValida(_fonte))
            _fonte = fontesDisponiveis().front();
        
        if(!audioValida(_audios))
            _audios = audiosDisponiveis().front();
        }

    void Tema::mudarFonte(const std::string& novaFonte) {
        if (fonteValida(novaFonte)) {
            _fonte = novaFonte;
        }
    }

    void Tema::mudarCor(const std::string& novaCor) {
        if (!novaCor.empty()) {
            _corDetalhe = novaCor;
        }
    }

    void Tema::mudarEstSons(const std::string& novoEstilo) {
        if (audioValida(novoEstilo)) {
            _audios = novoEstilo;
        }
    }

    int Tema::getIdTema() const {
        return _idTema;
    }

    std::string Tema::getFonte() const {
        return _fonte;
    }

    std::string Tema::getCorDetalhe() const {
        return _corDetalhe;
    }

    std::string Tema::getAudios() const {
        return _audios;
    }