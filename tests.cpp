#include "sopa.hpp"
#include <iostream>
#include <stdexcept>

int checks = 0;
void verificar(bool condicao, const char* caso) {
    checks++;
    if (!condicao) throw std::runtime_error(caso);
}
int main() {
    using sopa::Resultado;
    verificar(sopa::banco.size() == 30, "banco de 30 palavras");
    verificar(std::set<std::string>(sopa::banco.begin(), sopa::banco.end()).size() == 30, "banco sem duplicatas");
    for (const auto& palavra : sopa::banco) verificar(sopa::podeFormar(palavra), "todas as palavras podem ser formadas");
    verificar(sopa::normalizar("  agua \t") == "AGUA", "espacos e caixa");
    sopa::Partida jogo;
    verificar(jogo.tentar("agua") == Resultado::acerto, "primeiro acerto");
    verificar(jogo.tentar("AGUA") == Resultado::repetida && jogo.erros() == 0, "repeticao nao conta erro");
    verificar(jogo.tentar("123") == Resultado::erro, "numeros invalidos");
    verificar(jogo.tentar(std::string(10000, 'A')) == Resultado::erro, "entrada longa sem overflow");
    verificar(jogo.tentar("A GUA") == Resultado::erro, "espaco interno invalido");
    verificar(jogo.tentar("ZZZ") == Resultado::erro, "palavra fora do banco");
    verificar(jogo.tentar("XYZ") == Resultado::erro && jogo.terminou(), "cinco erros encerram");
    verificar(jogo.tentar("LEITE") == Resultado::terminou, "fim impede novos acertos");
    sopa::Partida completa;
    for (const auto& palavra : sopa::banco) verificar(completa.tentar(palavra) == Resultado::acerto, "cada palavra aceita uma vez");
    verificar(completa.terminou() && completa.erros() == 0, "vitoria em 30 acertos");
    sopa::Partida vazia;
    verificar(vazia.tentar("   ") == Resultado::encerrada && vazia.erros() == 0, "Enter encerra sem erro");
    sopa::Partida sair;
    verificar(sair.tentar("sair") == Resultado::encerrada, "comando sair");
    std::cout << checks << " verificacoes aprovadas.\n";
}
