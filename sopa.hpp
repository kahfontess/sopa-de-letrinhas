#pragma once
#include <algorithm>
#include <array>
#include <cctype>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace sopa {
inline const std::string letras = "AGUAMRGOTCCJOLEIESSUQNAUV";
inline const std::vector<std::string> banco = {
    "AGUA", "AMARGO", "ARCO", "ARO", "ATA", "CARO", "CIRCO", "COR", "JOGO", "LEITE",
    "LETRA", "LEVA", "LUA", "MACA", "MALA", "MESA", "META", "MIRA", "MISSA", "OVO",
    "RUA", "QUEIJO", "QUIMONO", "SINETA", "SINO", "SOLETRA", "SONECA", "SUINO", "SUMO", "TACO"
};
inline std::string normalizar(std::string palavra) {
    const auto inicio = palavra.find_first_not_of(" \t\r\n");
    if (inicio == std::string::npos) return "";
    palavra = palavra.substr(inicio, palavra.find_last_not_of(" \t\r\n") - inicio + 1);
    for (char& letra : palavra) {
        if (letra >= 'a' && letra <= 'z') letra = static_cast<char>(letra - 'a' + 'A');
    }
    return palavra;
}
inline bool apenasLetras(const std::string& palavra) {
    return !palavra.empty() && std::all_of(palavra.begin(), palavra.end(), [](char c) { return c >= 'A' && c <= 'Z'; });
}
inline bool podeFormar(const std::string& palavra) {
    std::array<int, 26> disponiveis{};
    for (char c : letras) disponiveis[c - 'A']++;
    for (char c : palavra) {
        if (c < 'A' || c > 'Z' || --disponiveis[c - 'A'] < 0) return false;
    }
    return true;
}
enum class Resultado { acerto, repetida, erro, encerrada, terminou };
class Partida {
    std::set<std::string> encontradas_;
    int erros_ = 0;
    bool encerrada_ = false;
public:
    int erros() const { return erros_; }
    const std::set<std::string>& encontradas() const { return encontradas_; }
    bool terminou() const { return encerrada_ || erros_ >= 5 || encontradas_.size() == banco.size(); }
    Resultado tentar(std::string entrada) {
        if (terminou()) return Resultado::terminou;
        const std::string palavra = normalizar(entrada);
        if (palavra.empty() || palavra == "SAIR") { encerrada_ = true; return Resultado::encerrada; }
        if (encontradas_.count(palavra)) return Resultado::repetida;
        if (apenasLetras(palavra) && podeFormar(palavra)
                && std::find(banco.begin(), banco.end(), palavra) != banco.end()) {
            encontradas_.insert(palavra);
            return Resultado::acerto;
        }
        erros_++;
        return Resultado::erro;
    }
};
}
