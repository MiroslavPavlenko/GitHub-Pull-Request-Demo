/*****************************************************************/
/* Source.cpp
/*
/* Author: Elijah Blaugnelson
/*
/* This file contains the driver and helper functions for Program 4.
/* The program reads an input gif image, finds connected segments of
/* similar color using recursive flood fill, computes the average color
/* of each segment, recolors each segment in an output image, writes the
/* final output gif, and reports summary information to the user.
/*
/*****************************************************************/

#include <iostream>
#include <string>
#include <cstdlib>
#include "Image.h"
#include "PixelContainer.h"

using namespace std;

// Forward declarations
bool pixelInImage(const Image &image, int row, int col);
bool isUnassigned(const Image &outputImage, int row, int col);
bool similarColor(const pixel &seed, const pixel &p);
void markVisited(Image &outputImage, int row, int col, const pixel &breadcrumb);
void growSegment(const Image &inputImage, Image &outputImage, int row, int col,
	const pixel &seedColor, PixelContainer &group, const pixel &breadcrumb);
void recolorGroup(Image &outputImage, const PixelContainer &group, const pixel &averageColor);

const string inputFile = "test4.gif";
const string outputFile = "output.gif";
const int threshold = 100;

/*
main()				: Run the image segmentation program.
Preconditions		: None.
Postconditions		: If the input image is valid, the image is segmented, recolored, written to outputFile, and summary
					  statistics are printed. If the image cannot be read, an error message is printed and the program ends.
*/
int main() {
	int segmentCount = 0;

	Image inputImage(inputFile);

	if (!inputImage.isValid()) {
		cout << "Error: could not read input image." << endl;
		return 1;
	}

	Image outputImage(inputImage.getNumRows(), inputImage.getNumCols());
	PixelContainer mergedGroup;
	pixel breadcrumb = {};

	breadcrumb.red = (byte)255;
	breadcrumb.blue = (byte)0;
	breadcrumb.green = (byte)0;

	for (int row = 0; row < inputImage.getNumRows(); row++) {
		for (int col = 0; col < inputImage.getNumCols(); col++) {

			if (isUnassigned(outputImage, row, col)) {
				PixelContainer currentGroup;
				pixel seedColor = inputImage.getPixel(row, col);

				growSegment(inputImage, outputImage, row, col, seedColor, currentGroup, breadcrumb);

				if (currentGroup.size() > 0) {
					pixel avgColor = currentGroup.averageColor();
					recolorGroup(outputImage, currentGroup, avgColor);
					mergedGroup.merge(currentGroup);
					segmentCount++;
				}
			}
		}
	}

	outputImage.writeImage(outputFile);

	cout << "Total number of segments: " << segmentCount << endl
		 << "Total pixels merged: " << mergedGroup.size() << endl;

	if (mergedGroup.size() > 0) {
		pixel mergedAverage = mergedGroup.averageColor();

		cout << "Merged average color (R, G, B): ("
			<< (int)mergedAverage.red << ", "
			<< (int)mergedAverage.green << ", "
			<< (int)mergedAverage.blue << ")" << endl;
	}

	return 0;
}

/*
pixelInImage()		: Check whether a row and column are inside image bounds.
Preconditions		: image is a valid Image.
Postconditions		: Returns true if (row, col) is within bounds; otherwise returns false.
*/
bool pixelInImage(const Image &image, int row, int col) {
	return row >= 0 && row < image.getNumRows() && col >= 0 && col < image.getNumCols();
}

/*
isUnassigned()		: Check whether an output pixel is still black.
Preconditions		: outputImage is a valid Image; (row, col) is in bounds.
Postconditions		: Returns true if the pixel at (row, col) is black; otherwise returns false.
*/
bool isUnassigned(const Image &outputImage, int row, int col) {
	pixel p = outputImage.getPixel(row, col);

	return (int)p.red == 0	&& (int)p.blue == 0 && (int)p.green == 0;
}

/*
similarColor()		: Determine whether two pixels are similar in color.
Preconditions		: seed and p are valid pixels.
Postconditions		: Returns true if the total RGB difference is below the threshold; otherwise returns false.
*/
bool similarColor(const pixel &seed, const pixel &p) {
	int difference = abs((int)seed.red - (int)p.red)
				   + abs((int)seed.blue - (int)p.blue)
				   + abs((int)seed.green - (int)p.green);

	return difference < threshold;
}

/*
markVisited()		: Mark a pixel as visited using the breadcrumb color.
Preconditions		: outputImage is valid; breadcrumb is not black; (row, col) is a valid output image location.
Postconditions		: outputImage pixel at (row, col) becomes breadcrumb.
*/
void markVisited(Image &outputImage, int row, int col, const pixel &breadcrumb) {
	outputImage.setPixel(row, col, breadcrumb);
}

/*
growSegment()		: Recursively build one connected segment.
Preconditions		: inputImage and outputImage are valid Images; group is a valid PixelContainer; seedColor is the starting color;
					  breadcrumb is not black.
Postconditions		: All connected pixels similar to seedColor are added to group and marked visited in outputImage.
*/
void growSegment(const Image &inputImage, Image &outputImage, int row, int col,
	const pixel &seedColor, PixelContainer &group, const pixel &breadcrumb) {

	if (!pixelInImage(inputImage, row, col)) {
		return;
	}

	if (!isUnassigned(outputImage, row, col)) {
		return;
	}

	pixel currentPixel = inputImage.getPixel(row, col);

	if (!similarColor(seedColor, currentPixel)) {
		return;
	}

	group.addPixel(currentPixel, row, col);
	markVisited(outputImage, row, col, breadcrumb);

	growSegment(inputImage, outputImage, row, col - 1, seedColor, group, breadcrumb);
	growSegment(inputImage, outputImage, row, col + 1, seedColor, group, breadcrumb);
	growSegment(inputImage, outputImage, row - 1, col, seedColor, group, breadcrumb);
	growSegment(inputImage, outputImage, row + 1, col, seedColor, group, breadcrumb);
}

/*
recolorGroup()		: Recolor all pixels in one group to the average color.
Preconditions		: outputImage is valid; group contains valid pixel locations.
Postconditions		: All pixels stored in group are recolored to averageColor in outputImage.
*/
void recolorGroup(Image &outputImage, const PixelContainer &group, const pixel &averageColor) {
	group.recolorImage(outputImage, averageColor);
}