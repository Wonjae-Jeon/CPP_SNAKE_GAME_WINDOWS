#pragma once

class Node {
	friend class Snake;

private:
	int xpos, ypos;
	Node* nextNode;
};

class Snake {
private:
	Node* front, * rear;

public:
	Snake();
	~Snake(); 
	void enqueue(int x, int y);
	void dequeue(int& x, int& y);
	void getFront(int& x, int& y);
	bool isEmpty();
};
