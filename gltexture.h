//////////////////////////////////////////////////////////////////////
//
// OpenGL Texture Class
// by: Matthew Fairfax
//
// gltexture.h: interface for the GLTexture class.
// This class loads a texture file and prepares it
// to be used in OpenGL. It can open a bitmap or a
// targa file. The min filter is set to mipmap b/c
// they look better and the performance cost on
// modern video cards is negligible.
//
// Usage:
// GLTexture tex;
// GLTexture tex1;
// GLTexture tex3;
//
// tex.Load("texture.bmp");               // Loads a bitmap
// tex.Use();                             // Binds the bitmap for use
//
// tex1.LoadFromResource("texture.tga");  // Loads a targa from VS resource
// tex1.Use();                            // Binds the targa for use
//
// tex3.BuildColorTexture(255, 0, 0);     // Builds a solid red texture
// tex3.Use();                            // Binds the color texture for use
//
//////////////////////////////////////////////////////////////////////
#ifndef GLTEXTURE_H
#define GLTEXTURE_H

#include <windows.h> // Header File For Windows
#include <GL/gl.h>   // Header File For The OpenGL32 Library
#include <GL/glu.h>  // Header File For The GLu32 Library

#ifdef _MSC_VER
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")
#endif

class GLTexture
{
public:
	char *texturename;                                                         // The texture's name
	unsigned int texture[1];                                                   // OpenGL's number for the texture
	int width;                                                                 // Texture's width
	int height;                                                                // Texture's height
	void Use();                                                                // Binds the texture for use
	void BuildColorTexture(unsigned char r, unsigned char g, unsigned char b); // Builds a 2x2 solid color texture
	void LoadTGAResource(const char *name);                                    // Load a targa from the resources
	void LoadBMPResource(const char *name);                                    // Load a bitmap from the resources
	void LoadFromResource(const char *name);                                   // Load the texture from a resource
	void LoadTGA(const char *name);                                            // Loads a targa file
	void LoadBMP(const char *name);                                            // Loads a bitmap file
	void Load(const char *name);                                               // Load the texture
	GLTexture();                                                               // Constructor
	virtual ~GLTexture();                                                      // Destructor
};

#endif // GLTEXTURE_H
