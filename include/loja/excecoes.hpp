#ifndef EXCECOES_HPP
#define EXCECOES_HPP

#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>

// Funcao auxiliar: formata um numero com 2 casas decimais
inline std::string formatarValor(double valor) {
    std::ostringstream saida;
    saida << std::fixed << std::setprecision(2) << valor;
    return saida.str();
}

// Excecao base, todas as excecoes proprias herdam dela
// Assim o main pode capturar qualquer erro do console com um unico catch
class ExcecaoConsole : public std::runtime_error {
public:
    explicit ExcecaoConsole(const std::string& mensagem) : std::runtime_error(mensagem) {}
};

// Lancada quando o jogador tenta comprar algo que custa mais do que o saldo.
class SaldoInsuficiente : public ExcecaoConsole {
private:
    double _necessario;  // preco do jogo
    double _disponivel;  // saldo do jogador no momento da compra
public:
    SaldoInsuficiente(double necessario, double disponivel)
        : ExcecaoConsole("Saldo insuficiente: o jogo custa " + formatarValor(necessario) +
                         " e o saldo e " + formatarValor(disponivel) + "."),
          _necessario(necessario), _disponivel(disponivel) {}
    double getNecessario() const { return _necessario; }
    double getDisponivel() const { return _disponivel; }
};

// Lancada quando nao ha espaco livre no console para instalar o jogo.
class MemoriaCheia : public ExcecaoConsole {
private:
    double _necessario;  // tamanho do jogo
    double _livre;       // espaco livre atual
public:
    MemoriaCheia(double necessario, double livre)
        : ExcecaoConsole("Memoria cheia: o jogo precisa de " + formatarValor(necessario) +
                         " GB e restam " + formatarValor(livre) + " GB."),
          _necessario(necessario), _livre(livre) {}
    double getNecessario() const { return _necessario; }
    double getLivre() const { return _livre; }
};

#endif
