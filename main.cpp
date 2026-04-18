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

int main(){
    Library biblioteca;
    int opcao = 0;

    while(opcao != 8){
        menu();

        if(!(cin >> opcao)){
            cout << "Opcao invalida! Digite um numero entre 1 e 8!\n";
            continue;
        }

        cin.ignore();
        switch(opcao){
            case 1: {
                string t, c, g;
                int a;

                cout << "Digite o nome do filme: ";
                getline(cin, t);
                cout << "Digite o caminho do arquivo de video: ";
                getline(cin, c);
                cout << "Digite o genero do filme: ";
                getline(cin, g);
                cout << "Digite o ano de lancamento: ";
                cin >> a;
                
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