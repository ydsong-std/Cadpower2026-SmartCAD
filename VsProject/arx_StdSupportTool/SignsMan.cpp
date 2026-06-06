#include "StdAfx.h"
#include "SignsMan.h"
#include "SignDraw.h"
#include "PsedDlg.h"
#include "DwgNameDlg.h"
#include "RoomNameDlg.h"
#include "WindowSignDlg.h"

SignMan::SignMan()
{

}

SignMan::~SignMan()
{

}

void SignMan::DrawSignNameDwg()
{
	DwgNameData sData;
	sData.Load();

	DwgNameDlg dlg(&sData);

	if(dlg.DoModal() == IDOK)
	{
		SignDraw sDraw;
		
		sDraw.m_pDND = &sData;
		sDraw.DrawDwgNameMain();

		sData.Save();
	}
}

void SignMan::DrawSignRoomName()
{
	RoomNameData sData;
	sData.Load();

	RoomNameDlg dlg(&sData);
	if(dlg.DoModal() == IDOK)
	{
		SignDraw sDraw;
		
		sDraw.m_pRND = &sData;
		sDraw.DrawRoomNameMain();

		sData.Save();
	}
}

void SignMan::DrawSignSpread()
{
	PsedData sData;
	sData.Load();

	PsedDlg dlg(&sData);

	if(dlg.DoModal() == IDOK)
	{
		SignDraw sDraw;
		
		sDraw.m_pPD = &sData;
		sDraw.DrawPsedMain();

		sData.Save();
	}
}

void SignMan::DrawSignWindow()
{
	WindowSignData sData;
	sData.Load();

	WindowSignDlg dlg(&sData);

	if(dlg.DoModal() == IDOK)
	{
		SignDraw sDraw;

		sDraw.m_pWSD = &sData;
		sDraw.DrawWinSignMain();

		sData.Save();
	}
}