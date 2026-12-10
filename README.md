# Simulador de Sistema de Console de Videogames

<p align="center">
  <img src="documents/exemplo.jpg" alt="Exemplo da interface do simulador" width="760"/>
</p>

Trabalho prático da disciplina **INF 112 — Programação 2**, desenvolvido em **C++**. O projeto simula o ecossistema de software de um console de videogames moderno, contemplando autenticação de usuários, loja digital, biblioteca com gerenciamento de disco, minigames jogáveis integrados, recursos sociais e múltiplas interfaces de operação (gráfica, terminal e batch/headless).

---

## Sumário

- [Modos de Operação](#modos-de-operação)
- [Funcionalidades Implementadas](#funcionalidades-implementadas)
- [Arquitetura e Orientação a Objetos](#arquitetura-e-orientação-a-objetos)
- [Tecnologias e Dependências](#tecnologias-e-dependências)
- [Estrutura do Repositório](#estrutura-do-repositório)
- [Compilar e Executar](#compilar-e-executar)
- [Modo Headless (Comandos de Automação)](#modo-headless-comandos-de-automação)
- [Dados do Aplicativo](#dados-do-aplicativo)
- [Diagrama de Classes](#diagrama-de-classes)
- [Sobre o Trabalho](#sobre-o-trabalho)

---

## Modos de Operação

O sistema pode ser executado de três formas distintas a partir do mesmo binário:

1. **Interface Gráfica:** Interface visual completa desenvolvida com **SFML 3.1.0**, com suporte a temas dinâmicos, fontes customizáveis, navegação por mouse/teclado e minigames renderizados em tela.
2. **Modo Terminal:** Menus interativos em linha de comando divididos por perfil de acesso Jogador ou Desenvolvedor.
3. **Modo Headless:** Execução automatizada sem interface interativa, lendo sequências de comandos a partir de um arquivo de entrada `.txt` e gerando um relatório detalhado de saída.

---

## Funcionalidades Implementadas

### Perfis e Autenticação
- Cadastro e login com validação de credenciais e tratamento de erros (`ErroAutenticacao`).
- Separação de permissões entre **Jogador** e **Desenvolvedor**.

### Loja Digital e Economia
- Catálogo unificado de **Jogos Jogáveis** e **Mídias**.
- Busca por título e filtragem avançada por gênero.
- Sistema de recomendações personalizadas baseadas no gênero favorito do jogador.
- Carteira digital com adição de fundos (validação de código de 16 dígitos).

### Biblioteca, Armazenamento e Jogos Integrados
- Gerenciamento de instalação e desinstalação de títulos adquiridos.
- Controle de capacidade de disco do console (**500 GB** padrão), impedindo instalações quando o espaço livre é insuficiente (`ErroArmazenamentoCheio`).
- **Minigames Jogáveis Nativos** (instanciados via `FabricaJogos` e funcionais tanto no terminal quanto na janela SFML):
  - **Clique Bobo:** Jogo incremental (*clicker*) com sistema de pontuação, upgrades de multiplicador, cliques automáticos e persistência de recorde.
  - **Monstro Bobo:** Batalha por turnos contra chefe com gerenciamento de vida, ataques físicos, habilidades de cura e redução de ataque inimigo.

### Ecossistema Social
- **Amizades:** Envio, aceitação e recusa de solicitações de amizade entre jogadores.
- **Empréstimos de Jogos:** Compartilhamento temporário de títulos da biblioteca com amigos, com controle de prazo em dias, expiração automática e devolução (`Emprestimo`).
- **Avaliações e Notas:** Publicação de reviews (nota de 1 a 5 e comentário) para itens adquiridos.
- **Troféus:** Conquistas desbloqueáveis vinculadas ao perfil do jogador.
- **Central de Notificações:** Alertas de pedidos de amizade, empréstimos recebidos/expirados e eventos do sistema.

### Personalização e Acessibilidade
- Customização visual e sonora vinculada ao perfil, salva automaticamente:
  - **6 Fontes Tipográficas:** `Arial`, `Inter`, `Montserrat`, `Space Grotesk`, `Playfair Display` e `Galactic Alphabet`.
  - **3 Paletas de Cores:** `Padrão`, `Alto Contraste` e `Noturno`.

### Portal do Desenvolvedor
- Publicação de novos itens no catálogo da loja (atualmente cadastrados como `MIDIA` não jogável; o sistema não recebe nem executa binários externos enviados por terceiros).
- Edição de preço, descrição e gerenciamento do portfólio publicado.

---

## Arquitetura e Orientação a Objetos

O projeto aplica pilares de Programação Orientada a Objetos em C++:

- **Herança e Polimorfismo:**
  - Hierarquia `Usuario` $\rightarrow$ `Jogador` e `Desenvolvedor`.
  - Hierarquia `Item` $\rightarrow$ `JogoJogavel` (com subclasses `CliqueBobo` e `MonstroBobo`) e `JogoMidia`.
  - Hierarquia de exceções customizadas em `excecoes.hpp` herdando de `ErroSistema` (`std::exception`): `ErroAutenticacao`, `ErroSaldoInsuficiente`, `ErroArmazenamentoCheio`, `ErroEmprestimoInvalido`, `ErroArquivo` e `ErroEntradaInvalida`.
- **Padrão Factory:** Classe `FabricaJogos` responsável por instanciar dinamicamente os jogos jogáveis registrados no sistema.
- **Composição e Associação:** Composição 1:1 entre `Usuario` e `Tema`/`Configuracoes`; agregação de `Item`, `Emprestimo`, `PedidoAmizade`, `Notificacao` e `Trofeu` no contexto do `Jogador`.
- **Separação de Camadas:** Desacoplamento entre regras de negócio (`usuario`, `loja`, `item`, `social`), persistência (`Repositorio`), execução automatizada (`ExecutorHeadless`) e apresentação (`menus`, `interfaceGrafica`).

---

## Tecnologias e Dependências

- **Linguagem:** C++17 (`-std=c++17`)
- **Build System:** GNU Make (`Makefile`)
- **Biblioteca Gráfica:** SFML 3.1.0
- **Automação de Dependência:** CMake e Git (invocados automaticamente pelo `Makefile` apenas caso a SFML 3.1.0 não seja encontrada localmente)

> **Nota:** O fluxo oficial de compilação é via `Makefile`. Instalações locais pré-compiladas da SFML são buscadas automaticamente em `libs/SFML` (Windows) ou `libs/SFML-linux` (Linux/WSL).

---

## Estrutura do Repositório

```text
.
├── Makefile                    # Automação de build, download da SFML e execução
├── main.cpp                    # Ponto de entrada e seleção de modo (GUI / Terminal / Headless)
├── include/                    # Arquivos de cabeçalho (.hpp)
│   ├── item/                   # Item, JogoJogavel, JogoMidia, FabricaJogos, CliqueBobo, MonstroBobo
│   ├── loja/                   # Loja, Biblioteca, Cartao
│   ├── menus/                  # Menus de terminal e InterfaceGrafica (SFML)
│   ├── persistencia/           # Repositorio, ExecutorHeadless e Excecoes
│   ├── social/                 # PedidoAmizade, Emprestimo, Avaliacao, Trofeu, Notificacao
│   └── usuario/                # Usuario, Jogador, Desenvolvedor, Tema, Configuracoes
├── src/                        # Implementações (.cpp) espelhando a estrutura de include/
├── assets/                     # Fontes (.ttf) e recursos gráficos
├── arquivosInformacoes/        # Base de dados persistente (.txt e backups .bak)
├── documents/                  # Diagrama de classes UML e capturas de tela
├── exemplos/
│   └── entrada_exemplo.txt     # Script de comandos de exemplo para o modo headless
├── libs/                       # Instalações locais opcionais da SFML 3.1.0
└── build/                      # Objetos compilados (.o) separados por sistema operacional.
```
---

## Compilar e executar

Execute os comandos a partir da raiz do repositório. Na primeira compilação, se não houver SFML local, o Makefile baixa a versão 3.1.0; é necessário ter Git, CMake e acesso à internet.

### Windows (MSYS2/MinGW)

Tenha `g++`, `mingw32-make`, Git e CMake disponíveis no terminal MinGW:

```bash
mingw32-make clean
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

Caso o usuário não tenha acesso ao comando de administrador (sudo), poderá ir por outro caminho (mais difícil):

```bash
*caso algo já tenha sido executado (ou por garantia)*
1. rm -rf libs/SFML-linux
2. make clean

*baixa e extrai o CMAKE portatil para o linux em /tmp*
3. curl -L https://github.com/Kitware/CMake/releases/download/v3.31.6/cmake-3.31.6-linux-x86_64.tar.gz -o /tmp/cmake.tar.gz
4. mkdir -p /tmp/cmake
5. tar -xzf /tmp/cmake.tar.gz -C /tmp/cmake --strip-components=1

*baixa e extrai o HarfBuzz sem sudo*
6. mkdir -p /tmp/debs /tmp/sysroot
7. cd /tmp/debs
8. apt-get download libharfbuzz-dev libharfbuzz0b
9. for f in *.deb; do dpkg-deb -x "$f" /tmp/sysroot; done

*ir a pasta do projeto*
10. cd /home/alunos/Documentos/team9/20262-team-9 (diretorio do projeto no seu computador!)

*compila a SFML e o projeto*
11. CMAKE_PREFIX_PATH=/tmp/sysroot/usr CMAKE=/tmp/cmake/bin/cmake make -j4
```

Depois compile e execute:

```bash
make -j4 (caso tenha executado o comando 11 pelo caminho sem sudo, essa linha não é necessária)
make run
```

No WSL, a interface gráfica requer WSLg ou um servidor gráfico X configurado. Os modos de terminal e headless não dependem da abertura de uma janela.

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
Para cadastrar um item nesse modo, o tipo permitido atualmente é `MIDIA`, que representa conteúdo não jogável.

`make clean` não remove os dados em `arquivosInformacoes/`, instalações locais em `libs/SFML` ou `libs/SFML-linux`, nem a antiga pasta `build-wsl`.

---

## Modo Headless (Comandos de Automação)

O parser do `ExecutorHeadless` suporta comandos como:
- `CADASTRAR_JOGADOR`, `CADASTRAR_DEV`, `LOGIN`, `LOGOUT`
- `PUBLICAR_ITEM` *(tipo suportado: `MIDIA`)*, `LISTAR_LOJA`, `BUSCAR_ITEM`, `FILTRAR_GENERO`
- `ADICIONAR_SALDO`, `RESGATAR_CARTAO`, `COMPRAR_ITEM`, `AVALIAR_ITEM`
- `INSTALAR_ITEM`, `DESINSTALAR_ITEM`, `LISTAR_BIBLIOTECA`
- `ENVIAR_AMIZADE`, `ACEITAR_AMIZADE`, `EMPRESTAR_ITEM`, `DEVOLVER_ITEM`
- `LISTAR_TROFEUS`, `LISTAR_NOTIFICACOES`, `ALTERAR_TEMA`

---

## Dados do aplicativo

Os dados são mantidos em arquivos de texto dentro de `arquivosInformacoes/` (`usuarios.txt`, `jogadores.txt`, `jogos.txt`, `emprestimos.txt` e `personalizacao.txt`). Ao salvar alterações, o sistema conserva a versão anterior de cada arquivo como `.bak`, substituindo esse backup no próximo salvamento.

---

## Diagrama de classes

<p align="center">
  <img src="documents/diagrama_de_classe.jpeg" alt="Diagrama de classes UML do projeto" width="800"/>
</p>

---

## Sobre o trabalho

Projeto desenvolvido pela **Equipe 9** para a disciplina **INF 112 — Programação 2** (Universidade Federal de Viçosa).

<table>
  <tr>
    <td align="center">
      <a href="https://github.com/AnthonyRodgs">
        <img src="https://github.com/AnthonyRodgs.png" width="100px;" alt="Foto de Anthony"/><br />
        <sub><b>Anthony</b></sub>
      </a>
    </td>
    <td align="center">
      <a href="https://github.com/apple-gold">
        <img src="https://github.com/apple-gold.png" width="100px;" alt="Foto de Davi"/><br />
        <sub><b>Davi</b></sub>
      </a>
    </td>
    <td align="center">
      <a href="https://github.com/joaosdias">
        <img src="https://github.com/joaosdias.png" width="100px;" alt="Foto de Joao"/><br />
        <sub><b>Joao</b></sub>
      </a>
    </td>
    <td align="center">
      <a href="https://github.com/lucas2007200">
        <img src="https://github.com/lucas2007200.png" width="100px;" alt="Foto de Lucas"/><br />
        <sub><b>Lucas</b></sub>
      </a>
    </td>
    <td align="center">
      <a href="https://github.com/mvinil7007">
        <img src="https://github.com/mvinil7007.png" width="100px;" alt="Foto de Vinicius"/><br />
        <sub><b>Vinicius</b></sub>
      </a>
    </td>
  </tr>
</table>