/*******************************************
* This is a Queue data structue which works
* like a snake in the main game. This file
* is included in main.cpp 
*********************************************/
//Authored by ZaifSenpai
//github repository: https://github.com/ZaifSenpai/SnakeGameInCpp.git

#include "Snake.h"
#include <iostream>
using namespace std;

Snake::Snake() {
	front = nullptr;
	rear = nullptr;
}

Snake::~Snake() {
	while (!isEmpty()) {
		int x, y;
		dequeue(x, y);
	}
}

void Snake::enqueue(int x, int y) {
	Node* newNode = new Node();
	newNode->xpos = x;
	newNode->ypos = y;
	newNode->nextNode = nullptr;

	if (rear == nullptr) {
		rear = newNode;
		front = newNode;
	}
	else {
		rear->nextNode = newNode;
		rear = newNode;
	}
}

void Snake::dequeue(int& x, int& y) {
	// It will directly put data in given variables
	if (!(this->isEmpty())) {
		x = front->xpos;
		y = front->ypos;

		Node* temp = front;
		front = front->nextNode;

		delete temp;

		if (this->isEmpty())
			rear = nullptr;
	}
	else cout << "Queue is Empty.\n";
}

void Snake::getFront(int& x, int& y) {
	// only return the node data from front of queue
	if (!(this->isEmpty())) {
		x = front->xpos;
		y = front->ypos;
	}

	else cout << "Queue is empty.\n";
}

bool Snake::isEmpty() {
	return (front == nullptr);
}