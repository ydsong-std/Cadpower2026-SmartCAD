#include "stdafx.h"
#include "guibaroffice.h"
#include "resource.h"
#include "WorkPanelAgg.h"
#include "ResentFileFunc.h" // added by lado

extern Adesk::Boolean acedPostCommand(const TCHAR *szCommand); // added by lado    

CGuiBarOffice::CGuiBarOffice(void)
{
}

CGuiBarOffice::~CGuiBarOffice(void)
{
}

#define ID_DOC 992
#define ID_DOCBLAN 994
#define ID_DOCWEB  995

BEGIN_MESSAGE_MAP(CGuiBarOffice, CGuiOfficeBar)
	//{{AFX_MSG_MAP(CMyBar)
	ON_WM_CREATE()
	ON_COMMAND(ID_DOC,OnOpenDoc)
	ON_COMMAND(ID_DOCBLAN,OnNuevoDoc)
	ON_COMMAND(ID_DOCWEB,OnNuevoWeb)
/*
	ON_COMMAND(9990,OnBtn0)
	ON_COMMAND(9991,OnBtn1)
	ON_COMMAND(9992,OnBtn2)
	ON_COMMAND(9993,OnBtn3)
	ON_COMMAND(9994,OnBtn4)
	ON_COMMAND(9995,OnBtn5)
	ON_COMMAND(9996,OnBtn6)
	ON_COMMAND(9997,OnBtn7)
	ON_COMMAND(9998,OnBtn8)
	ON_COMMAND(9999,OnBtn9)
*/
	ON_COMMAND_RANGE(9000, 9999, OnButtons) // modified by lado
	//}}AFX_MSG_MAP
	ON_WM_WINDOWPOSCHANGED()
	ON_WM_SIZE()
	ON_WM_TIMER()
	
END_MESSAGE_MAP()
/*
void CGuiBarOffice::OnBtn0()
{
	//OpenDwgFile("c:\\test.dwg");
	AfxMessageBox("0");
}
void CGuiBarOffice::OnBtn1()
{
	AfxMessageBox("1");
}
void CGuiBarOffice::OnBtn2()
{
	AfxMessageBox("2");
}
void CGuiBarOffice::OnBtn3()
{
	AfxMessageBox("3");
}
void CGuiBarOffice::OnBtn4()
{
	AfxMessageBox("4");
}
void CGuiBarOffice::OnBtn5()
{
	AfxMessageBox("5");
}
void CGuiBarOffice::OnBtn6()
{
	AfxMessageBox("6");
}
void CGuiBarOffice::OnBtn7()
{
	AfxMessageBox("7");
}
void CGuiBarOffice::OnBtn8()
{
	AfxMessageBox("8");
}
void CGuiBarOffice::OnBtn9()
{
	AfxMessageBox("9");
}
*/
void CGuiBarOffice::OnButtons(UINT nID)
{
	POSITION pos = m_lstFiles.FindIndex(nID-9000);
	if (!pos) return;

	CString strFile = m_lstFiles.GetAt(pos);

	if (!strFile.IsEmpty()) OpenDwgFile(strFile);
} // modified by lado

void CGuiBarOffice::OnMenu()
{
//	AfxMessageBox("Menu");
}

void CGuiBarOffice::OnBack()
{
//	m_wndPanel.ShowWindow(SW_HIDE);
//	m_ctClassView.ShowWindow(SW_SHOW);
//	ShowTitle("프로젝트 파일");
	acedPostCommand(_T("\x1B\x1B")); // 일단은... - by lado   
}

void CGuiBarOffice::OnForWard()
{
//	m_ctClassView.ShowWindow(SW_HIDE);
//	m_wndPanel.ShowWindow(SW_SHOW);
//	CString stTitle;
//	stTitle.LoadString(IDS_WP_FILEMANAGER);
//	ShowTitle(stTitle);
	acedPostCommand(_T("\x1B\x1B")); // 일단은... - by lado   
}

void CGuiBarOffice::OnOpenDoc()
{
	
}
void CGuiBarOffice::OnNuevoDoc()
{
	//GetParentFrame()->SendMessage(ID_FILE_NEW);
}
void CGuiBarOffice::OnNuevoWeb(){}


int CGuiBarOffice::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	
	if (CGuiOfficeBar::OnCreate(lpCreateStruct) == -1)
		return -1;
	SetSupporMultiView();
/*	
	//CString stPath = GetAppPathEx::GetAppPath("CpUtWorkPanel.Arx");
	char stPath[_MAX_PATH];	GetMyPath(stPath); // modified by lado
	//AfxMessageBox(msg);

	char path[_MAX_PATH];
	char dir[_MAX_DIR], drive[_MAX_DRIVE], fname[_MAX_FNAME], ext[_MAX_EXT];
    _splitpath(stPath , drive, dir, fname, ext);
    _makepath(path, drive, dir, fname, "ini");

	CFileFind ff;
	ff.FindFile(path);
	int b = ff.FindNextFile();
	if(b == 1)
	{
		//CProfile pro;
		int nNum;
		//pro.LoadPro("RecentFiles", "num", nNum, 0, path);
		_LoadPro("RecentFiles", "count", nNum, 0, path); // modified by lado
	}
*/
	const DWORD dwStyle =WS_CHILD | WS_VISIBLE;
	//m_ArrButtons[0].SetEnabled(FALSE);
	//m_ArrButtons[1].SetEnabled(FALSE);
	//Usted puede tener multiples ventanas hijas
	//y controlarlas con SW_HIDE y SW_SHOW

	if (!m_wndPanel.Create(dwStyle,CRect(0,0,0,0),this,9992))
		return -1;

	if (!m_ctClassView.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,124))
		return -1;
	m_TreeGaleria=(CTreeCtrl* )m_ctClassView.AddComponen(RUNTIME_CLASS(CTreeCtrl),3, TVS_HASLINES | 
								TVS_LINESATROOT | TVS_HASBUTTONS );
	m_ctClassView.ShowWindow(SW_HIDE);
	m_wndPanel.SetImageList(IDB_FILEVIEW,16, 0, RGB (255, 0, 0));

	m_wndPanel.Addlabel(9990,&m_ArrLabels[0]);
	m_ArrLabels[0].SetCaption(_T("최근 파일"));   

/*	for(int i=0; i<10; i++)
	{
		CString fname;
		fname.Format("A-평면-01%d.dwg",i);
		m_wndPanel.AddImageLink(9990+i,-1,&m_ArrLinks[i]);	
		m_ArrLinks[i].SetCaption(fname);
		m_ArrLinks[i].AjustRightText(16);
	//	m_ArrLinks[i].EnableWindow(FALSE);
	}

	for( i=10; i<20; i++)
	{
		CString fname;
		fname.Format("배치도 0912%d.dwg",i);
		m_wndPanel.AddImageLink(9990+i,-1,&m_ArrLinks[i]);	
		m_ArrLinks[i].SetCaption(fname);
		m_ArrLinks[i].AjustRightText(16);
	}

	for( i=20; i<30; i++)
	{
		CString fname;
		fname.Format("상세도-01%d.dwg",i);
		m_wndPanel.AddImageLink(9990+i,-1,&m_ArrLinks[i]);	
		m_ArrLinks[i].SetCaption(fname);
		m_ArrLinks[i].AjustRightText(16);
	}*/ // blocked by lado

	InitList(); // added by lado

/*	char chName[10][30]{"기단", "기둥", "공포", "석가래", "처마"}; 
	for(int i=0; i<5; i++)
	{
		CString fname;
		fname.Format("%s",chName[i]);
		m_wndPanel.AddImageLink(9990+i,-1,&m_ArrLinks[i]);	
		m_ArrLinks[i].SetCaption(fname);
		m_ArrLinks[i].AjustRightText(16);
	}
*/
/*	m_wndPanel.AddImageLink(992,0,&m_ArrLinks[0]);	
	m_ArrLinks[0].SetCaption("22");
	m_wndPanel.Addlabel(993,&m_ArrLabels[1]);
	m_ArrLabels[1].SetCaption("프로젝트 파일");
	m_wndPanel.AddImageLink(ID_FILE_NEW,1,&m_ArrLinks[1]);	
	m_ArrLinks[1].SetCaption("Documento en blanco");
	m_wndPanel.AddImageLink(995,2,&m_ArrLinks[2]);	
	m_ArrLinks[2].SetCaption("Pagina Web en blanco");
	m_wndPanel.AddImageLink(996,0,&m_ArrLinks[3]);	
	m_ArrLinks[3].SetCaption("Mensaje de correo electronico");
	m_wndPanel.Addlabel(997,&m_ArrLabels[2]);
	m_ArrLabels[2].SetCaption("Nuevo a partir de un documento existente");
	m_wndPanel.AddImageLink(998,1,&m_ArrLinks[4]);	
	m_ArrLinks[4].SetCaption("Elegir documento");
	m_wndPanel.AddImageLink(999,-1,&m_ArrLinks[5]);	
	m_ArrLinks[5].SetCaption("Mi nuevo documento 1");
	m_ArrLinks[5].AjustRightText(16);
	m_wndPanel.AddImageLink(998,-1,&m_ArrLinks[6]);	
	m_ArrLinks[6].SetCaption("Mi nuevo documento 2");
	m_ArrLinks[6].AjustRightText(16);
	m_wndPanel.AddImageLink(998,-1,&m_ArrLinks[7]);	
	m_ArrLinks[7].SetCaption("Mi nuevo documento 3");
	m_ArrLinks[7].AjustRightText(16);*/
	CString stTitle;
	stTitle.LoadString(IDS_WP_FILEMANAGER);
	ShowTitle(stTitle);
	return 0;
}
void CGuiBarOffice::OnWindowPosChanged(WINDOWPOS* lpwndpos)
{
	UpdateChilds();
	CGuiOfficeBar::OnWindowPosChanged(lpwndpos);
	// TODO: Add your message handler code here
}

void CGuiBarOffice::UpdateChilds()
{
	CRect rc;
	GetClientRect(rc);
	CWnd* pWnd = GetWindow(GW_CHILD);
	while (pWnd != NULL)
    {
        if (pWnd->IsWindowVisible())
		{
			pWnd->MoveWindow(rc);
			break;
		}
            pWnd=pWnd->GetWindow(GW_HWNDNEXT);
	}
}
void CGuiBarOffice::OnSize(UINT nType, int cx, int cy)
{
	
	UpdateChilds();
	CGuiOfficeBar::OnSize(nType, cx, cy);
	//nunca utilice el timer 1 porque es utilizado por la ventana padre
	//para manejar los botones de control
	SetTimer(100,100,NULL);
	// TODO: Add your message handler code here
}

void CGuiBarOffice::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default
	KillTimer(100);
	UpdateChilds();
	CGuiOfficeBar::OnTimer(nIDEvent);
}

bool CGuiBarOffice::OpenDwgFile(LPCTSTR lpctDPNE)
{
	// SDI. 
	// Is Opened File.
//	AfxMessageBox(lpctDPNE);
//	if(WorkPanelAgg::IsOpened(lpctDPNE)) return false; // blocked by lado
	if(!WorkPanelAgg::OpenDoc(lpctDPNE)) return false;
	return true;
}

void CGuiBarOffice::InitList()
{
	GetResentFile(m_lstFiles);

	int i=0;
	POSITION pos = m_lstFiles.GetHeadPosition();
	while (pos && i<30) {
		CString fname = m_lstFiles.GetNext(pos);
		m_wndPanel.AddImageLink(9000+i,-1,&m_ArrLinks[i]);	
		m_ArrLinks[i].SetCaption(fname);
		m_ArrLinks[i].SetToolTip(fname);
		m_ArrLinks[i].AjustRightText(16);
		i++;
	}
} // added by lado
