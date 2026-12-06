    #include "../../include/usuario/tema.hpp"
    #include <string>
    #include <vector>
    #include <algorithm>

    int Tema::_proximoId = 1;

    int Tema::gerarId() {
        return _proximoId++;
    }

    int Tema::atribuirId(int id) {
        if (id <= 0) {
            return gerarId();
        }
        if (id >= _proximoId) {
            _proximoId = id + 1;
        }
        return id;
    }

    const std::vector<std::string>& Tema::fontesDisponiveis(){
        static const std::vector<std::string> fontes =
        { "Default", "Comic Sans MS", 
        "Montserrat", "Space Grotesk",
        "Playfair Display", "Alfabeto Galáctico"
        };
        return fontes;
    }

    bool Tema::fonteValida(const std::string& fonte){
        const std::vector<std::string>& fontes = fontesDisponiveis();
        return std::find(fontes.begin(), fontes.end(), fonte) != fontes.end();

    }
    const std::vector<std::string>& Tema::coresDisponiveis(){
    static const std::vector<std::string> cores = {
        "Azul", "Roxo", "Verde", "Vermelho", "Dourado", "Branco"
    };
    return cores;
}
bool Tema::corValida(const std::string& cor){
    const auto& cores = coresDisponiveis();
    return std::find(cores.begin(), cores.end(), cor) != cores.end();
}
    const std::vector<std::string>& Tema::audiosDisponiveis(){
        static const std::vector<std::string> audios =
        {"Padrao", "Clique Tátil", "Pulso Digital",
        "Estalo Mecânico", "Gota Suave", "Toque Preciso",
        "Eco Sutil"
        };
        return audios;
    }

    bool Tema::audioValida(const std::string& audio){
        const std::vector<std::string>& audios = audiosDisponiveis();
        return std::find(audios.begin(), audios.end(), audio) != audios.end();
    }
    const std::vector<std::string>& Tema::coresFundoDisponiveis(){
        static const std::vector<std::string> corFundo = 
        {"Escuro", "Claro", "Azul", "Roxo Galactico", "Verde Jade", 
        "Carmesim"
        };
        return corFundo;
    }
    bool Tema::corFundoValida(const std::string& novaCorFundo){
        const std::vector<std::string>& corFundo = coresFundoDisponiveis();
        return std::find(corFundo.begin(), corFundo.end(), novaCorFundo) != corFundo.end();

    }

    Tema::Tema(int id, std::string fonte, std::string cor, std::string audios, std::string corFundo)
        : _idTema(atribuirId(id)), _fonte(fonte), _corDetalhe(cor), _audios(audios), _corFundo(corFundo) {
        if(!fonteValida(_fonte)) 
            _fonte = fontesDisponiveis().front();
        if(!audioValida(_audios)) 
            _audios = audiosDisponiveis().front();
        if(!corFundoValida(_corFundo)) 
            _corFundo = coresFundoDisponiveis().front();
        if(!corValida(_corDetalhe)) 
            _corDetalhe = coresDisponiveis().front();
        }

    void Tema::mudarFonte(const std::string& novaFonte) {
        if (fonteValida(novaFonte)) 
            _fonte = novaFonte;
        
    }
    void Tema::mudarCor(const std::string& novaCor) {
        if (corValida(novaCor))
            _corDetalhe = novaCor;
        
    }
    void Tema::mudarEstSons(const std::string& novoEstilo) {
        if (audioValida(novoEstilo))
            _audios = novoEstilo;
    }
   void Tema::mudarCorFundo(const std::string& novaCorFundo){
    if(corFundoValida(novaCorFundo))
        _corFundo = novaCorFundo;
    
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
    std::string Tema::getCorFundo() const{
        return _corFundo; 
    }