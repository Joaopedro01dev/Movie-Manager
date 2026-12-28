#include <iostream>
#include <string>
#include "library.hpp"
using namespace std;

void menu(){
    cout << "==========================================\n";
    cout << "        Plataforma de Videos Local\n";
    cout << "==========================================\n";
    cout << "1. Adicionar novo filme\n";
    cout << "2. Atualizar informacoes de um filme\n";
    cout << "3. Avaliar um filme\n";
    cout << "4. Listar todos os filmes\n";
    cout << "5. Filtrar filmes\n";
    cout << "6. Reproduzir um filme\n";
    cout << "7. Remover um filme\n";
    cout << "8. Sair\n";
    cout << "Escolha uma opcao: ";
}

string lerCampo(const string& mensagem, bool permiteBarra){
    string texto;

    cout << mensagem;
    while(getline(cin, texto)){
        if(!texto.empty() && (permiteBarra || campoValido(texto))) break;

        if(texto.empty()) cout << "O campo nao pode ficar vazio. Digite novamente: ";
        else cout << "O campo nao pode conter '|'. Digite novamente: ";
    }
    return texto;
}

int main(){
    Library biblioteca;
    int opcao = 0;

    while(opcao != 8){
        menu();

        string entrada;
        if(!getline(cin, entrada)){
            cout << "\n";
            break;
        }

        if(!converterInteiro(entrada, opcao)){
            cout << "Opcao invalida! Digite um numero entre 1 e 8!\n";
            continue;
        }

        switch(opcao){
            case 1: {
                string t = lerCampo("Digite o nome do filme: ", true);
                string c = removerAspas(lerCampo("Digite o caminho do arquivo de video: ", false));
                string g = lerCampo("Digite o genero do filme: ", false);
                string ano;
                int a = 0;

                cout << "Digite o ano de lancamento: ";
                while(getline(cin, ano) && (!converterInteiro(ano, a) || a <= 0)){
                    cout << "Ano invalido! Digite novamente: ";
                }

                if(!cin) break;

                biblioteca.adicionarFilme(Movie(t, c, g, a));
                break;
            }
            
            case 2: {
                string t;
                cout << "Digite o nome do filme a ser atualizado: ";
                getline(cin , t);
                biblioteca.atualizarInformacoes(t);
                break;
            }

            case 3: {
                string t;
                cout << "Digite o nome do filme que deseja avaliar: ";
                getline(cin, t);
                biblioteca.avaliarFilme(t);
                break;
            }

            case 4: {
                biblioteca.listarFilmes();
                break;
            }

            case 5: {
                string ctr, valor;
                cout << "Digite o criterio de filtragem (genero, ano, avaliacao): ";
                getline(cin, ctr);
                cout << "Digite o valor para filtrar: ";
                getline(cin, valor);

                biblioteca.filtrarFilmes(ctr, valor);
                break;
            }

            case 6: {
                string t;
                cout << "Digite o nome do filme que deseja assistir: ";
                getline(cin, t);
                biblioteca.reproduzirFilme(t);
                break;
            }

            case 7: {
                string t;
                cout << "Digite o nome do filme que deseja remover: ";
                getline(cin, t);
                biblioteca.removerFilme(t);
                break;
            }

            case 8: {
                cout << "Obrigado por usar o nosso sistema! Ate logo!\n";
                break;
            }

            default:
                cout << "Digite uma opcao valida!\n";
        }
    }

    return 0;
}