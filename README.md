# clings

Um curso de C por exercícios, no estilo [rustlings](https://github.com/rust-lang/rustlings):
53 programas pequenos, quebrados ou incompletos, para você consertar. Começa no
"Olá, mundo" e termina com você escrevendo um interpretador de uma mini linguagem.

Cada exercício traz uma **mini-lição** no topo do arquivo, uma **tarefa** e
**testes** (`assert`) que dizem se você acertou. Um exercício só usa o que os
anteriores ensinaram.

O conteúdo completo, exercício por exercício, está em [CONTEUDO.md](CONTEUDO.md).

## Instalação

Você precisa de `git`, `gcc` e `bash`.

- **Linux (Debian/Ubuntu):** `sudo apt install git gcc`
- **Windows:** instale o [WSL](https://learn.microsoft.com/windows/wsl/install) e siga as instruções de Linux dentro dele.
- **macOS:** o `gcc` que vem com o sistema é, na verdade, o clang. O curso foi
  testado só com o gcc de verdade no Linux; no macOS alguns exercícios podem
  mostrar mensagens diferentes das descritas nas lições.

Depois, baixe o curso:

```sh
git clone https://github.com/ruben-acevedo/clings.git
cd clings
```

## Como usar

```sh
./clings.sh          # compila e roda o exercício atual, mostrando o que falta
./clings.sh dica     # mostra as dicas do exercício atual
./clings.sh lista    # mostra seu progresso
```

O ciclo é sempre o mesmo:

1. Rode `./clings.sh`. Ele mostra qual é o exercício atual e o erro.
2. Abra o arquivo em `exercicios/`, **leia a lição** e faça a tarefa.
3. Rode de novo. Repita até aparecer "Compila e passa!".
4. Apague a primeira linha do arquivo (`// EU AINDA NAO TERMINEI`) para avançar.

Não altere os `assert` nem a função `main` (a não ser que a tarefa peça): eles
são o teste.

## Como ler os erros

- **Erro de compilação** (`arquivo.c:18:5: error: ...`): o gcc diz arquivo,
  linha e coluna. Conserte sempre o **primeiro** erro; os outros costumam ser
  consequência dele. Os exercícios compilam com todos os avisos ligados e
  tratados como erro: em C, aviso do compilador quase sempre é bug.
- **`Assertion ... failed`**: compilou, mas o resultado está errado. A mensagem
  mostra a linha do teste que falhou.
- **`AddressSanitizer` / `LeakSanitizer` / `runtime error`**: seu programa
  mexeu em memória que não devia, esqueceu um `free` ou fez uma conta
  inválida. Procure no relatório a primeira linha que cita o seu arquivo: é
  onde aconteceu. Em C esses bugs costumam passar em silêncio; aqui os
  detectores estão sempre ligados para você aprender a não cometê-los.

Travou? Use `./clings.sh dica`. Ainda travado? Coloque `printf` no código para
ver os valores. Em último caso, há uma solução de cada exercício em
`gabarito/`. Mas tente de verdade antes: é quebrando a cabeça que se aprende.
Depois de passar, vale comparar sua solução com a do gabarito.

## Roteiro

| Módulo | Exercícios | Assunto |
|---|---|---|
| 1 | 01 a 11 | Fundamentos |
| 2 | 12 a 20 | Ponteiros, arrays e strings |
| 3 | 21 a 25 | Tipos compostos |
| 4 | 26 a 32 | Memória dinâmica |
| 5 | 33 a 37 | Funções avançadas e pré-processador |
| 6 | 38 a 42 | Erros e arquivos |
| 7 | 43 e 44 | Organização de código |
| 8 | 45 a 53 | Estruturas de dados e projeto final |

O detalhe de cada exercício está em [CONTEUDO.md](CONTEUDO.md).

Os módulos 1 a 4 são a base: vá com calma, principalmente em ponteiros (12 a
16) e memória (26 a 32). É ali que C deixa de ser "só mais uma linguagem". Do
45 em diante os exercícios são maiores: você constrói, do zero, as peças de
que programas grandes são feitos.

## Para quem mantém o curso

- Um exercício é um arquivo `exercicios/NN_nome.c`, ou uma pasta
  `exercicios/NN_nome/` cujos `.c` são compilados juntos. A ordem é a alfabética.
- As dicas são as linhas que começam com `// DICA: `.
- Todo exercício tem a solução, com o mesmo nome, em `gabarito/`.
- `./clings.sh verifica` confere que todo gabarito passa e que todo exercício
  começa falhando. Rode depois de qualquer mudança.
