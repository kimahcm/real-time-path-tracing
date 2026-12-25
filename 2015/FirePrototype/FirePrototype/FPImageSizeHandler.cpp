#include "stdafx.h"

#include <iostream>
#include <fstream>

//#include "Common.h"
#include "FPImageSizeHandler.h"

namespace fpn {
	FPImageSizeHandler::FPImageSizeHandler() : m_data(NULL), m_width(0), m_height(0)
	{
	}

	FPImageSizeHandler::~FPImageSizeHandler()
	{
	}

	bool FPImageSizeHandler::Initialize()
	{
		// Set a basic 2 by 2 bitmap for testing.

		if (m_data != NULL)
		{
			delete[] m_data;
		}

		m_width = 2;
		m_height = 2;
		m_data = new unsigned char[GetByteCount()];

		m_data[0] = 0;   // Pixels(0,0) red value
		m_data[1] = 1;   // Pixels(0,0) green value
		m_data[2] = 2;   // Pixels(0,0) blue value
		m_data[3] = 253; // Pixels(1,0)
		m_data[4] = 254;
		m_data[5] = 255;
		m_data[6] = 253; // Pixels(0,1)
		m_data[7] = 254;
		m_data[8] = 255;
		m_data[9] = 0;   // Pixels(1,1)
		m_data[10] = 1;
		m_data[11] = 2;

		return true;
	}

	// Perform a basic 'pixel' enlarging resample.
	bool FPImageSizeHandler::Resample(const char* imgFilePath, int oldWidth, int oldHeight, int newWidth, int newHeight)
	{
		if (m_data == NULL)
		{
			return false;
		}

		/*
		m_data = stbi_load(imgFilePath, (int*)&oldWidth, (int*)&oldHeight, NULL, 4);
		if (!m_data)
		{
			return false;
		}*/

		// Get a new buuffer to interpolate into
		unsigned char* newData = new unsigned char[newWidth * newHeight * 3];

		double scaleWidth = (double)newWidth / (double)m_width;
		double scaleHeight = (double)newHeight / (double)m_height;

		for (int cy = 0; cy < newHeight; cy++)
		{
			for (int cx = 0; cx < newWidth; cx++)
			{
				int pixel = (cy * (newWidth * 3)) + (cx * 3);
				int nearestMatch = (((int)(cy / scaleHeight) * (m_width * 3)) + ((int)(cx / scaleWidth) * 3));

				newData[pixel] = m_data[nearestMatch];
				newData[pixel + 1] = m_data[nearestMatch + 1];
				newData[pixel + 2] = m_data[nearestMatch + 2];
			}
		}

		delete[] m_data;
		m_data = newData;
		m_width = newWidth;
		m_height = newHeight;

		return true;
	}

	// Return the total number of bytes in the Bitmap.
	int FPImageSizeHandler::GetByteCount()
	{
		return (m_width * m_height * 3);
	}

	bool FPImageSizeHandler::RewriteImage(const char* imgFilePath)
	{
		std::ofstream file;

		file.open(imgFilePath, std::ios::out | std::ios::binary);

		if (!file)
		{
			std::cout << "Can't open the file." << imgFilePath << std::endl;
			return false;
		}

		file.write(reinterpret_cast<char *>(m_data), (m_width * m_height * 3)*sizeof(unsigned char));

		if (file.fail())
		{
			std::cout << "Can't write the image in " << imgFilePath << std::endl;
			return false;
		}

		file.close();
	}
}
