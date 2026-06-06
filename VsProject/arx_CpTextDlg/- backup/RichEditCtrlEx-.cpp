// RichEditCtrlEx.cpp : implementation file
//
//해결해야 할일 : 
//		윈도우에 특정한 길이만큼만 입력이 가능하게 하고자 할때,
//		OnChar 메세지 처리부에서 라인 정보를 얻어와서 현재의 포지션이 
//		라인 중앙일경우 현라인의 길이가 설정길이보다 길경우 설정길이만큼 잘라서
//		나머지 부분을 다음라인과 합쳐서 밀어내는 기능과
//		현재의 위치가 설정길이를 넘어갈때 NewLine코드 생성기능.
//      ---> 디폴트로도 될것 같은데....... SetRect가 먹지 않음...
//		---> LimitText 기능은 전체 Edit상에서 쓰여질수 있는 문자의 갯수제한...

//디폴트 LimitText는 UINT_MAX이다.

#include "stdafx.h"
#include "RichEditCtrlEx.h"
#include "string.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define DELETE_EXCEPTION(e) do { e->Delete(); } while (0)

class _afxRichEditCookie
{
public:
	CArchive& m_ar;
	DWORD m_dwError;
	_afxRichEditCookie(CArchive& ar) : m_ar(ar) {m_dwError=0;}
};

/////////////////////////////////////////////////////////////////////////////
// CRichEditCtrlEx

CRichEditCtrlEx::CRichEditCtrlEx()
{
	m_option = 0;
	m_maxline = 0;
}

CRichEditCtrlEx::~CRichEditCtrlEx()
{
}


BEGIN_MESSAGE_MAP(CRichEditCtrlEx, CRichEditCtrl)
	//{{AFX_MSG_MAP(CRichEditCtrlEx)
	ON_WM_KEYDOWN()
	ON_CONTROL_REFLECT(EN_SETFOCUS, OnSetfocus)
	ON_WM_CHAR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRichEditCtrlEx message handlers

void CRichEditCtrlEx::Initialize(int option) //int LimitCharOnLine)
{
	//m_LimitCharOnLine = LimitCharOnLine;
	m_option = option;
	PARAFORMAT pf;
	pf.cbSize = sizeof(PARAFORMAT);
	pf.dwMask = PFM_TABSTOPS | PFM_ALIGNMENT;
	/*pf.dwMask = PFM_STARTINDENT | PFM_RIGHTINDENT | PFM_OFFSET | PFM_TABSTOPS;
	pf.dxStartIndent = 0;
	pf.dxOffset = 0;
	pf.dxRightIndent = 200;*/
	pf.wAlignment = PFA_CENTER;
	pf.cTabCount = MAX_TAB_STOPS;
	for( int itab = 0 ; itab < pf.cTabCount  ; itab++ )
		pf.rgxTabs[itab] = (itab + 1) * 1440/5 ;

	SetParaFormat( pf );

	CHARFORMAT cfDefault;
	cfDefault.cbSize = sizeof(cfDefault);
	cfDefault.dwEffects = CFE_PROTECTED; 
	cfDefault.dwMask = CFM_FACE | CFM_CHARSET | CFM_PROTECTED;
	cfDefault.yHeight = 200;
	cfDefault.bCharSet = HANGEUL_CHARSET; 
	_tcscpy(cfDefault.szFaceName, _T("MS Sans Serif")); // Unicode 2006.05

	SetDefaultCharFormat(cfDefault);
	
	SetEventMask(ENM_CHANGE | ENM_SELCHANGE | ENM_PROTECTED);

	CRichEditCtrl::CanUndo();
	CRichEditCtrl::LimitText(0);
}


void CRichEditCtrlEx::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	if (nChar == _T('\t') && GetKeyState(VK_CONTROL) >= 0) { // Unicode 2006.05
		ReplaceSel(_T("\t")); // Unicode 2006.05
		return;
	}
	int count;
	if (nChar == 13 && m_option) {
		count = CRichEditCtrl::GetLineCount();
		if (count >= m_maxline) return;
	}

	CRichEditCtrl::OnChar(nChar, nRepCnt, nFlags);
}

void CRichEditCtrlEx::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	if (nChar == _T('\t') && GetKeyState(VK_CONTROL) >= 0) { // Unicode 2006.05
		ReplaceSel(_T("\t")); // Unicode 2006.05
		return;
	}
	int count;
	if (nChar == 13 && m_option) {
		count = CRichEditCtrl::GetLineCount();
		if (count >= m_maxline) return;
	}

	CRichEditCtrl::OnKeyDown(nChar, nRepCnt, nFlags);
}

int CRichEditCtrlEx::LineLength(int nLine)
{
	return CRichEditCtrl::LineLength(nLine);
}

//현재의 줄 다음에 추가한다.
void CRichEditCtrlEx::AddLine(CString str)
{
	CRichEditCtrl::OnKeyDown(VK_END, 0, 0); //해당 줄의 끝으로 보낸다.
	CString line;

	if (CRichEditCtrl::GetTextLength())
		line = _T("\n") + str; // Unicode 2006.05
	else line = str;

	EDITSTREAM es = {(DWORD)&line, 0, EditStreamCallBack };

	// richEd is the rich edit control
	CRichEditCtrl::StreamIn( SF_TEXT | SFF_SELECTION , es);
}

void CRichEditCtrlEx::OnSetfocus() 
{
}

void CRichEditCtrlEx::SetMaxLine(long count)
{
	m_maxline = count;
}

bool CRichEditCtrlEx::FileSave(CString fname)
{
TRY {    
	CFile savefile(fname, CFile::modeCreate | CFile::modeWrite);
	CArchive ar(&savefile, CArchive::store, 4096, NULL);

	EDITSTREAM es = {0, 0, EditFileStreamCallBack};
	_afxRichEditCookie cookie(ar);
	es.dwCookie = (DWORD)&cookie;

	// richEd is the rich edit control
	CRichEditCtrl::StreamOut( SF_TEXT, es);
	
	ar.Close();
	savefile.Close();
}	
CATCH( CFileException, e) {    
	CString msg;

	msg.Format(_T("화일 생성 오류\n%s"), e->m_cause); // Unicode 2006.05
	AfxMessageBox(msg, MB_ICONSTOP);
	return false;
}
END_CATCH
	return true;
}

bool CRichEditCtrlEx::FileOpen(CString fname)
{
TRY {    
	CFile loadfile(fname, CFile::modeRead);
	CArchive ar(&loadfile, CArchive::load, 4096, NULL);

	EDITSTREAM es = {0, 0, EditFileStreamCallBack};
	_afxRichEditCookie cookie(ar);
	es.dwCookie = (DWORD)&cookie;

	// richEd is the rich edit control
	CRichEditCtrl::StreamIn( SF_TEXT | SFF_SELECTION, es);
	
	ar.Close();
	loadfile.Close();
}	
CATCH( CFileException, e) {    
	CString msg;

	msg.Format(_T("화일 읽기 오류\n%s"), e->m_cause); // Unicode 2006.05
	AfxMessageBox(msg, MB_ICONSTOP);
	return false;
}
END_CATCH
	return true;
}

//////////////EditStreamCallBack////////////////////////////
DWORD CALLBACK CRichEditCtrlEx::EditStreamCallBack(	DWORD dwCookie, 
										LPBYTE pbBuff, 
										LONG cb, 
										LONG *pcb )
{
	CString *pstr = (CString *)dwCookie;

	if( pstr->GetLength() < cb ) {
		*pcb = pstr->GetLength();
		memcpy(pbBuff, (LPCTSTR)*pstr, *pcb ); // Unicode 2006.05
		pstr->Empty();
	} else {
		*pcb = cb;
		memcpy(	pbBuff, (LPCTSTR)*pstr, *pcb ) ; // Unicode 2006.05
		*pstr = pstr->Right( pstr->GetLength() - cb ) ;
	}
	return 0;
}

DWORD CALLBACK CRichEditCtrlEx::EditFileStreamCallBack(	DWORD dwCookie, 
										LPBYTE pbBuff, 
										LONG cb, 
										LONG *pcb )
{
	_afxRichEditCookie* pCookie = (_afxRichEditCookie*)dwCookie;
	CArchive& ar = pCookie->m_ar;
	ar.Flush();
	DWORD dw = 0;
	*pcb = cb;
	TRY
	{
		if (ar.IsStoring())
			ar.GetFile()->WriteHuge(pbBuff, cb);
		else
			*pcb = ar.GetFile()->ReadHuge(pbBuff, cb);
	}
	CATCH(CFileException, e)
	{
		*pcb = 0;
		pCookie->m_dwError = (DWORD)e->m_cause;
		dw = 1;
		DELETE_EXCEPTION(e);
	}
	AND_CATCH_ALL(e)
	{
		*pcb = 0;
		pCookie->m_dwError = (DWORD)CFileException::generic;
		dw = 1;
		DELETE_EXCEPTION(e);
	}
	END_CATCH_ALL
	return dw;
}
////////////////////////////////////////////////////////////////////////

long CRichEditCtrlEx::GetMaxLine()
{
	return m_maxline;
}
