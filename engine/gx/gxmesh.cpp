// Mesh buffers: filled in memory by the core, sent to GL when a draw finds them changed.
#include "gxmesh.h"

#include <external/glad.h>

#include <stddef.h>

gxMesh::gxMesh( gxGraphics *g,int max_vs,int max_ts ):
graphics(g),max_verts(max_vs),max_tris(max_ts),mesh_dirty(false),stale(true),vao(0),vbo(0),ibo(0),
verts(new Vertex[max_vs]),tri_indices(new unsigned short[max_ts*3]){
}

gxMesh::~gxMesh(){
	if( vao ){
		glDeleteVertexArrays( 1,&vao );
		glDeleteBuffers( 1,&vbo );
		glDeleteBuffers( 1,&ibo );
	}
	delete[] verts;
	delete[] tri_indices;
}

void gxMesh::bind(){
	if( !vao ){
		glGenVertexArrays( 1,&vao );
		glGenBuffers( 1,&vbo );
		glGenBuffers( 1,&ibo );
		glBindVertexArray( vao );
		glBindBuffer( GL_ARRAY_BUFFER,vbo );
		glBindBuffer( GL_ELEMENT_ARRAY_BUFFER,ibo );
		for( int k=0;k<4;++k ) glEnableVertexAttribArray( k );
		glVertexAttribPointer( 0,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)offsetof( Vertex,coords ) );
		glVertexAttribPointer( 1,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)offsetof( Vertex,normal ) );
		//0xAARRGGBB in memory is b,g,r,a
		glVertexAttribPointer( 2,GL_BGRA,GL_UNSIGNED_BYTE,GL_TRUE,sizeof(Vertex),(void*)offsetof( Vertex,argb ) );
		glVertexAttribPointer( 3,4,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)offsetof( Vertex,tex_coords ) );
	}else{
		glBindVertexArray( vao );
	}
	if( !stale ) return;
	stale=false;
	// ponytail: every lock sends both buffers whole, also for the four vertices of one sprite in the shared
	// sprite mesh. Track the locked range (or map the buffer) if uploads ever show up in a profile.
	glBindBuffer( GL_ARRAY_BUFFER,vbo );
	glBufferData( GL_ARRAY_BUFFER,max_verts*sizeof(Vertex),verts,GL_DYNAMIC_DRAW );
	glBufferData( GL_ELEMENT_ARRAY_BUFFER,max_tris*3*sizeof(unsigned short),tri_indices,GL_DYNAMIC_DRAW );
}
