#ifndef CGUI_H
#define CGUI_H

// CEGUI disabled - library not available on modern systems
// Original code used CEGUI 0.7.5 which is obsolete

namespace CEGUI{

	class CGUI{
	public:

		CGUI();
		~CGUI();

		bool GUIInitialize();
		bool GUIRender();
		bool m_Initialized;

	protected:
		void* m_pRenderer;
	};
};

#endif	//CGUI_H