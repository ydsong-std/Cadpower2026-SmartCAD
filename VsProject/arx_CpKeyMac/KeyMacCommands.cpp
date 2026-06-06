//
// ObjectARX defined commands

#include "StdAfx.h"
#include "StdArx.h"


//-- by iknow... 2004.12.10 --//	refactoring...
//void set_var_int(const char* var, int value)
//{
//	struct resbuf rb;
//	rb.restype = RTSHORT;
//	rb.resval.rint = value;
//	ads_setvar(var, &rb);
//}

void STRETCH_CROSSING()
{
	// TODO: Implement the command
	ads_printf(_T("(KEY)STRETCH - Crossing"));

	ads_command(RTSTR, _T("_.STRETCH"), RTSTR, _T("c"), RTNONE);
}

// This is command 'ARRAY_RECT'
void ARRAY_RECT()
{
	// TODO: Implement the command
	ads_printf(_T("(KEY)ARRAY - Rect"));	

	ads_name ssname;
	if (ads_ssget(NULL, NULL, NULL, NULL, ssname) != RTNORM) return;
	ads_command(RTSTR, _T("_.ARRAY"), RTSTR, _T("p"), RTSTR, _T(""), RTSTR, _T("r"),	
		RTSTR, PAUSE, RTSTR, PAUSE, RTSTR, PAUSE, RTSTR, PAUSE, RTNONE);
	ads_ssfree(ssname);
}

// This is command 'ARRAY_POLAR'
void ARRAY_POLAR()
{
	// TODO: Implement the command
	ads_printf(_T("(KEY)ARRAY - Rect"));	

	ads_name ssname;
	if (ads_ssget(NULL, NULL, NULL, NULL, ssname) != RTNORM) return;
	ads_command(RTSTR, _T("_.ARRAY"), RTSTR, _T("p"), RTSTR, _T(""), RTSTR, _T("p"),	
		RTSTR, PAUSE, RTSTR, PAUSE, RTSTR, PAUSE, RTSTR, PAUSE, RTNONE);
	ads_ssfree(ssname);
}

// This is command 'OSNAP_NONE'
void OSNAP_NONE()
{
	// TODO: Implement the command
	ads_printf(_T("(KEY) OSNAP - None"));	

	set_var_int(_T("OSMODE"), 0);	
}

// This is command 'OSNAP_END'
void OSNAP_END()
{
	// TODO: Implement the command
	ads_printf(_T("(KEY) OSNAP - End"));	

	set_var_int(_T("OSMODE"), 1);	
}

// This is command 'OSNAP_MID'
void OSNAP_MID()
{
	// TODO: Implement the command
	ads_printf(_T("(KEY) OSNAP - Mid"));	

	set_var_int(_T("OSMODE"), 2);	
}

// This is command 'OSNAP_INT'
void OSNAP_INT()
{
	// TODO: Implement the command
	ads_printf(_T("(KEY) OSNAP - Int"));	

	set_var_int(_T("OSMODE"), 32);	
}

// This is command 'OSNAP_PER_INT'
void OSNAP_PER_INT()
{
	// TODO: Implement the command
	ads_printf(_T("(KEY) OSNAP - Per,Int"));	

	set_var_int(_T("OSMODE"), 160);	
}

// This is command 'OSNAP_END_INT'
void OSNAP_END_INT()
{
	// TODO: Implement the command
	ads_printf(_T("(KEY) OSNAP - End,Int"));	

	set_var_int(_T("OSMODE"), 33);	
}

// This is command 'VIEW_SAVE'
void VIEW_SAVE()
{
	// TODO: Implement the command
	ads_printf(_T("(KEY) VIEW - Save"));	

	ads_command(RTSTR, _T("_.view"), RTSTR, _T("s"), RTSTR, PAUSE, RTNONE);	
}

// This is command 'VIEW_RESTORE'
void VIEW_RESTORE()
{
	// TODO: Implement the command
	ads_printf(_T("(KEY) VIEW - Restore"));	

	ads_command(RTSTR, _T("_.view"), RTSTR, _T("r"), RTSTR, PAUSE, RTNONE);	
}

// This is command 'ZOOM_ALL'
void ZOOM_ALL()
{
	// TODO: Implement the command
	set_var_int(_T("CMDECHO"), 0);	

	ads_printf(_T("(KEY) ZOOM - All"));	

	ads_command(RTSTR, _T("_.zoom"), RTSTR, _T("a"), RTNONE);	

	set_var_int(_T("CMDECHO"), 1);	
}

// This is command 'ZOOM_DYNAMIC'
void ZOOM_DYNAMIC()
{
	// TODO: Implement the command
	set_var_int(_T("CMDECHO"), 0);	

	ads_printf(_T("(KEY) ZOOM - Dynamic"));	

	ads_command(RTSTR, _T("_.zoom"), RTSTR, _T("d"), RTNONE);	

	set_var_int(_T("CMDECHO"), 1);	
}

// This is command 'ZOOM_EXTENTS'
void ZOOM_EXTENTS()
{
	// TODO: Implement the command
	set_var_int(_T("CMDECHO"), 0);	

	ads_printf(_T("(KEY) ZOOM - Extents"));	

	ads_command(RTSTR, _T("_.zoom"), RTSTR, _T("e"), RTNONE);	

	set_var_int(_T("CMDECHO"), 1);	
}

// This is command 'ZOOM_WINDOW'
void ZOOM_WINDOW()
{
	// TODO: Implement the command
	set_var_int(_T("CMDECHO"), 0);	

	ads_printf(_T("(KEY) ZOOM - Window"));	

	ads_command(RTSTR, _T("_.zoom"), RTSTR, _T("w"), RTNONE);	

	set_var_int(_T("CMDECHO"), 1);	
}

// This is command 'ZOOM_PREVIOUS'
void ZOOM_PREVIOUS()
{
	// TODO: Implement the command
	set_var_int(_T("CMDECHO"), 0);	

	ads_printf(_T("(KEY) ZOOM - Previous"));	

	acDocManager->sendStringToExecute(acDocManager->curDocument(), _T("_.zoom p "), false, true, false);
	
	//ads_command(RTSTR, _T("_.zoom"), RTSTR, _T("p"), RTNONE);	

	set_var_int(_T("CMDECHO"), 1);	
}

//-- by iknow... 2004.07.28 --//
// TextTools ∑Œ »Æ¿Â ¿Ã¿¸..
//
//
// This is command 'DANSUNTEXT'
//void DansunText()
//{
//	// TODO: Implement the command
//	ads_printf("(KEY)Text - Dansun");
//
//	ads_command(RTSTR, "dtext", RTSTR, "s", RTSTR, "whgtxt", RTNONE);
//}
//
// This is command 'BOKSUNTEXT'
//void BoksunText()
//{
//	// TODO: Implement the command
//	ads_printf("(KEY)Text - Boksun");
//
//	ads_command(RTSTR, "dtext", RTSTR, "s", RTSTR, "whgdtxt", RTNONE);
//}
//
// This is command 'BATANGTEXT'
//void BatangText()
//{
//	// TODO: Implement the command
//	ads_printf("(KEY)Text - Batang");
//
//	ads_command(RTSTR, "dtext", RTSTR, "s", RTSTR, "πŸ≈¡√º", RTNONE);
//}
//
// This is command 'DODUMTEXT'
//void DodumText()
//{
//	// TODO: Implement the command
//	ads_printf("(KEY)Text - Dodum");
//
//	ads_command(RTSTR, "dtext", RTSTR, "s", RTSTR, "µ∏øÚ√º", RTNONE);
//}
//
// This is command 'GULIMTEXT'
//void GulimText()
//{
//	// TODO: Implement the command
//	ads_printf("(KEY)Text - Gulim");
//
//	ads_command(RTSTR, "dtext", RTSTR, "s", RTSTR, "±º∏≤√º", RTNONE);
//}
//
