// A JPEG as the original read it.
// The original's FreeImage plugin (libjpeg 6b) asked libjpeg for its quick decode unless it was given the load
// flag JPEG_ACCURATE, and Blitz3D gives none: cinfo.dct_method=JDCT_IFAST, cinfo.do_fancy_upsampling=FALSE.
// (Read off the shipped runtime.dll: loadSurface pushes flags 0 at 1005A7B9, the plugin tests them for 2 at
// 100B7AC2 and writes those two fields.) stb_image, which raylib decodes with, has the accurate IDCT and smooth
// chroma only; on a 4:2:0 file the two are up to 88 levels apart, and the black pixels an image mask keys on
// are not the same set.
// So stb_image still reads the file (markers, Huffman, progressive scans) and libjpeg 6b's integer arithmetic
// takes over from the coefficients on: the IDCT of jidctfst.c with the multipliers of jddctmgr.c, chroma
// repeated pixel for pixel (jdmerge.c, jdsample.c without fancy upsampling) and the YCbCr tables of jdcolor.c.
// libjpeg is the Independent JPEG Group's software; the code here is written after it, not copied.
#include <raylib.h>

#include <stdlib.h>
#include <string.h>

// A private copy of the decoder raylib is built with: its internals are used below. raylib 5.5 has
// stb_image 2.30; another version may name them differently.
#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_JPEG
#define STBI_NO_STDIO
#define STBI_NO_SIMD
#include "external/stb_image.h"

static stbi__jpeg *jpeg;	//the file being decoded (the main thread loads images): idctFast finds its component here

// jddctmgr.c: the AAN scale factors, 14 bits up
static const short aanscales[64]={
	16384,22725,21407,19266,16384,12873, 8867, 4520,
	22725,31521,29692,26722,22725,17855,12299, 6270,
	21407,29692,27969,25172,21407,16819,11585, 5906,
	19266,26722,25172,22654,19266,15137,10426, 5315,
	16384,22725,21407,19266,16384,12873, 8867, 4520,
	12873,17855,16819,15137,12873,10114, 6967, 3552,
	 8867,12299,11585,10426, 8867, 6967, 4799, 2446,
	 4520, 6270, 5906, 5315, 4520, 3552, 2446, 1247
};

// what libjpeg's range limit table makes of an IDCT result: +128, clamped, wrapping beyond 10 bits
static inline stbi_uc idctLimit( int v ){
	v&=1023;
	return (stbi_uc)( v<128 ? v+128 : v<512 ? 255 : v<896 ? 0 : v-896 );
}

static inline int mul( int v,int c ){ return (v*c)>>8; }	//MULTIPLY: 8 bit constants, no rounding

// One half of jpeg_idct_ifast: 8 values in (step s apart), 8 out.
static inline void idctPass( const int *in,int s,int *o ){
	int tmp10=in[0]+in[4*s],tmp11=in[0]-in[4*s];
	int tmp13=in[2*s]+in[6*s];
	int tmp12=mul( in[2*s]-in[6*s],362 )-tmp13;
	int tmp0=tmp10+tmp13,tmp3=tmp10-tmp13,tmp1=tmp11+tmp12,tmp2=tmp11-tmp12;

	int z13=in[5*s]+in[3*s],z10=in[5*s]-in[3*s],z11=in[1*s]+in[7*s],z12=in[1*s]-in[7*s];
	int tmp7=z11+z13;
	tmp11=mul( z11-z13,362 );
	int z5=mul( z10+z12,473 );
	tmp10=mul( z12,277 )-z5;
	tmp12=mul( z10,-669 )+z5;
	int tmp6=tmp12-tmp7,tmp5=tmp11-tmp6,tmp4=tmp10+tmp5;

	o[0]=tmp0+tmp7;o[7]=tmp0-tmp7;
	o[1]=tmp1+tmp6;o[6]=tmp1-tmp6;
	o[2]=tmp2+tmp5;o[5]=tmp2-tmp5;
	o[4]=tmp3+tmp4;o[3]=tmp3-tmp4;
}

// stb_image's IDCT hook. data is coefficient * quantizer in natural order, as stb_image keeps a block.
// ponytail: that product is a short there, so a coefficient is only recovered if it fits one: true of what an
// encoder writes, not of a file built to overflow it (stb_image itself decodes such a file wrongly too).
static void idctFast( stbi_uc *out,int stride,short data[64] ){
	const stbi__uint16 *q=jpeg->dequant[0];
	for( int k=0;k<jpeg->s->img_n;++k ){
		const auto &c=jpeg->img_comp[k];
		if( (size_t)(out-c.data)<(size_t)c.w2*c.h2 ) q=jpeg->dequant[c.tq];
	}

	int in[64],ws[64],col[8];
	for( int i=0;i<64;++i ){
		//jddctmgr.c: the quantizer times the scale factor, 2 bits kept, as a short; the coefficient as a short
		short m=(short)( (q[i]*aanscales[i]+(1<<11))>>12 );
		in[i]=data[i] ? (short)( data[i]/q[i] )*m : 0;
	}
	for( int x=0;x<8;++x ){	//columns
		idctPass( in+x,8,col );
		for( int y=0;y<8;++y ) ws[y*8+x]=col[y];
	}
	for( int y=0;y<8;++y,out+=stride ){	//rows: down by 2 bits and by the factor of 8
		idctPass( ws+y*8,1,col );
		for( int x=0;x<8;++x ) out[x]=idctLimit( col[x]>>5 );
	}
}

static inline unsigned char limit( int v ){ return (unsigned char)( v<0 ? 0 : v>255 ? 255 : v ); }

// The pixels of a JPEG file as RGBA (alpha 255), w*h*4 bytes from MemAlloc, or 0 when the file is not one this
// can do: then the caller's ordinary decoder has it.
// ponytail: 4 component files (CMYK, YCCK; the original made a mess of those) and sampling factors that are
// not whole multiples (libjpeg 6b refused them) are left to the ordinary decoder. The game has neither.
unsigned char *gxJpegAsOriginal( const unsigned char *d,int n,int *w,int *h ){
	stbi__context s;
	stbi__start_mem( &s,d,n );
	s.img_n=0;
	stbi__jpeg *j=(stbi__jpeg*)calloc( 1,sizeof(stbi__jpeg) );
	if( !j ) return 0;
	j->s=&s;
	stbi__setup_jpeg( j );
	j->idct_block_kernel=idctFast;
	jpeg=j;

	unsigned char *rgba=0;
	int comps=0;
	if( stbi__decode_jpeg_image( j ) ) comps=s.img_n;
	bool whole=comps==1 || comps==3;
	for( int k=0;k<comps;++k ){
		whole=whole && j->img_comp[k].data && j->img_h_max%j->img_comp[k].h==0 && j->img_v_max%j->img_comp[k].v==0;
	}
	if( whole && (rgba=(unsigned char*)MemAlloc( s.img_x*s.img_y*4 )) ){
		*w=s.img_x;*h=s.img_y;
		//jdapimin.c: JFIF means YCbCr; else Adobe's marker says; else components named R,G,B are RGB
		bool rgb=!j->jfif && (j->app14_color_transform>=0 ? j->app14_color_transform==0 : j->rgb==3);
		unsigned char *p=rgba;
		for( int y=0;y<*h;++y ){
			const stbi_uc *row[3]={};
			int hs[3]={ 1,1,1 };
			for( int k=0;k<comps;++k ){
				const auto &c=j->img_comp[k];
				hs[k]=j->img_h_max/c.h;
				row[k]=c.data+(size_t)(y/(j->img_v_max/c.v))*c.w2;
			}
			for( int x=0;x<*w;++x,p+=4 ){
				int c0=row[0][x/hs[0]];
				if( comps==1 ){
					p[0]=p[1]=p[2]=(unsigned char)c0;
				}else if( rgb ){
					p[0]=(unsigned char)c0;p[1]=row[1][x/hs[1]];p[2]=row[2][x/hs[2]];
				}else{
					//jdcolor.c: 16 bit fixed point, red and blue rounded, green rounded once for both terms
					int cb=row[1][x/hs[1]]-128,cr=row[2][x/hs[2]]-128;
					p[0]=limit( c0+((91881*cr+32768)>>16) );
					p[1]=limit( c0+((-22554*cb-46802*cr+32768)>>16) );
					p[2]=limit( c0+((116130*cb+32768)>>16) );
				}
				p[3]=255;
			}
		}
	}
	stbi__cleanup_jpeg( j );
	free( j );
	return rgba;
}
