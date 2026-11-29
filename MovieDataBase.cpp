#include <iostream>
#include "MovieDataBase.h"

using namespace std;
//prototype
void printMenu();
void methodCaller(int, MovieDataBase<string>&);
int main()
{
	cout << "******************************" << endl;
	cout << "Welcome to the Movie Data Base" << endl;
	cout << "******************************" << endl;
	MovieDataBase<string> DataBase;

	int input = 0;
	while (input != 8)
	{
		printMenu();
		cin >> input;
		if (cin.fail())
		{
			cin.clear();
			cin.ignore();
			input = 0;
		}
		cin.ignore();
		methodCaller(input, DataBase);
	}
	return 0;
}

void printMenu()
{
	cout << "\nWhat would you like to do?" << endl;
	cout << "1. Add a genre" << endl;
	cout << "2. Add a movie" << endl;
	cout << "3. Modify a movie" << endl;
	cout << "4. List all genres" << endl;
	cout << "5. List all movies for a genre" << endl;
	cout << "6. Search for a movie" << endl;
	cout << "7. Delete a movie" << endl;
	cout << "8. Exit" << endl;
}

void methodCaller(int x, MovieDataBase<string>& DataBase)
{
	switch (x)
	{
		case 1:
			DataBase.addAGenre();
			break;
		case 2:
			DataBase.addAMovie();
			break;
		case 3:
			DataBase.modifyAMovie();
			break;
		case 4:
			DataBase.listAllGenre();
			break;
		case 5:
			DataBase.listAllMovies();
			break;
		case 6:
			DataBase.searchForAMovie();
			break;
		case 7:
			DataBase.deleteAMovie();
			break;
		case 8:
			DataBase.Exit();
			break;
		default:
			cout << "Invalid option. Please try again." << endl;
	}
}