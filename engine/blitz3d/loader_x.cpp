#include "std.h"
#include "loader_x.h"
#include "meshmodel.h"
#include "animation.h"
#include "pivot.h"
#include "../api/bbpath.h"

#include <algorithm>

extern gxRuntime *gx_runtime;
static map<string,MeshModel*> frames_map;
static int anim_len;

static bool conv,flip_tris;
static Transform conv_tform;
static bool collapse,animonly;

/****************************** .x file reader ******************************/

//walks the members of an object; reading past the end yields 0 so a short object cannot crash the loader
struct XNums{
	const vector<double> *v;size_t k;

	XNums( const XObj *o ):v(&o->nums),k(0){}
	double operator[]( int n )const{ return k+n<v->size() ? (*v)[k+n] : 0; }
	double operator*()const{ return (*this)[0]; }
	XNums operator++(int){ XNums t=*this;++k;return t; }
	XNums &operator+=( int n ){ k+=n;return *this; }
	int left()const{ return k<v->size() ? v->size()-k : 0; }
};

//Raw deflate (RFC 1951), after Mark Adler's puff.c. Output is appended to 'out', and matches may reach
//back to out[base]: MSZIP blocks share their history.
struct Inflate{
	const unsigned char *in;size_t n,base,pos;unsigned bits;int cnt;

	struct Huff{ short count[16],symbol[288]; };

	Inflate( const unsigned char *in,size_t n,size_t base ):in(in),n(n),base(base),pos(0),bits(0),cnt(0){}

	int get( int need ){
		unsigned v=bits;
		while( cnt<need ){
			if( pos>=n ) throw 0;
			v|=unsigned(in[pos++])<<cnt;cnt+=8;
		}
		bits=v>>need;cnt-=need;
		return v&((1u<<need)-1);
	}
	static void build( Huff &h,const short *len,int n ){
		short offs[16];int k;
		memset( h.count,0,sizeof(h.count) );
		for( k=0;k<n;++k ) ++h.count[len[k]];
		for( offs[1]=0,k=1;k<15;++k ) offs[k+1]=offs[k]+h.count[k];
		for( k=0;k<n;++k ) if( len[k] ) h.symbol[offs[len[k]]++]=k;
	}
	int decode( const Huff &h ){
		int code=0,first=0,index=0;
		for( int len=1;len<=15;++len ){
			code|=get(1);
			int count=h.count[len];
			if( code-count<first ) return h.symbol[index+(code-first)];
			index+=count;first+=count;first<<=1;code<<=1;
		}
		throw 0;
	}
	void codes( string &out,const Huff &lc,const Huff &dc ){
		static const short lens[29]={3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258};
		static const short lext[29]={0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0};
		static const short dists[30]={1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577};
		static const short dext[30]={0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13};
		for(;;){
			int sym=decode( lc );
			if( sym==256 ) return;
			if( sym<256 ){ out+=char(sym);continue; }
			sym-=257;if( sym>=29 ) throw 0;
			int len=lens[sym]+get( lext[sym] );
			sym=decode( dc );if( sym>=30 ) throw 0;
			size_t dist=dists[sym]+get( dext[sym] );
			if( dist>out.size()-base ) throw 0;
			while( len-- ) out+=out[out.size()-dist];
		}
	}
	void run( string &out ){
		for( int last=0;!last; ){
			last=get(1);
			int type=get(2),k;
			short l[320];
			Huff lc,dc;
			if( type==0 ){			//stored
				bits=cnt=0;
				if( pos+4>n ) throw 0;
				size_t len=in[pos]|(in[pos+1]<<8);pos+=4;
				if( pos+len>n ) throw 0;
				out.append( (const char*)in+pos,len );pos+=len;
				continue;
			}else if( type==1 ){	//fixed codes
				for( k=0;k<144;++k ) l[k]=8;
				for( ;k<256;++k ) l[k]=9;
				for( ;k<280;++k ) l[k]=7;
				for( ;k<288;++k ) l[k]=8;
				build( lc,l,288 );
				for( k=0;k<30;++k ) l[k]=5;
				build( dc,l,30 );
			}else if( type==2 ){	//dynamic codes
				static const short order[19]={16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15};
				int nlen=get(5)+257,ndist=get(5)+1,ncode=get(4)+4;
				if( nlen>286 || ndist>30 ) throw 0;
				for( k=0;k<ncode;++k ) l[order[k]]=get(3);
				for( ;k<19;++k ) l[order[k]]=0;
				build( lc,l,19 );
				for( k=0;k<nlen+ndist; ){
					int sym=decode( lc ),len=0,rep;
					if( sym<16 ){ l[k++]=sym;continue; }
					if( sym==16 ){ if( !k ) throw 0;len=l[k-1];rep=3+get(2); }
					else if( sym==17 ) rep=3+get(3);
					else rep=11+get(7);
					if( k+rep>nlen+ndist ) throw 0;
					while( rep-- ) l[k++]=len;
				}
				build( lc,l,nlen );
				build( dc,l+nlen,ndist );
			}else throw 0;
			codes( out,lc,dc );
		}
	}
};

class XReader{
public:
	XReader( XFile &x ):x(x){}

	bool load( const string &file ){
		FILE *f=fopen( bbResolvePath( file ).c_str(),"rb" );
		if( !f ) return false;
		char tmp[4096];
		for( size_t n;(n=fread( tmp,1,sizeof(tmp),f ))>0; ) buf.append( tmp,n );
		fclose( f );

		//header: "xof ", version, format ("txt ","bin ","tzip","bzip"), float size ("0032","0064")
		if( buf.size()<16 || buf.compare( 0,4,"xof " ) ) return false;
		string format=buf.substr( 8,4 );
		if( format=="tzip" || format=="bzip" ){
			if( !unzip() ) return false;
			format=format=="tzip" ? "txt " : "bin ";
		}
		if( format!="txt " && format!="bin " ) return false;
		binary=format=="bin ";
		float_size=buf.compare( 12,4,"0064" ) ? 4 : 8;
		pos=16;list_n=0;

		try{
			next();
			while( tok==NAME ) x.top.push_back( parseObj() );
			if( tok!=END ) throw 0;
		}catch( int ){
			if( binary ) x.error="syntax error near byte "+itoa( pos );
			else x.error="syntax error near line "+itoa( count( buf.begin(),buf.begin()+min( pos,buf.size() ),'\n' )+1 );
		}
		return true;
	}

private:
	enum{ END,NAME,NUMBER,STRING,OBRACE,CBRACE };

	XFile &x;

	string buf;size_t pos;
	bool binary;int float_size;
	int list_n;bool list_floats;	//rest of a binary number list

	int tok;string tok_s;double tok_n;

	map<string,XObj*> named;

	//MSZIP: a dword (uncompressed size), then blocks of {word uncompressed size,word size,"CK",deflate data}
	bool unzip(){
		string out=buf.substr( 0,16 );
		try{
			for( size_t p=20;p+4<=buf.size(); ){
				size_t sz=(unsigned char)buf[p+2]|((unsigned char)buf[p+3]<<8);
				p+=4;
				if( sz<2 || p+sz>buf.size() || buf[p]!='C' || buf[p+1]!='K' ) return false;
				Inflate( (const unsigned char*)buf.data()+p+2,sz-2,16 ).run( out );
				p+=sz;
			}
		}catch( int ){
			return false;
		}
		buf.swap( out );
		return true;
	}

	void next(){
		tok_s.clear();
		if( binary ) nextBinary();
		else nextText();
	}

	void skipSpace(){
		for(;;){
			while( pos<buf.size() && isspace( (unsigned char)buf[pos] ) ) ++pos;
			if( pos<buf.size() && (buf[pos]=='#' || !buf.compare( pos,2,"//" )) ){
				while( pos<buf.size() && buf[pos]!='\n' ) ++pos;
			}else return;
		}
	}

	void nextText(){
		for(;;){
			skipSpace();
			if( pos>=buf.size() ){ tok=END;return; }
			char c=buf[pos++];
			if( c=='{' ){ tok=OBRACE;return; }
			if( c=='}' ){ tok=CBRACE;return; }
			if( c==';' || c==',' ) continue;
			if( c=='<' ){	//a guid
				while( pos<buf.size() && buf[pos++]!='>' ){}
				continue;
			}
			if( c=='"' ){
				while( pos<buf.size() && buf[pos]!='"' ) tok_s+=buf[pos++];
				++pos;tok=STRING;return;
			}
			tok_s=c;
			while( pos<buf.size() && !isspace( (unsigned char)buf[pos] ) && !strchr( "{};,\"<",buf[pos] ) ) tok_s+=buf[pos++];
			if( tok_s=="template" ){
				while( pos<buf.size() && buf[pos++]!='}' ){}
				tok_s.clear();continue;
			}
			//Member values always end in a separator. Anything else names an object or its type:
			//names may start with a digit ("Frame 294_screen {") so this is the only way to tell.
			skipSpace();
			if( pos>=buf.size() || strchr( ";,}",buf[pos] ) ){
				tok=NUMBER;tok_n=atof( tok_s.c_str() );
			}else tok=NAME;
			return;
		}
	}

	template<class T> T read(){
		T t;
		if( pos+sizeof(T)>buf.size() ) throw 0;
		memcpy( &t,buf.data()+pos,sizeof(T) );pos+=sizeof(T);
		return t;
	}

	//one token of a binary file; returns its code
	int rawBinary(){
		if( pos+2>buf.size() ){ tok=END;return 0; }
		int code=read<unsigned short>();
		switch( code ){
		case 1:case 2:{		//name, string
			size_t n=read<unsigned>();
			if( n>buf.size()-pos ) throw 0;
			tok_s.assign( buf,pos,n );pos+=n;
			tok=code==1 ? NAME : STRING;
			}break;
		case 3:tok=NUMBER;tok_n=read<int>();break;
		case 5:pos+=16;tok=-1;break;	//guid
		case 6:case 7:list_n=read<int>();list_floats=code==7;tok=-1;break;
		case 10:tok=OBRACE;break;
		case 11:tok=CBRACE;break;
		default:tok=-1;		//separators and the keywords of template bodies carry no data
		}
		return code;
	}

	void nextBinary(){
		for(;;){
			if( list_n>0 ){
				--list_n;tok=NUMBER;
				if( !list_floats ) tok_n=read<int>();
				else if( float_size==8 ) tok_n=read<double>();
				else tok_n=read<float>();
				return;
			}
			int code=rawBinary();
			if( code==31 ){		//template
				while( tok!=END && rawBinary()!=11 ){}
				continue;
			}
			if( tok>=0 ) return;
		}
	}

	//at the type name of an object; leaves the token after its closing brace
	XObj *parseObj(){
		XObj *o=&x.objs.emplace_back();
		o->type=tok_s;
		next();
		if( tok!=OBRACE ){
			if( tok!=NAME ) throw 0;
			o->name=tok_s;
			next();
			if( tok!=OBRACE ) throw 0;
		}
		if( o->name.size() ) named[o->name]=o;
		next();
		for(;;){
			switch( tok ){
			case CBRACE:
				next();
				return o;
			case NUMBER:
				o->nums.push_back( tok_n );
				next();
				break;
			case STRING:
				o->strs.push_back( tok_s );
				next();
				break;
			case NAME:{
				XObj::Kid kid={ parseObj(),false };
				o->kids.push_back( kid );
				}break;
			case OBRACE:{	//{ name } refers to an object seen earlier in the file
				next();
				map<string,XObj*>::iterator it=named.find( tok_s );
				if( it!=named.end() ){
					XObj::Kid kid={ it->second,true };
					o->kids.push_back( kid );
				}
				while( tok!=CBRACE ){
					if( tok==END ) throw 0;
					next();
				}
				next();
				}break;
			default:
				throw 0;
			}
		}
	}
};

bool XFile::load( const string &file ){
	return XReader( *this ).load( file );
}

/******************************** the loader ********************************/

static void parseAnimKey( XObj *fileData,MeshModel *e ){

	XNums data( fileData );

	int type=*data++;
	int cnt=*data++;
	if( cnt>data.left() ) cnt=data.left();
	Animation anim=e->getAnimation();
	for( int k=0;k<cnt;++k ){
		int time=*data++;
		int n=*data++;
		if( time>anim_len ) anim_len=time;
		switch( type ){
		case 0:
			if( n==4 ){
				Quat rot=Quat( data[0],Vector( data[1],data[2],data[3] ) );
				if( conv ){
					if( fabs(rot.w)<1-EPSILON ){
						rot.normalize();
						//quat-to-axis/angle
						float half=acosf( rot.w );
						if( flip_tris ) half=-half;
						rot=Quat( cosf( half ),(conv_tform.m*rot.v).normalized()*sinf( half ) );
					}else rot=Quat();
				}
				anim.setRotationKey( time,rot );
			}
			break;
		case 1:
			if( n==3 ){
				Vector scl=Vector( data[0],data[1],data[2] );
				if( conv ) scl=conv_tform.m * scl;
				scl.x=fabs(scl.x);scl.y=fabs(scl.y);scl.z=fabs(scl.z);
				anim.setScaleKey( time,scl );
			}
			break;
		case 2:
			if( n==3 ){
				Vector pos=Vector( data[0],data[1],data[2] );
				if( conv ) pos=conv_tform*pos;
				anim.setPositionKey( time,pos );
			}
			break;
		}
		data+=n;
	}
	e->setAnimation( anim );
}

static void parseAnim( XObj *fileData ){
	MeshModel *frame=0;

	//find the frame reference
	for( int k=0;k<fileData->kids.size();++k ){
		XObj *childData=fileData->kids[k].obj;
		if( fileData->kids[k].ref ){
			if( childData->type=="Frame" ){
				//the original read names into a char[80] and ignored longer ones
				if( childData->name.size()<80 ){
					map<string,MeshModel*>::iterator it=frames_map.find( childData->name );
					if( it!=frames_map.end() ) frame=it->second;
				}
			}
		}else if( frame ){
			if( childData->type=="AnimationKey" ){
				parseAnimKey( childData,frame );
			}
		}
	}
}

static void parseAnimSet( XObj *fileData ){
	for( int k=0;k<fileData->kids.size();++k ){
		if( fileData->kids[k].ref ) continue;
		XObj *childData=fileData->kids[k].obj;
		if( childData->type=="Animation" ){
			parseAnim( childData );
		}
	}
}

static Brush parseMaterial( XObj *fileData ){

	Brush brush;

	XNums data( fileData );

	brush.setColor( Vector( data[0],data[1],data[2] ) );
	if( data[3] ) brush.setAlpha( data[3] );

	for( int k=0;k<fileData->kids.size();++k ){
		if( fileData->kids[k].ref ) continue;
		XObj *childData=fileData->kids[k].obj;
		if( childData->type=="TextureFilename" ){
			if( childData->strs.size() ){
				brush.setTexture( 0,Texture( childData->strs[0],0 ),0 );
				brush.setColor( Vector( 1,1,1 ) );
			}
		}
	}

	return brush;
}

static void parseMaterialList( XObj *fileData,vector<Brush> &mats ){

	//iterate through child objects (nested or referenced)...
	for( int k=0;k<fileData->kids.size();++k ){
		XObj *childData=fileData->kids[k].obj;
		if( childData->type=="Material" ){
			mats.push_back( parseMaterial( childData ) );
		}
	}
}

struct FaceX{
	XNums data;int mat_index;
	FaceX( XNums d ):data(d),mat_index(0){}
};

static void parseMesh( XObj *fileData,MeshModel *mesh ){

	XNums data( fileData );

	//stuff...
	vector<FaceX> faces;
	vector<Brush> mats;

	//setup vertices
	int num_verts=*data++;
	if( num_verts<0 || num_verts>data.left()/3 ) return;

	MeshLoader::beginMesh();

	int k;
	for( k=0;k<num_verts;++k ){
		Surface::Vertex v;
		v.coords=Vector( data[0],data[1],data[2] );
		if( conv ) v.coords=conv_tform * v.coords;
		v.color=0xffffffff;//Vector(1,1,1);
		MeshLoader::addVertex( v );
		data+=3;
	}

	//setup faces
	int num_faces=*data++;
	for( k=0;k<num_faces;++k ){
		if( *data<0 || *data>=data.left() ) break;
		faces.push_back( FaceX( data ) );
		data+=*data+1;
	}

	bool normals=false;

	//get material and texture info
	for( int n=0;n<fileData->kids.size();++n ){
		if( fileData->kids[n].ref ) continue;
		XObj *childData=fileData->kids[n].obj;
		XNums data( childData );
		if( childData->type=="MeshMaterialList" ){
			int num_mats=*data++;
			int num_faces=*data++;
			for( int k=0;k<num_faces && k<faces.size();++k ){
				faces[k].mat_index=*data++;
			}
			parseMaterialList( childData,mats );
		}else if( childData->type=="MeshTextureCoords" ){
			int num_coords=*data++;
			if( num_coords==num_verts ){
				for( int k=0;k<num_coords;++k ){
					Surface::Vertex &v=MeshLoader::refVertex(k);
					float tu=*data++;float tv=*data++;
					v.tex_coords[0][0]=v.tex_coords[1][0]=tu;
					v.tex_coords[0][1]=v.tex_coords[1][1]=tv;
				}
			}
		}else if( childData->type=="MeshVertexColors" ){
			int num_colors=*data++;
			if( num_colors==num_verts ){
				for( int k=0;k<num_colors;++k ){
					int index=*data++;
					if( index>=0 && index<num_verts ){
						Surface::Vertex &v=MeshLoader::refVertex(index);
						float t[3]={ float(data[0]),float(data[1]),float(data[2]) };
						v.color=0xff000000|(int(t[0]*255)<<16)|(int(t[1]*255)<<8)|int(t[2]*255);
//						v.color=Vector( t[0],t[1],t[2] );
					}
					data+=4;
				}
			}
		}else if( childData->type=="MeshNormals" ){
			int num_normals=*data++;
			if( num_normals==num_verts ){
				Matrix co=conv_tform.m.cofactor();
				for( int k=0;k<num_normals;++k ){
					Surface::Vertex &v=MeshLoader::refVertex(k);
					v.normal=(co * Vector( data[0],data[1],data[2] )).normalized();
					data+=3;
				}
				normals=true;
			}
		}
	}
	if( !mats.size() ) mats.push_back( Brush() );

	for( k=0;k<faces.size();++k ){
		const FaceX &f=faces[k];
		XNums data=f.data;
		int cnt=*data++;if( cnt<3 ) continue;
		if( f.mat_index<0 || f.mat_index>=mats.size() ) continue;
		int tri[3];
		tri[0]=data[0];
		for( int j=2;j<cnt;++j ){
			tri[1]=data[j-1+flip_tris];
			tri[2]=data[j-flip_tris];
			if( (unsigned)tri[0]>=(unsigned)num_verts || (unsigned)tri[1]>=(unsigned)num_verts || (unsigned)tri[2]>=(unsigned)num_verts ) continue;
			MeshLoader::addTriangle( tri,mats[f.mat_index] );
		}
	}

	MeshLoader::endMesh( mesh );

	if( !normals ) mesh->updateNormals();
}

static MeshModel *parseFrame( XObj *fileData ){

	MeshModel *e=d_new MeshModel();

	//the original read the name into a char[80] and gave up on the frame if it did not fit
	if( fileData->name.size()>=80 ) return e;

	e->setName( fileData->name );
	frames_map[fileData->name]=e;

	//iterate through child objects...
	for( int k=0;k<fileData->kids.size();++k ){
		if( fileData->kids[k].ref ) continue;
		XObj *childData=fileData->kids[k].obj;
		if( childData->type=="FrameTransformMatrix" ){
			XNums data( childData );	//a row major 4x4 matrix
			Transform tform=Transform( Matrix(
				Vector( data[0],data[1],data[2] ),
				Vector( data[4],data[5],data[6] ),
				Vector( data[8],data[9],data[10] ) ),
				Vector( data[12],data[13],data[14] ) );
			if( conv ) tform=conv_tform * tform * -conv_tform;
			e->setLocalTform( tform );
		}else if( childData->type=="Mesh" ){
			if( !animonly ) parseMesh( childData,e );
		}else if( childData->type=="Frame" ){
			MeshModel *t=parseFrame( childData );
			t->setParent( e );
		}
	}
	return e;
}

static MeshModel *parseFile( const string &file ){

	XFile xfile;
	if( !xfile.load( file ) ) return 0;

	anim_len=0;
	MeshModel *e=d_new MeshModel();
	for( int k=0;k<xfile.top.size();++k ){
		XObj *fileData=xfile.top[k];

		if( fileData->type=="Mesh" ){
			if( !animonly) parseMesh( fileData,e );
		}else if( fileData->type=="Frame" ){
			MeshModel *t=parseFrame( fileData );
			t->setParent( e );
		}else if( fileData->type=="AnimationSet" ){
			if( !collapse ) parseAnimSet( fileData );
		}
	}

	if( !collapse ){
		e->setAnimator( d_new Animator( e,anim_len ) );
	}

	return e;
}

MeshModel *Loader_X::load( const string &filename,const Transform &t,int hint ){
	conv_tform=t;
	conv=flip_tris=false;
	if( conv_tform!=Transform() ){
		conv=true;
		if( conv_tform.m.i.cross(conv_tform.m.j).dot(conv_tform.m.k)<0 ) flip_tris=true;
	}
	collapse=!!(hint&MeshLoader::HINT_COLLAPSE);
	animonly=!!(hint&MeshLoader::HINT_ANIMONLY);

	MeshModel *e=parseFile( filename );
	frames_map.clear();
	return e;
}
