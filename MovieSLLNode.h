#pragma once
#include <iostream>
#include "MovieBSTree.h"
using namespace std;

template <class T>
class SLLNode {
public:
	SLLNode(); //Default constructor
	SLLNode(T, const BSTree<T>& , SLLNode<T>* ); //Special constructor
	T getInfo(); //getInfo
	SLLNode<T>* getNext(); // getNext
	void setInfo(T); //setInfo
	void setNext(SLLNode<T>*); //Set next
	BSTree<T>& getCastNCrew();
private:
	T info; //Actual data
	BSTree<T> castncrew;
	SLLNode<T>* next; //Points to the next node in the list
};

template <class T>
SLLNode<T>::SLLNode() { next = 0; castncrew; }

template <class T>
SLLNode<T>::SLLNode(T i, const BSTree<T>& BST, SLLNode<T>* n) {
	info = i;
	next = n;
	castncrew = BST;
}
template <class T>
T SLLNode<T>::getInfo() { return info; }

template <class T>
SLLNode<T>* SLLNode<T>::getNext() { return next; }

template <class T>
void SLLNode<T>::setInfo(T i) { info = i; }

template <class T>
void SLLNode<T>::setNext(SLLNode<T>* n) { next = n; }

template <class T>
BSTree<T>& SLLNode<T>::getCastNCrew() { return castncrew; }