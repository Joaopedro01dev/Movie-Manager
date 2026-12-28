#include "library.hpp"
#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <algorithm>

bool converterInteiro(const std::string& texto, int& numero){
    try{
        size_t posicao = 0;
        int valor = std::stoi(texto, &posicao);

        if(texto.find_first_not_of(" \r", posicao) != std::string::npos) return false;

        numero = valor;
        return true;
    }
    catch(const std::exception&){
        return false;
    }
}

bool campoValido(const std::string& texto){
    return texto.find('|') == std::string::npos;
}

std::string removerAspas(const std::string& texto){
    if(texto.size() >= 2 && texto.front() == '"' && texto.back() == '"'){
        return texto.substr(1, texto.size() - 2);
    }
    return texto;
}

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

        std::string campos[4];
        bool completa = true;

        for(int i = 3; i >= 0; i--){
            size_t separador = linha.rfind('|');
            if(separador == std::string::npos){
                completa = false;
                break;
            }
            campos[i] = linha.substr(separador + 1);
            linha.erase(separador);
        }

        int ano, rating;
        if(completa && converterInteiro(campos[2], ano) && converterInteiro(campos[3], rating)){
            filmes.push_back(Movie(linha, campos[0], campos[1], ano, rating));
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
            std::string novoTitulo, novoCaminho, novoGenero, entrada;
            int novoAno = f.getAno();

            std::cout << "Titulo atual: " << f.getTitulo() << ". Digite o novo titulo ou pressione Enter para manter: ";
            std::getline(std::cin, novoTitulo);

            std::cout << "Caminho atual: " << f.getCaminho() << ". Digite o novo caminho ou pressione Enter para manter: ";
            while(std::getline(std::cin, novoCaminho) && !campoValido(novoCaminho)){
                std::cout << "O caminho nao pode conter '|'. Digite novamente: ";
            }

            std::cout << "Genero atual: " << f.getGenero() << ". Digite o novo genero ou pressione Enter para manter: ";
            while(std::getline(std::cin, novoGenero) && !campoValido(novoGenero)){
                std::cout << "O genero nao pode conter '|'. Digite novamente: ";
            }

            std::cout << "Ano atual: " << f.getAno() << ". Digite o novo ano ou pressione Enter para manter: ";
            while(std::getline(std::cin, entrada) && !entrada.empty()){
                if(converterInteiro(entrada, novoAno) && novoAno > 0) break;

                novoAno = f.getAno();
                std::cout << "Ano invalido! Digite novamente ou pressione Enter para manter: ";
            }

            if(!std::cin) return;

            novoCaminho = removerAspas(novoCaminho);
            if(!novoTitulo.empty()) f.setTitulo(novoTitulo);
            if(!novoCaminho.empty()) f.setCaminho(novoCaminho);
            if(!novoGenero.empty()) f.setGenero(novoGenero);
            f.setAno(novoAno);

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
            std::string entrada;
            int nota;

            std::getline(std::cin, entrada);
            if(!converterInteiro(entrada, nota)){
                std::cout << "Entrada invalida! Digite um numero.\n";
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

            return;
        }
    }

    std::cout << "Filme nao encontrado!\n";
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
    int numero = 0;

    if(criterio != "genero" && criterio != "ano" && criterio != "avaliacao"){
        std::cout << "Criterio invalido! Use genero, ano ou avaliacao.\n";
        return;
    }

    if(criterio != "genero" && !converterInteiro(valorBusca, numero)){
        std::cout << "Erro: O valor de busca para ano ou avaliacao deve ser numerico!\n";
        return;
    }

    for(const auto& f : filmes){
        bool bateuFiltro = false;

        if(criterio == "genero"){
            bateuFiltro = (f.getGenero() == valorBusca);
        }
        else if(criterio == "ano"){
            bateuFiltro = (f.getAno() == numero);
        }
        else{
            bateuFiltro = (f.getRating() == numero);
        }

        if(bateuFiltro) encontrados.push_back(f);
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
            
            std::string caminho = removerAspas(f.getCaminho());
            std::ifstream teste(caminho);
            if (!teste.good()) {
                std::cout << "Erro: Arquivo nao encontrado no caminho: " << f.getCaminho() << "\n";
                return;
            }
            teste.close();

            std::string comando;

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