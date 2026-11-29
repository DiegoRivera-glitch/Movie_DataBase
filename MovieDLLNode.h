#pragma once

#include "MovieSLList.h"
#include <iostream>
using namespace std;

template <class T>
class DLLNode {
public:
	DLLNode(); //Default constructor
	DLLNode(DLLNode<T>*, T, const SLList<T>&, DLLNode<T>*); //Special constructor
	T getGenre(); //getInfo
	DLLNode<T>* getNext(); // getNext
	DLLNode<T>* getPrev(); // getPrev
	SLList<T>& getList(); // return movie list
	void setGenre(T); //setInfo
	void setNext(DLLNode<T>*); //Set next
	void setPrev(DLLNode<T>*); //Set Prev

private:
	DLLNode<T>* prev;//Points to the previous node in the list
	T genre; 
	SLList<T> genreMovieList;
	DLLNode<T>* next; //Points to the next node in the list
};

template <class T>
DLLNode<T>::DLLNode()
{
	next = prev = 0;
	genreMovieList;
}
template <class T>
DLLNode<T>::DLLNode(DLLNode<T>* p, T g, const SLList<T>& list, DLLNode<T>* n)
{
	genre = g; prev = p; next = n; genreMovieList = list;
}
template <class T>
T DLLNode<T>::getGenre() { return genre; }

template <class T>
DLLNode<T>* DLLNode<T>::getNext() { return next; }

template <class T>
DLLNode<T>* DLLNode<T>::getPrev() { return prev; }

template <class T>
void DLLNode<T>::setGenre(T g) { genre = g; }

template <class T>
void DLLNode<T>::setNext(DLLNode<T>* n) { next = n; }

template <class T>
void DLLNode<T>::setPrev(DLLNode<T>* p) { prev = p; }

template<class T>
SLList<T>& DLLNode<T>::getList()
{
	return genreMovieList; 
}