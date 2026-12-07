# TP2 — Simulador de Sistema de Console de Videogames (INF 112)

<p align="center">
  <img src="documents/exemplo.jpg" alt="Exemplo da interface do simulador" width="760"/>
</p>

Trabalho prático de Programação 2 desenvolvido em C++17. O projeto simula o
software de um console de videogames: perfis, loja, biblioteca, recursos sociais
e interfaces gráfica e de terminal, sem simular o hardware do console.

---

## Sobre o projeto

O programa oferece três formas de uso:

- **Interface gráfica:** interface de console implementada com SFML.
- **Modo terminal:** menus interativos para jogadores e desenvolvedores.
- **Modo headless:** execução de comandos a partir de um arquivo de entrada,
  com relatório gravado em outro arquivo.

### Funcionalidades

- Criação e autenticação de perfis de jogador e desenvolvedor.
- Loja com catálogo, busca, filtros, compras e avaliações.
- Biblioteca de jogos, instalação e controle do espaço de armazenamento.
- Saldo e carteira do jogador.
- Solicitações de amizade, empréstimos e notificações.
- Troféus, avaliações e recomendações por gênero.
- Personalização de perfil e configurações.
- Gerenciamento de publicações e avaliações para desenvolvedores.

**Limite atual do cadastro:** novos itens publicados por desenvolvedores são
criados como mídia não jogável. O sistema não recebe nem instala executáveis
enviados por desenvolvedores.

## Tecnologias

- C++17
- GNU Make
- SFML 3.1.0 para a interface gráfica
- CMake usado pelo Makefile somente para baixar e compilar a SFML quando não
  existe uma instalação local compatível

O fluxo oficial de compilação do projeto é o **Makefile**. O `CMakeLists.txt`
permanece no repositório, mas não é usado pelos comandos abaixo para compilar
o aplicativo.

Instalações locais da SFML são procuradas em `libs/SFML` no Windows e
`libs/SFML-linux` no Linux/WSL.

## Estrutura do projeto

```text
.
├── Makefile
├── main.cpp
├── include/                  # Interfaces das classes
│   ├── item/                 # Itens, jogos jogáveis e mídias
│   ├── loja/                 # Loja, biblioteca e cartão
│   ├── menus/                # Menus e interface gráfica
│   ├── persistencia/         # Repositório e execução headless
│   ├── social/               # Amizade, empréstimos, avaliações e troféus
│   └── usuario/              # Jogador, desenvolvedor e configurações
├── src/                      # Implementações organizadas pelos mesmos módulos
├── assets/                   # Fontes e recursos visuais
├── arquivosInformacoes/      # Dados persistentes do aplicativo
├── documents/                # Imagens e diagrama de classes
├── exemplos/
│   └── entrada_exemplo.txt   # Entrada de demonstração do modo headless
├── libs/                     # Instalações locais opcionais da SFML
└── build/                    # Arquivos gerados, separados por plataforma
```

## Compilar e executar

Execute os comandos a partir da raiz do repositório. Na primeira compilação,
se não houver SFML local, o Makefile baixa a versão 3.1.0; é necessário ter
Git, CMake e acesso à internet.

### Windows (MSYS2/MinGW)

Tenha `g++`, `mingw32-make`, Git e CMake disponíveis no terminal MinGW:

```bash
mingw32-make -j4
mingw32-make run
```

### Linux / WSL (Ubuntu)

Instale as dependências para compilar a SFML:

```bash
sudo apt update
sudo apt install -y build-essential cmake git ninja-build \
    libx11-dev libxrandr-dev libxcursor-dev libxi-dev \
    libudev-dev libgl1-mesa-dev libfreetype-dev libharfbuzz-dev
```

Depois compile e execute:

```bash
make -j4
make run
```

No WSL, a interface gráfica requer WSLg ou um servidor gráfico X configurado.
Os modos de terminal e headless não dependem da abertura de uma janela.

### Comandos do Makefile

| Comando | Ação |
|---|---|
| `make` ou `make -j4` | Compila o aplicativo; `-j4` permite até quatro tarefas simultâneas. |
| `make run` | Inicia o modo interativo e permite escolher a interface gráfica ou o terminal. |
| `make headless` | Executa `exemplos/entrada_exemplo.txt` e grava o relatório em `saida.txt`. |
| `make clean` | Remove `build/` e o executável da plataforma atual. |

No Windows, use `mingw32-make` no lugar de `make` nos comandos da tabela.

O modo headless também pode receber arquivos próprios:

```bash
./executavel entrada.txt saida.txt
```

No Windows, use `.\executavel.exe entrada.txt saida.txt`.
Para cadastrar um item nesse modo, o tipo permitido atualmente é `MIDIA`,
que representa conteúdo não jogável.

`make clean` não remove os dados em `arquivosInformacoes/`, instalações locais
em `libs/SFML` ou `libs/SFML-linux`, nem a antiga pasta `build-wsl`.

## Dados do aplicativo

Os dados são mantidos em arquivos de texto dentro de `arquivosInformacoes/`.
Ao salvar alterações, o sistema conserva a versão anterior de cada arquivo
como `.bak`, substituindo esse backup no próximo salvamento.

## Diagrama de classes

<p align="center">
  <img src="documents/diagrama_de_classe.jpeg" alt="Diagrama de classes UML do projeto" width="800"/>
</p>

## Sobre o trabalho

Projeto desenvolvido pela equipe 9 para a disciplina **INF 112 — Programação 2**.

