#pragma once

#include "movie.hpp"
#include <string>
#include <vector>

class Library{
private:
    std::vector<Movie> filmes;
    const std::string nomeDoArquivo = "movies.txt";

    void carregarDoArquivo();
    void salvarTodosNoArquivo();

public:
    Library();

    void adicionarFilme(const Movie& novoFilme);
    void atualizarInformacoes(const std::string& titulo);
    void avaliarFilme(const std::string& titulo);
    void listarFilmes() const;
    void filtrarFilmes(const std::string& criterio, const std::string& valorBusca);
    void reproduzirFilme(std::string& titulo) const;
    void removerFilme(std::string& titulo);
};