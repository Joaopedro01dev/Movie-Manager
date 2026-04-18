#include "library.hpp"
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <algorithm>
#include <fstream>

Library::Library(){
    std::ofstream arquivo(nomeDoArquivo, std::ios::app);
    arquivo.close();

    carregarDoArquivo();
}

void Library::carregarDoArquivo(){
    std::ifstream arquivo(nomeDoArquivo);
    std::string linha;

    filmes.clear();

    while(std::getline(arquivo, linha)){
        if(linha.empty()) continue;

        std::stringstream ss(linha);
        std::string t, c, g, anoStr, ratingStr;

        std::getline(ss, t, '|');
        std::getline(ss, c, '|');
        std::getline(ss, g, '|');
        std::getline(ss, anoStr, '|');
        std::getline(ss, ratingStr, '|');

        try{
            int ano = std::stoi(anoStr);
            int rating = std::stoi(ratingStr);

            filmes.push_back(Movie(t, c, g, ano, rating));
        }
        catch(...){
            continue;
        }
    }

    arquivo.close();
}

void Library::salvarTodosNoArquivo(){
    std::ofstream arquivo(nomeDoArquivo);
    if(arquivo.is_open()){
        for(const auto& f : filmes){
            arquivo << f.paraLinhaArquivo() << std::endl;
        }
        arquivo.close();
    }
}

void Library::adicionarFilme(const Movie& novoFilme){
    filmes.push_back(novoFilme);

    std::ofstream arquivo(nomeDoArquivo, std::ios::app);
    if(arquivo.is_open()){
        arquivo << novoFilme.paraLinhaArquivo() << std::endl;
        arquivo.close();
        std::cout << "Filme adicionado com sucesso!\n";
    }
    else{
        std::cout << "Erro ao abrir o arquivo para salvar!\n";
    }
}

void Library::atualizarInformacoes(const std::string& titulo){

    for(auto& f: filmes){
        if(f.getTitulo() == titulo){
            std::string entrada;

            std::cout << "Titulo atual: " << f.getTitulo() << ". Digite o novo titulo ou pressione Enter para manter: ";
            std::getline(std::cin, entrada);
            if(!entrada.empty()){
                f.setTitulo(entrada);
            }

            std::cout << "Caminho atual: " << f.getCaminho() << ". Digite o novo caminho ou pressione Enter para manter: ";
            std::getline(std::cin, entrada);
            if(!entrada.empty()){
                f.setCaminho(entrada);
            }

            std::cout << "Genero atual: " << f.getGenero() << ". Digite o novo genero ou pressione Enter para manter: ";
            std::getline(std::cin, entrada);
            if(!entrada.empty()){
                f.setGenero(entrada);
            }

            std::cout << "Ano atual: " << f.getAno() << ". Digite o novo ano ou pressione Enter para manter: ";
            std::getline(std::cin, entrada);
            if(!entrada.empty()){
                f.setAno(std::stoi(entrada));
            }

            salvarTodosNoArquivo();
            std::cout << "Filme atualizado com sucesso!\n";
            return;
        }
    }

    std::cout << "Filme nao encontrado!\n";
}

void Library::avaliarFilme(const std::string& titulo){
    for(auto& f : filmes){
        if(f.getTitulo() == titulo){
            std::cout << "Digite uma nota de 1 a 5: ";
            int nota;
            
            if (!(std::cin >> nota)) {
                std::cout << "Entrada invalida! Digite um numero.\n";
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                return;
            }

            try{
                f.setRating(nota);
                salvarTodosNoArquivo();
                std::cout << "Filme avaliado com sucesso!\n";
            }
            catch(const std::invalid_argument& e){
                std::cout << "Erro: " << e.what() << "\n";
            }

            salvarTodosNoArquivo();
            return;
        }
    }

    std::cout << "Filme não encontrado!\n";
}

void Library::listarFilmes() const{
    if (filmes.empty()) {
        std::cout << "\nA biblioteca esta vazia. Que tal adicionar um filme primeiro?\n";
        return;
    }

    std::cout << "Lista de filmes cadastrados:\n";
    std::cout << "---------------------------------------------------\n";

    for(const auto& f : filmes){
        std::cout << f.getTitulo() << " (" << f.getAno() << ") - Genero: " << f.getGenero() << " - Avaliacao: " << f.getRating() << "/5\n";
    }
}

void Library::filtrarFilmes(const std::string& criterio, const std::string& valorBusca){
    std::vector<Movie> encontrados;

    try{
        for(const auto& f : filmes){
            bool bateuFiltro = false;

            if(criterio == "genero"){
                bateuFiltro = (f.getGenero() == valorBusca);
            }
            else if(criterio == "ano"){
                bateuFiltro = (f.getAno() == std::stoi(valorBusca));
            }
            else if(criterio == "avaliacao"){
                bateuFiltro = (f.getRating() == std::stoi(valorBusca));
            }

            if(bateuFiltro) encontrados.push_back(f);
        }
    }
    catch(...){
        std::cout << "Erro: O valor de busca para ano ou avaliacao deve ser numerico!\n";
        return;
    }

    if(encontrados.empty()){
        std::cout << "Nenhum filme atende ao filtro utilizado!\n";
    }
    else{
        std::cout << "\nFilmes encontrados:\n";
        std::cout << "---------------------------------------------------\n";

        for(const auto& f : encontrados){
            std::cout << f.getTitulo() << " (" << f.getAno() << ") - Genero: " << f.getGenero() << " - Avaliacao: " << f.getRating() << "/5\n";
        }
    }
}

void Library::reproduzirFilme(std::string& tituloBusca) const {
    for (const auto& f : filmes) {
        if (f.getTitulo() == tituloBusca) {
            
            std::ifstream teste(f.getCaminho());
            if (!teste.good()) {
                std::cout << "Erro: Arquivo nao encontrado no caminho: " << f.getCaminho() << "\n";
                return;
            }
            teste.close();

            std::string comando;
            std::string caminho = f.getCaminho();

            #ifdef _WIN32
                comando = "start \"\" \"" + caminho + "\"";
            #elif __APPLE__
                comando = "open \"" + caminho + "\"";
            #elif __linux__
                comando = "xdg-open \"" + caminho + "\"";
            #else
                std::cout << "Erro: Sistema operacional nao suportado para reproducao automatica.\n";
                return;
            #endif

            std::cout << "Abrindo: " << f.getTitulo() << "...\n";
            std::cout << "Caminho do arquivo: " << f.getCaminho() << "\n";
            system(comando.c_str());
            return;
        }
    }
    std::cout << "Filme nao encontrado!\n";
}

void Library::removerFilme(std::string& titulo){
    int tamanhoOriginal = filmes.size();

    auto it = std::remove_if(filmes.begin(), filmes.end(),
        [&titulo](const Movie& f){
            return f.getTitulo() == titulo;
        }
    );

    filmes.erase(it, filmes.end());

    int tamanhoNovo = filmes.size();
    if(tamanhoNovo < tamanhoOriginal){
        salvarTodosNoArquivo();
        std::cout << "Filme removido com sucesso!\n";
    }
    else{
        std::cout << "Filme nao encontrado para a remocao!\n";
    }
}