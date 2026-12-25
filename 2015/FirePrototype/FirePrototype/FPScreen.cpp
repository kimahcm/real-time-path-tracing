#include "stdafx.h"
#include "FPScreen.h"

namespace fpn {

	FPScreen::FPScreen(int height, int width)
	{
		m_height = height;
		m_width = width;
	}


	FPScreen::~FPScreen()
	{

	}

	int FPScreen::GetHeight()
	{
		return m_height;
	}

	int FPScreen::GetWidth()
	{
		return m_width;
	}
}
