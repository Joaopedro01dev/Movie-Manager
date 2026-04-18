#pragma once
#include <string>
#include <stdexcept>

class Movie{
private:
    std::string titulo;
    std::string caminho;
    std::string genero;
    int ano;
    int rating;

public:
    Movie(std::string t, std::string c, std::string g, int a, int r = 0);

    std::string getTitulo() const {return titulo;}
    std::string getCaminho() const {return caminho;}
    std::string getGenero() const {return genero;}
    int getAno() const {return ano;}
    int getRating() const {return rating;}

    void setGenero(const std::string& g){genero = g;}
    void setAno(int a){ano = a;}
    void setCaminho(const std::string& c){caminho = c;}
    void setTitulo(const std::string& t){titulo = t;}
    void setRating(int r){
        if(r >= 1 && r <= 5){
            rating = r;
        }
        else{
            throw std::invalid_argument("A nota deve estar entre 1 e 5.");
        }
    }

    std::string paraLinhaArquivo() const;
};