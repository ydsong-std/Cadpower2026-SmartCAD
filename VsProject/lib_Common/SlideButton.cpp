
#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "SlideButton.h"
  
#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

// no automatic class substitution for this file!
#ifdef CSlideButton
#undef CSlideButton      CSlideButton
#endif

#define SLIDE_MAXSLDRLEN      31
#define SLIDE_TEST_NUMBER     0x1234
#define SLIDE_ACADSLIDE       "AutoCAD Slide"/*DNT*/
#define SLIDE_OFFSETVECTOR    '\xFB'
#define SLIDE_ENDOFFILE       '\xFC'
#define SLIDE_SOLIDFILL       '\xFD'
#define SLIDE_COMMONENDVECTOR '\xFE'
#define SLIDE_NEWCOLOR        '\xFF'
#define SLIDE_LIBEXT          ".slb"/*DNT*/



inline int __cdecl strings_i_compare(const char * dst, const char * src)
{
        int f,l;

            do {
                if ( ((f = (unsigned char)(*(dst++))) >= 'A') && (f <= 'Z') )
                    f -= ('A' - 'a');

                if ( ((l = (unsigned char)(*(src++))) >= 'A') && (l <= 'Z') )
                    l -= ('A' - 'a');
            } while ( f && (f == l) );

        return(f - l);
}

#define strsame(a,b) (!strcmp((a),(b)))
#define strisame(a,b) (!strings_i_compare((a),(b)))
#define strnsame(a,b,c) (!strncmp((a),(b),(c)))
#define strnisame(a,b,c) (!strnicmp((a),(b),(c)))

const COLORREF AcadColor[] =
{
  RGB(  0,   0,   0),   // black //
  RGB(255,   0,   0),   // red //
  RGB(255, 255,   0),   // yellow //
  RGB(  0, 255,   0),   // green //
  RGB(  0, 255, 255),   // cyan //
  RGB(  0,   0, 255),   // blue //
  RGB(255,   0, 255),   // magenta //
  RGB(255, 255, 255),   // white //
  RGB(152, 152, 152),   // grey -- an educated guess //
  RGB(192, 192, 192),   // light grey -- an educated guess //
  RGB(255,   0,   0),RGB(255, 128, 128),RGB(166,   0,   0),
  RGB(166,  83,  83),RGB(128,   0,   0),RGB(128,  64,  64),RGB( 76,   0,   0),
  RGB( 76,  38,  38),RGB( 38,   0,   0),RGB( 38,  19,  19),RGB(255,  64,   0),
  RGB(255, 159, 128),RGB(166,  41,   0),RGB(166, 104,  83),RGB(128,  32,   0),
  RGB(128,  80,  64),RGB( 76,  19,   0),RGB( 76,  48,  38),RGB( 38,  10,   0),
  RGB( 38,  24,  19),RGB(255, 128,   0),RGB(255, 191, 128),RGB(166,  83,   0),
  RGB(166, 124,  83),RGB(128,  64,   0),RGB(128,  96,  64),RGB( 76,  38,   0),
  RGB( 76,  57,  38),RGB( 38,  19,   0),RGB( 38,  29,  19),RGB(255, 191,   0),
  RGB(255, 223, 128),RGB(166, 124,   0),RGB(166, 145,  83),RGB(128,  96,   0),
  RGB(128, 112,  64),RGB( 76,  57,   0),RGB( 76,  67,  38),RGB( 38,  29,   0),
  RGB( 38,  33,  19),RGB(255, 255,   0),RGB(255, 255, 128),RGB(166, 166,   0),
  RGB(166, 166,  83),RGB(128, 128,   0),RGB(128, 128,  64),RGB( 76,  76,   0),
  RGB( 76,  76,  38),RGB( 38,  38,   0),RGB( 38,  38,  19),RGB(191, 255,   0),
  RGB(223, 255, 128),RGB(124, 166,   0),RGB(145, 166,  83),RGB( 96, 128,   0),
  RGB(112, 128,  64),RGB( 57,  76,   0),RGB( 67,  76,  38),RGB( 29,  38,   0),
  RGB( 33,  38,  19),RGB(128, 255,   0),RGB(191, 255, 128),RGB( 83, 166,   0),
  RGB(124, 166,  83),RGB( 64, 128,   0),RGB( 96, 128,  64),RGB( 38,  76,   0),
  RGB( 57,  76,  38),RGB( 19,  38,   0),RGB( 29,  38,  19),RGB( 64, 255,   0),
  RGB(159, 255, 128),RGB( 41, 166,   0),RGB(104, 166,  83),RGB( 32, 128,   0),
  RGB( 80, 128,  64),RGB( 19,  76,   0),RGB( 48,  76,  38),RGB( 10,  38,   0),
  RGB( 24,  38,  19),RGB(  0, 255,   0),RGB(128, 255, 128),RGB(  0, 166,   0),
  RGB( 83, 166,  83),RGB(  0, 128,   0),RGB( 64, 128,  64),RGB(  0,  76,   0),
  RGB( 38,  76,  38),RGB(  0,  38,   0),RGB( 19,  38,  19),RGB(  0, 255,  64),
  RGB(128, 255, 159),RGB(  0, 166,  41),RGB( 83, 166, 104),RGB(  0, 128,  32),
  RGB( 64, 128,  80),RGB(  0,  76,  19),RGB( 38,  76,  48),RGB(  0,  38,  10),
  RGB( 19,  38,  24),RGB(  0, 255, 128),RGB(128, 255, 191),RGB(  0, 166,  83),
  RGB( 83, 166, 124),RGB(  0, 128,  64),RGB( 64, 128,  96),RGB(  0,  76,  38),
  RGB( 38,  76,  57),RGB(  0,  38,  19),RGB( 19,  38,  29),RGB(  0, 255, 191),
  RGB(128, 255, 223),RGB(  0, 166, 124),RGB( 83, 166, 145),RGB(  0, 128,  96),
  RGB( 64, 128, 112),RGB(  0,  76,  57),RGB( 38,  76,  67),RGB(  0,  38,  29),
  RGB( 19,  38,  33),RGB(  0, 255, 255),RGB(128, 255, 255),RGB(  0, 166, 166),
  RGB( 83, 166, 166),RGB(  0, 128, 128),RGB( 64, 128, 128),RGB(  0,  76,  76),
  RGB( 38,  76,  76),RGB(  0,  38,  38),RGB( 19,  38,  38),RGB(  0, 191, 255),
  RGB(128, 223, 255),RGB(  0, 124, 166),RGB( 83, 145, 166),RGB(  0,  96, 128),
  RGB( 64, 112, 128),RGB(  0,  57,  76),RGB( 38,  67,  76),RGB(  0,  29,  38),
  RGB( 19,  33,  38),RGB(  0, 128, 255),RGB(128, 191, 255),RGB(  0,  83, 166),
  RGB( 83, 124, 166),RGB(  0,  64, 128),RGB( 64,  96, 128),RGB(  0,  38,  76),
  RGB( 38,  57,  76),RGB(  0,  19,  38),RGB( 19,  29,  38),RGB(  0,  64, 255),
  RGB(128, 159, 255),RGB(  0,  41, 166),RGB( 83, 104, 166),RGB(  0,  32, 128),
  RGB( 64,  80, 128),RGB(  0,  19,  76),RGB( 38,  48,  76),RGB(  0,  10,  38),
  RGB( 19,  24,  38),RGB(  0,   0, 255),RGB(128, 128, 255),RGB(  0,   0, 166),
  RGB( 83,  83, 166),RGB(  0,   0, 128),RGB( 64,  64, 128),RGB(  0,   0,  76),
  RGB( 38,  38,  76),RGB(  0,   0,  38),RGB( 19,  19,  38),RGB( 64,   0, 255),
  RGB(159, 128, 255),RGB( 41,   0, 166),RGB(104,  83, 166),RGB( 32,   0, 128),
  RGB( 80,  64, 128),RGB( 19,   0,  76),RGB( 48,  38,  76),RGB( 10,   0,  38),
  RGB( 24,  19,  38),RGB(128,   0, 255),RGB(191, 128, 255),RGB( 83,   0, 166),
  RGB(124,  83, 166),RGB( 64,   0, 128),RGB( 96,  64, 128),RGB( 38,   0,  76),
  RGB( 57,  38,  76),RGB( 19,   0,  38),RGB( 29,  19,  38),RGB(191,   0, 255),
  RGB(223, 128, 255),RGB(124,   0, 166),RGB(145,  83, 166),RGB( 96,   0, 128),
  RGB(112,  64, 128),RGB( 57,   0,  76),RGB( 67,  38,  76),RGB( 29,   0,  38),
  RGB( 33,  19,  38),RGB(255,   0, 255),RGB(255, 128, 255),RGB(166,   0, 166),
  RGB(166,  83, 166),RGB(128,   0, 128),RGB(128,  64, 128),RGB( 76,   0,  76),
  RGB( 76,  38,  76),RGB( 38,   0,  38),RGB( 38,  19,  38),RGB(255,   0, 191),
  RGB(255, 128, 223),RGB(166,   0, 124),RGB(166,  83, 145),RGB(128,   0,  96),
  RGB(128,  64, 112),RGB( 76,   0,  57),RGB( 76,  38,  67),RGB( 38,   0,  29),
  RGB( 38,  19,  33),RGB(255,   0, 128),RGB(255, 128, 191),RGB(166,   0,  83),
  RGB(166,  83, 124),RGB(128,   0,  64),RGB(128,  64,  96),RGB( 76,   0,  38),
  RGB( 76,  38,  57),RGB( 38,   0,  19),RGB( 38,  19,  29),RGB(255,   0,  64),
  RGB(255, 128, 159),RGB(166,   0,  41),RGB(166,  83, 104),RGB(128,   0,  32),
  RGB(128,  64,  80),RGB( 76,   0,  19),RGB( 76,  38,  48),RGB( 38,   0,  10),
  RGB( 38,  19,  24),RGB( 84,  84,  84),RGB(118, 118, 118),RGB(152, 152, 152),
  RGB(187, 187, 187),RGB(221, 221, 221),RGB(255, 255, 255)
};

typedef double vc_point[3];
// CSlideButton
IMPLEMENT_DYNAMIC(CSlideButton, CButton)

CSlideButton::CSlideButton() 
{  
#if (_MFC_VER < 0x0250)
  hwndOwner = NULL;  // initialize hwndOwner for GetOwner() and SetOwner() support in MFC < 2.5
#endif 

	m_nBevelThickness=0;
	m_crBorderColor=RGB(255, 255, 255);
	m_crBackColor=RGB(0,0,0);
	m_bChecked=FALSE;
	m_bSlide=FALSE;	
} 



CSlideButton::~CSlideButton()
{
} 

void CSlideButton::SetSelectType(COLORREF borderColor,int bevel)
{
	m_crBorderColor=borderColor;
	m_nBevelThickness=bevel;
}

void CSlideButton::SetBackColor(COLORREF crBack)
{
	m_crBackColor=crBack;
}

void CSlideButton::SetCheck(BOOL state)
{
	m_bChecked=state;
	Invalidate();
}
void CSlideButton::SetSlide(CString szSlideFileName)
{
	m_strSlideFileName=szSlideFileName;
} 


void CSlideButton::DrawLine(CDC* pDC,int nXVectStart, int nYVectStart, int nXVectEnd, int nYVectEnd, int nColor) 
{
	CPen newPen;
	
	COLORREF tColor=AcadColor[nColor];

	newPen.CreatePen(PS_SOLID, 0, tColor);
	CPen *oldPen = pDC->SelectObject(&newPen);
	pDC->MoveTo(nXVectStart, nYVectStart);
	pDC->LineTo(nXVectEnd, nYVectEnd);
	pDC->SelectObject(oldPen);
    newPen.DeleteObject();
}

void CSlideButton::DrawPolygon(CDC* pDC,POINT *points,int nColor,short vertices) 
{
	CPen newPen;
	
	COLORREF tColor=AcadColor[nColor];

	newPen.CreatePen(PS_SOLID, 0, tColor);
	CPen *oldPen = pDC->SelectObject(&newPen);
	pDC->Polygon(points,vertices);
	pDC->SelectObject(oldPen);
    newPen.DeleteObject();
}

void CSlideButton::DrawItem(LPDRAWITEMSTRUCT lpDIS)
{
	CDC* pDC = CDC::FromHandle(lpDIS->hDC);

	UINT state = lpDIS->itemState; 

	CRect focusRect, btnRect;
	focusRect.CopyRect(&lpDIS->rcItem); 
	btnRect.CopyRect(&lpDIS->rcItem); 

	CDC dcMem;
	CBitmap MemBitmap;

	dcMem.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC,btnRect.right,btnRect.bottom);

	CBitmap *pOldBitmap = dcMem.SelectObject(&MemBitmap);
	dcMem.FillSolidRect(btnRect,RGB(0,0,0));
	
	DrawSlideFile(&dcMem,m_strSlideFileName,btnRect);

	dcMem.Draw3dRect(btnRect,RGB(128,128,128),RGB(255,255,255));

	if(m_bChecked) {		
		CRect tRect(btnRect);
		if(m_nBevelThickness>0){			
			tRect.DeflateRect(1,1);	
			for(int i=0;i<m_nBevelThickness;i++){
				tRect.DeflateRect(1,1);		
				dcMem.Draw3dRect(tRect,m_crBorderColor,m_crBorderColor);
			}			
		}	
	}	

	pDC->BitBlt(0,0,btnRect.right,btnRect.bottom,&dcMem,0,0,SRCCOPY);	//See Note 3
	
	dcMem.SelectObject(pOldBitmap);
} 

//-- by iknow... 2006.5.23 --// for unicode...
bool CSlideButton::DrawSlideFile(CDC* pDC,const TCHAR *szSlideFileName, RECT *pRect )
{
    FILE     *fptr=NULL;      
    char   *szSlName=NULL,
		     *szLibName=NULL;
    double  fr1;
	char     *slnamstr=NULL,
		     *fptr1=NULL,
		     *fptr2=NULL,
              tmpfname[512],
//              fs1[512],
              cvalue[1];
    double  pt[20],
              lst[2];
    short     tvalue[1],
              nverts[1];
    char      String[SLIDE_MAXSLDRLEN*2+1],
             *cp1;
    short     fi1,
              color;
    vc_point ptt[2]={{0.0,0.0,0.0},{0.0,0.0,0.0}};
	short     pix[3][2][2];
    double    asp[2],
    		  ar1,
    		  ar2;
	long      aspect;
	POINT    *points=NULL;
    BOOL      testflag;

	//-- by iknow... 2006.5.23 --// 아스키로 그대로 유지..	CT2A
	USES_CONVERSION;
	if ((slnamstr=(char *) calloc(1,(strlen(CT2A(szSlideFileName)))+1))==NULL) 
	{
		goto err;
	}
	strcpy(slnamstr, CT2A(szSlideFileName));


	if ((fptr1=strstr(slnamstr,"(*")) && (fptr2=strstr(slnamstr,"*)"))) 
	{
		*fptr1=0;
        //*** Get the pathname for the slide library
        strncpy(tmpfname,slnamstr,sizeof(tmpfname)-1);
		strcat(tmpfname,SLIDE_LIBEXT);

    	//if((vci_findfile(tmpfname,fs1))!=VC_RTNORM) goto err;

//-- by iknow... 2006.6.5 --// 메모리 할당에 문제로 mfc 코어쪽 문제 유발..
		szLibName = _strdup(tmpfname);
		//if ((szLibName=(char *) calloc(1,(strlen(fs1))+1))==NULL) goto err;
				//- memset(szLibName,0x0,
				//- strncpy(szLibName,fs1,strlen(fs1)+1);
		//sprintf(szLibName,"%s",tmpfname);
//
		*fptr2=0; 
		fptr1=fptr1+2;
		if (fptr1) 
		{
			if ((szSlName=(char *) calloc(1,(strlen(fptr1))+1))==NULL) 
				goto err;
			strncpy(szSlName,fptr1,strlen(fptr1)+1);
		} 
		else 
			goto err;

    	// Open slide file.
	   	if ((fptr=fopen(szLibName,"rb"))==NULL) 
			goto err;

		fseek(fptr,32L,SEEK_SET);
		while (aspect=fread(String,1,36,fptr))
		{
			if (aspect<36 && !feof(fptr)) 
				goto err;
			if (strisame(String,szSlName)) 
			{
				memcpy(&aspect,String+32,4);
				break;
			}
		}
		if (feof(fptr)) 
			goto err;
		fseek(fptr,aspect,SEEK_SET);
	} 
	else 
	{
	   	if ((szSlName=(char *) calloc(1,(strlen(slnamstr))+1))==NULL) 
			goto err;
    	strncpy(szSlName,slnamstr,strlen(slnamstr)+1);

//		if(vc_chkext(szSlName,"sld")) 
//		{
			if ((szSlName=(char *) realloc(szSlName,(strlen(szSlName))+(strlen(".sld"))+1))==NULL)
				goto err;

			strcat(szSlName,".sld");
//		}

		// stkim
	//	if((vci_findfile(szSlName,fs1))!=VC_RTNORM) 
	//		goto err;
    	// Open slide file.
	   	if ((fptr=fopen(szSlName,"rb"))==NULL) 
			goto err;
	}

	if (fread(String,1,SLIDE_MAXSLDRLEN,fptr)!=SLIDE_MAXSLDRLEN  || strnicmp(String,SLIDE_ACADSLIDE,strlen(SLIDE_ACADSLIDE)) || String[18]<1 || String[18]>2) 
	{
	    goto err;
    }

    // Get the test number.
    cp1=(char *)(&fi1); 
	*(cp1)=*((char *)(String+29));  
	*(cp1+1)=*((char *)(String+30));
    testflag=(SLIDE_TEST_NUMBER==fi1)?FALSE:TRUE;

    if (testflag) 
	{
        cp1=(char *)(&fi1); 
		*(cp1+1)=*((char *)(String+19));  
		*(cp1)=*((char *)(String+20));
    } 
	else 
	{
    	fi1=*((short *)(String+19));
    }
    ar1=fi1;
	// get the height in pix.
    if (testflag)
	{
        cp1=(char *)(&fi1); 
		*(cp1+1)=*((char *)(String+21));  
		*(cp1)=*((char *)(String+22));
    } 
	else 
	{
	    fi1=*((short *)(String+21));
    }
    ar2=fi1;
	// get the aspect ratio. always written with the least significant byte first.
  	aspect=*((long *)(String+23));

    //  Set up these source and dest screen parameters:
    //
    //   (Meaning: pix[source/dest/working][LL/UR][X/Y])
    //
    //   pix[0][0][0] : Lower left  X for source window (pixels)
    //   pix[0][0][1] : Lower left  Y for source window (pixels)
    //   pix[0][1][0] : Upper right X for source window (pixels)
    //   pix[0][1][1] : Upper right Y for source window (pixels)
    //   pix[1][0][0] : Lower left  X for dest   window (pixels)
    //   pix[1][0][1] : Lower left  Y for dest   window (pixels)
    //   pix[1][1][0] : Upper right X for dest   window (pixels)
    //   pix[1][1][1] : Upper right Y for dest   window (pixels)
    //  asp[0] : Aspect ratio  for source (>0.0)
    //  asp[1] : Aspect ratio  for dest   (>0.0)

	pix[0][0][0]=0;
	pix[0][0][1]=0;
	pix[0][1][0]=(short)ar1;
	pix[0][1][1]=(short)ar2;
	pix[1][0][0]=(short)pRect->left;
	pix[1][0][1]=(short)pRect->bottom;
	pix[1][1][0]=(short)pRect->right;
	pix[1][1][1]=(short)pRect->top;

    // Calculate the aspect ratio.
    asp[0]=ar1/ar2;
	asp[1]=(double)pRect->right/(double)pRect->bottom;

    //  Determine pixel coords of the lower left and upper right
    //  corners of the target rectangle in the dest window:
    //
    if (asp[1]>asp[0]) 
	{  // Top and bottom will touch
        fr1=(0.5*(1.0-asp[0]/asp[1])*((double)(pix[1][1][0]-pix[1][0][0])));
        pix[2][0][0]=pix[1][0][0]+(short)fr1; 
		pix[2][0][1]=pix[1][0][1];
        pix[2][1][0]=pix[1][1][0]-(short)fr1; 
		pix[2][1][1]=pix[1][1][1];
    } else {  // Sides will touch 
        fr1=(0.5*(1.0-asp[1]/asp[0])*((double)(pix[1][1][1]-pix[1][0][1])));
        pix[2][0][0]=pix[1][0][0];
		pix[2][0][1]=pix[1][0][1]+(short)fr1;
        pix[2][1][0]=pix[1][1][0]; 
		pix[2][1][1]=pix[1][1][1]-(short)fr1;
    }

    // Set the interpolation factors:
    ar1=((double)(pix[2][1][0]-pix[2][0][0]))/((double)(pix[0][1][0]-pix[0][0][0]));
    ar2=((double)(pix[2][1][1]-pix[2][0][1]))/((double)(pix[0][1][1]-pix[0][0][1]));

    for(;;) 
	{
        // Read (2) bytes in.
        if (fread(String,1,2,fptr)!=2) 
			goto err;
        switch(String[(testflag)?0:1]) 
		{
            case SLIDE_OFFSETVECTOR:
                if (fread(String+2,1,3,fptr)!=3) 
					goto err;
                memcpy(cvalue,String+((testflag)?1:0),sizeof(char));
                pt[0]=lst[0]+(double)cvalue[0];
                memcpy(cvalue,String+2,sizeof(char));
                pt[1]=lst[1]+(double)cvalue[0];
                memcpy(cvalue,String+3,sizeof(char));
                pt[2]=lst[0]+(double)cvalue[0];
                memcpy(cvalue,String+4,sizeof(char));
                pt[3]=lst[1]+(double)cvalue[0];

				// save last point
                lst[0]=pt[0]; 
				lst[1]=pt[1];

			    pt[0]=(((double)pix[2][0][0])+ar1*((double)(pt[0]-pix[0][0][0])));  /* X */
			    pt[1]=(((double)pix[2][0][1])+ar2*((double)(pt[1]-pix[0][0][1])));  /* Y */
			    pt[2]=(((double)pix[2][0][0])+ar1*((double)(pt[2]-pix[0][0][0])));  /* X */
			    pt[3]=(((double)pix[2][0][1])+ar2*((double)(pt[3]-pix[0][0][1])));  /* Y */

				DrawLine(pDC,(short)pt[0],(short)pt[1],(short)pt[2],(short)pt[3],color);

                break;
            case SLIDE_ENDOFFILE:
                fclose(fptr);
                goto err;
            case SLIDE_SOLIDFILL:
                if (fread(String,1,4,fptr)!=4)
				{
					ASSERT(false);
					goto err;
					
				}

                if (testflag) 
				{
                    cp1=(char *)(&fi1); *(cp1+1)=*((char *)(String+1)); *(cp1)=*((char *)(String));
                    nverts[0]=(short)cp1;
                } 
				else 
				{
                    memcpy(nverts,String,sizeof(short)); 
                }

                if (testflag) 
				{
                    cp1=(char *)(&fi1); *(cp1+1)=*((char *)(String+3)); *(cp1)=*((char *)(String+2));
                    tvalue[0]=(short)cp1;
                } 
				else
				{
                    memcpy(tvalue,String+2,sizeof(short));
                }

                 if (nverts[0]>1 && (2*nverts[0])<=sizeof(pt)/sizeof(pt[0]) && tvalue[0]<0) 
				 {
                     if ((points=(POINT *)calloc(nverts[0],sizeof(POINT)))==NULL) 
					 {
						 ASSERT(false);
						 goto err;
					 }
                     for(fi1=0;fi1<nverts[0];++fi1) 
					 {
                        if (fread(String,1,2,fptr)!=2 || String[(testflag)?0:1]!=SLIDE_SOLIDFILL || fread(String,1,4,fptr)!=4) 
							goto err;

                        if (testflag) 
						{
                            cp1=(char *)(&fi1); 
							*(cp1+1)=*((char *)(String+1)); 
							*(cp1)=*((char *)(String));
                            tvalue[0]=(short)cp1;
                        } 
						else 
						{
                            memcpy(tvalue,String,sizeof(short));
                        }
                        pt[fi1*2]=tvalue[0];

                        if (testflag) 
						{
                            cp1=(char *)(&fi1); 
							*(cp1+1)=*((char *)(String+1)); 
							*(cp1)=*((char *)(String));
                            tvalue[0]=(short)cp1;
                        } 
						else 
						{
                            memcpy(tvalue,String+2,sizeof(short));
                        }
                        pt[fi1*2+1]=tvalue[0];

                        if (pt[fi1*2+1]<0) 
						{
								// negative y-coordinate should only be at the end of the flood sequence
							    if (fi1 != nverts[0] - 1) 
								{
									ASSERT(false);
									goto err;
								}
							    // ignore this last point
							    nverts[0]--;
                        }


			  		     pt[fi1*2]  =(((double)pix[2][0][0])+ar1*((double)(pt[fi1*2]-pix[0][0][0])));    // X 
			 		     pt[fi1*2+1]=(((double)pix[2][0][1])+ar2*((double)(pt[fi1*2+1]-pix[0][0][1])));  // Y 
			 			 points[fi1].x=(long)pt[fi1*2];
			 			 points[fi1].y=(long)pt[fi1*2+1];
                     }


                 	 DrawPolygon(pDC,points,color,(short)*nverts);
    			     free(points); points=NULL;
                 }
                 break;
            case SLIDE_COMMONENDVECTOR:
                if (fread(String+2,1,1,fptr)!=1) 
					goto err;
                pt[0]=lst[0]; pt[1]=lst[1];

				// save last point.
                memcpy(cvalue,String+((testflag)?1:0),sizeof(char));
				lst[0]=pt[2]=pt[0]+(double)cvalue[0];
                memcpy(cvalue,String+2,sizeof(char));
				lst[1]=pt[3]=pt[1]+(double)cvalue[0];

			    pt[0]=(((double)pix[2][0][0])+ar1*((double)(pt[0]-pix[0][0][0])));  /* X */
			    pt[1]=(((double)pix[2][0][1])+ar2*((double)(pt[1]-pix[0][0][1])));  /* Y */
			    pt[2]=(((double)pix[2][0][0])+ar1*((double)(pt[2]-pix[0][0][0])));  /* X */
			    pt[3]=(((double)pix[2][0][1])+ar2*((double)(pt[3]-pix[0][0][1])));  /* Y */

                DrawLine(pDC,(short)pt[0],(short)pt[1],(short)pt[2],(short)pt[3],color);
                break;
            case SLIDE_NEWCOLOR:
                // this is the color stuff.
                color=String[(testflag)?1:0];
                if (color<0)
				{
					color=256+color;
				}
                if (color>255 || color<0) 
				{
					color=7;
				}
                break;
            default:
                if (String[(testflag)?0:1]<0) 
					goto err;

                if (testflag) 
				{
                    memcpy((char *)tvalue,String+1,sizeof(char));
                    memcpy((char *)tvalue+1,String,sizeof(char));
                } 
				else 
				{
                    memcpy(tvalue,String,sizeof(short));
                }

                pt[0]=(double)tvalue[0];
                for(fi1=1;fi1<4;++fi1) 
				{
                    if (fread(String,1,2,fptr)!=2) 
						goto err;

                    if (testflag) 
					{
                        memcpy((char *)tvalue,String+1,sizeof(char));
                        memcpy((char *)tvalue+1,String,sizeof(char));
                    } 
					else 
					{
                        memcpy(tvalue,String,sizeof(short));
                    }

                    pt[fi1]=(double)tvalue[0];
                }

                // save last point.
                lst[0]=pt[0]; lst[1]=pt[1];

			    pt[0]=(((double)pix[2][0][0])+ar1*((double)(pt[0]-pix[0][0][0])));  /* X */
			    pt[1]=(((double)pix[2][0][1])+ar2*((double)(pt[1]-pix[0][0][1])));  /* Y */
			    pt[2]=(((double)pix[2][0][0])+ar1*((double)(pt[2]-pix[0][0][0])));  /* X */
			    pt[3]=(((double)pix[2][0][1])+ar2*((double)(pt[3]-pix[0][0][1])));  /* Y */

                ptt[0][0]=pt[0]; ptt[0][1]=pt[1];
                ptt[1][0]=pt[2]; ptt[1][1]=pt[3];

                DrawLine(pDC,(short)pt[0],(short)pt[1],(short)pt[2],(short)pt[3],color);
                break;
        }
    }


	if (slnamstr)   
		free(slnamstr);
	if (szSlName) 
		free(szSlName);
	if (szLibName) 
		free(szLibName);
    if (fptr)      
		fclose(fptr);
	if (points)   
		free(points);
	
	m_bSlide=TRUE;
	return true;

	err:
		if (slnamstr) 
			free(slnamstr);
		if (szSlName) 
			free(szSlName);
		if (szLibName)
			free(szLibName);		
		if (fptr)      
			fclose(fptr);
		if (points)    
			free(points);
	return false;
}




