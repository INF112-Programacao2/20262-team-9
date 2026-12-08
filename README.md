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
- [Compilação e Execução](#compilação-e-execução)
- [Modo Headless (Comandos de Automação)](#modo-headless-comandos-de-automação)
- [Persistência de Dados e Backups](#persistência-de-dados-e-backups)
- [Diagrama de Classes](#diagrama-de-classes)
- [Equipe](#equipe)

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
- Recuperação de conta e alteração de dados cadastrais (nome, senha e e-mail).

### Loja Digital e Economia
- Catálogo unificado de **Jogos Jogáveis** e **Mídias** (DLCs, trilhas sonoras, expansões).
- Busca por título e filtragem avançada por categoria/gênero e faixa de preço.
- Sistema de recomendações personalizadas baseadas no histórico e gênero favorito do jogador.
- Carteira digital com adição de fundos e resgate de **Cartões Pré-Pagos** (validação de código de 16 dígitos).

### Biblioteca, Armazenamento e Jogos Integrados
- Gerenciamento de instalação e desinstalação de títulos adquiridos.
- Controle de capacidade de disco do console (**500 GB** padrão), impedindo instalações quando o espaço livre é insuficiente (`ErroArmazenamentoCheio`).
- **Minigames Jogáveis Nativos** (instanciados via `FabricaJogos` e funcionais tanto no terminal quanto na janela SFML):
  - **Clique Bobo:** Jogo incremental (*clicker*) com sistema de pontuação, upgrades de multiplicador, cliques automáticos e persistência de recorde.
  - **Monstro Bobo:** Batalha por turnos contra chefe com gerenciamento de vida, ataques físicos, habilidades de cura e redução de ataque inimigo.

### Ecossistema Social
- **Amizades:** Envio, aceitação, recusa e remoção de solicitações de amizade entre jogadores.
- **Empréstimos de Jogos:** Compartilhamento temporário de títulos da biblioteca com amigos, com controle de prazo em dias, expiração automática e devolução (`Emprestimo`).
- **Avaliações e Notas:** Publicação de reviews (nota de 1 a 5 e comentário) para itens adquiridos.
- **Troféus:** Conquistas desbloqueáveis vinculadas ao perfil do jogador.
- **Central de Notificações:** Alertas de pedidos de amizade, empréstimos recebidos/expirados e eventos do sistema.

### Personalização e Acessibilidade
- Customização visual e sonora vinculada ao perfil (`Tema` e `Configuracoes`), salva automaticamente:
  - **6 Fontes Tipográficas:** `Arial`, `Inter`, `Montserrat`, `Space Grotesk`, `Playfair Display` e `Galactic Alphabet`.
  - **3 Paletas de Cores:** `Padrão`, `Alto Contraste` e `Noturno`.
  - **4 Perfis de Áudio de Interface:** `Padrão`, `Suave`, `Arcade` e `Mudo`.

### Portal do Desenvolvedor
- Publicação de novos itens no catálogo da loja (atualmente cadastrados como `MIDIA` não jogável; o sistema não recebe nem executa binários externos enviados por terceiros).
- Edição de preço, descrição e gerenciamento do portfólio publicado.
- Consulta de estatísticas de vendas e avaliações recebidas pelos seus títulos.

---

## Arquitetura e Orientação a Objetos

O projeto aplica pilares de Programação Orientada a Objetos em C++17:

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
└── build/                      # Objetos compilados (.o) separados por sistema operacional