// DongleWarning.h : main header file for the DongleWarning DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CDongleWarningApp
// See DongleWarning.cpp for the implementation of this class
//

class CDongleWarningApp : public CWinApp
{
public:
	CDongleWarningApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
