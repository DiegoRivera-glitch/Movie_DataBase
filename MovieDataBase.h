#pragma once

#include "MovieDLList.h"
#include "MovieSLList.h"
#include <string>

template <class T>
class MovieDataBase
{
public:
    MovieDataBase();
    void addAGenre();
    void addAMovie();
    void modifyAMovie();
    void listAllGenre();
    void deleteAMovie();
	void listAllMovies(); //Takes a genre as input and lists all the movies in that genre
    void searchForAMovie();
    void Exit();

private:
    DLList<T> genreList;
    SLList<T> movieList;
};

template<class T>
MovieDataBase<T>::MovieDataBase()
{
    genreList; movieList;
}

template <class T>
void MovieDataBase<T>::addAGenre()
{
    T genre;
    cout << "Enter a new genre: " << endl;
    getline(cin, genre);
    if (genreList.isEmpty())
    {
        genreList.addToHead(genre, movieList);
    }
    else
    {
        genreList.addToTail(genre, movieList);
    }
    cout << "Genre successfully added" << endl;
}

template <class T>
void MovieDataBase<T>::addAMovie()
{
    string genre = " ";
    string movieInfo = " ";
    genreList.printList();
    cout << endl << "Select a genre to add a movie to" << endl;
	getline(cin, genre);
    if (genreList == genre)
    {
        cout << "Genre found" << endl;
        movieInfo = genreList.getMovieInfo();
        genreList.addMovie(genre, movieInfo);
        cout << "Movie successfully added" << endl;
    }
    else
    {
        cout << "Error... Genre not found" << endl;
    }
}

template<class T>
void MovieDataBase<T>::listAllGenre()
{
    if (genreList.isEmpty())
    {
        cout << "No genres available." << endl;
        return;
    }

    else { genreList.listAllGenres(); }
}

template<class T>
void MovieDataBase<T>::listAllMovies()
{
    string x = " ";
	cout << "Insert a genre to show its movies: " << endl;
	getline(cin, x);
    genreList.listMoviesForGenre(x);
}

template <class T>
void MovieDataBase<T>::searchForAMovie()
{
    string movieInfo = " ";
    string title = " ";

    cout << "Enter the movie's title: " << endl;
    getline(cin, title);

    if (genreList.findMovie(title, movieInfo))
    {
        cout << "\nMovie found! " << endl;
        cout << movieInfo << endl;
    }
    else
    {
        cout << "Error... Movie not found! " << endl;
    }
}

template <class T>
void MovieDataBase<T>::modifyAMovie()
{
    string title = " ";
    string movieInfo = " ";
    string answer = " ";

    cout << "Enter the movie's title to modify: " << endl;
    getline(cin, title);

    if (genreList.findMovie(title, movieInfo))
    {
        cout << "Movie found!" << endl;
        cout << movieInfo << endl;

        cout << "Do you really want to modify this movie?" << endl;
        cout << "Yes=y or No=n" << endl;
        getline(cin, answer);

        if (answer == "y" || answer == "Y")
        {
            movieInfo = genreList.getMovieInfo();

            genreList.modifyAMovie(title, movieInfo);

            cout << "Movie successfully modified" << endl;
        }
        else
        {
            cout << "Movie modification cancelled" << endl;
        }
    }
    else
    {
        cout << "Error... Movie not found!" << endl;
    }
}

template<class T>
void MovieDataBase<T>::deleteAMovie()
{
    string x = " ";

    cout << "Enter the movie's title to delete: " << endl;
    getline(cin, x);

    if (genreList.deleteMovie(x))
    {
        cout << "Movie successfully deleted. " << endl;
    }
    else
    {
        cout << "Movie not found." << endl;
    }
}

template<class T>
void MovieDataBase<T>::Exit()
{
	cout << "Thank you for using our service. Goodbye!" << endl;
}