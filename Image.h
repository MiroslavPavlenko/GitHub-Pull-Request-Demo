/*****************************************************************/
/* Image.h
/*
/* Author: Elijah Blaugnelson
/*
/* This file describes the interface for the Image class.
/* The Image class is a wrapper around the procedural ImageLib image type.
/* It provides constructors, destructors, operator overloads and helper methods
/* to read, write, access, and manipulate gif images in memory.
/*
/*****************************************************************/

#pragma once

// BUG: missing ImageLib in repo please add it
#include "ImageLib.h"
#include <ostream>
#include <string>

class Image
{

	/*
	operator<<     : Outputs basic information about an Image.
	Preconditions  : out is a valid output stream; other contains a valid Image.
	Postconditions : The number of rows and columns of other have been written
					 to the output stream. The image is not modified.
	*/
	friend ostream &operator<<(ostream &out, const Image &other);

public:
	/*
	Image(filename) : Constructs an Image by reading data from a GIF file.
	Preconditions   : fileName refers to a valid gif file that can be read.
	Postconditions  : The Image has been initialized with the pixel data read
					  from the specified file.
	*/
	explicit Image(const string &fileName);

	/*
	Image(rows, cols) : Constructs a blank image with the given dimensions.
	Preconditions     : rows > 0 & cols > 0.
	Postconditions	  : The image has been initialized with a newly allocated
						image of size rows by cols.
	*/
	Image(int rows, int cols);

	/*
	Image(copy)    : Constructs a new Image as a copy of another Image.
	Preconditions  : other contains a valid Image.
	Postconditions : This Image has been initialized as a copy of other.
	*/
	Image(const Image &other);

	/*
	~Image         : Deallocates memory owned by this Image.
	Preconditions  : This image contains image data allocated using ImageLib.
	Postconditions : The memory allocated to this Image's pixels has been deallocated.
	*/
	~Image();

	/*
	operator=      : Assigns one image to another using a deep copy.
	Preconditions  : other contains a valid Image.
	Postconditions : this image becomes a deep copy of other.
	*/
	const Image &operator=(const Image &other);

	/*
	getNumRows     : Provides the number of rows in the Image.
	Preconditions  : This Image has been properly initialized.
	Postconditions : Returns the number of rows in the Image.
	*/
	int getNumRows() const;

	/*
	getNumCols     : Provides the number of columns in the Image.
	Preconditions  : This Image has been properly initialized.
	Postconditions : Returns the number of columns in the Image.
	*/
	int getNumCols() const;

	/*
	getPixel       : Provides access to a specific pixel in the Image.
	Preconditions  : None
	Postconditions : Returns a copy the pixel at (row, col) if in bounds;
					 If out of bounds returns a black pixel (0,0,0)
	*/
	pixel getPixel(int row, int col) const;

	/*
	setPixel       : Replaces the pixel stored at (row,col) with the given value.
	Preconditions  : None
	Postconditions : If (row,col) is in bounds, the pixel has been set to value.
					 Otherwise an error message is printed and the image is unchanged.
	*/
	void setPixel(int row, int col, const pixel &value);

	/*
	writeImage     : Writes the Image to a GIF file.
	Preconditions  : fileName is a valid output file name.
					 This Image contains valid image data.
	Postconditions : The Image has been written to a GIF file with the specified name.
	*/
	void writeImage(const string &filename) const;

	/*
	isValid        : Reports whether this Image appears to contain usable image data
	Preconditions  : None
	Postconditions : Returns true if the stored image has positive row/column dimensions
					 and a non-null pixel pointer; otherwise returns false.
	*/
	bool isValid() const;

	/*
	operator==     : Compares two Images for pixel-by-pixel equality.
	Preconditions  : None
	Postconditions : Returns true if all corresponding pixels in the two images
					 have identical color values; otherwise returns false.
	*/
	bool operator==(const Image &other) const;

	/*
	operator!=     : Determines whether two Images are not equal.
	Preconditions  : None.
	Postconditions : Returns true if the image are not equal; otherwise returns false.
	*/
	bool operator!=(const Image &other) const;

	/*
	operator>      : Compares two Images based on total pixel count.
	Preconditions  : None.
	Postconditions : Returns true if this Images contains more total pixels than other;
					 otherwise returns false.
	*/
	bool operator>(const Image &other) const;

	/*
	operator<      : Compares two Images based on total pixel count.
	Preconditions  : None.
	Postconditions : Returns true if this image contains fewer total pixels than other;
					 otherwise returns false.
	*/
	bool operator<(const Image &other) const;

	/*
	mirror         : Creates a horizontally mirrored copy of the Image.
	Preconditions  : This Image contains valid image data.
	Postconditions : Returns a new Image that is a horizontal mirror of this Image.
					 The original Image is not modified.
	*/
	Image mirror() const;

private:
	image img;

	/*
	inBounds       : Checks whether a row & col index is within the Image bounds
	Preconditions  : This Image has been properly initialized
	Postconditions : Returns true if 0 <= row < getNumRows and 0 <= col < getNumCols;
					 otherwise returns false
	*/
	bool inBounds(int row, int col) const;
};