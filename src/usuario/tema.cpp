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

    std::array<int, 3> Tema::rgbCorDetalhe(const std::string& cor){
        if (cor == "Roxo")     return {160, 110, 255};
        if (cor == "Verde")    return {70, 200, 120};
        if (cor == "Vermelho") return {235, 75, 85};
        if (cor == "Dourado")  return {240, 190, 60};
        if (cor == "Branco")   return {245, 245, 250};
        return {91, 145, 255}; // Azul (padrao)
    }

    Tema::PaletaFundo Tema::paletaFundo(const std::string& corFundo){
        //                fundo           painel          painelClaro      lateral         borda            texto            secundario
        if (corFundo == "Claro")
            return {{238, 241, 247}, {255, 255, 255}, {222, 228, 240}, {226, 231, 242}, {190, 198, 215}, {24, 28, 42},    {95, 105, 128}};
        if (corFundo == "Azul")
            return {{8, 24, 52},     {15, 40, 82},    {26, 62, 118},   {6, 18, 40},     {50, 86, 142},   {232, 240, 255}, {150, 175, 215}};
        if (corFundo == "Roxo Galactico")
            return {{16, 8, 36},     {32, 18, 64},    {52, 32, 98},    {12, 6, 28},     {88, 62, 140},   {240, 234, 255}, {175, 155, 215}};
        if (corFundo == "Verde Jade")
            return {{6, 26, 24},     {12, 44, 40},    {22, 70, 62},    {4, 20, 18},     {44, 96, 86},    {230, 250, 245}, {140, 190, 178}};
        if (corFundo == "Carmesim")
            return {{30, 8, 12},     {54, 16, 24},    {84, 26, 38},    {24, 6, 10},     {122, 48, 60},   {255, 236, 238}, {205, 150, 158}};
        return {{10, 13, 24},    {22, 28, 46},    {38, 48, 75},    {19, 22, 35},    {57, 64, 87},    {239, 241, 250}, {157, 170, 196}}; // Escuro (padrao)
    }

    std::string Tema::arquivoFonte(const std::string& fonte){
        // "Comic Sans MS" e proprietaria; usamos a Comic Neue (licenca OFL), que tem o mesmo estilo.
        if (fonte == "Comic Sans MS")      return "ComicNeue-Regular.ttf";
        if (fonte == "Montserrat")         return "Montserrat-Regular.ttf";
        if (fonte == "Space Grotesk")      return "SpaceGrotesk-Regular.ttf";
        if (fonte == "Playfair Display")   return "PlayfairDisplay-Regular.ttf";
        if (fonte == "Alfabeto Galáctico") return "GalacticAlphabet.ttf";
        return "Inter-Regular.ttf"; // Default
    }
