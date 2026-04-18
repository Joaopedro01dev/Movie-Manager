#include "movie.hpp"
#include <string>

Movie::Movie(std::string t, std::string c, std::string g, int a, int r) : titulo(t), caminho(c), genero(g), ano(a), rating(r){

}

std::string Movie::paraLinhaArquivo() const{
    return titulo + "|" + caminho + "|" + genero + "|" + std::to_string(ano) + "|" + std::to_string(rating);
}