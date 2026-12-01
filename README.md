# Sopa de Letrinhas

Jogo acadêmico de anagramas em C++: encontre 30 palavras usando as letras de um quadro embaralhado. Cada palavra vale um acerto; cinco erros encerram a partida. Pressionar Enter ou digitar sair encerra antes do final, com opção de consultar o banco de palavras.

## Origem e créditos

Revisão do trabalho em equipe [ProjetoIntII/Sopa-De-Letrinhas](https://github.com/ProjetoIntII/Sopa-De-Letrinhas), versão `b3f4345190ed33aad1f03ca51a309ebde794924a`, desenvolvido em 2021. Integrantes registrados no trabalho original: **Artur Henrique Pagno, Carlos Eduardo Fontes Camacho, Cesar Augusto Camote Inocencio, Patrick Pimentel Correa Leite, Felipe de Moura Tayar e Joao Victor Moreira Vidal**. Atividade orientada pelas monitoras Giulia e Anita.

Esta revisão é mantida por Carlos para o portfólio, com as correções descritas abaixo. A autoria acadêmica coletiva é preservada. O arquivo original permanece em `legacy/` como referência; não participa da compilação atual. Não foi adicionada uma nova licença.

## Regras

1. Digite palavras do banco com as letras disponíveis. Maiúsculas/minúsculas e espaços nas extremidades são normalizados.
2. São aceitas somente letras de A a Z, sem acentos, números ou espaços internos.
3. Uma palavra já encontrada não soma ponto nem erro.
4. Palavras inválidas ou fora do banco contam como erro.
5. A partida termina em 30 acertos, cinco erros, Enter, sair ou encerramento da entrada.

As letras são embaralhadas a cada execução. O banco é fixo; este jogo não consulta um dicionário completo da língua portuguesa. A quantidade disponível de cada letra é respeitada.

## Tecnologias e organização

C++17 e biblioteca padrão, sem dependências externas. Usa string, vector, set, array, geração pseudoaleatória e separação entre regras e terminal.

| Arquivo | Responsabilidade |
| --- | --- |
| sopa.hpp | Banco, normalização, validação e estado da partida |
| main.cpp | Regras apresentadas, quadro, entrada e resultado |
| tests.cpp | Regressões das regras e consistência do banco |
| CMakeLists.txt | Compilação e registro do teste |
| legacy/ | Implementação acadêmica original para referência |

## Compilar e executar

Requer um compilador C++17 e, para o fluxo recomendado, CMake 3.16 ou superior. No Windows, use MSVC com ferramentas C++ instaladas ou MinGW; no Linux, GCC/Clang.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Execute `build/sopa` no Linux ou `build/Debug/sopa.exe` no gerador padrão do Visual Studio. Em um gerador de configuração única no Windows, o executável pode ficar em `build/sopa.exe`.

Também é possível usar GCC diretamente:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o sopa
g++ -std=c++17 -Wall -Wextra -pedantic tests.cpp -o sopa_tests
./sopa_tests
./sopa
```

No VS Code, abra a pasta com um compilador C++ configurado; a extensão CMake Tools pode utilizar o CMakeLists.txt.

## Correções desta revisão

- Strings e contêineres substituem os vetores de caracteres usados sem inicialização e a leitura sem limite.
- A detecção de palavra repetida é independente de tentativas anteriores.
- Enter funciona como saída real; a versão anterior lia palavras com o operador de extração e não capturava uma linha vazia.
- A validação rejeita entradas não alfabéticas e verifica a quantidade das letras.
- A letra V foi incluída no quadro: LEVA e OVO existiam no banco original, mas não podiam ser formadas com o quadro apresentado.
- O banco inteiro é validado pelas verificações; o placar permanece visível entre tentativas.
- Foram removidas as dependências de funções exclusivas do compilador Microsoft e do comportamento indefinido de fflush(stdin).

## Verificação e limites

As verificações incluem banco sem duplicatas, possibilidade de formar cada palavra, acertos repetidos, entradas inválidas/longas, limite de erros, vitória, Enter e comando sair. O workflow do GitHub compila os dois executáveis e executa os testes e uma saída de terminal.

A compilação C++17, os testes das regras e a saída por Enter foram aprovados no [workflow do GitHub](https://github.com/kahfontess/sopa-de-letrinhas/actions/runs/46573551157). Nesta máquina não foi encontrado um compilador C++ disponível no PATH; a validação compilada foi executada no ambiente Linux do GitHub. A consistência das letras também foi conferida separadamente.

Não há interface web, persistência, multiplayer, ranking ou busca em dicionário externo. O código em legacy exige o ambiente antigo e é preservado apenas como documentação histórica.
