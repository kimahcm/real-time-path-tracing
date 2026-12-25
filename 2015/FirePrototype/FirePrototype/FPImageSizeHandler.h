#ifndef FPIMAGESIZEHANDLER_H
#define FPIMAGESIZEHANDLER_H

namespace fpn {

	class FPImageSizeHandler
	{
	private:
		int m_width;
		int m_height;
		unsigned char* m_data;
	public:
		FPImageSizeHandler();
		~FPImageSizeHandler();

		bool Initialize();

		bool Resample(const char* imgFilePath, int oldWidth, int oldHeight, int newWidth, int newHeight);
		int GetByteCount();

		bool RewriteImage(const char* imgFilePath);
	};
}

#endif

