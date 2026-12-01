#include "sopa.hpp"
#include <iostream>
#include <random>

int main() {
    std::cout << "SOPA DE LETRINHAS\nProjeto academico — jogo de anagramas\n"
              << "Encontre 30 palavras. Cinco erros encerram a partida.\n"
              << "Use apenas letras sem acentos. Enter ou sair encerra.\n";
    std::string quadro = sopa::letras;
    std::mt19937 gerador(std::random_device{}());
    std::shuffle(quadro.begin(), quadro.end(), gerador);
    sopa::Partida partida;
    while (!partida.terminou()) {
        std::cout << "\nQUADRO\n";
        for (std::size_t i = 0; i < quadro.size(); i++) {
            std::cout << quadro[i] << ' ';
            if ((i + 1) % 5 == 0) std::cout << '\n';
        }
        std::cout << "\nAcertos: " << partida.encontradas().size() << "/30 | Erros: " << partida.erros() << "/5\n";
        for (const auto& palavra : partida.encontradas()) std::cout << palavra << ' ';
        std::cout << "\nPalavra: ";
        std::string entrada;
        if (!std::getline(std::cin, entrada)) break;
        const auto resultado = partida.tentar(entrada);
        if (resultado == sopa::Resultado::acerto) std::cout << "Boa! Palavra encontrada.\n";
        if (resultado == sopa::Resultado::repetida) std::cout << "Essa palavra ja foi encontrada; nenhum erro acrescentado.\n";
        if (resultado == sopa::Resultado::erro) std::cout << "Palavra invalida ou fora do banco.\n";
    }
    std::cout << "\nFim: " << partida.encontradas().size() << " acertos, " << partida.erros() << " erros.\n";
    if (partida.encontradas().size() == sopa::banco.size()) std::cout << "Parabens! Voce completou o banco.\n";
    std::cout << "Ver banco de palavras? [s/N]: ";
    std::string resposta;
    if (std::getline(std::cin, resposta) && sopa::normalizar(resposta) == "S") {
        for (const auto& palavra : sopa::banco) std::cout << palavra << ' ';
        std::cout << '\n';
    }
}
