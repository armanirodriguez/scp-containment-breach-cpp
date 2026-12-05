#ifndef GXMESH_H
#define GXMESH_H

#include <string.h>

class gxGraphics;

// A fixed-capacity vertex + 16 bit index buffer, filled by the core between lock() and unlock()
// and drawn by gxScene::render. Created through gxGraphics::createMesh.
// The buffers live in memory; they go to GL (again) at the first draw after a lock.
class gxMesh{
public:
	// Same layout as Surface::Vertex in ../blitz3d/surface.h (the core memcpy's whole vertices).
	struct Vertex{
		float coords[3];
		float normal[3];
		unsigned argb;
		float tex_coords[4];
	};

	gxMesh( gxGraphics *graphics,int max_verts,int max_tris );
	~gxMesh();

	int maxVerts()const{ return max_verts; }
	int maxTris()const{ return max_tris; }

	// True when the buffer contents were lost and the owner must refill it (never, without lost devices).
	bool dirty()const{ return mesh_dirty; }

	// For the renderer: the CPU copy of the buffers.
	const Vertex *vertices()const{ return verts; }
	const unsigned short *indices()const{ return tri_indices; }
	// For the renderer: binds the GL vertex array of this mesh, with the current buffer contents uploaded.
	// Attributes: 0 coords, 1 normal, 2 colour (normalised rgba), 3 both texture coordinate sets as one vec4.
	void bind();

	/***** GX INTERFACE *****/
	// all=true: the whole buffer is about to be rewritten. Returns true when locked.
	bool lock( bool all ){ stale=true;return true; }
	void unlock(){}

	//VERY NAUGHTY!!!!!
	void setVertex( int n,const void *v ){
		memcpy( verts+n,v,sizeof(Vertex) );
	}
	void setVertex( int n,const float coords[3],const float normal[3],const float tex_coords[2][2] ){
		Vertex *t=verts+n;
		memcpy( t->coords,coords,12 );
		memcpy( t->normal,normal,12 );
		t->argb=0xffffffff;
		memcpy( t->tex_coords,tex_coords,16 );
	}
	void setVertex( int n,const float coords[3],const float normal[3],unsigned argb,const float tex_coords[2][2] ){
		Vertex *t=verts+n;
		memcpy( t->coords,coords,12 );
		memcpy( t->normal,normal,12 );
		t->argb=argb;
		memcpy( t->tex_coords,tex_coords,16 );
	}
	void setTriangle( int n,int v0,int v1,int v2 ){
		tri_indices[n*3]=v0;
		tri_indices[n*3+1]=v1;
		tri_indices[n*3+2]=v2;
	}

private:
	gxGraphics *graphics;
	int max_verts,max_tris;
	bool mesh_dirty;
	bool stale;				//changed in memory since the last upload
	unsigned vao,vbo,ibo;
	Vertex *verts;
	unsigned short *tri_indices;
};

#endif
