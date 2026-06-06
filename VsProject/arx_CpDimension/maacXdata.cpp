// maacXData.cpp: implementation of the maacXData class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "adslib.h"
#include "dbxutil.h"
#include "maacXData.h"



#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maacXData::maacXData()
{

}

maacXData::~maacXData()
{

}



//////////////////////////////////////////////////////////////////////
// Member Function
//////////////////////////////////////////////////////////////////////

//-- by iknow... 2006.6.11 --// unicode 지원
void maacXData::addXdata()
{
	ads_name ename;
	int success;
	ads_point pt;
	AcDbObjectId objId;
	AcDbEntity *pEnt;
	TCHAR STR1[256], STR2[256];	
	
	ads_printf(_T("\n>> Add X Data..."));	
	/////////Get Entity////////////////////
	success = EntSel(NULL, ename, pt);
	if (success != RTNORM) return;
	STR2[0] = STR1[0] = _T('\0');	
	/////////Get String////////////////////
	success = ads_getstring(1, _T("\nInput registered application name: "), STR1);	
	if (success != RTNORM || !STR1[0]) return;
	success = ads_getstring(1, _T("\nInput application's extended data: "), STR2);	
	if (success != RTNORM) return;
	/////////Open Entity//////////////////////
	if (acdbGetObjectId(objId, ename) != Acad::eOk) {
		ads_printf(_T("<*ERROR*> retrieving object id.\n"));	
		return;
	}
	ads_ssfree(ename);

	if (acdbOpenObject(pEnt, objId, AcDb::kForWrite) != Acad::eOk) {
		ads_printf(_T("<*ERROR*> opening object for write.\n"));	
		return;
	}
	/////////Add X Data////////////////////////
	struct  resbuf  *pRb, *pTemp;
    
    pRb = pEnt->xData(STR1);
    if (pRb != NULL) {
        // If xdata is present, then walk to the
        // end of the list.
        //
        for (pTemp = pRb; pTemp->rbnext != NULL;
                pTemp = pTemp->rbnext)
                { ; }
    } else {
        // If xdata is not present, register the application
        // and add appName to the first resbuf in the list.
        // Notice that there is no -3 group as there is in

        // AutoLISP. This is ONLY the xdata so
        // the -3 xdata-start marker isn't needed.
        // 
        ads_regapp(STR1);
        pRb = ads_newrb(AcDb::kDxfRegAppName);
        pTemp = pRb;
//-- by iknow... 2006.6.11 --// unicode 지원
		pTemp->resval.rstring = (TCHAR*) malloc((_tcslen(STR1) + 1) * sizeof(TCHAR));	
        //pTemp->resval.rstring = (TCHAR*) malloc(_tcslen(STR1) + 1);	
//
        _tcscpy(pTemp->resval.rstring, STR1);
    }

    // Add user-specified string to the xdata.
    //
    pTemp->rbnext = ads_newrb(AcDb::kDxfXdAsciiString);
    pTemp = pTemp->rbnext;
//-- by iknow... 2006.6.11 --//
	pTemp->resval.rstring = (TCHAR*) malloc((_tcslen(STR2) + 1) * sizeof(TCHAR));
    //pTemp->resval.rstring = (TCHAR*) malloc(_tcslen(STR2) + 1);
//
    _tcscpy(pTemp->resval.rstring, STR2);

    // The following code shows the use of upgradeOpen()
    // to change the entity from read to write.
    //
    pEnt->upgradeOpen();
    pEnt->setXData(pRb);
    
    pEnt->close();
    ads_relrb(pRb);

}

void maacXData::addXdata(AcDbObjectId objId, CString appName, int nData)
{
	CString xData;
	xData.Format(_T("%d"), nData);	
	addXdata(objId, appName, xData);
}
void maacXData::addXdata(AcDbObjectId objId, CString appName, double dData)
{
	CString xData;
	xData.Format(_T("%.4f"), dData);	
	addXdata(objId, appName, xData);
}
void maacXData::addXdata(AcDbObjectId objId, CString appName, CString xData)
{
	TCHAR STR1[256], STR2[256];	
	//STR2[0] = STR1[0] = '\0';
	struct  resbuf  *pRb, *pTemp;
	AcDbEntity* pEnt;

	//// Object ID을 이용해서 Entity를 Write Mode로 연다.
	if (acdbOpenObject(pEnt, objId, AcDb::kForWrite) != Acad::eOk) {
//		ads_printf("<*ERROR*> opening object for Write.\n"); //explode 될 경우. 메시지 숨김
		return;
	}	
	//// Type Convert
	_stprintf(STR1, _T("%s"), appName);	
	_stprintf(STR2, _T("%s"), xData);	

    pRb = pEnt->xData(STR1);
    if (pRb != NULL) {
        // If xdata is present, then walk to the
        // end of the list.
        //
        for (pTemp = pRb; pTemp->rbnext != NULL;
                pTemp = pTemp->rbnext)
                { ; }
    } else {
        // If xdata is not present, register the application
        // and add appName to the first resbuf in the list.
        // Notice that there is no -3 group as there is in

        // AutoLISP. This is ONLY the xdata so
        // the -3 xdata-start marker isn't needed.
        // 
        ads_regapp(STR1);
        pRb = ads_newrb(AcDb::kDxfRegAppName);
        pTemp = pRb;
//-- by iknow... 2006.6.11 --// unicode 지원
		pTemp->resval.rstring = (TCHAR*) malloc((_tcslen(STR1) + 1) * sizeof(TCHAR));
		//pTemp->resval.rstring = (TCHAR*) malloc(tcslen(STR1) + 1);
//
        _tcscpy(pTemp->resval.rstring, STR1);
    }

    // Add user-specified string to the xdata.
    //
    pTemp->rbnext = ads_newrb(AcDb::kDxfXdAsciiString);
    pTemp = pTemp->rbnext;
//-- by iknow... 2006.6.11 --// unicode 지원
	pTemp->resval.rstring = (TCHAR*) malloc((_tcslen(STR2) + 1) * sizeof(TCHAR));
    //pTemp->resval.rstring = (TCHAR*) malloc(_tcslen(STR2) + 1);
//
    _tcscpy(pTemp->resval.rstring, STR2);

    // The following code shows the use of upgradeOpen()
    // to change the entity from read to write.
    //
    pEnt->setXData(pRb);

    //// Close Entity
    pEnt->close();
    ads_relrb(pRb);

}

void maacXData::GetObjXData(CStringArray &arr)
{
	arr.RemoveAll();

	ads_name ename;
	int success;
	ads_point pt;
	AcDbObjectId objId;
	AcDbEntity *pEnt;
	
	ads_printf(_T("\n>> List X Data..."));	
	/////////Get Entity////////////////////
	success = EntSel(NULL, ename, pt);
	if (success != RTNORM) return;
	/////////Open Entity//////////////////////
	if (acdbGetObjectId(objId, ename) != Acad::eOk) {
		ads_printf(_T("<*ERROR*> retrieving object id.\n"));	
		return;
	}
	ads_ssfree(ename);

	if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
		ads_printf(_T("<*ERROR*> opening object for read.\n"));	
		return;
	}

    // Get the application name for the xdata.
    //
    
	/*char appname[133];
    if (ads_getstring(NULL,
        "\nEnter the desired Xdata application name: ",
        appname) != RTNORM) return;*/

    // Get the xdata for the application name.
    //
    struct resbuf *pRb, *pTrace;
    pRb = pEnt->xData();//Get All X Data Header
	
	//pRb = pEnt->xData(appname); 
    if (pRb != NULL) {
        // Print the existing xdata if any is present.
        // Notice that there is no -3 group, as there is in
        // LISP. This is ONLY the xdata, so
        // the -3 xdata-start marker isn't needed.
        // 
		pTrace = pRb;
		do {
        	//printList(pTrace);
			arr.Add((CString) pTrace->resval.rstring);
			pTrace = pTrace->rbnext;
		} while (pTrace);
        ads_relrb(pRb);
    }
	/*else {
		#ifdef _DEBUG
        ads_printf("\nNo xdata for this appname");
		#endif
    }*/
    pEnt->close();
}

bool maacXData::GetObjXData(AcDbObjectId objId, CStringArray &arr)
{
	arr.RemoveAll();
	AcDbEntity *pEnt;
	
	if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
		ads_printf(_T("<*ERROR*> opening object for read.\n"));	
		return false;
	}

    // Get the application name for the xdata.
    //
    
	/*char appname[133];
    if (ads_getstring(NULL,
        "\nEnter the desired Xdata application name: ",
        appname) != RTNORM) return;*/

    // Get the xdata for the application name.
    //
    struct resbuf *pRb, *pTrace;
    pRb = pEnt->xData();//Get All X Data Header
	
	//pRb = pEnt->xData(appname); 
    if (pRb != NULL) {
        // Print the existing xdata if any is present.
        // Notice that there is no -3 group, as there is in
        // LISP. This is ONLY the xdata, so
        // the -3 xdata-start marker isn't needed.
        // 
		pTrace = pRb;
		do {
        	//printList(pTrace);
			CString tmp;
			tmp = (LPCTSTR) pTrace->resval.rstring;
			arr.Add(tmp);
			pTrace = pTrace->rbnext;
		} while (pTrace);
        ads_relrb(pRb);
    }/*else {
		#ifdef _DEBUG
        ads_printf("\nNo xdata for this appname");
		#endif
    }*/
    pEnt->close();
	return true;
}


// iknow추가.. 열린상태.
void maacXData::GetObjXData(AcDbEntity* pEnt, const CString &appname, CString &data)
{
	CString app;
	int i=0;
    struct resbuf *pRb, *pTrace;
	while(1)
	{
		app = appname;
		pRb = pEnt->xData(app); 
		if (pRb != NULL)
		{
			pTrace = pRb;
			do {
				data = ((CString) pTrace->resval.rstring);
				pTrace = pTrace->rbnext;
			} while (pTrace);
			ads_relrb(pRb);
			break;
		}
		else {	// modified by iknow...
			break;
//			#ifdef _DEBUG
//			ads_printf("\nNo xdata for this appname");
//			break;
//			#endif
		}
	}
}

void maacXData::GetObjXData(AcDbObjectId objId, const CString &appname, CString &data)
{

	AcDbEntity *pEnt;
	
	if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
		ads_printf(_T("<*ERROR*> opening object for read.\n"));	
		return;
	}

    // Get the xdata for the application name.
	CString app;
	int i=0;
    struct resbuf *pRb, *pTrace;

	while(1)
	{
		app = appname;
		pRb = pEnt->xData(app); 
		if (pRb != NULL)
		{
			pTrace = pRb;
			do {
				data = ((CString) pTrace->resval.rstring);
				pTrace = pTrace->rbnext;
			} while (pTrace);
			ads_relrb(pRb);
			break;
		}
		else {	// modified by iknow...
			break;
//			#ifdef _DEBUG
//			ads_printf("\nNo xdata for this appname");
//			break;
//			#endif
		}
	}
    pEnt->close();
}

void maacXData::GetObjXMatData(AcDbObjectId objId, const CString &appname, CStringArray &arr)
{
	arr.RemoveAll();

	AcDbEntity *pEnt;
	
	if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
		ads_printf(_T("<*ERROR*> opening object for read.\n"));	
		return;
	}

    // Get the application name for the xdata.
    //
    
	/*char appname[133];
    if (ads_getstring(NULL,
        "\nEnter the desired Xdata application name: ",
        appname) != RTNORM) return;*/

    // Get the xdata for the application name.
    //
	CString app;
	int i=0;
    struct resbuf *pRb, *pTrace;

	while(1)
	{
		app.Format(_T("%s-%d"), appname, i++);	
		pRb = pEnt->xData(app); 
		if (pRb != NULL) {
			// Print the existing xdata if any is present.
			// Notice that there is no -3 group, as there is in
			// LISP. This is ONLY the xdata, so
			// the -3 xdata-start marker isn't needed.
			// 
			pTrace = pRb;
			do {
        		//printList(pTrace);
				arr.Add((CString) pTrace->resval.rstring);
				pTrace = pTrace->rbnext;
			} while (pTrace);
			ads_relrb(pRb);
		}
		/*else {
			#ifdef _DEBUG
			ads_printf("\nNo xdata for this appname");
			break;
			#endif
		}*/
	}
    pEnt->close();
}

void maacXData::listXdata()
{
	ads_name ename;
	int success;
	ads_point pt;
	AcDbObjectId objId;
	AcDbEntity *pEnt;
	
	ads_printf(_T("\n>> List X Data..."));	
	/////////Get Entity////////////////////
	success = EntSel(NULL, ename, pt);
	if (success != RTNORM) return;
	/////////Open Entity//////////////////////
	if (acdbGetObjectId(objId, ename) != Acad::eOk) {
		ads_printf(_T("<*ERROR*> retrieving object id.\n"));	
		return;
	}
	ads_ssfree(ename);

	if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
		ads_printf(_T("<*ERROR*> opening object for read.\n"));	
		return;
	}

    // Get the application name for the xdata.
    //
    
	/*char appname[133];
    if (ads_getstring(NULL,
        "\nEnter the desired Xdata application name: ",
        appname) != RTNORM) return;*/

    // Get the xdata for the application name.
    //
    struct resbuf *pRb, *pTrace;
    pRb = pEnt->xData();//Get All X Data Header
	
	//pRb = pEnt->xData(appname); 
    if (pRb != NULL) {
        // Print the existing xdata if any is present.
        // Notice that there is no -3 group, as there is in
        // LISP. This is ONLY the xdata, so
        // the -3 xdata-start marker isn't needed.
        // 
		pTrace = pRb;
		do {
        	printList(pTrace);
			pTrace = pTrace->rbnext;
		} while (pTrace);
        ads_relrb(pRb);
    } else
	{
        ads_printf(_T("\nNo material data for this appname"));	

    }
    pEnt->close();
}

void maacXData::printList(struct resbuf *rb)
{
	switch (rb->restype) {
	case 1001 : 
		ads_printf(_T("\nApp Name : %s"), rb->resval.rstring);	
		break;
	case 1000 :
		ads_printf(_T("\nString : %s"), rb->resval.rstring);	
		break;
	}
}

void maacXData::removeXdata()
{
	ads_name ename;
	int success;
	ads_point pt;
	AcDbObjectId objId;
	AcDbEntity *pEnt;
	TCHAR STR1[256], STR2[256];	
	
	ads_printf(_T("\n>> Remove X Data..."));	
	/////////Get Entity////////////////////
	success = EntSel(NULL, ename, pt);
	if (success != RTNORM) return;
	STR2[0] = STR1[0] = _T('\0');	
	/////////Get String////////////////////
	success = ads_getstring(1, _T("\nInput registered application name: "), STR1);	
	if (success != RTNORM || !STR1[0]) return;
	/////////Open Entity//////////////////////
	if (acdbGetObjectId(objId, ename) != Acad::eOk) {
		ads_printf(_T("<*ERROR*> retrieving object id.\n"));	
		return;
	}
	ads_ssfree(ename);

	if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
		ads_printf(_T("<*ERROR*> opening object for read.\n"));	
		return;
	}
	/////////Add X Data////////////////////////
	struct  resbuf  *pRb;
    
    pRb = pEnt->xData();
    if (pRb == NULL) {
		pEnt->close();
		ads_printf(_T("\n<*INFORMATION*> not exist X data.."));	
		return;
    } 
	pEnt->upgradeOpen();
	if (STR1[0] == _T('*')) {	
		do {
			STR2[0] = _T('\0');	
			while (pRb) {
				if (pRb->restype == 1001) {
					_tcscpy(STR2, pRb->resval.rstring);		
					break;
				}
				pRb = pRb->rbnext;
			}
			ads_relrb(pRb);
			pRb = NULL;
			if (STR2[0]) {
				pRb = ads_newrb(1001);
				newString(STR1, pRb->resval.rstring); //For ACAD14...modified by iknow
//				acutNewString(STR1, pRb->resval.rstring); // 020724, mania
				pEnt->setXData(pRb);
				pRb->rbnext = NULL;
				ads_relrb(pRb);
			} else break;
			pRb = pEnt->xData();
		} while (pRb);
	} else {
		ads_relrb(pRb);
		pRb = NULL;
		pRb = ads_newrb(1001);
		newString(STR1, pRb->resval.rstring); //For ACAD14...modified by iknow
//		acutNewString(STR1, pRb->resval.rstring); 		// 020724, mania
	    pEnt->setXData(pRb);
		pRb->rbnext = NULL;
		ads_relrb(pRb);
	}
    pEnt->close();
}

void maacXData::removeXdata(AcDbObjectId objId, const CString &appname)
{
	TCHAR STR[256];	
	STR[0] = _T('\0');	
	struct  resbuf  *pRb;
	AcDbEntity* pEnt;
	CString stData;

	//// Object ID을 이용해서 Entity를 Write Mode로 연다.
	if (acdbOpenObject(pEnt, objId, AcDb::kForWrite) != Acad::eOk) {
		ads_printf(_T("<*ERROR*> opening object for Write.\n"));	
		return;
	}

	/////////Delete XData////////////////////////
	while(1) {
		pRb = pEnt->xData();
		if (!pRb) break;

		STR[0] = _T('\0');	
		//// Entity에 붇은 AppName을 찾아낸다.
		while (pRb)
		{
			if (pRb->restype == 1001)
			{
				_tcscpy(STR, pRb->resval.rstring);	
				stData =  STR;		// x64...
			}


			// appname과 XData에 들어있는 appname이 같아야 지운다.
			if(appname.Left(appname.GetLength()) == stData.Left(appname.GetLength()))
			{
				//// AppName에 NULL 값을 주어서 Entity에서 사라지게 한다.
				ads_relrb(pRb);
				pRb = NULL;
				if (STR[0]) {
					pRb = ads_newrb(1001);
					newString(STR, pRb->resval.rstring); //For ACAD14...modified by iknow
//					acutNewString(STR, pRb->resval.rstring); // 020724, mania
					pEnt->setXData(pRb);
					pRb->rbnext = NULL;
					ads_relrb(pRb);
					break;
				} 
			}
			pRb = pRb->rbnext;
		}

		if(pRb == NULL) break;
	}

	//// Entity Close
    pEnt->close();
}

void maacXData::removeXdata(AcDbObjectId objId)
{
	TCHAR STR[256];	
	STR[0] = _T('\0');	
	struct  resbuf  *pRb;
	AcDbEntity* pEnt;

	//// Object ID을 이용해서 Entity를 Write Mode로 연다.
	if (acdbOpenObject(pEnt, objId, AcDb::kForWrite) != Acad::eOk) {
		ads_printf(_T("<*ERROR*> opening object for Write.\n"));	
		return;
	}

	/////////Delete XData////////////////////////
	while(1) {
		pRb = pEnt->xData();
		if (!pRb) break;

		STR[0] = _T('\0');	
		//// Entity에 붇은 AppName을 찾아낸다.
		while (pRb) {
			if (pRb->restype == 1001) {
				_tcscpy(STR, pRb->resval.rstring);	
				//utRelRb(pRb);
			break;
			}
			pRb = pRb->rbnext;
		}

		//// AppName에 NULL 값을 주어서 Entity에서 사라지게 한다.
		ads_relrb(pRb);
		pRb = NULL;
		if (STR[0]) {
			pRb = ads_newrb(1001);
			newString(STR, pRb->resval.rstring); //For ACAD14...modified by iknow
//			acutNewString(STR, pRb->resval.rstring); // 020724, mania
			pEnt->setXData(pRb);
			pRb->rbnext = NULL;
			ads_relrb(pRb);
		} else break;
	}

	//// Entity Close
    pEnt->close();
}

void maacXData::XData(CStringArray& StrArr, AcDbObjectId objId)
{
	CString str;
    struct resbuf *pRb, *pTrace;
	AcDbEntity* pEnt;

	if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
		ads_printf(_T("<*ERROR*> opening object for read.\n"));	
		return;
	}

	//// Get XData 
	////
    pRb = pEnt->xData();//Get All X Data Header

	//// XData List를 m_strArrXData에 넣는다.
	////
    if (pRb != NULL) {
		pTrace = pRb;
		do {
			str = pTrace->resval.rstring;		// x64...
			StrArr.Add(str);
			pTrace = pTrace->rbnext;
		} while (pTrace);
        ads_relrb(pRb);
    } else {
        ads_printf(_T("\nNo material data for this appname"));	
    }

	//// Close AcDbEntity
	////
	pEnt->close();
}

void maacXData::PrintXData(CStringArray& strArr)
{
	for(int j=0; j<strArr.GetSize(); j++)
		ads_printf(_T("\nXData %s"), strArr.GetAt(j));	
}

// iknow추가 함수.
bool maacXData::IsContainXData(AcDbEntity* pEnt)
{
	struct resbuf *pRb;
    pRb = pEnt->xData();
    if (pRb==NULL)
		return false;
	return true;
}

// 수정...
bool maacXData::IsContainXData(AcDbObjectId objId)
{
	bool ok;
	AcDbEntity *pEnt;
	if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
		ads_printf(_T("<*ERROR*> opening object for read.\n"));	
		return false;
	}
	ok = IsContainXData(pEnt);
	pEnt->close();
	return ok;
}
