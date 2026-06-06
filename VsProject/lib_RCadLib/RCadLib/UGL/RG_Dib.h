// RgDIB.h : header file
//
#if !defined(__RG_DIB_H__)
#define __RG_DIB_H__

#include <vfw.h>
#define new DEBUG_NEW

#pragma comment(lib, "vfw32.lib")

struct _HSDIB_;
////////////////////////////////////////////////////////////
///
class  RgDIB : public CObject
{
// Construction
public:
	RgDIB();
	RgDIB(BYTE* pDIB, HDRAWDIB hDrawDib);
	RgDIB(struct _HSDIB_& SDIB);
	virtual ~RgDIB();

// Attributes
public:
	BYTE* GetBits();
	CSize GetSize();
	BOOL IsValid() { return (m_hDrawDib != NULL); }
 	operator HDRAWDIB()	{ return m_hDrawDib; }

	HDRAWDIB GetDrawDib() { return m_hDrawDib; }
	BYTE* GetDib() { return m_pDIB; }
	void Set(BYTE* pDib, HDRAWDIB hDrawDib) { m_pDIB=pDib; m_hDrawDib=hDrawDib; }


// Operations
public:
	BOOL Open(const TCHAR* pzFileName);
	void Close();
	void Draw(CDC* pDC, int nWidth, int nHeight, int left=0, int top=0);

// Implementation
protected:
	BOOL	 m_bFreeAble;
	BYTE*	 m_pDIB;
	HDRAWDIB m_hDrawDib;
};

typedef struct _HSDIB_
{
	BYTE*		pDIB;
	HDRAWDIB	hDrawDib;
	
	void Set(RgDIB* pDib)
	{
		pDIB = pDib->GetDib();
		hDrawDib = pDib->GetDrawDib();
	}

	void operator = (struct _HSDIB_* pb)
	{
		pDIB = (pb ? pb->pDIB : NULL);
		hDrawDib = (pb ? pb->hDrawDib : NULL);
	}

	BOOL IsEmpty()
	{
		return (!pDIB || !hDrawDib);
	}

	CSize GetSize()
	{
		return CSize( ((BITMAPINFOHEADER*) pDIB)->biWidth,
						((BITMAPINFOHEADER*) pDIB)->biHeight);
	}
} HSDIB;


#endif