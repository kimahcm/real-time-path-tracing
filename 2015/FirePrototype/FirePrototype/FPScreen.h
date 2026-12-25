#ifndef FPSCREEN_H
#define FPSCREEN_H

namespace fpn {

	class FPScreen
	{
	private:
		int m_height;
		int m_width;
	protected:
		FPScreen(int height, int width);
		~FPScreen();

	public:
		int GetHeight();
		int GetWidth();

		void Resize(int newHeight, int newWidth);
	};
}

#endif
