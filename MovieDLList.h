#pragma once

#include "MovieDLLNode.h"
#include "MovieSLList.h"
#include <string>
#include <limits>
template <class T>
class DLList {
public:
	DLList(); //Default constructor: creates an empty list
	DLList(const DLList<T>& L1); //Copy Constructor
	~DLList(); //Destructor: deallocate memory
	void addToHead(T val, SLList<T>&); //creates a new node with val as info,
	//and this new node is the new head
	void addToTail(T val, SLList<T>&); //creates a new node with val as info,
	//and this new node is the new tail
	void addMovie(T, T); //Return movie list
	T getMovieInfo(); //Obtain all the movie information
	void deleteFromHead(); //removes head from the list, the new head is the
	//previous head->next. if the list had only one node, head and tail=null
	void deleteFromTail(); // removes tail from the list, the new tail is the previous
	//node to tail. if the list had only one node, head and tail point null
	bool isEmpty(); //In the list is empty, returns true; otherwise, returns false
	void printList(); //prints all nodes in the list from head to tail
	void printRevList();// prints all nodes in the list from tail to head
	void listAllGenres();
	void listMoviesForGenre(T genre);
	bool operator==(string); //Overload ==: find the genre to add the movie
	bool deleteMovie(T title);
	//ModifyAMovie();
	bool findMovie(T title, T& movieInfo);
	bool modifyAMovie(T title, T newInfo);

private:
	DLLNode<T>* head; //A pointer to the first node
	DLLNode<T>* tail; //A pointer to the last node 
};

template <class T>
DLList<T>::DLList()
{
	tail = head = 0;
}

template <class T>
DLList<T>::DLList(const DLList<T>& L1)
{
	DLLNode<T>* ptrNode = L1.head;
	DLLNode<T>* tail = 0;

	while (ptrNode != 0)
	{
		if (head == 0)
		{
			tail = head = new DLLNode<T>(0, ptrNode->getInfo(), head);
		}
		else
		{
			tail->setNext(new DLLNode<T>(tail, ptrNode->getInfo(), 0));
			tail = tail->getNext();
		}
		ptrNode = ptrNode->getNext();
	}
}

template <class T>
DLList<T>::~DLList()
{
	//Declare a pointer prtNode
	DLLNode<T>* prtNode;
	//prtNode points head
	prtNode = head;
	//While there is a node in the list, remove it
	while (prtNode != 0) {
		//prtNode points head->next
		prtNode = head->getNext();
		//delete head
		delete head;
		//the new head is prtNode
		head = prtNode;
	}
}

template<class T>
void DLList<T>::addToHead(T val, SLList<T>& L)
{
	if (head != 0) {
		head->setPrev(new DLLNode<T>(0, val, L, head));
		head = head->getPrev();
	}
	else {
		tail = head = new DLLNode<T>(0, val, L, head);
	}
}

template<class T>
void DLList<T>::addToTail(T val, SLList<T>& L)
{
	if (tail != 0) {
		tail->setNext(new DLLNode<T>(tail, val, L, 0));
		tail = tail->getNext();
	}
	else {
		head = tail = new DLLNode<T>(tail, val, L, 0);
	}
}

template<class T>
void DLList<T>::deleteFromHead()
{
	if (head != 0) {
		DLLNode<T>* tmp;
		tmp = head;
		head = head->getNext();
		if (head == 0) { tail = 0; }
		else { head->setPrev(0); }
		delete tmp;
	}
}
template<class T>
void DLList<T>::deleteFromTail()
{
	if (head != 0) {
		DLLNode<T>* tmp;
		tmp = tail;
		if (head != tail) {
			tail = tmp->getPrev();
			tail->setNext(0);
		}
		else { head = tail = 0; }
		delete tmp;
	}
}

template<class T>
void DLList<T>::printList()
{
	DLLNode<T>* prtNode;
	prtNode = head;
	while (prtNode != 0) {
		cout << prtNode->getGenre() << " ";
		prtNode = prtNode->getNext();
	}
}

template<class T>
void DLList<T>::printRevList()
{
	DLLNode<T>* prtNode;
	prtNode = tail;
	while (prtNode != 0) {
		cout << prtNode->getInfo() << " ";
		prtNode = prtNode->getPrev();
	}
}

template<class T>
bool DLList<T>::isEmpty()
{
	bool res;
	res = false;
	if (head == 0) { res = true; }
	return res;
}

template<class T>
bool DLList<T>::operator==(string genre) 
{
	DLLNode<T>* temp = head;
	while (temp != 0)
	{
		if (temp->getGenre() == genre)
		{
			temp = 0;
			delete temp;
			return true;
		}
		temp = temp->getNext();
	}
	temp = 0;
	delete temp;
	return false;
}

template<class T>
void DLList<T>::addMovie(T genre, T info)
{
	DLLNode<T>* temp = head;
	while (temp != 0)
	{
		if (temp->getGenre() == genre)
		{
			temp->getList().addToTail(info);
			return;
		}
		temp = temp->getNext();
	}
}

template<class T>
T DLList<T>::getMovieInfo()
{
	string name, synopsis, director, year;
	cout << "Insert the movie's name" << endl;
	getline(cin, name);
	cout << "Write the movie's synopsis" << endl;
	getline(cin, synopsis);
	cout << "Insert the movie's director" << endl;
	getline(cin, director);
	cout << "Insert when the year in which the movie was published" << endl;
	getline(cin, year);
	return "\nName:" + name + "\nSynopsis: " + synopsis + "\nDirector: " + director + "\nYear: " + year;
}

template<class T>
void DLList<T>::listAllGenres()
{
	DLLNode<T>* temp = head;
	DLLNode<T>* temp2 = head->getNext();

	while (temp != 0)
	{
		temp2 = temp->getNext();

		while (temp2 != 0)
		{
			if (temp->getGenre() > temp2->getGenre())
			{
				T tmpGenre = temp->getGenre();

				temp->setGenre(temp2->getGenre());
				temp2->setGenre(tmpGenre);
			}

			temp2 = temp2->getNext();
		}

		temp = temp->getNext();
	}

	cout << "\nAll Genres" << endl;

	temp = head;
	int count = 1;

	while (temp != 0)
	{
		cout << count << ". "
			<< temp->getGenre() << endl;

		count++;
		temp = temp->getNext();
	}
}

template<class T>
void DLList<T>::listMoviesForGenre(T genre)
{
	DLLNode<T>* temp = head;

	while (temp != 0)
	{
		if (temp->getGenre() == genre)
		{
			cout << "\nMovies in " << genre << endl;

			if (temp->getList().isEmpty())
			{
				cout << "No movies available for this genre."
					<< endl;
			}
			else
			{
				temp->getList().printList();
			}

			return;
		}

		temp = temp->getNext();
	}

	cout << "Genre not found." << endl;
}

//ModifyAMovie();
template <class T>
bool DLList<T>::findMovie(T title, T& movieInfo)
{
	DLLNode<T>* temp = head;
	while (temp != 0)
	{
		if (temp->getList().findMovie(title, movieInfo))
		{
			return true;
		}

		temp = temp->getNext();
	}

	return false;
}

template <class T>
bool DLList<T>::modifyAMovie(T title, T newInfo)
{
	DLLNode<T>* temp = head;
	while (temp != 0)
	{
		if (temp->getList().modifyAMovie(title, newInfo))
		{
			return true;
		}

		temp = temp->getNext();
	}

	return false;
}

template<class T>
bool DLList<T>::deleteMovie(T title)
{
	DLLNode<T>* temp = head;

	while (temp != 0)
	{
		if (temp->getList().deleteMovie(title))
		{
			return true;
		}

		temp = temp->getNext();
	}

	return false;
}