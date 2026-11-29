#pragma once

#include "MovieSLLNode.h"
#include <string>
template<class T>
class SLList {
public:
	SLList(); //Default constructor: creates an empty list
	//SLList(const SLList<T>& L1); //Copy Constructor
	~SLList(); //Destructor: deallocate memory
	//void addToHead(T val); //addToHead(T val): creates a new node with val as info,
	//and this new node is the new head
	void addToTail(T val); //addToTail(T val): creates a new node with val as info,
	//and this new node is the new tail
	void deleteFromHead(); //deleteFromHead: remove head from the list,
	//the new head is the previous head->next
	//if the list had only one node, head and tail point null
	void deleteFromTail();
	bool isEmpty(); //In the list is empty, returns true; otherwise, returns false
	void printList(); //printList(): prints all nodes in the list
	BSTree<T>& getCast(BSTree<T>); // Uses a BSTree to store the cast of a movie
	bool findMovie(T, T&); // Searches for a movie by title and returns its info
	bool modifyAMovie(T, T); // Modifies a movie's information
	bool deleteMovie(T); // Deletes a movie by title


private:
	SLLNode<T>* head; //A pointer to the first node
	SLLNode<T>* tail; //A pointer to the last node
};

template <class T>
SLList<T>::SLList()
{
	tail = head = 0;
}

template<class T>
SLList<T>::~SLList() {
	//Declare a pointer prtNode
	SLLNode<T>* prtNode;
	//prtNode points head
	prtNode = head;

	//While there is a node in the list,
		//remove it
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
void SLList<T>::addToTail(T val) {
	BSTree<T> list;
	getCast(list);
	if (tail != 0) {
		tail->setNext(new SLLNode<T>(val, list, 0));
		tail = tail->getNext();
	}
	else {
		head = tail = new SLLNode<T>(val, list, 0);
	}
}

template<class T>
void SLList<T>::deleteFromHead() {
	if (head != 0) {
		SLLNode<T>* tmp;
		tmp = head;
		head = head->getNext();
		if (head == 0) { tail = 0; }
		delete tmp;
	}
}

template<class T>
void SLList<T>::deleteFromTail() {
	if (head != 0) {
		SLLNode<T>* tmp;
		tmp = head;
		if (head != tail) {
			while (tmp->getNext() != tail) {
				tmp = tmp->getNext();
			}
			tail = tmp;
			tmp = tmp->getNext();
			tail->setNext(0);
		}
		else { head = tail = 0; }
		delete tmp;
	}
}

template<class T>
void SLList<T>::printList()
{
	SLLNode<T>* prtNode;
	prtNode = head;
	while (prtNode != 0) {
		cout << prtNode->getInfo() << " ";
		prtNode = prtNode->getNext();
	}
	delete prtNode;
}

template<class T>
bool SLList<T>::isEmpty() {
	bool res;
	res = false;
	if (head == 0) {
		res = true;
	}
	return res;
}

template<class T>
BSTree<T>& SLList<T>::getCast(BSTree<T> l)
{
	string input = "y";
	string actor = " ";
	while (input == "y" || input == "Y")
	{
		cout << "Insert an actor's name in the movie" << endl;
		getline(cin, actor);
		l.insert(actor);
		cout << "Do you want to insert another actor?" << endl;
		cout << "Write 'y' or 'n'" << endl;
		getline(cin, input);
	}
	return l;
}

//ModifyAMovie()
template <class T>
bool SLList<T>::findMovie(T title, T& movieInfo)
{
	SLLNode<T>* temp = head;
	while (temp != 0)
	{
		string info = temp->getInfo();
		size_t end = info.find('\n');
		string movieTitle = info.substr(5, end - 5);

		if (movieTitle == title)
		{
			movieInfo = temp->getInfo();
			return true;
		}

		temp = temp->getNext();
	}

	return false;
}

template <class T>
bool SLList<T>::modifyAMovie(T title, T newInfo)
{
	SLLNode<T>* temp = head;
	while (temp != 0)
	{
		string info = temp->getInfo();
		size_t end = info.find('\n');
		string movieTitle = info.substr(5, end - 5);

		if (movieTitle == title)
		{
			temp->setInfo(newInfo);
			return true;
		}

		temp = temp->getNext();
	}

	return false;
}

template<class T>
bool SLList<T>::deleteMovie(T title)
{
	SLLNode<T>* temp = head;
	SLLNode<T>* previous = 0;


	while (temp != 0)
	{
		string info = temp->getInfo();
		size_t end = info.find('\n');

		if (info.substr(5, end - 5) == title)
		{
			if (previous == 0)
			{
				head = head->getNext();
			}
			else
			{
				previous->setNext(temp->getNext());
			}

			if (temp == tail)
			{
				tail = previous;
			}

			delete temp;
			return true;
		}

		previous = temp;
		temp = temp->getNext();
	}

	return false;
}