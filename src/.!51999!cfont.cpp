#include <Windows.h>
#include<gl/gl.h> 
#include "cfont.h"

CFont::CFont()
{

}

CFont::~CFont()
{
	if(m_hFont)
