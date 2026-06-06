// ApImageGradientDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ApImageGradientDlg.h"
//#include "xImage.h"		//-- by iknow... 2005.7.4 --//
#include "ApCommonVars.h"
//#include "ApRegistry.h"	//-- by iknow... 2006.6.9 --// Common의 Registry.h 로 통합..


extern int		CompareDescending(const void *a, const void *b);
extern int		CompareAscending(const void *a, const void *b);


// CApImageGradientDlg 대화 상자입니다.
#ifndef _ACR15
	IMPLEMENT_DYNAMIC(CApImageGradientDlg, CTabPageSSL)
#endif

CApImageGradientDlg::CApImageGradientDlg(CWnd* pParent /*=NULL*/)
	: CTabPageSSL(CApImageGradientDlg::IDD, pParent)
{
	m_strImagePath = gapImageRootPath + _T("\\gradient");	
	m_strRegPath = acpxProductKey() + _T("\\ApGradientImagePage1");	

	m_nImageWidth=80;
	m_nImageHeight=80;
	
	RegRead();
}

void CApImageGradientDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(HKEY_CURRENT_USER, m_strRegPath)){
		reg.Open(HKEY_CURRENT_USER,m_strRegPath);		
		reg.ReadValue(_T("ImageFile"),	 m_strImageFile);			
	}
	else{
		reg.CreateKey(HKEY_CURRENT_USER, m_strRegPath);
		m_strImageFile=m_strImagePath+_T("\\GD_01.BMP");	
		
		RegWrite();
	}
}


void CApImageGradientDlg::RegWrite()
{
	CRegistry reg;

	GetSelImageFile();

	reg.Open(HKEY_CURRENT_USER,m_strRegPath);
	reg.WriteValue(_T("ImageFile"),	    m_strImageFile);			
	
}

CApImageGradientDlg::~CApImageGradientDlg()
{
	DeleteImageList();
}

void CApImageGradientDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX,IDC_AP_GIMGLIST, m_ListCtrl);
}


BEGIN_MESSAGE_MAP(CApImageGradientDlg, CTabPageSSL)
END_MESSAGE_MAP()

BOOL CApImageGradientDlg::OnInitDialog()
{
	CTabPageSSL::OnInitDialog();

	m_ListCtrl.SetIconSpacing(m_nImageWidth+10,m_nImageHeight+25);
	InitGradientList();
	
	m_ListCtrl.SetFocus();


	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CApImageGradientDlg::InitGradientList()
{
	CStringArray fileList;

	GetFileList(fileList);
	DisplayImageList(fileList);
	
	int nIndex=FindImageIndex(fileList,m_strImageFile);

	m_ListCtrl.SetItemState(nIndex,LVIS_SELECTED | LVIS_FOCUSED , LVIS_SELECTED | LVIS_FOCUSED);
}

int	CApImageGradientDlg::FindImageIndex(CStringArray& fileList,CString strFile)
{
	for(int i=0;i<fileList.GetSize();i++){
		CString fileName;
		fileName.Format(_T("%s\\%s"),m_strImagePath,fileList.GetAt(i));	

		if(fileName.CompareNoCase(strFile)==0) return i;		
	}
	return 0;	
}

void CApImageGradientDlg::GetFileList(CStringArray& fileList)
{
	CString szTemp;

	szTemp.Format(_T("%s\\*.*"),m_strImagePath);	
	
	CFileFind finder;
	BOOL bWorking = finder.FindFile(szTemp);
	while (bWorking)
	{
		bWorking = finder.FindNextFile();
		if (finder.IsDots()) continue;

		if (!finder.IsDirectory()){
			CString strFileName=finder.GetFileName();
			strFileName.MakeUpper();

			if(strFileName.Find(_T(".BMP"))>0 ||	
			   strFileName.Find(_T(".PNG"))>0 ||	
			   strFileName.Find(_T(".JPG"))>0 ||	
			   strFileName.Find(_T(".TIF"))>0 ){	
				fileList.Add(strFileName);
			}
		}		
	}
	SortStringArray(fileList);
}

void CApImageGradientDlg::SortStringArray (CStringArray& csa, BOOL bDescending)
{
  int iArraySize = csa.GetSize();
  if (iArraySize <= 0)
     return;

  int iCSSize = sizeof (CString*);
  void* pArrayStart = (void *)&csa[0];

  if (bDescending)
     qsort (pArrayStart, iArraySize, iCSSize, CompareDescending);
  else
     qsort (pArrayStart, iArraySize, iCSSize, CompareAscending);
}


void CApImageGradientDlg::DeleteImageList()
{
	if(m_ImageList.m_hImageList) {
		//int count = m_ImageList.GetImageCount();
		//for (int i = 0; i < count ; i++) m_ImageList.Remove(i);
		m_ImageList.DeleteImageList();
	}
}

void CApImageGradientDlg::GetImageList(CStringArray& fileList)
{
	CString strThumb;	

	strThumb.Format(_T("%s\\ApThumbnail.db"),m_strImagePath);	

	DeleteImageList();

	m_ImageList.Create(m_nImageWidth,m_nImageHeight,ILC_COLOR24|ILC_MASK,0,0);		
	//m_ImageList.SetBkColor(RGB(255,255,255));

	if(IsExistFile(strThumb)){
		CFile  thumbFile(strThumb, CFile::modeRead);
		CArchive ar(&thumbFile, CArchive::load);

		// Load the image list from the archive.
		m_ImageList.Read(&ar);
	}
	else{
		CClientDC dc(&m_ListCtrl);
		CDC	 dcMem;
		CBitmap	mbmp;

		if(!dcMem) dcMem.CreateCompatibleDC(&dc);		
		
		CString fileName;
		for(int i=0;i<fileList.GetSize();i++){
			if (!mbmp.m_hObject) mbmp.CreateCompatibleBitmap(&dc, m_nImageWidth, m_nImageHeight);

			//CBrush	brush(RGB(128,128,128));
			CBrush	brush(RGB(255,255,255));
			CBrush* pOldBrush = dcMem.SelectObject(&brush);
			CBitmap* pOldBitmap = dcMem.SelectObject(&mbmp);
			dcMem.PatBlt(0,0,m_nImageHeight,m_nImageHeight,PATCOPY);
			
			CPen penBlack;
			penBlack.CreatePen(PS_SOLID, 1, RGB(150, 150, 150));
			CPen* pOldPen = dcMem.SelectObject(&penBlack);


			fileName.Format(_T("%s\\%s"),m_strImagePath,fileList.GetAt(i));	

			CFileFind finder;		
			DrawBitmap(fileName,&dcMem,m_nImageWidth,m_nImageHeight);
			
			dcMem.LineTo(CPoint(m_nImageWidth-1,0));
			dcMem.LineTo(CPoint(m_nImageWidth-1,m_nImageHeight-1));
			dcMem.LineTo(CPoint(0,m_nImageHeight-1));
			dcMem.LineTo(CPoint(0,0));

			dcMem.SelectObject(pOldPen);
			dcMem.SelectObject(pOldBitmap);
			dcMem.SelectObject(pOldBrush);
			brush.DeleteObject();

			m_ImageList.Add(&mbmp,RGB(128,126,126)); 		
			
			if(mbmp.m_hObject) mbmp.DeleteObject();	
		}
		ReleaseDC(&dc);
	}

}

BOOL CApImageGradientDlg::IsExistFile(CString strFile)
{
	CFileFind finder;	
	
	return finder.FindFile(strFile);
}


void CApImageGradientDlg::DisplayImageList(CStringArray& fileList)
{	
	m_ListCtrl.DeleteAllItems();
	
	if(fileList.GetSize()==0) return;	//-- by iknow... 2005.7.4 --//

	GetImageList(fileList);
	
	m_ListCtrl.SetImageList(&(m_ImageList),LVSIL_NORMAL);
	
	for(int i=0;i<fileList.GetSize();i++){
		CString fileName=fileList.GetAt(i);
		fileName.MakeUpper();
		m_ListCtrl.InsertItem(i,GetFileName(fileName),i);
	}

	CString strThumb;
	strThumb.Format(_T("%s\\ApThumbnail.db"),m_strImagePath);	
	if(!IsExistFile(strThumb)){
		CFile thumbFile(strThumb, CFile::modeCreate | CFile::modeWrite);
		CArchive ar(&thumbFile, CArchive::store);

		// Store the image list in the archive.
		m_ImageList.Write(&ar);
	}

	m_ListCtrl.EnsureVisible(0,FALSE);	
}

CString CApImageGradientDlg::GetFileName(CString& pathName)
{
	
	CString fileName;
	TCHAR szFileName[_MAX_PATH];
	TCHAR szFileExt[_MAX_PATH];

	_tsplitpath((LPCTSTR)pathName, NULL, NULL, szFileName, szFileExt);	

	fileName.Format(_T("%s%s"),szFileName,szFileExt);	

	return fileName;
}

CString CApImageGradientDlg::GetFileTitle(CString& pathName)
{
	
	CString fileName;
	TCHAR szFileName[_MAX_PATH];	

	_tsplitpath((LPCTSTR)pathName, NULL, NULL, szFileName, NULL);	

	fileName = szFileName;		// x64...

	return fileName;
}

void CApImageGradientDlg::DrawBitmap(CString filename,CDC* pDC,int nWidth,int nHeight)   
{	
	//-- by iknow... 2006.5.24 --// MBCS lib 를 함께 사용하려....
	USES_CONVERSION;

	CxImage  image;
	int imageWidth,imageHeight;
	if(filename.Find(_T(".BMP"))>0)			image.Load(CT2A(filename), CXIMAGE_FORMAT_BMP);
	else if(filename.Find(_T(".JPG"))>0)	image.Load(CT2A(filename), CXIMAGE_FORMAT_JPG);
	else if(filename.Find(_T(".PNG"))>0)	image.Load(CT2A(filename), CXIMAGE_FORMAT_PNG);
	else if(filename.Find(_T(".TIF"))>0)    image.Load(CT2A(filename), CXIMAGE_SUPPORT_TIF);

	if(image.IsValid()){
		imageWidth=image.GetWidth();
		imageHeight=image.GetHeight();

		CRect srcRect;

		if(imageWidth>imageHeight){
			double ratio=nWidth/(double)imageWidth;		

			int nh,oh;
			nh=(int)(ratio*imageHeight);
			oh=(int)((nHeight-nh)/2.0);
			srcRect.SetRect(0,oh,nWidth,oh+nh);
		}
		else if(imageWidth<imageHeight){
			double ratio=nHeight/(double)imageHeight;
			int nw,ow;
			nw=(int)(ratio*imageWidth);
			ow=(int)((nWidth-nw)/2.0);
			
			srcRect.SetRect(ow,0,ow+nw,nHeight);
		}
		else{
			srcRect.SetRect(0,0,nWidth,nHeight);
		}

		image.Stretch(pDC->m_hDC,srcRect);
	}
}


void CApImageGradientDlg::GetSelImageFile()
{
	int index = m_ListCtrl.GetNextItem( -1, LVNI_SELECTED);
	if (index==-1)	return;
	
	m_strImageFile.Format(_T("%s\\%s"),m_strImagePath,m_ListCtrl.GetItemText(index,0));		
}

CString	CApImageGradientDlg::GetImageName()
{
	return GetFileTitle(m_strImageFile);
}

