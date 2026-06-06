/**************************************************************************************
  작 성 자 : 안 창근(Prodori)
  작성일자 : 1998-08-31
  수정일자 : 2002-09-04   
  Comments :
			버튼에 이미지를 간단하게 접목을 시키고 툴팁을 표현하기 위해서 만들어짐.
			라디오 버튼까지 처리하기 위해서 만들어진 이미지 버튼.

			Shade 기능은 CShadeButtonST에서 따와서 텍스트까지 같이 표현되도록 유도.


			CImgButton 클래스로 수정.. jpg 지원...
 **************************************************************************************/
// ImgButton.cpp : implementation file
//

#include "stdafx.h"
#include "ImgButton.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CImgButton

CImgButton::CImgButton()
{
	m_bkColor = ::GetSysColor(COLOR_BTNFACE);
	m_textColor = RGB(0, 0, 0);
}

CImgButton::~CImgButton()
{
	m_ToolTip.DestroyWindow();
}


BEGIN_MESSAGE_MAP(CImgButton, CButton)
	//{{AFX_MSG_MAP(CImgButton)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CImgButton message handlers

bool CImgButton::SetBitmap(UINT nID, bool bStretch, COLORREF transColor)
{
	CBitmap BMP;
	BMP.LoadBitmap(nID);
	if (BMP.GetSafeHandle()==NULL) return false;
	return SetBitmap(BMP, bStretch, transColor);
}

bool CImgButton::SetBitmap(CString filename, bool bStretch, COLORREF transColor)
{
	CString strExt = filename.Right(4);
	if (!strExt.CompareNoCase(_T(".bmp"))) {	
		HBITMAP hbitmap;
		hbitmap = (HBITMAP)::LoadImage(AfxGetInstanceHandle(), filename,
			IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE|LR_CREATEDIBSECTION);
		if (hbitmap == NULL) return false;
		CBitmap BMP;
		BMP.Attach(hbitmap);
		return SetBitmap(BMP, bStretch, transColor);
	}
	
	IPicture *gpPicture = NULL;	
    {
		// open file
		HANDLE hFile = CreateFile(filename/*szFile*/, GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL);
		_ASSERTE(INVALID_HANDLE_VALUE != hFile);
		
		// get file size
		DWORD dwFileSize = GetFileSize(hFile, NULL);
		_ASSERTE(-1 != dwFileSize);
		
		LPVOID pvData = NULL;
		// alloc memory based on file size
		HGLOBAL hGlobal = GlobalAlloc(GMEM_MOVEABLE, dwFileSize);
		_ASSERTE(NULL != hGlobal);
		
		pvData = GlobalLock(hGlobal);
		_ASSERTE(NULL != pvData);
		
		DWORD dwBytesRead = 0;
		// read file and store in global memory
		BOOL bRead = ReadFile(hFile, pvData, dwFileSize, &dwBytesRead, NULL);
		_ASSERTE(FALSE != bRead);
		GlobalUnlock(hGlobal);
		CloseHandle(hFile);
		
		LPSTREAM pstm = NULL;
		// create IStream* from global memory
		HRESULT hr = CreateStreamOnHGlobal(hGlobal, TRUE, &pstm);
		_ASSERTE(SUCCEEDED(hr) && pstm);
		
		// Create IPicture from image file
		if (gpPicture)
			gpPicture->Release();
		hr = ::OleLoadPicture(pstm, dwFileSize, FALSE, IID_IPicture, (LPVOID *)&gpPicture);
		//
		// End of code taken from Loadpic sample
		//
        pstm->Release();
        if (SUCCEEDED(hr) && gpPicture)
        {
            HBITMAP bmp = NULL;
            gpPicture->get_Handle((OLE_HANDLE *)&bmp);
            if (bmp)
            {
				CBitmap BMP;
				BMP.Attach(bmp);
				return SetBitmap(BMP, bStretch, transColor);				
            }
        }
    }
	return false;
}

bool CImgButton::SetBitmap(CBitmap &BMP, bool bStretch, COLORREF transColor)
{
	if (BMP.GetSafeHandle()==NULL) return false;
	if (GetBitmap()) ::DeleteObject(GetBitmap());
	ModifyStyle(0, BS_BITMAP);
	//Bitmap Size와 버튼 크기를 고려해서 Bitmap 원형이 깨지지 않게 만든다.
	
	BITMAP bm;
	BMP.GetBitmap(&bm);
	//Bitmap Size와 버튼 크기를 고려해서 Bitmap 원형이 깨지지 않게 만든다.
	CSize bsize;
	CRect rect;
	GetClientRect(rect); //Button Size
	
	//rect.DeflateRect(3, 3);
	if (bStretch) { //Bitmap 크기를 Button에 맞춘다.
		long value1, value2;
		double scale;

		//Scale
		bsize.cx = bm.bmWidth;
		bsize.cy = bm.bmHeight;
		if (bsize.cx > bsize.cy) {
			value1 = rect.Width();
			value2 = bsize.cx;
		} else {
			value1 = rect.Height();
			value2 = bsize.cy;
		}
		if (value2)
			scale = (double)value1 / (double)value2;
		else scale = 1;
		bsize.cx = (int)(bsize.cx * scale)-1;
		bsize.cy = (int)(bsize.cy * scale)-1;
	} else {
		bsize.cx = bm.bmWidth;
		bsize.cy = bm.bmHeight;
	} 	

	CClientDC dc(this);

	CDC dcMem1, dcMem2;
	if (!dcMem1.CreateCompatibleDC(&dc)) return false;
	if (!dcMem2.CreateCompatibleDC(&dc)) return false;
	
	CBitmap tmpBMP, madeBMP;
	//읽어들인 이미지를 메모리 DC에 담는다.
	tmpBMP.CreateCompatibleBitmap(&dc, bm.bmWidth, bm.bmHeight);
	dcMem1.SelectObject(&tmpBMP);
	dcMem1.FillSolidRect(0, 0, bm.bmWidth, bm.bmHeight, m_bkColor);
	DrawTransparent(&dcMem1, 0, 0, BMP, transColor);
	//최종 이미지를 위한 메모리 DC를 초기화한다.
	madeBMP.CreateCompatibleBitmap(&dc, rect.Width(),rect.Height());
	dcMem2.SelectObject(&madeBMP); //m_bitmap와 dcMem2를 연결한다.
	//버튼 배경 초기화....
	dcMem2.FillSolidRect(rect, m_bkColor);
	//읽어들인 이미지를 버튼 영역에 원하는 형태로 변형시킨다.
	dcMem2.StretchBlt((rect.Width() - bsize.cx) / 2, (rect.Height() - bsize.cy) / 2, 
					 bsize.cx, bsize.cy,//rect.Width(), rect.Height(), 
					 &dcMem1, 0, 0, bm.bmWidth, bm.bmHeight,
					 SRCCOPY); //m_bitmap로 stretch되어서 들어간다.
	CButton::SetBitmap((HBITMAP)madeBMP);
	madeBMP.Detach();
	dcMem1.DeleteDC();
	dcMem2.DeleteDC();
	BMP.DeleteObject(); //읽어들인 이미지 해제
	tmpBMP.DeleteObject(); //중간 가공 이미지 해제
	madeBMP.DeleteObject(); //최종 가공 이미지 해제
	return true;
}

void CImgButton::SetToolTip(CString tooltip)
{
	EnableToolTips(true);
	if (m_ToolTip.GetSafeHwnd()) 
		m_ToolTip.UpdateTipText((LPCTSTR)tooltip, this);
	else {
		VERIFY(m_ToolTip.Create(this, TTS_ALWAYSTIP));
		m_ToolTip.AddTool(this, (LPCTSTR)tooltip);//, &rect, GetDlgCtrlID());
	}
}

void CImgButton::SetBkColor(COLORREF color)
{
	m_bkColor = color;
}

void CImgButton::SetTextColor(COLORREF color)
{
	m_textColor = color;
}

BOOL CImgButton::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if (m_ToolTip.GetSafeHwnd()) m_ToolTip.RelayEvent(pMsg);
	return CButton::PreTranslateMessage(pMsg);
}

void CImgButton::SetShade(UINT shadeID,BYTE granularity,BYTE highlight, BYTE coloring,COLORREF color)
{
	CCeXDib CXDNormal,CXDh,CXDv;
	srand( (unsigned)time( NULL ) );
	//다음 코드는 CShadeButtonST::SetShade 코드를 가져온 것이다.
	long	sXSize,sYSize,bytes,j,i,k,h;
	BYTE	*iDst ,*posDst;
	
	RECT rect;
	GetWindowRect(&rect);
	sYSize=rect.bottom-rect.top;
	sXSize=rect.right-rect.left ;

	CXDh.Create(fmax(1,sXSize /*-2*m_FocusRectMargin-1*/ ),1,8);	//create the horizontal focus bitmap
	CXDv.Create(1,fmax(1,sYSize /*-2*m_FocusRectMargin*/),8);	//create the vertical focus bitmap

	CXDNormal.Create(sXSize,sYSize,8);					//create the default bitmap

	COLORREF hicr=GetSysColor(COLOR_BTNHIGHLIGHT);		//get the button base colors
	COLORREF midcr=GetSysColor(COLOR_BTNFACE);
	COLORREF locr=GetSysColor(COLOR_BTNSHADOW);
	long r,g,b;											//build the shaded palette
	for(i=0;i<129;i++){
		r=((128-i)*GetRValue(locr)+i*GetRValue(midcr))/128;
		g=((128-i)*GetGValue(locr)+i*GetGValue(midcr))/128;
		b=((128-i)*GetBValue(locr)+i*GetBValue(midcr))/128;
		CXDNormal.SetPaletteIndex((BYTE)i,(BYTE)r,(BYTE)g,(BYTE)b);
		CXDh.SetPaletteIndex((BYTE)i,(BYTE)r,(BYTE)g,(BYTE)b);
		CXDv.SetPaletteIndex((BYTE)i,(BYTE)r,(BYTE)g,(BYTE)b);
	}
	for(i=1;i<129;i++){
		r=((128-i)*GetRValue(midcr)+i*GetRValue(hicr))/128;
		g=((128-i)*GetGValue(midcr)+i*GetGValue(hicr))/128;
		b=((128-i)*GetBValue(midcr)+i*GetBValue(hicr))/128;
		CXDNormal.SetPaletteIndex((BYTE)(i+127),(BYTE)r,(BYTE)g,(BYTE)b);
		CXDh.SetPaletteIndex((BYTE)(i+127),(BYTE)r,(BYTE)g,(BYTE)b);
		CXDv.SetPaletteIndex((BYTE)(i+127),(BYTE)r,(BYTE)g,(BYTE)b);
	}

	CXDNormal.BlendPalette(color,coloring);	//color the palette

	iDst=CXDh.GetBits();		//build the horiz. dotted focus bitmap
	j=(long)CXDh.GetWidth();
	for(i=0;i<j;i++){
//		iDst[i]=64+127*(i%2);	//soft
		iDst[i]=255*(i%2);		//hard
	}

	iDst=CXDv.GetBits();		//build the vert. dotted focus bitmap
	j=(long)CXDv.GetHeight();
	for(i=0;i<j;i++){
//		*iDst=64+127*(i%2);		//soft
		*iDst=255*(i%2);		//hard
		iDst+=4;
	}

	bytes = CXDNormal.GetLineWidth();
	iDst = CXDNormal.GetBits();
	posDst =iDst;
	long a,x,y,d,xs,idxmax,idxmin;

	int grainx2=RAND_MAX/(max(1,2*granularity));
	idxmax=255-granularity;
	idxmin=granularity;

	switch(shadeID){
//----------------------------------------------------
	case 8:	//SHS_METAL
		CXDNormal.Clear();
		// create the strokes
		k=40;	//stroke granularity
		for(a=0;a<200;a++){
			x=rand()/(RAND_MAX/sXSize); //stroke postion
			y=rand()/(RAND_MAX/sYSize);	//stroke position
			xs=rand()/(RAND_MAX/min(sXSize,sYSize))/2; //stroke lenght
			d=rand()/(RAND_MAX/k);	//stroke color
			for(i=0;i<xs;i++){
				if (((x-i)>0)&&((y+i)<sYSize))
					CXDNormal.SetPixelIndex(x-i,y+i,(BYTE)d);
				if (((x+i)<sXSize)&&((y-i)>0))
					CXDNormal.SetPixelIndex(sXSize-x+i,y-i,(BYTE)d);
			}
		}
		//blend strokes with SHS_DIAGONAL
		posDst =iDst;
		a=(idxmax-idxmin-k)/2;
		for(i = 0; i < sYSize; i++) {
			for(j = 0; j < sXSize; j++) {
				d=posDst[j]+((a*i)/sYSize+(a*(sXSize-j))/sXSize);
				posDst[j]=(BYTE)d;
				posDst[j]+=rand()/grainx2;
			}
			posDst+=bytes;
		}

		break;
//----------------------------------------------------
	case 7:	// SHS_HARDBUMP
		//set horizontal bump
		for(i = 0; i < sYSize; i++) {
			k=(255*i/sYSize)-127;
			k=(k*(k*k)/128)/128;
			k=(k*(128-granularity*2))/128+128;
			for(j = 0; j < sXSize; j++) {
				posDst[j]=(BYTE)k;
				posDst[j]+=rand()/grainx2-granularity;
			}
			posDst+=bytes;
		}
		//set vertical bump
		d=fmin(16,sXSize/6);	//max edge=16
		a=sYSize*sYSize/4;
		posDst =iDst;
		for(i = 0; i < sYSize; i++) {
			y=i-sYSize/2;
			for(j = 0; j < sXSize; j++) {
				x=j-sXSize/2;
				xs=sXSize/2-d+(y*y*d)/a;
				if (x>xs) posDst[j]=idxmin+(BYTE)(((sXSize-j)*128)/d);
				if ((x+xs)<0) posDst[j]=idxmax-(BYTE)((j*128)/d);
				posDst[j]+=rand()/grainx2-granularity;
			}
			posDst+=bytes;
		}
		break;
//----------------------------------------------------
	case 6: //SHS_SOFTBUMP
		for(i = 0; i < sYSize; i++) {
			h=(255*i/sYSize)-127;
			for(j = 0; j < sXSize; j++) {
				k=(255*(sXSize-j)/sXSize)-127;
				k=(h*(h*h)/128)/128+(k*(k*k)/128)/128;
				k=k*(128-granularity)/128+128;
				if (k<idxmin) k=idxmin;
				if (k>idxmax) k=idxmax;
				posDst[j]=(BYTE)k;
				posDst[j]+=rand()/grainx2-granularity;
			}
			posDst+=bytes;
		}
		break;
//----------------------------------------------------
	case 5: // SHS_VBUMP
		for(j = 0; j < sXSize; j++) {
			k=(255*(sXSize-j)/sXSize)-127;
			k=(k*(k*k)/128)/128;
			k=(k*(128-granularity))/128+128;
			for(i = 0; i < sYSize; i++) {
				posDst[j+i*bytes]=(BYTE)k;
				posDst[j+i*bytes]+=rand()/grainx2-granularity;
			}
		}
		break;
//----------------------------------------------------
	case 4: //SHS_HBUMP
		for(i = 0; i < sYSize; i++) {
			k=(255*i/sYSize)-127;
			k=(k*(k*k)/128)/128;
			k=(k*(128-granularity))/128+128;
			for(j = 0; j < sXSize; j++) {
				posDst[j]=(BYTE)k;
				posDst[j]+=rand()/grainx2-granularity;
			}
			posDst+=bytes;
		}
		break;
//----------------------------------------------------
	case 1:	//SHS_DIAGSHADE
		a=(idxmax-idxmin)/2;
		for(i = 0; i < sYSize; i++) {
			for(j = 0; j < sXSize; j++) {
				posDst[j]=(BYTE)(idxmin+a*i/sYSize+a*(sXSize-j)/sXSize);
				posDst[j]+=rand()/grainx2-granularity;
			}
			posDst+=bytes;
		}
		break;
//----------------------------------------------------
	case 2:	//SHS_HSHADE
		a=idxmax-idxmin;
		for(i = 0; i < sYSize; i++) {
			k=a*i/sYSize+idxmin;
			for(j = 0; j < sXSize; j++) {
				posDst[j]=(BYTE)k;
				posDst[j]+=rand()/grainx2-granularity;
			}
			posDst+=bytes;
		}
		break;
//----------------------------------------------------
	case 3:	//SHS_VSHADE:
		a=idxmax-idxmin;
		for(j = 0; j < sXSize; j++) {
			k=a*(sXSize-j)/sXSize+idxmin;
			for(i = 0; i < sYSize; i++) {
				posDst[j+i*bytes]=(BYTE)k;
				posDst[j+i*bytes]+=rand()/grainx2-granularity;
			}
		}
		break;
//----------------------------------------------------
	default:	//SHS_NOISE
		for(i = 0; i < sYSize; i++) {
			for(j = 0; j < sXSize; j++) {
				posDst[j]=128+rand()/grainx2-granularity;
			}
			posDst+=bytes;
		}
	}
//----------------------------------------------------

	///////////////////////////////////////////////////////////
	//생성된 Shade 이미지를 이용해서 버튼 이미지를 생성한 후 등록한다.
	if (GetBitmap()) ::DeleteObject(GetBitmap());
	ModifyStyle(WS_BORDER, BS_BITMAP);
	CClientDC dc(this);
	CRect btnRect;
	GetClientRect(&btnRect);
	CDC dcMem1;
	if (!dcMem1.CreateCompatibleDC(&dc)) return;
	CBitmap madeBMP;
	madeBMP.CreateCompatibleBitmap(&dc, btnRect.Width(), btnRect.Height());
	dcMem1.SelectObject(&madeBMP);
	dcMem1.FillSolidRect(btnRect, m_bkColor);
	CXDNormal.Draw(dcMem1.m_hDC, 0, 0);
	CString strText;
	GetWindowText(strText);
	dcMem1.SelectObject(GetParent()->GetFont());
	dcMem1.SetTextColor(m_textColor);
	dcMem1.SetBkMode(TRANSPARENT);
	dcMem1.DrawText(strText, btnRect, DT_CENTER | DT_SINGLELINE | DT_VCENTER);

	CButton::SetBitmap((HBITMAP)madeBMP);
	madeBMP.Detach();
	dcMem1.DeleteDC();
	madeBMP.DeleteObject(); //최종 가공 이미지 해제
}