# Movie Manager

A command-line app written in C++ to organize and play the movies stored on your computer.

The in-app text is in Portuguese.

## Features

- Add movies with title, file path, genre and release year
- Update a movie's information
- Rate movies from 1 to 5
- List all movies, or filter them by genre, year or rating
- Open a movie in the default video player on Windows, macOS or Linux
- Remove movies from the library

The library is saved to a text file, so it is kept after the program closes. Removing a movie from the library does not delete the video file.

## Getting started

You need a compiler with C++11 support or later, such as **G++**.

```bash
git clone https://github.com/Joaopedro01dev/Movie-Manager.git
cd Movie-Manager
g++ main.cpp library.cpp movie.cpp -o movie-manager
./movie-manager
```

On Windows (PowerShell or CMD), run the program with:

```powershell
.\movie-manager.exe
```

## Usage

The program shows this menu, with options to add, update, rate, list, filter, play and remove movies, and to exit:

```text
==========================================
        Plataforma de Videos Local
==========================================
1. Adicionar novo filme
2. Atualizar informacoes de um filme
3. Avaliar um filme
4. Listar todos os filmes
5. Filtrar filmes
6. Reproduzir um filme
7. Remover um filme
8. Sair
Escolha uma opcao:
```

Titles must be typed exactly as they were saved, including uppercase and lowercase letters. To filter, type one of the criteria: `genero` (genre), `ano` (year) or `avaliacao` (rating).

## How data is stored

Movies are saved in `movies.txt`, created in the folder where you run the program. Each line is one movie, with title, path, genre, year and rating separated by `|`:

```text
Matrix|C:\Movies\matrix.mp4|Acao|1999|5
```

## Project structure

```text
Movie-Manager/
├── library.cpp
├── library.hpp
├── main.cpp
├── movie.cpp
├── movie.hpp
├── LICENSE
└── README.md
```

- `Movie`: stores the data of one movie
- `Library`: manages the list of movies and the file
- `main.cpp`: shows the menu and reads the user's input

## License

Released under the MIT License. See [LICENSE](LICENSE) for details.
