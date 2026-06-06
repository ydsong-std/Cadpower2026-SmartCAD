#ifndef __LAYER_DB_H__
#define __LAYER_DB_H__

typedef struct _STANDARD_LAYER
{
	CString sGroup1; // .map 파일의 []에 해당하는 그룹
	CString sGroup2; // .map 파일의 {}에 해당하는 그룹
	CString sGroup3; // .map 파일의 ()에 해당하는 그룹
	
	CString sLevel;   // 레벨
	CString sLayer;   // 레이어
	CString sType;    // 요소
	CString sColor;   // 색상
	CString sLinetype;// 라인타입
	CString sLweight; // 라인두께
	CString sDoc;     // 설명

	_STANDARD_LAYER()
	{
		init();
	}

	void init(){
		sLevel = _T("");
		sLayer = _T("");
		sType  = _T("");
		sColor = _T("");
		sLinetype = _T("");
		sLweight = _T("");
		sDoc = _T("");

		sGroup1 = _T("");
		sGroup2 = _T("");
		sGroup3 = _T("");
	}

	void Set(CString _sLevel, CString _sLayer, CString _sType, CString _sColor, CString _sLinetype, CString _sLweight, CString _sDoc,
		CString _sGroup1, CString _sGroup2, CString _sGroup3)
	{
		sLevel = _sLevel;
		sLayer = _sLayer;
		sType  = _sType;
		sColor = _sColor;
		sLinetype = _sLinetype;
		sLweight = _sLweight;
		sDoc = _sDoc;

		sGroup1 = _sGroup1;
		sGroup2 = _sGroup2;
		sGroup3 = _sGroup3;
	}

	void Set(_STANDARD_LAYER* pData)
	{
		sLevel = pData->sLevel;
		sLayer = pData->sLayer;
		sType  = pData->sType;
		sColor = pData->sColor;
		sLinetype = pData->sLinetype;
		sLweight = pData->sLweight;
		sDoc = pData->sDoc;

		sGroup1 = pData->sGroup1;
		sGroup2 = pData->sGroup2;
		sGroup3 = pData->sGroup3;
	}

}STDLAY;

class StdLayList : public CList<STDLAY*, STDLAY*>
{
public:
	RgStringArray m_DefineGpList1;
	RgStringArray m_DefineGpList2;

public:
	StdLayList()
	{
		m_DefineGpList1.RemoveAll();
		m_DefineGpList2.RemoveAll();
	}

	~StdLayList()
	{
		clear();
	}
	
	CString GetDefineGp(int DgNum, CString sGroup){
		int in=0;
		CString sSymbol = _T("");
		
		if(DgNum==1){
			for(in=0; in<m_DefineGpList1.Length(); in++){
				RgStringArray slist;
				rg_strsplit(m_DefineGpList1[in], slist, _T(':'), false);
				if(slist.Length() == 2 && slist[0]==sGroup){
					return m_DefineGpList1[in];
				}
			}
		}else{
			for(in=0; in<m_DefineGpList2.Length(); in++){
				RgStringArray slist;
				rg_strsplit(m_DefineGpList2[in], slist, _T(':'), false);
				if(slist.Length() == 2 && slist[0]==sGroup){
					return m_DefineGpList2[in];
				}
			}
		}

		AfxMessageBox(_T("그룹을 찾을 수 없습니다."));

		return _T("");
	}

	CString GetDefineSymbol(int DgNum, CString sGroup){
		int in=0;
		CString sSymbol = _T("");
		
		if(DgNum==1){
			for(in=0; in<m_DefineGpList1.Length(); in++){
				RgStringArray slist;
				rg_strsplit(m_DefineGpList1[in], slist, _T(':'), false);
				if(slist.Length() == 2 && slist[0]==sGroup){
					return slist[1];
				}
			}
		}else{
			for(in=0; in<m_DefineGpList2.Length(); in++){
				RgStringArray slist;
				rg_strsplit(m_DefineGpList2[in], slist, _T(':'), false);
				if(slist.Length() == 2 && slist[0]==sGroup){
					return slist[1];
				}
			}
		}

		AfxMessageBox(_T("그룹을 찾을 수 없습니다."));

		return _T("");
	}

	void Append(StdLayList& list){
		
		m_DefineGpList1.Append(list.m_DefineGpList1);
		m_DefineGpList2.Append(list.m_DefineGpList2);

		POSITION pos = list.GetHeadPosition();
		while(pos){
			STDLAY* pdata = list.GetNext(pos);
			if(pdata){
				Append(*pdata);
			}
		}
	}
	
	void Append(StdLayList* pList){

		m_DefineGpList1.Append(pList->m_DefineGpList1);
		m_DefineGpList2.Append(pList->m_DefineGpList2);

		POSITION pos  = pList->GetHeadPosition();
		while(pos){
			STDLAY* pdata = pList->GetNext(pos);
			Append(*pdata);
		}
	}
	
	void Append(STDLAY& pdata){
		STDLAY* newdata = new STDLAY;
		newdata->Set(pdata.sLevel, pdata.sLayer, pdata.sType, pdata.sColor, pdata.sLinetype, pdata.sLweight, pdata.sDoc,
			pdata.sGroup1, pdata.sGroup2, pdata.sGroup3);
		AddTail(newdata);
	}
	
	void Append(CString _sLevel, CString _sLayer, CString _sType, CString _sColor, CString _sLinetype, CString _sLweight, CString _sDoc,
				CString _sGroup1, CString _sGroup2, CString _sGroup3){
		STDLAY* newdata = new STDLAY;
		newdata->Set(_sLevel, _sLayer, _sType, _sColor, _sLinetype, _sLweight, _sDoc, _sGroup1, _sGroup2, _sGroup3);
		AddTail(newdata);
	}
	
	STDLAY* GetData(long index){
		POSITION pos = this->FindIndex(index);
		return (pos) ? this->GetAt(pos) : NULL;
	}
	
	STDLAY* GetData(CString _sLayer)
	{
		POSITION pos = GetHeadPosition();
		while(pos){
			STDLAY* pdata = GetNext(pos);
			if(pdata->sLayer == _sLayer){
				return pdata;
			}
		}
		return NULL;
	}

	void GetData(CString _sLayer, CString& sType,
				 CString& sColor, CString& sLinetype, CString& sLweight, CString& sDoc)
	{
		POSITION pos = GetHeadPosition();
		while(pos){
			STDLAY* pdata = GetNext(pos);
			if(pdata->sLayer == _sLayer){
				 sType = pdata->sType;
				 sColor = pdata->sColor;
				 sLinetype = pdata->sLinetype;
				 sLweight = pdata->sLweight;
				 sDoc = pdata->sDoc;
			}
		}
	}

	BOOL HasData(CString _sLayer, CString sExceptLayer)
	{
		POSITION pos = GetHeadPosition();
		while(pos){
			STDLAY* pdata = GetNext(pos);
			
			if(pdata->sLayer == sExceptLayer)
				continue;

			if(pdata->sLayer == _sLayer){
				return TRUE;
			}
		}

		return FALSE;
	}

	void clear(){
		m_DefineGpList1.RemoveAll();
		m_DefineGpList2.RemoveAll();

		POSITION pos = GetHeadPosition();
		while(pos){
			STDLAY* deldata = GetNext(pos);
			if(deldata)
				delete deldata;
		}
		RemoveAll();
	}

	BOOL Load(CString sFilePath)
	{
		int in = 0;
		RgFileCtrl file;
		CString sTemp = _T(""), sGroup1 = _T(""), sGroup2 = _T(""), sGroup3 = _T("");
		RgStringArray sTempList;
		if(!rg_ExistFile(sFilePath))
		{
			AfxMessageBox(_T("표준 레이어 파일이 존재하지 않습니다."));
			return FALSE;
		}

		clear();

		file.readOpen(sFilePath);
		file.getString(sTemp);
		if(sTemp != _T("@_STD_LAYER_@"))
			return FALSE;

		file.getString(sTemp);
		rg_strsplit(sTemp, sTempList, _T('|'), false);
		if(sTempList.Length() < 2 || sTempList[0] != _T("#DEFINEGP1"))
			return FALSE;
		for(in=1; in<sTempList.Length(); in++)
			m_DefineGpList1.Append(sTempList[in]);
		
		file.getString(sTemp);
		rg_strsplit(sTemp, sTempList, _T('|'), false);
		if(sTempList.Length() < 2 || sTempList[0] != _T("#DEFINEGP2"))
			return FALSE;
		for(in=1; in<sTempList.Length(); in++)
			m_DefineGpList2.Append(sTempList[in]);

		while(file.getString(sTemp))
		{	
			rg_strsplit(sTemp, sTempList, _T('|'), false);
			if(sTempList.Length() < 1)
				continue;

			if((-1 != sTempList[0].Find(_T("["))) && (-1 != sTempList[0].Find(_T("]"))))
			{
				//rg_strtrim(sTempList[0]);
				//sGroup1 = sTempList[0];
				
				sGroup1 = rg_strTrim(rg_strTrim(sTempList[0], 0, _T('['), 1), -1, _T(']'), -1);
			}
			else if((-1 != sTempList[0].Find(_T("{"))) && (-1 != sTempList[0].Find(_T("}"))))
			{
				//rg_strtrim(sTempList[0]);
				//sGroup2 = sTempList[0];
				
				sGroup2 = rg_strTrim(rg_strTrim(sTempList[0], 0, _T('{'), 1), -1, _T('}'), -1);
			}
			else if((-1 != sTempList[0].Find(_T("("))) && (-1 != sTempList[0].Find(_T(")"))))
			{
				//rg_strtrim(sTempList[0]);
				//sGroup3 = sTempList[0];
				
				sGroup3 = rg_strTrim(rg_strTrim(sTempList[0], 0, _T('('), 1), -1, _T(')'), -1);
			}
			else
			{
				if(sTempList.Length() == 7)
					Append(sTempList[0], sTempList[1], sTempList[2], sTempList[3], sTempList[4], sTempList[5], sTempList[6], sGroup1, sGroup2, sGroup3);
			}
		}
		file.fileClose();

		if(GetSize()<1)
			return FALSE;

		return TRUE;
	}

	BOOL Save(CString sFilePath)
	{
		int in = 0;
		RgFileCtrl file;
		CString sTemp = _T(""), sGroup1 = _T(""), sGroup2 = _T(""), sGroup3 = _T("");
		CString str;

		file.writeOpen(sFilePath);
		
		file.putString(_T("@_STD_LAYER_@\n"));
		
		str = _T("#DEFINEGP1");
		for(in=0; in<m_DefineGpList1.Length(); in++){
			str += _T('|'); str += m_DefineGpList1[in];
		}
		str += _T("\n");
		file.putString(str);
		
		str = _T("#DEFINEGP2");
		for(in=0; in<m_DefineGpList2.Length(); in++){
			str += _T('|'); str += m_DefineGpList2[in];
		}
		str += _T("\n");
		file.putString(str);
		
		POSITION pos = GetHeadPosition();
		while(pos)
		{
			STDLAY* pData = GetAt(pos);
			if(sGroup1 != pData->sGroup1){
				file.putStringf(_T("[%s]\n"), pData->sGroup1);
				sGroup1 = pData->sGroup1;
			}

			if(sGroup2 != pData->sGroup2){
				file.putStringf(_T("{%s}\n"), pData->sGroup2);
				sGroup2 = pData->sGroup2;
			}

			if(sGroup3 != pData->sGroup3){
				file.putStringf(_T("(%s)\n"), pData->sGroup3);
				sGroup3 = pData->sGroup3;
			}

			file.putStringf(_T("%s|%s|%s|%s|%s|%s|%s\n"), pData->sLevel, pData->sLayer, pData->sType, pData->sColor, pData->sLinetype, pData->sLweight, pData->sDoc);
			
			GetNext(pos);
		}
		
		file.fileClose();
	
		return TRUE;
	}
};

///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////
#define LAY_W_DEF _T("Default")
#define LAY_T_DEF _T("LIN")
#define LAY_C_DEF _T("7")
#define LAY_L_DEF _T("CONTINUOUS")

typedef struct _MAP_LAYER
{
	CString sCLayer;
	CString sSLayer;
	CString sColor;
	CString sLineType;
	CString sLineWeight;

	void init(){
		sCLayer = _T("0");	
		sSLayer = _T("0");
		sColor = LAY_C_DEF;
		sLineType = LAY_L_DEF;
		sLineWeight = LAY_W_DEF;
	}

	void Set(CString _sCLayer, CString _sSLayer, CString _sColor, CString _sLineType, CString _sLineWeight)
	{
		sCLayer = _sCLayer;
		sSLayer = _sSLayer;
		sColor = _sColor;
		sLineType = _sLineType;
		sLineWeight = _sLineWeight;
	}

}MAPLAY;

class MapLayList : public CList<MAPLAY*, MAPLAY*>
{
public:
	~MapLayList()
	{
		clear();
	}
	
	void Append(MapLayList& list){
		POSITION pos = list.GetHeadPosition();
		while(pos){
			MAPLAY* pdata = list.GetNext(pos);
			if(pdata){
				Append(*pdata);
			}
		}
	}
	
	void Append(MapLayList* pList){
		POSITION pos  = pList->GetHeadPosition();
		while(pos){
			MAPLAY* pdata = pList->GetNext(pos);
			Append(*pdata);
		}
	}
	
	void Append(MAPLAY& pdata){
		MAPLAY* newdata = new MAPLAY;
		newdata->Set(pdata.sCLayer, pdata.sSLayer, pdata.sColor, pdata.sLineType, pdata.sLineWeight);
		AddTail(newdata);
	}
	
	void Append(CString _sCLayer, CString _sSLayer, CString _sColor, CString _sLineType, CString _sLineWeight){
		MAPLAY* newdata = new MAPLAY;
		newdata->Set(_sCLayer, _sSLayer, _sColor, _sLineType, _sLineWeight);
		AddTail(newdata);
	}
	
	MAPLAY* GetData(long index){
		POSITION pos = this->FindIndex(index);
		return this->GetAt(pos);
	}
	
	void GetLineProp(CString _sCLayer, CString& _sSLayer, CString& _sColor, CString& _sLineType, CString& _sLineWeight)
	{
		POSITION pos = GetHeadPosition();
		while(pos){
			MAPLAY* pdata = GetNext(pos);
			if(pdata->sCLayer == _sCLayer){
				 _sSLayer = pdata->sSLayer;
				 _sColor = pdata->sColor;
				 _sLineType = pdata->sLineType;
				 _sLineWeight = pdata->sLineWeight;
			}
		}
	}
	
	CString GetsSLayer(CString _sCLayer)
	{
		POSITION pos = GetHeadPosition();
		while(pos){
			MAPLAY* pdata = GetNext(pos);
			if(pdata->sCLayer == _sCLayer)
				return pdata->sSLayer;
		}
		return _T("");
	}

	CString GetsLineType(CString _sCLayer)
	{
		POSITION pos = GetHeadPosition();
		while(pos){
			MAPLAY* pdata = GetNext(pos);
			if(pdata->sCLayer == _sCLayer)
				return pdata->sLineType;
		}
		return LAY_L_DEF;
	}
	
	CString GetLineWeight(CString _sCLayer)
	{
		POSITION pos = GetHeadPosition();
		while(pos){
			MAPLAY* pdata = GetNext(pos);
			if(pdata->sCLayer == _sCLayer)
				return pdata->sLineWeight;
		}
		return LAY_W_DEF;
	}

	CString GetColor(CString _sCLayer)
	{
		POSITION pos = GetHeadPosition();
		while(pos){
			MAPLAY* pdata = GetNext(pos);
			if(pdata->sCLayer == _sCLayer)
				return pdata->sColor;
		}
		return LAY_C_DEF;
	}

	void clear(){
		POSITION pos = GetHeadPosition();
		while(pos){
			MAPLAY* deldata = GetNext(pos);
			if(deldata)
				delete deldata;
		}
		RemoveAll();
	}
};

///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////

typedef struct _STD_INSPECTION
{
	CString m_sName;
	unsigned long m_iCnt;

	void init(){
		m_sName = _T("");	
		m_iCnt = 0;
	}

	void Set(CString _sName, unsigned long _iCnt)
	{
		m_sName = _sName;
		m_iCnt = _iCnt;
	}

}STDI;

class StdInspectList : public CList<STDI*, STDI*>
{
public:
	~StdInspectList()
	{
		clear();
	}
	
	void Append(StdInspectList& list){
		POSITION pos = list.GetHeadPosition();
		while(pos){
			STDI* pdata = list.GetNext(pos);
			if(pdata){
				Append(*pdata);
			}
		}
	}
	
	void Append(StdInspectList* pList){
		POSITION pos  = pList->GetHeadPosition();
		while(pos){
			STDI* pdata = pList->GetNext(pos);
			Append(*pdata);
		}
	}
	
	void Append(STDI& pdata){
		STDI* newdata = new STDI;
		newdata->Set(pdata.m_sName, pdata.m_iCnt);
		AddTail(newdata);
	}

	void Append(CString _sName, unsigned long _iCnt){
		STDI* newdata = new STDI;
		newdata->Set(_sName, _iCnt);
		AddTail(newdata);
	}
	
	STDI* GetData(long index){
		POSITION pos = this->FindIndex(index);
		return this->GetAt(pos);
	}
	
	STDI* GetData(CString _sName)
	{
		POSITION pos = GetHeadPosition();
		while(pos){
			STDI* pdata = GetNext(pos);
			if(pdata->m_sName == _sName){
				return pdata;
			}
		}

		return NULL;
	}

	BOOL HasData(CString _sName, CString sExceptName)
	{
		POSITION pos = GetHeadPosition();
		while(pos){
			STDI* pdata = GetNext(pos);
			
			if(pdata->m_sName == sExceptName)
				continue;

			if(pdata->m_sName == _sName){
				return TRUE;
			}
		}

		return FALSE;
	}

	void clear(){
		POSITION pos = GetHeadPosition();
		while(pos){
			STDI* deldata = GetNext(pos);
			if(deldata)
				delete deldata;
		}
		RemoveAll();
	}
};

typedef struct {
	LVITEM* plvi;
	CString sCol2;
} lvItem, *plvItem;

#define STR_LAY_CUR   _T("CUR")
#define STR_LAY_NOT   _T("NOT")
#define STR_LAY_OFF   _T("꺼짐")
#define STR_LAY_ON    _T("켜짐")
#define STR_LAY_FRE   _T("동결")
#define STR_LAY_NFRE  _T("해제")
#define STR_LAY_LOCK  _T("잠김")
#define STR_LAY_NLOCK _T("풀림")

#endif

