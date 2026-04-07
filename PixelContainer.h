/*****************************************************************/
/* PixelContainer.h
/*
/* Author: Elijah Blaugnelson
/*
/* This file describes the interface for the PixelContainer class.
/* The PixelContainer class stores a linked list of pixels along with
/* their row and column positions in an image. It supports adding
/* pixels, merging containers, computing an average color, retrieving
/* pixel information by index, and recoloring all stored locations in
/* an Image.
/*
/*****************************************************************/

#pragma once

#include "Image.h"

class PixelContainer {
public:

	/*
	PixelContainer()	: Initialize an empty PixelContainer.
	Preconditions		: None.
	Postconditions		: head == nullptr; tail == nullptr; count == 0.
	*/
	PixelContainer();

	/*
	PixelContainer(copy): Initialize this container as a deep copy of another container.
	Preconditions		: other is a valid PixelContainer.
	Postconditions		: this is a deep copy of the other container's nodes; count == other.count.
	*/
	PixelContainer(const PixelContainer& other);

	/*
	~PixelContainer()	: Free all dynamically allocated memory.
	Preconditions		: None.
	Postconditions		: All nodes are deleted; head == nullptr; tail == nullptr; count == 0.
	*/
	~PixelContainer();

	/*
	operator=			: Replace this container's contents with a deep copy of another container.
	Preconditions		: other is a valid PixelContainer.
	Postconditions		: this becomes a deep copy of other; prior contents of this are deleted.
	*/
	PixelContainer& operator=(const PixelContainer& other);

	/*
	addPixel()			: Append one pixel and its location to the container.
	Preconditions		: row and col represent a valid pixel location.
	Postconditions		: A new node containing p, row, and col is appended to the list; tail points to the new node; if the
						  container was empty, head points to the new node; count increases by 1.
	*/
	void addPixel(pixel p, int row, int col);

	/*
	merge()				: Append a deep copy of other to this container.
	Preconditions		: other is a valid PixelContainer.
	Postconditions		: this contains its original nodes and copies of all nodes from other; count increases by other.count.
	*/
	void merge(const PixelContainer& other);

	/*
	size()				: Return the number of stored pixels.
	Preconditions		: None.
	Postconditions		: Returns count.
	*/
	int size() const;

	/*
	averageColor()		: Return the average color of all stored pixels.
	Preconditions		: None.
	Postconditions		: If the container is non-empty, returns a pixel whose red, green, and blue values are the averages of all
						  stored pixels rounded down. If the container is empty, returns black (0,0,0).
	*/
	pixel averageColor() const;

	/*
	getPixelAt(int)		: Return the pixel stored at a specific index.
	Preconditions		: None.
	Postconditions		: If 0 <= index < size(), returns the pixel at the
						  given index. Otherwise returns black (0,0,0).
	*/
	pixel getPixelAt(int index) const;

	/*
	getPixelAt(int, int&, int&) : Return the pixel and location at a specific index.
	Preconditions				: None.
	Postconditions				: If 0 <= index < size(), returns the pixel at the given index and sets row and col to its
								  location. Otherwise row and col are set to -1 and black (0,0,0) is returned.
	*/
	pixel getPixelAt(int index, int& row, int& col) const;

	/*
	recolorImage()		: Recolor all stored pixel locations in an Image.
	Preconditions		: outputImg is a valid Image; stored row/col values refer to valid locations in outputImg.
	Postconditions		: Every location stored in the container is recolored to newColor in outputImg.
	*/
	void recolorImage(Image& outputImg, const pixel& newColor) const;

private:
	struct Node {
		pixel data;
		int row;
		int col;
		Node* next;
	};

	Node* head;
	Node* tail;
	int count;

	/*
	clear()				: Delete all nodes in the list.
	Preconditions		: None.
	Postconditions		: All nodes in the container are deleted; head == nullptr; tail == nullptr; count == 0.
	*/
	void clear();

	/*
	copyFrom()			: Deep copy nodes from another container into this one.
	Preconditions		: other is a valid PixelContainer.
	Postconditions		: Existing nodes in this container are deleted; this becomes a deep copy of other.
	*/
	void copyFrom(const PixelContainer& other);

	/*
	appendNode()		: Attach a node to the end of the list.
	Preconditions		: newNode is a valid node whose next is nullptr.
	Postconditions		: newNode is added to the end of the list; tail is updated; count increases by 1.
	*/
	void appendNode(Node* newNode);
};