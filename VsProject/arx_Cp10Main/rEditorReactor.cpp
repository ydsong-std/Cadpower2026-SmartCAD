
#include "StdAfx.h"
#include "rEditorReactor.h"
#include "MenuFunc.h"

BOOL g_bFirstRibbonDisplayed = FALSE;
BOOL g_bFirstMenuDispalayed = FALSE;



//-----------------------------------------------------------------------------
EditorReactor::EditorReactor(const bool autoInitAndRelease)
{
	m_autoInitAndRelease = autoInitAndRelease;
	if (m_autoInitAndRelease)
		if (NULL != acedEditor)
			acedEditor->addReactor(this);
		else
			m_autoInitAndRelease = false;
}

//-----------------------------------------------------------------------------
EditorReactor::~EditorReactor()
{
	if (m_autoInitAndRelease)
		if (NULL != acedEditor)
			acedEditor->removeReactor(this);
}

//-----------------------------------------------------------------------------

void EditorReactor::sysVarChanged(const TCHAR* varName, Adesk::Boolean success)
{
	//ryu code : 메뉴를 보이게 하기 위해서
//	if(CPX::v2009<=AcInfoVersion())
	{
		//CString str;
		//str.Format(_T("sysVarChanged : %s"), varName);
		//AfxMessageBox(str);

		if(_tcsicmp(varName, _T("RIBBONSTATE"))==0 && !g_bFirstRibbonDisplayed){
			if(success == Adesk::kTrue){
				int bSet = 0;
				get_var_int(_T("RIBBONSTATE"), bSet);
				if(bSet == 1){
					ads_queueexpr(_T("(command \"menubar\" \"1\")"));
					g_bFirstRibbonDisplayed = TRUE;
				}
			}
		}
		
		if(_tcsicmp(varName, _T("MENUBAR"))==0 && !g_bFirstMenuDispalayed){
			if(success == Adesk::kTrue){
				int bSet = 0;
				get_var_int(_T("MENUBAR"), bSet);
				if(bSet == 0){
					ads_queueexpr(_T("(command \"menubar\" \"1\")"));
					g_bFirstMenuDispalayed = TRUE;
				}
			}
		}
	}

	if (_tcsicmp(varName, _T("WSCURRENT"))==0)
	{		
		int nVal = GetCurrentMenu();
		UnLoadMenuFunc((nVal==-1)?1:nVal);
	}	
}

void EditorReactor::sysVarWillChange(const TCHAR* varName)
{
	
}





