# Relatório de Análise Estática (`cppcheck`)

Comando executado:

    cppcheck --enable=warning,style,performance,portability --std=c11 --inline-suppr --suppress=missingIncludeSystem src tests 2> docs/cppcheck_bruto.txt

## Resumo dos Apontamentos

| Arquivo / Linha | Severidade | Descrição | Ação Tomada |
| :--- | :---: | :--- | :--- |
| `src/basicos/*.c` e `src/avancados/*.c` | — | Nenhum erro ou aviso encontrado nos seis algoritmos. | Nenhuma alteração necessária. |
| `tests/test_basic.c:11` | `warning` | `Possible null pointer dereference: v` no caso de teste vazio (`n = 0`, onde `v == NULL`). | **Corrigido:** adicionada verificação explícita `if (v == NULL \|\| n <= 0)` em `somaVetor` e `verifica`. |
| `src/bench.c:69` | `style` | `Parameter 'tamanhos_todos' / 'funcoes' can be declared as const array [constParameter]`. | **Corrigido:** vetores auxiliares declarados como `const` na reescrita do benchmark. |
| `src/main.c:29` | `style` | `Parameter 'argv' can be declared as const array [constParameter]`. | **Mantido:** a assinatura `int main(int argc, char *argv[])` segue o padrão oficial da norma ISO C11. |

## Compilação (`gcc`)

Todo o projeto compila com zero avisos sob as flags `-std=c11 -O2 -Wall -Wextra -Werror`.
