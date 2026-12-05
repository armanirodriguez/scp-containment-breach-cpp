
#include "std.h"
#include "meshloader.h"
#include "meshmodel.h"

struct Tri{
	int verts[3];
};

struct Surf{
	Brush brush;
	vector<Tri> tris;
};

// The surfaces of a mesh come out in the order their brushes first appear in the file. The original kept them in
// a map<Brush,Surf*>, ordered by Brush::operator<, which compares the render states byte by byte, texture pointers
// included: the order of a mesh's surfaces (GetSurface, and the drawing order within the mesh) then depended on heap
// addresses, which differ from run to run and from build to build.
struct MLMesh{
	vector<Surf*> surfs;
	Surf *last=0;	//consecutive triangles mostly share their brush
	vector<Surface::Vertex> verts;

	MLMesh(){
	}

	~MLMesh(){
		for( Surf *s:surfs ) delete s;
	}
};

static MLMesh *ml_mesh;
static vector<MLMesh*> mesh_stack;

static bool sameBrush( const Brush &a,const Brush &b ){
	return !(a<b) && !(b<a);
}

void MeshLoader::beginMesh(){
	mesh_stack.push_back( ml_mesh );
	ml_mesh=d_new MLMesh();
}

int MeshLoader::numVertices(){
	return ml_mesh->verts.size();
}

void MeshLoader::addVertex( const Surface::Vertex &v ){
	ml_mesh->verts.push_back( v );
}

void MeshLoader::addTriangle( const int verts[3],const Brush &b ){
	addTriangle( verts[0],verts[1],verts[2],b );
}

void MeshLoader::addBone( int n,float w,int b ){
	Surface::Vertex &v=ml_mesh->verts[n];
	int i;
	for( i=0;i<MAX_SURFACE_BONES;++i ){
		if( v.bone_bones[i]==255 || w>v.bone_weights[i] ) break;
	}
	if( i==MAX_SURFACE_BONES ) return;
	for( int k=MAX_SURFACE_BONES-1;k>i;--k ){
		v.bone_bones[k]=v.bone_bones[k-1];
		v.bone_weights[k]=v.bone_weights[k-1];
	}
	v.bone_bones[i]=b;
	v.bone_weights[i]=w;
}

Surface::Vertex &MeshLoader::refVertex( int n ){
	return ml_mesh->verts[n];
}

void MeshLoader::addTriangle( int v0,int v1,int v2,const Brush &b ){
	//find surface
	Surf *surf=ml_mesh->last;
	if( !surf || !sameBrush( surf->brush,b ) ){
		surf=0;
		for( Surf *s:ml_mesh->surfs ) if( sameBrush( s->brush,b ) ){ surf=s;break; }
		if( !surf ){
			surf=d_new Surf;
			surf->brush=b;
			ml_mesh->surfs.push_back( surf );
		}
		ml_mesh->last=surf;
	}

	Tri tri;
	tri.verts[0]=v0;tri.verts[1]=v1;tri.verts[2]=v2;
	surf->tris.push_back( tri );
}

void MeshLoader::endMesh( MeshModel *mesh ){
	if( mesh ){
		//fix bone weights
		int k,max_bones=0;
		for( k=0;k<ml_mesh->verts.size();++k ){
			Surface::Vertex &v=ml_mesh->verts[k];
			if( v.bone_bones[0]==255 ) continue;
			int j;
			float t=0;
			for( j=0;j<MAX_SURFACE_BONES;++j ){
				if( v.bone_bones[j]==255 ) break;
				t+=v.bone_weights[j];
			}
			if( j>max_bones ) max_bones=j;
			t=1.0f/t;
			for( j=0;j<MAX_SURFACE_BONES;++j ){
				v.bone_weights[j]*=t;
			}
		}
		map<int,int> vert_map;
		for( Surf *t:ml_mesh->surfs ){
			vert_map.clear();
			const Brush &b=t->brush;
			Surface *surf=mesh->findSurface( b );
			if( !surf ) surf=mesh->createSurface( b );
			for( int k=0;k<t->tris.size();++k ){
				Surface::Triangle tri;
				for( int j=0;j<3;++j ){
					int n=t->tris[k].verts[j],id;
					map<int,int>::const_iterator it=vert_map.find( n );
					if( it!=vert_map.end() ) id=it->second;
					else{
						id=surf->numVertices();
						surf->addVertex( ml_mesh->verts[n] );
						vert_map.insert( make_pair( n,id ) );
					}
					tri.verts[j]=id;
				}
				surf->addTriangle( tri );
			}
		}
	}
	delete ml_mesh;
	ml_mesh=mesh_stack.back();
	mesh_stack.pop_back();
}
