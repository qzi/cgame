#include "cgui.h"

// CEGUI disabled - library not available on modern systems
// Stub implementation to allow compilation

#define TRUE		1
#define FALSE		0

using namespace CEGUI;

CGUI::CGUI()
{
	m_Initialized = FALSE;
	m_pRenderer = nullptr;
}

CGUI::~CGUI()
{
}

bool CGUI::GUIInitialize()
{
	// CEGUI initialization disabled
	m_Initialized = TRUE;
	return m_Initialized;
}

bool CGUI::GUIRender()
{
	// CEGUI rendering disabled
	return TRUE;
}
