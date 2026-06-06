// EditCtrlEx.cpp : implementation file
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
#include "EditCtrlEx.h"
//#include "string.h" // blocked by lado


#include <fstream>	//-- by iknow... 2006.5.22 --//	#include "fstream.h"	

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEditCtrlEx

CEditCtrlEx::CEditCtrlEx()
{
	m_option = 0;
	m_maxline = 0;
}

CEditCtrlEx::~CEditCtrlEx()
{
}


BEGIN_MESSAGE_MAP(CEditCtrlEx, CEdit)
	//{{AFX_MSG_MAP(CEditCtrlEx)
	ON_WM_KEYDOWN()
	ON_CONTROL_REFLECT(EN_SETFOCUS, OnSetfocus)
	ON_WM_CHAR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CEditCtrlEx message handlers

void CEditCtrlEx::Initialize(int option) //int LimitCharOnLine)
{
	m_option = option;
	
	CEdit::CanUndo();
	CEdit::LimitText(0);
}


void CEditCtrlEx::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	if (nChar == _T('\t') && GetKeyState(VK_CONTROL) >= 0) {
		ReplaceSel(_T("\t"));
		return;
	}
	int count;
	if (nChar == 13 && m_option) {
		count = CEdit::GetLineCount();
		if (count >= m_maxline) return;
	}

	CEdit::OnChar(nChar, nRepCnt, nFlags);
}

void CEditCtrlEx::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	if (nChar == _T('\t') && GetKeyState(VK_CONTROL) >= 0) {
		ReplaceSel(_T("\t"));
		return;
	}
	int count;
	if (nChar == 13 && m_option) {
		count = CEdit::GetLineCount();
		if (count >= m_maxline) return;
	}

	CEdit::OnKeyDown(nChar, nRepCnt, nFlags);
}

int CEditCtrlEx::LineLength(int nLine)
{
	return CEdit::LineLength(nLine);
}

//현재의 줄 다음에 추가한다.
void CEditCtrlEx::AddLine(CString str)
{
	CEdit::OnKeyDown(VK_END, 1, 2062); //해당 줄의 끝으로 보낸다.

	if (CEdit::LineLength(-1)) //현재의 라인..
		//CEdit::OnKeyDown(VK_RETURN, 1, 2076);
		str = _T("\r\n") + str;

	CEdit::ReplaceSel(str, TRUE);
}

void CEditCtrlEx::OnSetfocus() 
{
}

void CEditCtrlEx::SetMaxLine(long count)
{
	m_maxline = count;
}

bool CEditCtrlEx::FileSave(CString fname)
{
TRY {    
	//-- by iknow... 2006.5.22 --//	???
	fstream SF(fname, ios::out | ios::trunc);
	//fstream SF(fname, ios::out | ios::trunc, filebuf::sh_write | filebuf::sh_read);
	if (!SF.is_open()) return false;
	long linecount = CEdit::GetLineCount(), line=0;
	TCHAR *Buffer=NULL;
	CString str;
	while (line < linecount) {
		long lineindex  = CEdit::LineIndex(line);
		//long linelength = CEdit::LineLength(lineindex);
		long linelength = CEdit::LineLength(lineindex)*2; // modified by lado - for R16
		if (linelength) {
			Buffer = new TCHAR [linelength+1];
			CEdit::GetLine(line, Buffer, linelength);
		//	*(Buffer+linelength) = _T('\0'); // blocked by lado - for R16
			if (linelength) SF << Buffer;
		}
		line++;
		if (line < linecount) //ar << '\n'; 
			SF << _T("\n");
		if (Buffer) {
			delete [] Buffer;
			Buffer = NULL;
		}
	}
	SF.close();	
}	
CATCH( CFileException, e) {    
	CString msg;

	msg.Format(_T("화일 생성 오류\n%s"), e->m_cause);
	AfxMessageBox(msg, MB_ICONSTOP);
	return false;
}
END_CATCH
	return true;
}

bool CEditCtrlEx::FileOpen(CString fname)
{
TRY {    
	CFile loadfile(fname, CFile::modeRead);
	CArchive ar(&loadfile, CArchive::load, 4096, NULL);

	CString rString;

	BOOL status, First = TRUE;
	while (1) {
		status = ar.ReadString(rString);
		if (!status) break;
		if (!First)	{
			CEdit::OnKeyDown(VK_END, 1, 2062); //해당 줄의 끝으로 보낸다.
			rString = _T("\r\n")+rString;
		} else First = FALSE;
		CEdit::ReplaceSel(rString, FALSE);
	} 
	
	ar.Close();
	loadfile.Close();
}	
CATCH( CFileException, e) {    
	CString msg;

	msg.Format(_T("화일 읽기 오류\n%s"), e->m_cause);
	AfxMessageBox(msg, MB_ICONSTOP);
	return false;
}
END_CATCH
	return true;
}

long CEditCtrlEx::GetMaxLine()
{
	return m_maxline;
}
