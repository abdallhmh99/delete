//////////////////////////////////////////////////////////////////////
//
// OpenGL Texture Class
// by: Matthew Fairfax
//
// GLTexture.cpp: implementation of the GLTexture class.
// This class loads a texture file and prepares it
// to be used in OpenGL. It can open a bitmap or a
// targa file. The min filter is set to mipmap b/c
// they look better and the performance cost on
// modern video cards is negligible.
//
//////////////////////////////////////////////////////////////////////

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include "C:\Users\SyrianTechnology\Desktop\New folder (3)\gltexture.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char *DuplicateNormalizedName(const char *name, bool stripQuotes)
{
	if (!name)
		return NULL;

	size_t len = strlen(name);
	char *out = new char[len + 1];
	size_t j = 0;

	for (size_t i = 0; i < len; ++i)
	{
		char c = name[i];
		if (stripQuotes && c == '\"')
			continue;
		if (c >= 'A' && c <= 'Z')
			c = static_cast<char>(c - 'A' + 'a');
		out[j++] = c;
	}
	out[j] = '\0';
	return out;
}

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

GLTexture::GLTexture()
	: texturename(NULL), width(0), height(0)
{
	texture[0] = 0;
}

GLTexture::~GLTexture()
{
	delete[] texturename;
	texturename = NULL;
}

void GLTexture::Load(const char *name)
{
	if (!name)
		return;

	delete[] texturename;
	texturename = DuplicateNormalizedName(name, true);
	if (!texturename)
		return;

	// Check the file extension to see what type of texture
	if (strstr(texturename, ".bmp"))
		LoadBMP(texturename);
	if (strstr(texturename, ".tga"))
		LoadTGA(texturename);
}

void GLTexture::LoadFromResource(const char *name)
{
	if (!name)
		return;

	delete[] texturename;
	texturename = DuplicateNormalizedName(name, false);
	if (!texturename)
		return;

	// Check the file extension to see what type of texture
	if (strstr(texturename, ".bmp"))
		LoadBMPResource(name);
	if (strstr(texturename, ".tga"))
		LoadTGAResource(name);
}

void GLTexture::Use()
{
	glEnable(GL_TEXTURE_2D);                  // Enable texture mapping
	glBindTexture(GL_TEXTURE_2D, texture[0]); // Bind the texture as the current one
}

void GLTexture::LoadBMP(const char *name)
{
	if (!name || name[0] == '\0')
		return;

	FILE *file = fopen(name, "rb");
	if (!file)
		return;

	BITMAPFILEHEADER fileHeader;
	BITMAPINFOHEADER infoHeader;

	if (fread(&fileHeader, sizeof(BITMAPFILEHEADER), 1, file) != 1 ||
		fileHeader.bfType != 0x4D42 || // 'BM'
		fread(&infoHeader, sizeof(BITMAPINFOHEADER), 1, file) != 1)
	{
		fclose(file);
		return;
	}

	// Support 24-bit and 32-bit uncompressed BMP files
	if (infoHeader.biCompression != BI_RGB ||
		(infoHeader.biBitCount != 24 && infoHeader.biBitCount != 32))
	{
		fclose(file);
		return;
	}

	LONG rawWidth = infoHeader.biWidth;
	LONG rawHeight = infoHeader.biHeight;
	bool topDown = (rawHeight < 0);
	if (topDown)
		rawHeight = -rawHeight;

	if (rawWidth <= 0 || rawHeight <= 0)
	{
		fclose(file);
		return;
	}

	width = static_cast<int>(rawWidth);
	height = static_cast<int>(rawHeight);

	size_t bytesPerPixel = static_cast<size_t>(infoHeader.biBitCount / 8);
	size_t rowBytes = static_cast<size_t>(width) * bytesPerPixel;
	size_t rowPadded = (rowBytes + 3u) & ~static_cast<size_t>(3u);
	size_t imageSize = rowBytes * static_cast<size_t>(height);

	GLubyte *imageData = new GLubyte[imageSize];
	GLubyte *rowBuffer = new GLubyte[rowPadded];

	if (fseek(file, static_cast<long>(fileHeader.bfOffBits), SEEK_SET) != 0)
	{
		delete[] rowBuffer;
		delete[] imageData;
		fclose(file);
		return;
	}

	for (int y = 0; y < height; ++y)
	{
		if (fread(rowBuffer, 1, rowPadded, file) != rowPadded)
		{
			delete[] rowBuffer;
			delete[] imageData;
			fclose(file);
			return;
		}

		int dstRow = topDown ? (height - 1 - y) : y;
		GLubyte *dst = imageData + static_cast<size_t>(dstRow) * rowBytes;

		for (int x = 0; x < width; ++x)
		{
			size_t idx = static_cast<size_t>(x) * bytesPerPixel;
			// Convert BGR(A) to RGB(A)
			dst[idx] = rowBuffer[idx + 2];
			dst[idx + 1] = rowBuffer[idx + 1];
			dst[idx + 2] = rowBuffer[idx];
			if (bytesPerPixel == 4)
				dst[idx + 3] = rowBuffer[idx + 3];
		}
	}

	delete[] rowBuffer;
	fclose(file);

	GLenum format = (bytesPerPixel == 4) ? GL_RGBA : GL_RGB;
	GLint internalFormat = (bytesPerPixel == 4) ? 4 : 3;

	// Generate the OpenGL texture id
	glGenTextures(1, &texture[0]);

	// Bind this texture to its id
	glBindTexture(GL_TEXTURE_2D, texture[0]);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	// Use mipmapping filter
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	// Generate the mipmaps
	gluBuild2DMipmaps(GL_TEXTURE_2D, internalFormat, width, height, format, GL_UNSIGNED_BYTE, imageData);

	// Cleanup
	delete[] imageData;
}

void GLTexture::LoadTGA(const char *name)
{
	if (!name || name[0] == '\0')
		return;

	GLubyte TGAheader[12] = {0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0}; // Uncompressed TGA header
	GLubyte TGAcompare[12];                                       // Used to compare TGA header
	GLubyte header[6];                                            // First 6 useful bytes of the header

	FILE *file = fopen(name, "rb"); // Open the TGA file

	// Load the file and perform checks
	if (file == NULL ||
		fread(TGAcompare, 1, sizeof(TGAcompare), file) != sizeof(TGAcompare) ||
		memcmp(TGAheader, TGAcompare, sizeof(TGAheader)) != 0 ||
		fread(header, 1, sizeof(header), file) != sizeof(header))
	{
		if (file != NULL)
			fclose(file);
		return;
	}

	// Determine the TGA width and height (highbyte*256+lowbyte)
	width = static_cast<int>(header[1]) * 256 + static_cast<int>(header[0]);
	height = static_cast<int>(header[3]) * 256 + static_cast<int>(header[2]);

	// Check to make sure the targa is valid and is 24 bit or 32 bit
	if (width <= 0 || height <= 0 || (header[4] != 24 && header[4] != 32))
	{
		fclose(file);
		return;
	}

	unsigned int bpp = header[4];
	size_t bytesPerPixel = static_cast<size_t>(bpp / 8u);
	size_t imageSize = static_cast<size_t>(width) * static_cast<size_t>(height) * bytesPerPixel;

	GLubyte *imageData = new GLubyte[imageSize];

	if (fread(imageData, 1, imageSize, file) != imageSize)
	{
		delete[] imageData;
		fclose(file);
		return;
	}

	// Loop through the image data and swap the 1st and 3rd bytes (red and blue)
	for (size_t i = 0; i < imageSize; i += bytesPerPixel)
	{
		GLubyte temp = imageData[i];
		imageData[i] = imageData[i + 2];
		imageData[i + 2] = temp;
	}

	fclose(file);

	GLenum format = (bpp == 24) ? GL_RGB : GL_RGBA;
	GLint internalFormat = (bpp == 24) ? GL_RGB : GL_RGBA;

	// Generate the OpenGL texture id
	glGenTextures(1, &texture[0]);

	// Bind this texture to its id
	glBindTexture(GL_TEXTURE_2D, texture[0]);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	// Use mipmapping filter
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	// Generate the mipmaps
	gluBuild2DMipmaps(GL_TEXTURE_2D, internalFormat, width, height, format, GL_UNSIGNED_BYTE, imageData);

	// Cleanup
	delete[] imageData;
}

void GLTexture::LoadBMPResource(const char *name)
{
	if (!name || name[0] == '\0')
		return;

	// Find the bitmap in the bitmap resources (RT_BITMAP = MAKEINTRESOURCEA(2))
	HRSRC hrsrc = FindResourceA(0, name, MAKEINTRESOURCEA(2));
	if (hrsrc == 0)
		return;

	HGLOBAL resource = LoadResource(0, hrsrc);
	if (resource == 0)
		return;

	DWORD resSize = SizeofResource(0, hrsrc);
	const void *buffer = LockResource(resource);
	if (!buffer || resSize < sizeof(BITMAPINFOHEADER))
		return;

	BITMAPINFOHEADER bmih;
	memcpy(&bmih, buffer, sizeof(BITMAPINFOHEADER));

	if (bmih.biCompression != BI_RGB ||
		(bmih.biBitCount != 24 && bmih.biBitCount != 32))
		return;

	LONG rawWidth = bmih.biWidth;
	LONG rawHeight = bmih.biHeight;
	bool topDown = (rawHeight < 0);
	if (topDown)
		rawHeight = -rawHeight;

	if (rawWidth <= 0 || rawHeight <= 0)
		return;

	width = static_cast<int>(rawWidth);
	height = static_cast<int>(rawHeight);

	size_t bytesPerPixel = static_cast<size_t>(bmih.biBitCount / 8);
	size_t rowBytes = static_cast<size_t>(width) * bytesPerPixel;
	size_t rowPadded = (rowBytes + 3u) & ~static_cast<size_t>(3u);
	size_t pixelOffset = static_cast<size_t>(bmih.biSize) + static_cast<size_t>(bmih.biClrUsed) * sizeof(RGBQUAD);
	size_t srcRequired = pixelOffset + rowPadded * static_cast<size_t>(height);

	if (static_cast<size_t>(resSize) < srcRequired)
		return;

	const GLubyte *srcBase = static_cast<const GLubyte *>(buffer) + pixelOffset;
	size_t imageSize = rowBytes * static_cast<size_t>(height);
	GLubyte *imageData = new GLubyte[imageSize];

	for (int y = 0; y < height; ++y)
	{
		const GLubyte *srcRow = srcBase + static_cast<size_t>(y) * rowPadded;
		int dstRowIdx = topDown ? (height - 1 - y) : y;
		GLubyte *dstRow = imageData + static_cast<size_t>(dstRowIdx) * rowBytes;

		for (int x = 0; x < width; ++x)
		{
			size_t idx = static_cast<size_t>(x) * bytesPerPixel;
			dstRow[idx] = srcRow[idx + 2];
			dstRow[idx + 1] = srcRow[idx + 1];
			dstRow[idx + 2] = srcRow[idx];
			if (bytesPerPixel == 4)
				dstRow[idx + 3] = srcRow[idx + 3];
		}
	}

	GLenum format = (bytesPerPixel == 4) ? GL_RGBA : GL_RGB;
	GLint internalFormat = (bytesPerPixel == 4) ? 4 : 3;

	// Generate the OpenGL texture id
	glGenTextures(1, &texture[0]);

	// Bind this texture to its id
	glBindTexture(GL_TEXTURE_2D, texture[0]);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	// Use mipmapping filter
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	// Generate the mipmaps
	gluBuild2DMipmaps(GL_TEXTURE_2D, internalFormat, width, height, format, GL_UNSIGNED_BYTE, imageData);

	delete[] imageData;
}

void GLTexture::LoadTGAResource(const char *name)
{
	if (!name || name[0] == '\0')
		return;

	GLubyte TGAheader[12] = {0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0}; // Uncompressed TGA header
	GLubyte TGAcompare[12];
	GLubyte header[6];

	// Find the targa in the "TGA" resources
	HRSRC hrsrc = FindResourceA(0, name, "TGA");
	if (hrsrc == 0)
		return;

	HGLOBAL resource = LoadResource(0, hrsrc);
	if (resource == 0)
		return;

	DWORD resSize = SizeofResource(0, hrsrc);
	const void *buffer = LockResource(resource);
	if (!buffer || resSize < 18u)
		return;

	const GLubyte *raw = static_cast<const GLubyte *>(buffer);
	memcpy(TGAcompare, raw, sizeof(TGAcompare));
	memcpy(header, raw + 12, sizeof(header));

	if (memcmp(TGAheader, TGAcompare, sizeof(TGAheader)) != 0)
		return;

	width = static_cast<int>(header[1]) * 256 + static_cast<int>(header[0]);
	height = static_cast<int>(header[3]) * 256 + static_cast<int>(header[2]);

	if (width <= 0 || height <= 0 || (header[4] != 24 && header[4] != 32))
		return;

	unsigned int bpp = header[4];
	size_t bytesPerPixel = static_cast<size_t>(bpp / 8u);
	size_t imageSize = static_cast<size_t>(width) * static_cast<size_t>(height) * bytesPerPixel;

	if (static_cast<size_t>(resSize) < 18u + imageSize)
		return;

	GLubyte *imageData = new GLubyte[imageSize];
	memcpy(imageData, raw + 18, imageSize);

	// Loop through the image data and swap the 1st and 3rd bytes (red and blue)
	for (size_t i = 0; i < imageSize; i += bytesPerPixel)
	{
		GLubyte temp = imageData[i];
		imageData[i] = imageData[i + 2];
		imageData[i + 2] = temp;
	}

	GLenum format = (bpp == 24) ? GL_RGB : GL_RGBA;
	GLint internalFormat = (bpp == 24) ? GL_RGB : GL_RGBA;

	// Generate the OpenGL texture id
	glGenTextures(1, &texture[0]);

	// Bind this texture to its id
	glBindTexture(GL_TEXTURE_2D, texture[0]);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	// Use mipmapping filter
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	// Generate the mipmaps
	gluBuild2DMipmaps(GL_TEXTURE_2D, internalFormat, width, height, format, GL_UNSIGNED_BYTE, imageData);

	// Cleanup
	delete[] imageData;
}

void GLTexture::BuildColorTexture(unsigned char r, unsigned char g, unsigned char b)
{
	unsigned char data[12]; // a 2x2 texture at 24 bits

	// Store the data
	for (int i = 0; i < 12; i += 3)
	{
		data[i] = r;
		data[i + 1] = g;
		data[i + 2] = b;
	}

	// Generate the OpenGL texture id
	glGenTextures(1, &texture[0]);

	// Bind this texture to its id
	glBindTexture(GL_TEXTURE_2D, texture[0]);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	// Use mipmapping filter
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	// Generate the texture
	gluBuild2DMipmaps(GL_TEXTURE_2D, 3, 2, 2, GL_RGB, GL_UNSIGNED_BYTE, data);
}
