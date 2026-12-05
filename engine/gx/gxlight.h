#ifndef GXLIGHT_H
#define GXLIGHT_H

#include <string.h>

class gxScene;

// Plain light parameters; the renderer reads the public fields when gxScene::begin gets the light list.
// Created through gxScene::createLight.
class gxLight{
public:
	gxLight( gxScene *scene,int type );
	~gxLight();

	int type;				//LIGHT_DISTANT, LIGHT_POINT or LIGHT_SPOT
	float color[3];			//0..1 each, default 1,1,1
	float range;			//default 1000; the original used attenuation 1/(range*distance)
	float position[3];		//world space
	float direction[3];		//world space, default 0,0,1
	float inner_angle;		//spot cone angles in radians (D3D theta/phi), defaults 0 and PI/2
	float outer_angle;

	/***** GX INTERFACE *****/
	enum{
		LIGHT_DISTANT=1,LIGHT_POINT=2,LIGHT_SPOT=3
	};
	void setRange( float r ){ range=r; }
	void setColor( const float rgb[3] ){ memcpy( color,rgb,12 ); }
	void setPosition( const float pos[3] ){ memcpy( position,pos,12 ); }
	void setDirection( const float dir[3] ){ memcpy( direction,dir,12 ); }
	void setConeAngles( float inner,float outer ){ inner_angle=inner;outer_angle=outer; }

	void getColor( float rgb[3] ){ memcpy( rgb,color,12 ); }

private:
	gxScene *scene;
};

#endif
