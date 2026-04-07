/*****************************************************************/
/* Image.cpp
/*
/* Author: Elijah Blaugnelson
/*
/* This file implements the Image class defined in Image.h
/* The Image class manages image memory using ImageLib routines,
/* supports deep copying via the assignment operator, and provides
/* methods for pixel access, writing images comparisons
/* and mirroring an image horizontally.
/*
/*****************************************************************/

#include "Image.h"
#include <iostream>

/*
operator<<     : Outputs basic information about an Image.
Preconditions  : out is a valid output stream; other contains a valid Image.
Postconditions : The number of rows and columns of other have been written
				 to the output stream. The image is not modified.
*/
ostream& operator<<(ostream& out, const Image& other) {
	out << "Number of Rows: " << other.getNumRows() << endl
		<< "Number of Columns: " << other.getNumCols() << endl;

	return out;
}

/*
Image(filename) : Constructs an Image by reading data from a GIF file.
Preconditions   : fileName refers to a valid gif file that can be read.
Postconditions  : The Image has been initialized with the pixel data read
				  from the specified file.
*/
Image::Image(const string &fileName) {
	this->img = ReadGIF(fileName);
}

/*
Image(rows, cols) : Constructs a blank image with the given dimensions.
Preconditions     : rows > 0 & cols > 0.
Postconditions	  : The image has been initialized with a newly allocated
					image of size rows by cols.
*/
Image::Image(int rows, int cols) {
	this->img = CreateImage(rows, cols);
}

/*
Image(copy)    : Constructs a new Image as a copy of another Image.
Preconditions  : other contains a valid Image.
Postconditions : This Image has been initialized as a copy of other.
*/
Image::Image(const Image& other) {
	this->img = CopyImage(other.img);
}

/*
~Image         : Deallocates memory owned by this Image.
Preconditions  : This image contains image data allocated using ImageLib.
Postconditions : The memory allocated to this Image's pixels has been deallocated.
*/
Image::~Image() {
	DeallocateImage(this->img);
}

/*
operator=      : Assigns one image to another using a deep copy.
Preconditions  : other contains a valid Image.
Postconditions : this image becomes a deep copy of other.
*/
const Image& Image::operator=(const Image& other) {
	if (this != &other) {
		DeallocateImage(this->img);
		this->img = CopyImage(other.img);
	}
	return *this;
}

/*
getNumRows     : Provides the number of rows in the Image.
Preconditions  : This Image has been properly initialized.
Postconditions : Returns the number of rows in the Image.
*/
int Image::getNumRows() const {
	return this->img.rows;
}

/*
getNumCols     : Provides the number of columns in the Image.
Preconditions  : This Image has been properly initialized.
Postconditions : Returns the number of columns in the Image.
*/
int Image::getNumCols() const {
	return this->img.cols;
}

/*
isValid        : Reports whether this Image appears to contain usable image data
Preconditions  : None
Postconditions : Returns true if the stored image has positive row/column dimensions
				 and a non-null pixel pointer; otherwise returns false.
*/
bool Image::isValid() const {
	return (img.rows > 0 && img.cols > 0 && img.pixels != nullptr);
}

/*
inBounds       : Checks whether a row & col index is within the Image bounds
Preconditions  : This Image has been properly initialized
Postconditions : Returns true if 0 <= row < getNumRows and 0 <= col < getNumCols;
				 otherwise returns false
*/
bool Image::inBounds(int row, int col) const {
	return row >= 0 && col >= 0 && row < this->getNumRows() && col < this->getNumCols();
}

/*
getPixel       : Provides access to a specific pixel in the Image.
Preconditions  : None
Postconditions : Returns a copy of the pixel at (row, col) if in bounds;
				 If out of bounds returns a black pixel (0,0,0)
*/
pixel Image::getPixel(int row, int col) const {
	// Checks if P is in bound if not returns a black pixel
	if (!(this->inBounds(row, col))) {
		pixel p{};
		return p;
	}
	
	return this->img.pixels[row][col];
}

/*
setPixel       : Replaces the pixel stored at (row,col) with the given value.
Preconditions  : None
Postconditions : If (row,col) is in bounds, the pixel has been set to value.
				 Otherwise an error message is printed and the image is unchanged.
*/
void Image::setPixel(int row, int col, const pixel &value) {
	if (!inBounds(row, col)) {
		cout << "Pixel is out of bounds" << endl;
		return;
	}
	
	this->img.pixels[row][col] = value;
}

/*
writeImage     : Writes the Image to a GIF file.
Preconditions  : fileName is a valid output file name.
				 This Image contains valid image data.
Postconditions : The Image has been written to a GIF file with the specified name.
*/
void Image::writeImage(const string &filename) const {
	WriteGIF(filename, this->img);
}

/*
operator==     : Compares two Images for pixel-by-pixel equality.
Preconditions  : None
Postconditions : Returns true if all corresponding pixels in the two images
				 have identical color values; otherwise returns false.
*/
bool Image::operator==(const Image& other) const {
	// Check dimensions 
	if ((this->getNumRows() != other.getNumRows())
		|| this->getNumCols() != other.getNumCols()) {
		return false;
	}
	
	// Checks every pixel
	for (int row = 0; row < this->getNumRows(); row++) {
		for (int col = 0; col < this->getNumCols(); col++) {
			const pixel inPixel = this->getPixel(row,col);
			const pixel outPixel = other.getPixel(row,col);

			if (inPixel.blue != outPixel.blue
				|| inPixel.green != outPixel.green
				|| inPixel.red != outPixel.red) {
				return false;
			}
		}
	}

	return true;
}

/*
operator!=     : Determines whether two Images are not equal.
Preconditions  : None.
Postconditions : Returns true if the image are not equal; otherwise returns false.
*/
bool Image::operator!=(const Image& other) const {
	return !(*this == other);
}

/*
operator>      : Compares two Images based on total pixel count.
Preconditions  : None.
Postconditions : Returns true if this Images contains more total pixels than other;
				 otherwise returns false.
*/
bool Image::operator>(const Image& other) const {
	int totalPixels = (this->getNumCols() * this->getNumRows());
	int totalPixelsOther = (other.getNumCols() * other.getNumRows());
	return (totalPixels > totalPixelsOther);
}

/*
operator<      : Compares two Images based on total pixel count.
Preconditions  : None.
Postconditions : Returns true if this image contains fewer total pixels than other;
				 otherwise returns false.
*/
bool Image::operator<(const Image& other) const {
	int totalPixels = (this->getNumCols() * this->getNumRows());
	int totalPixelsOther = (other.getNumCols() * other.getNumRows());
	return (totalPixels < totalPixelsOther);
}

/*
mirror         : Creates a horizontally mirrored copy of the Image.
Preconditions  : This Image contains valid image data.
Postconditions : Returns a new Image that is a horizontal mirror of this Image.
				 The original Image is not modified.
*/
Image Image::mirror() const {
	Image mirrored(this->getNumRows(), this->getNumCols());

	for (int row = 0; row < mirrored.getNumRows(); row++) {
		for (int col = 0; col < mirrored.getNumCols(); col++) {
			int mirroredCol = this->getNumCols() - 1 - col;
			pixel p = this->getPixel(row, mirroredCol);
			mirrored.setPixel(row, col, p);
		}
	}

	return  mirrored;
}
