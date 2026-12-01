// #include <SFML/Graphics.hpp>
#include <fstream>
#include <iostream>
#include <thread>
#include "usuario.hpp"
#include "jogador.hpp"
#include <vector>

Usuario *carregarUsuarios()
{
    std::ifstream fin("usuarios.txt");
    std::ofstream fout("usuarios.txt");

    int size = 0;
    std::string line;

    while (getline(fin, line))
    {
        size++;
    }
    fin.clear();
    fin.seekg(0);

    Usuario *usuarios = new Usuario[size];

    std::string nome;
    std::string gastoTexto;
    
    double gasto;

    for (int i = 0; i < size; i++)
    {
        fin >> nome >> gastoTexto;
        
        gasto = std::stod(gastoTexto.substr(2));

        funcionarios[i].setNome(nome);
        funcionarios[i].setGasto(gasto);
    }

}

void modoTerminal()
{
    Jogador u1(1, "joao", "jota", "123", 0.0);
    std::cout << "CARREGANDO\n"
              << std::flush;
    for (int i = 0; i < 3; i++)
    {
        std::cout << " . " << std::flush;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    std::cout << "\n";

    while (true)
    {
        int opc = 0;
        std::cout << "===== BEM VINDO AO CONSOLE! =====" << std::endl;
        std::cout << "1. Logar" << std::endl;
        std::cout << "2. Criar Conta" << std::endl;
        std::cin >> opc;
        switch (opc)
        {
        case 1:

            break;
        case 2:

            break;
        default:
            std::cerr << "Opcao invalida" << std::endl;
        }
    }
}

void modoGrafico() {}

int main(int argc, char *argv[])
{
    std::vector<Usuario> usuarios;
    if (argc == 3)
    {
        // modo headless
    }
    else
    {
        while (true)
        {
            int opc = 0;
            std::cout << "===== ESCOLHA O MODO DE VISUALIZACAO =====" << std::endl;
            std::cout << "1. Modo UI" << std::endl;
            std::cout << "2. Modo terminal" << std::endl;
            std::cout << "0. Sair" << std::endl;
            std::cin >> opc;

            try
            {
                switch (opc)
                {
                case 1:
                    modoTerminal();
                    break;
                case 2:
                    modoGrafico();
                    break;
                case 0:
                    return 0;
                default:
                    throw std::invalid_argument("Opcao invalida.");
                }
            }
            catch (const std::invalid_argument &e)
            {
                std::cerr << e.what() << std::endl;
            }
        }
    }

    return 0;
}