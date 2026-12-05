#ifndef GXFONT_H
#define GXFONT_H

#include <string>

class gxCanvas;
class gxGraphics;

// A bitmap font: the characters of one Windows font at one size, drawn once into a canvas (white on black,
// not antialiased, as the original made them). Created only through gxGraphics::loadFont.
class gxFont{
public:
	gxFont(
		gxGraphics *graphics,gxCanvas *canvas,
		int width,int height,int begin_char,int end_char,int def_char,
		int *offs,int *widths );
	~gxFont();

	// For gxCanvas::text. charWidth takes the character as the caller has it (the original passes a signed
	// char here, so bytes over 127 count with the width of the default character while clipping);
	// glyph gives the place of a character 0..255 in the canvas and its width.
	int charWidth( int c )const;
	int glyph( int c,int *x,int *y )const;

	/***** GX INTERFACE *****/
	enum{
		FONT_BOLD=1,
		FONT_ITALIC=2,
		FONT_UNDERLINE=4
	};

	//ACCESSORS
	int getWidth()const;							//width of widest char
	int getHeight()const;							//height of font
	int getWidth( const std::string &text )const;	//width of string
	bool isPrintable( int chr )const;				//printable char?

private:
	friend class gxCanvas;

	gxGraphics *graphics;
	gxCanvas *canvas;
	int width,height,begin_char,end_char,def_char;
	int *offs,*widths;
};

#endif
