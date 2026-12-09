# Biblioteca - Sistema de Gerenciamento de Biblioteca

## Nome dos integrantes do grupo
- Gustavo de Assis Coutinho
- Tiago Vieira da Silva

## Visão Geral
Este projeto é um sistema de gerenciamento de biblioteca em C desenvolvido para a disciplina Programação de Computadores I. Ele permite cadastrar, listar, buscar, remover, gerar relatórios e salvar/carregar livros utilizando um vetor dinâmico (`malloc`/`realloc`), arquivos de texto (`livros.txt`) e arquivos binários (`livros.dat`).

## Estrutura de Pastas
```text
biblioteca/
├─ 📂 include          # cabeçalhos (.h)
│   ├─ utils.h
│   ├─ livro.h
│   ├─ vetor.h
│   └─ arquivo.h
├─ 📂 src              # implementação (.c)
│   ├─ utils.c
│   ├─ livro.c
│   ├─ vetor.c
│   ├─ arquivo.c
│   └─ main.c
├─ 📂 obj               # objetos e dependências gerados pelo Makefile (não versionado)
├─ 📄 Makefile          # script de compilação
├─ 📄 livros.txt         # arquivo de teste com 5 livros
└─ 📄 README.md          # este documento
```

## Requisitos
- **Compilador GCC** (ex.: MinGW-w64 no Windows ou GCC no Linux)
- **Make** (ou `mingw32-make` no Windows)

## Compilação
Abra um terminal na pasta raiz do projeto e execute:
```bash
make            # ou "mingw32-make" se estiver usando MinGW
```
O comando acima:
1. Cria a pasta `obj/`.
2. Compila cada arquivo `.c` em objetos (`*.o`) e arquivos de dependência (`*.d`).
3. Liga os objetos e gera o executável `biblioteca` (ou `biblioteca.exe` conforme o alvo configurado).

Você também pode compilar e executar direto com `make run`, limpar os artefatos com `make clean` ou compilar manualmente sem o `make`:
```bash
gcc -Wall -Wextra -std=c11 -Iinclude src/*.c -o biblioteca
```

## Execução
No Linux:
```bash
./biblioteca
```
No Windows (PowerShell ou CMD):
```powershell
.\biblioteca.exe
```
Ao iniciar, o programa tenta carregar os livros existentes em `livros.txt` (se o arquivo ainda não existir, inicia com o acervo vazio). Em seguida apresenta o menu:
```text
Sistema de Gerenciamento de Biblioteca
1. Cadastrar livro
2. Listar livros
3. Buscar livros
4. Remover livro por ID
5. Salvar dados em arquivo texto (livros.txt)
6. Salvar dados em arquivo binario (livros.dat)
7. Carregar dados de arquivo
8. Gerar relatorios
9. Sair
Escolha uma opcao:
```
Siga as instruções na tela. O programa aceita entradas **com espaços** para título, autor e categoria e valida entradas numéricas (ID e ano) para evitar caracteres inválidos.

## Funcionalidades Implementadas
- **Cadastro** com validação de entrada numérica (ID e ano) e verificação de ID duplicado.
- **Listagem** com ordenação por título ou por ano (cópia temporária para não alterar a ordem original).
- **Busca** por título, autor ou categoria (aceita correspondência parcial sem diferenciar maiúsculas/minúsculas).
- **Remoção** por ID (com validação numérica), reorganizando o vetor para evitar “buracos”.
- **Persistência** em arquivo texto (`livros.txt`) e arquivo binário (`livros.dat`), com opção de carregar de qualquer um dos formatos.
- **Relatórios** sobre o acervo por meio de `vetor_relatorio`.
- **Makefile** com compilação incremental, rastreamento de headers (`.h`) e alvos `all`, `run` e `clean`.

## Arquivo de Teste (`livros.txt`)
O repositório já contém um arquivo de exemplo com 5 registros:
```text
1|O Senhor dos Anéis|J.R.R. Tolkien|1954|Fantasia
2|Dom Quixote|Miguel de Cervantes|1605|Clássico
3|1984|George Orwell|1949|Distopia
4|A Culpa é das Estrelas|John Green|2012|Romance
5|Clean Code|Robert C. Martin|2008|Programação
```
Ele será lido automaticamente na inicialização caso esteja presente no diretório de execução.