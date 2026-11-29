#pragma once

#include "MovieBSTNode.h"
using namespace std;

template <class T>
class BSTree {
public:
	//Default constructor: creates an empty tree
	BSTree();

	//Copy constructor
	BSTree(const BSTree<T>& BST);

	//Destructor: deallocate memory
	~BSTree();

	//insert(T val): creates a new node with val as info, 
	void insert(T val);

	//remove(T val): remove the first node with val as info, 
	//if the node is removed, returns true, otherwise returns false
	bool remove(T val);

	//search(T val): returns a pointer to node with val as info
	BSTNode<T>* search(T val);

	//If the tree is empty, returns true
	//otherwise, returns false
	//bool isEmpty();

	//printInOrder(): InOrder Traversal
	void printInOrder();

	//printPreOrder(): PreOrder Traversal
	void printPreOrder();

	//printPostOrder(): PostOrder Traversal
	void printPostOrder();

	//Organize the tree in alfabetic order
	void sortInOrder();

private:
	BSTNode<T>* root; // A pointer to the first node
	void visitInOrder(BSTNode<T>* node); // Recursive support method for printInOrder
	void visitPreOrder(BSTNode<T>* node); // Recursive support method for printPreOrder
	void visitPostOrder(BSTNode<T>* node); // Recursive support method for printPostOrder
	void removePostOrder(BSTNode<T>* node); // Recursive support method for the destructor
	BSTNode<T>* recursiveSearch(BSTNode<T>* node, T val); // Recursive support method for search
	bool recursiveSearchForRemove(BSTNode<T>* node, T val); // Recursive support method for remove
	BSTNode<T>* findLowest(BSTNode<T>* node); // Extract the lowest node in a subtree rooted on node
	BSTNode<T>* recursiveCopy(const BSTNode<T>* node);//Copy constructor method for the recursive call
};

/****************
	Default constructor: creates an empty Binary Search tree
*****************/
template <class T>
BSTree<T>::BSTree()
{
	root = 0;
}

/****************
	Copy constructor: creates an Binary Search tree from another tree
*****************/
template <class T>
BSTree<T>::BSTree(const BSTree<T>& BST)
{
	root = 0;
	recursiveCopy(BST.root);
}

/*****************
	Destructor: deallocate memory removing each node from the tree
*****************/
template <class T>
BSTree<T>::~BSTree()
{
	removePostOrder(root);
}

/*****************
	Recursive support method for the copy constructor
*****************/
template<class T>
BSTNode<T>* BSTree<T>::recursiveCopy(const BSTNode<T>* ptr)
{
	if (ptr == 0)
	{
		return 0;
	}
	BSTNode<T>* branch = new BSTNode<T>(0, ptr->getInfo(), 0);
	branch->getLeft()->setLeft(recursiveCopy(branch->getLeft()));
	branch->getRight()->setRight(recursiveCopy(branch->getRight()));
	return branch;
}

/*****************
	Recursive support method for the destructor
*****************/
template <class T>
void BSTree<T>::removePostOrder(BSTNode<T>* node)
{
	if (node != 0) {
		removePostOrder(node->getLeft());
		removePostOrder(node->getRight());
		delete node;
	}
}

/*****************
	search(T val): returns a pointer to node with val as info
*****************/
template <class T>
BSTNode<T>* BSTree<T>::search(T val)
{
	return recursiveSearch(root, val);
}

/*****************
	Recursive support method for search
*****************/
template <class T>
BSTNode<T>* BSTree<T>::recursiveSearch(BSTNode<T>* node, T val)
{
	BSTNode<T>* res;//function result
	res = 0; //default value
	if (node != 0)
	{
		if (val == node->getInfo()) // Node found
			res = node;
		else if (val < node->getInfo()) // Search at the left
			res = recursiveSearch(node->getLeft(), val);
		else // Search at the right
			res = recursiveSearch(node->getRight(), val);
	}
	return res;
}

/*****************
	Recursive support method for remove
*****************/
template <class T>
bool BSTree<T>::recursiveSearchForRemove(BSTNode<T>* node, T val)
{
	bool res; //function result
	res = false; //default value
	BSTNode<T>* tmp, * found;
	if ((node->getLeft() != 0) && (val < node->getInfo())) { //It could be at the left
		if (node->getLeft()->getInfo() == val)
		{//val is its left child
			found = node->getLeft();
			if (found->getRight() == 0) {//No right child
				node->setLeft(found->getLeft());
			}
			else {//right child
				tmp = findLowest(found->getRight()); //find the lowest greater children
				node->setLeft(tmp);
			}
			res = true;
		}
		else
			res = recursiveSearchForRemove(node->getLeft(), val); //It could be at the left
	}
	else if ((node->getRight() != 0) && (val > node->getInfo()))
	{ //It could be at the right
		if (node->getRight()->getInfo() == val) {//val is its right child
			found = node->getRight();
			if (found->getRight() == 0)//No right child
				node->setRight(found->getLeft());
			else {
				tmp = findLowest(found->getRight()); //find the lowest greater children
				node->setRight(tmp);
			}
			res = true;
		}
		else
			res = recursiveSearchForRemove(node->getRight(), val); //it could be at the right
	}
	return res;
}

/*****************
	Extract the lowest node in a subtree rooted on node
*****************/
template <class T>
BSTNode<T>* BSTree<T>::findLowest(BSTNode<T>* node)
{
	BSTNode<T>* tmp;
	if (node->getLeft() == 0) { //No left child
		tmp = node;
	}
	else { //find the lowest value
		while (node->getLeft()->getLeft() != 0)
			node = node->getLeft();
		tmp = node->getLeft();
		node->setLeft(tmp->getRight());
	}
	return tmp;
}

/*****************
	printInOrder(): InOrder Traversal
*****************/
template <class T>
void BSTree<T>::printInOrder()
{
	visitInOrder(root);
}

/*****************
	Recursive support method for printInOrder
*****************/
template <class T>
void BSTree<T>::visitInOrder(BSTNode<T>* node)
{
	/*
		PLACE YOU CODE HERE
	*/
	if (node != 0) {
		visitInOrder(node->getLeft());
		cout << "-" << node->getInfo() << "-";
		visitInOrder(node->getRight());
	}
}

/*****************
	printPreOrder(): PreOrder Traversal
*****************/
template <class T>
void BSTree<T>::printPreOrder()
{
	visitPreOrder(root);
}

/*****************
	Recursive support method for printPreOrder
*****************/
template <class T>
void BSTree<T>::visitPreOrder(BSTNode<T>* node)
{
	/*
		PLACE YOU CODE HERE
	*/
	if (node != 0) {
		cout << "-" << node->getInfo() << "-";
		visitPreOrder(node->getLeft());
		visitPreOrder(node->getRight());
	}
}

/*****************
	printPostOrder(): PostOrder Traversal
*****************/
template <class T>
void BSTree<T>::printPostOrder()
{
	visitPostOrder(root);
}

/*****************
	Recursive support method for printPostOrder
*****************/
template <class T>
void BSTree<T>::visitPostOrder(BSTNode<T>* node)
{
	if (node != 0) {
		visitPostOrder(node->getLeft());
		visitPostOrder(node->getRight());
		cout << "-" << node->getInfo() << "-";
	}
}

/*****************
	remove(T val): remove the first node with val as info,
	if the node is removed, returns true, otherwise returns false
*****************/
template <class T>
bool BSTree<T>::remove(T val)
{
	bool res = false;
	if (root != 0)
	{
		if (root->getInfo() == val) { //Remove root
			if ((root->getLeft() == 0) && (root->getRight() == 0)) {//Delete root without children
				delete root;
				root = 0;
			}
			else {
				BSTNode<T>* tmp;
				tmp = root;
				if (root->getLeft() == 0) //Root does not have left child
					root = root->getRight();//The new root is its right child				
				else if (root->getRight() == 0)//Root does not have right child
					root = root->getLeft();//The new root is its left child
				else {
					BSTNode<T>* lowest;
					lowest = findLowest(root->getRight()); //find the lowest greater children

					if (root->getRight() == lowest) {//The lowest is its right child
						lowest->setLeft(root->getLeft());
						root = lowest;
					}
					else {
						root = lowest;
						root->setLeft(tmp->getLeft());
						root->setRight(tmp->getRight());
					}
				}	delete tmp;
			}	res = true;
		}
		else
			res = recursiveSearchForRemove(root, val); // It is not the root
	}	return res;
}

/***********************
	Implement other methods
***********************/

template <class T>
void BSTree<T>::insert(T val)
{
	/*
		PLACE YOU CODE HERE
	*/
	if (root == 0)
	{
		root = new BSTNode<T>(0, val, 0);
	}
	else
	{
		BSTNode<T>* temp = root;
		BSTNode<T>* temp2 = 0;

		while (temp != 0)
		{
			temp2 = temp;
			if (temp2->getInfo() > val)
			{
				temp = temp->getLeft();
			}
			else
			{
				temp = temp->getRight();
			}
		}
		if (temp2->getInfo() > val)
		{
			temp2->setLeft(new BSTNode<T>(0, val, 0));
		}
		else
		{
			temp2->setRight(new BSTNode<T>(0, val, 0));
		}
	}
}
