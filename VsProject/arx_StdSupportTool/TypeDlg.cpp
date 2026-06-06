// BarTypeDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TypeDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CBarTypeDlg dialog

TypeDlg::TypeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(TypeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CBarTypeDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_index  = 0;
	m_post.x = 0;
	m_post.y = 0;
}


void TypeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(TypeDlg)
	DDX_Control(pDX, IDC_SCROLLBAR, m_ScrollBar);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(TypeDlg, CDialog)
	//{{AFX_MSG_MAP(TypeDlg)
	ON_WM_VSCROLL()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_IMAGE1, OnImage1)
	ON_BN_CLICKED(IDC_IMAGE2, OnImage2)
	ON_BN_CLICKED(IDC_IMAGE3, OnImage3)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBarTypeDlg message handlers


BOOL TypeDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	//////////////////////////////////////
	/// 스크롤 설정
	//////////////////////////////////////
	int CNT = m_imageList.GetSize();

	SCROLLINFO info;
	info.fMask = SIF_PAGE|SIF_RANGE;
	info.nMin = 1;
	info.nMax =  CNT - (3-1);
	info.nPage = 1;
	if (!m_ScrollBar.SetScrollInfo(&info, true))
		m_ScrollBar.SetScrollRange(info.nMin, info.nMax, true);
	m_ScrollBar.SetScrollPos(1);
	//////////////////////////////////////
	m_CurScrollPos = 0;

	//--- 윈도우 위치이동
	if (m_post.x && m_post.y)
		SetWindowPos(NULL, m_post.x, m_post.y, 0,0, SWP_NOZORDER | SWP_NOSIZE);

	SetFocus();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void TypeDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	setImage();
}

void TypeDlg::LoadBitmap(CBitmap& Bitmap, int image, LPCTSTR simage)
{
	simage ? Bitmap.LoadBitmap(simage) : Bitmap.LoadBitmap(image);
}

//--- 전체 이미지 리스트를 만든다.
void TypeDlg::setImage()
{
	int index=0, in=0;
	int CNT = m_imageList.GetSize();
	int idArr[] = { IDC_IMAGE1, IDC_IMAGE2, IDC_IMAGE3 };

	for (in=m_CurScrollPos; index<3 && in<CNT; in++)
	{
		int image = m_imageList[in];
		m_Bitmap[index].DeleteObject();
		LoadBitmap(m_Bitmap[index], image);
		((CButton*)GetDlgItem(idArr[index]))->SetBitmap(m_Bitmap[index]);

		index++;
	}

	//--- 없는것은 clear한다. 
	for (in=index; in<3; in++)
	{
		m_Bitmap[in].DeleteObject();
		((CButton*)GetDlgItem(idArr[in]))->SetBitmap(m_Bitmap[in]);
	}
}


void TypeDlg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iMaxPos = m_imageList.GetSize() - (3-1);
	int curpos = pScrollBar->GetScrollPos();
	bool Invalid = false;

	switch (nSBCode) 
	{
		case SB_LINEDOWN:
			if (curpos-1 == iMaxPos) break;
			if (curpos < iMaxPos) curpos++;
			Invalid = true;
			break;
		case SB_LINEUP:
			if (curpos==1) break;
			if (curpos>1) curpos--;
			else curpos = 1;
			Invalid = true;
			break;
		case SB_PAGEDOWN:
			break;
		case SB_PAGEUP:
			break;
		case SB_THUMBPOSITION:   //---- BAR를 잡고 움직인것
			if (curpos != (int)nPos) 
			{
				Invalid = true;
				curpos = nPos;
			}
			break;
		case SB_THUMBTRACK:      //---- BAR를 누른것
			if ((int)nPos < 1 || (int)nPos > iMaxPos) break;
			if (curpos != (int)nPos) 
			{
				Invalid = true;
				curpos = nPos;
			}
			break;
	}

	if (curpos < 1) curpos = 1;
	if (curpos > iMaxPos) curpos = iMaxPos;

	pScrollBar->SetScrollPos(curpos);
	m_CurScrollPos = curpos-1;
	if (Invalid)
		setImage();

	CDialog::OnVScroll(nSBCode, nPos, pScrollBar);
}


void TypeDlg::OnImage1() 
{
	SetSelect(0);
}

void TypeDlg::OnImage2() 
{
	SetSelect(1);
}

void TypeDlg::OnImage3() 
{
	SetSelect(2);
}

void TypeDlg::SetSelect(int index)
{
	int CNT = m_imageList.GetSize();
	if (index < CNT-m_CurScrollPos)
		CDialog::EndDialog(m_imageList[m_CurScrollPos+index]);
}
