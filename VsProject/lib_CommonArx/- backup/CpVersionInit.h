#pragma once


//-- by iknow... 2006.5.16 --//	 ARX 모듈의 경우 CommonArx.lib 에서.._hdllInstance 값을 입력..해줌..
struct CpVersionInit
{
	CpVersionInit()
	{
		_hCpxDllInstance = _hdllInstance; 

		CString strMsg;
		strMsg.Format(_T("%ld"), _hCpxDllInstance);
		AfxMessageBox(strMsg);

		strMsg.Format(_T("%ld"), _hdllInstance);
		AfxMessageBox(strMsg);
	}
};

CpVersionInit Init;


