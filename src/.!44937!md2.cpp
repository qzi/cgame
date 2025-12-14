#include "md2.h"
#include "ctexture.h"

#include <stdio.h>
#include <fstream>
#include <GL/glut.h>


//
//// precalculated normal vectors
//vec3_t   CMD2Model::anorms[ NUMVERTEXNORMALS ] = {
//#include    "anorms.h"
//};
//
//// precalculated dot product results
//float    CMD2Model::anorms_dots[ SHADEDOT_QUANT ][256] = {
//#include    "anormtab.h"
//};
//
//
//static float    *shadedots = CMD2Model::anorms_dots[0];
//static vec3_t   lcolor;
//
//
///////////////////////////////////////////////////
//
//vec3_t          g_lightcolor    = { 1.0, 1.0, 1.0 };
//int             g_ambientlight  = 32;
//float           g_shadelight    = 128;
//float           g_angle         = 0.0;
//
///////////////////////////////////////////////////
//
//// ----------------------------------------------
//// constructor - reset all data.
//// ----------------------------------------------
//
//CMD2Model::CMD2Model( void )
//{
//	m_vertices      = 0;
//	m_glcmds        = 0;
//	m_lightnormals  = 0;
//
//	num_frames      = 0;
//	num_xyz         = 0;
//	num_glcmds      = 0;
//
//	m_texid         = 0;
//	m_scale         = 1.0;
//
//	SetAnim( 0 );
//}
//
//// ----------------------------------------------
//// destructor - free allocated memory.
//// ----------------------------------------------
//
//CMD2Model::~CMD2Model( void )
//{
//	delete [] m_vertices;
//	delete [] m_glcmds;
//	delete [] m_lightnormals;
//}
//
//// ----------------------------------------------
//// LoadModel() - load model from file.
//// ----------------------------------------------
//
//
//bool CMD2Model::LoadModel( const char *filename )
//{
//	FILE * pFile = NULL ;
//	char * buffer; // buffer storing frame data
//	frame_t         *frame;         // temporary variable
//	vec3_t          *ptrverts;      // pointer on m_vertices
//	int             *ptrnormals;    // pointer on m_lightnormals
//
//	pFile = fopen( "filename", "rb" ); // binary 
//
//	if ( pFile != NULL )
//	{
//		MD2FILEHEADER md2Header;
//		
//		// md2 header
//		fread( &md2Header, sizeof( MD2FILEHEADER ), 1, pFile );
//		
//		if ( ( md2Header.ident != MD2_IDENT ) && ( md2Header.version != MD2_VERSION ))
//		{
//			// this is not a MD2 model
//			fclose(pFile);
//			return false;
//		}
//		// initialize member variables
//		num_frames = md2Header.num_frames;
//		num_xyz = md2Header.num_xyz;
//		num_glcmds = md2Header.num_glcmds;
//
//		m_vertices = new vec3_t[ num_xyz * num_frames ];
//		m_glcmds = new int[ num_glcmds ];
//		m_lightnormals = new int[ num_xyz * num_frames ];
//		buffer = new char[ num_frames * md2Header.framesize ];
//
//		/////////////////////////////////////////////
//		//          reading file data
//		fseek( pFile, md2Header.ofs_frames, SEEK_SET );
//		fread( buffer, md2Header.num_frames, md2Header.framesize, pFile );
//
//		fseek( pFile, md2Header.ofs_glcmds, SEEK_SET );
//		fread( m_glcmds, md2Header.num_glcmds, sizeof( int ), pFile );
//
//		/////////////////////////////////////////////
//
//		// vertex array initialization
//		for ( int j = 0; j < num_frames; j++ )
//		{
//			// ajust pointers
//			frame = (frame_t *)&buffer[ md2Header.framesize * j ];
//			ptrverts	= &m_vertices[ num_xyz * j ];
//			ptrnormals	= &m_lightnormals[ num_xyz * j ];
//			for ( int i = 0; i < num_xyz; i++ )
//			{
//				ptrverts[i][0] = (frame->verts[i].v[0] * frame->scale[0]) + frame->translate[0];
//				ptrverts[i][1] = (frame->verts[i].v[1] * frame->scale[1]) + frame->translate[1];
//				ptrverts[i][2] = (frame->verts[i].v[2] * frame->scale[2]) + frame->translate[2];
//				
//				ptrnormals[i] = frame->verts[i].lightnormalindex;
//			}
//		}
//
//		// free buffer's memory
//		delete [] buffer;
//		
//		// close the file and return
//		fclose(pFile);
//		return true;
//
//	}else{
