/*****************************************************************/
/* PixelContainer.cpp
/*
/* Author: Elijah Blaugnelson
/*
/* This file implements the PixelContainer class defined in
/* PixelContainer.h. The PixelContainer class manages a singly linked
/* list of pixels and their image positions. It supports deep copying,
/* memory cleanup, average color calculation, merging groups of pixels,
/* indexed access, and recoloring all stored positions in an Image.
/*
/*****************************************************************/

#include "PixelContainer.h"

/*
PixelContainer()	: Initialize an empty PixelContainer.
Preconditions		: None.
Postconditions		: head == nullptr; tail == nullptr; count == 0.
*/
PixelContainer::PixelContainer() : head(nullptr), tail(nullptr), count(0) {
}

/*
PixelContainer(copy): Initialize this container as a deep copy of another container.
Preconditions		: other is a valid PixelContainer.
Postconditions		: this is a deep copy of the other container's nodes; count == other.count.
*/
PixelContainer::PixelContainer(const PixelContainer &other) : head(nullptr), tail(nullptr), count(0) {
	this->copyFrom(other);
}

/*
~PixelContainer()	: Free all dynamically allocated memory.
Preconditions		: None.
Postconditions		: All nodes are deleted; head == nullptr; tail == nullptr; count == 0.
*/
PixelContainer::~PixelContainer() {
	this->clear();
}

/*
operator=			: Replace this container's contents with a deep copy of another container.
Preconditions		: other is a valid PixelContainer.
Postconditions		: this becomes a deep copy of other; prior contents of this are deleted.
*/
PixelContainer& PixelContainer::operator=(const PixelContainer &other) {
	if (this != &other) {
		this->copyFrom(other);
	}

	return *this;
}

/*
addPixel()			: Append one pixel and its location to the container.
Preconditions		: row and col represent a valid pixel location.
Postconditions		: A new node containing p, row, and col is appended to the list; tail points to the new node; if the
					  container was empty, head points to the new node; count increases by 1.
*/
void PixelContainer::addPixel(pixel p, int row, int col) {
	Node* newNode = new Node;

	newNode->row = row;
	newNode->col = col;
	newNode->data = p;
	newNode->next = nullptr;

	appendNode(newNode);
}

/*
merge()				: Append a deep copy of other to this container.
Preconditions		: other is a valid PixelContainer.
Postconditions		: this contains its original nodes and copies of all nodes from other; count increases by other.count.
*/
void PixelContainer::merge(const PixelContainer& other) {
	Node* walker = other.head;

	while (walker != nullptr) {
		Node* newNode = new Node;

		newNode->row = walker->row;
		newNode->col = walker->col;
		newNode->data = walker->data;
		newNode->next = nullptr;

		appendNode(newNode);
		walker = walker->next;
	}
}

/*
size()				: Return the number of stored pixels.
Preconditions		: None.
Postconditions		: Returns count.
*/
int PixelContainer::size() const {
	return this->count;
}

/*
averageColor()		: Return the average color of all stored pixels.
Preconditions		: None.
Postconditions		: If the container is non-empty, returns a pixel whose red, green, and blue values are the averages of all
					  stored pixels rounded down. If the container is empty, returns black (0,0,0).
*/
pixel PixelContainer::averageColor() const {
	pixel average = {};

	if (this->count == 0) {
		return average;
	}

	int sumRed = 0;
	int sumBlue = 0;
	int sumGreen = 0;

	Node* walker = this->head;

	while (walker != nullptr) {
		sumRed += (int)walker->data.red;
		sumBlue += (int)walker->data.blue;
		sumGreen += (int)walker->data.green;
		walker = walker->next;
	}

	average.red = (byte)(sumRed / this->count);
	average.blue = (byte)(sumBlue / this->count);
	average.green = (byte)(sumGreen / this->count);

	return average;
}

/*
getPixelAt(int)		: Return the pixel stored at a specific index.
Preconditions		: None.
Postconditions		: If 0 <= index < size(), returns the pixel at the given index. Otherwise returns black (0,0,0).
*/
pixel PixelContainer::getPixelAt(int index) const {
	pixel invalidPixel = {};

	if (index < 0 || index >= this->count) {
		return invalidPixel;
	}

	Node *walker = this->head;

	for (int i = 0; i < index; i++) {
		walker = walker->next;
	}

	return walker->data;
}

/*
getPixelAt(int, int&, int&) : Return the pixel and location at a specific index.
Preconditions				: None.
Postconditions				: If 0 <= index < size(), returns the pixel at the given index and sets row and col to its
							  location. Otherwise row and col are set to -1 and black (0,0,0) is returned.
*/
pixel PixelContainer::getPixelAt(int index, int &row, int &col) const {
	pixel invalidPixel = {};

	if (index < 0 || index >= this->count) {
		row = -1;
		col = -1;
		return invalidPixel;
	}

	Node *walker = this->head;

	for (int i = 0; i < index; i++) {
		walker = walker->next;
	}

	row = walker->row;
	col = walker->col;

	return walker->data;
}

/*
recolorImage()		: Recolor all stored pixel locations in an Image.
Preconditions		: outputImg is a valid Image; stored row/col values refer to valid locations in outputImg.
Postconditions		: Every location stored in the container is recolored to newColor in outputImg.
*/
void PixelContainer::recolorImage(Image &outputImg, const pixel &newColor) const {
	Node *walker = this->head;

	while (walker != nullptr) {
		outputImg.setPixel(walker->row, walker->col, newColor);
		walker = walker->next;
	}
}

/*
clear()				: Delete all nodes in the list.
Preconditions		: None.
Postconditions		: All nodes in the container are deleted; head == nullptr; tail == nullptr; count == 0.
*/
void PixelContainer::clear() {
	Node *walker = this->head;

	while (walker != nullptr) {
		Node *temp = walker->next;
		delete walker;
		walker = temp;
	}

	this->head = nullptr;
	this->tail = nullptr;
	this->count = 0;
}

/*
copyFrom()			: Deep copy nodes from another container into this one.
Preconditions		: other is a valid PixelContainer.
Postconditions		: Existing nodes in this container are deleted; this
					  becomes a deep copy of other.
*/
void PixelContainer::copyFrom(const PixelContainer &other) {
	this->clear();
	this->merge(other);
}

/*
appendNode()		: Attach a node to the end of the list.
Preconditions		: newNode is a valid node whose next is nullptr.
Postconditions		: newNode is added to the end of the list; tail is
					  updated; count increases by 1.
*/
void PixelContainer::appendNode(Node *newNode) {
	if (this->head == nullptr) {
		this->head = newNode;
		this->tail = newNode;
	}
	else {
		this->tail->next = newNode;
		this->tail = newNode;
	}

	this->count++;
}