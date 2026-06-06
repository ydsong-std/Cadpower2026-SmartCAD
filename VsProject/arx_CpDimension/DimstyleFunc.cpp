#include "stdafx.h"
#include "DimstyleFunc.h"




bool IsOverride(AcDbDatabase* pDb, AcDbObjectId dimId)
{
	bool ok;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, dimId, AcDb::kForRead) != Acad::eOk)
		return true;
	ok = IsOverride(pDb, pRec);
	pRec->close();
	return ok;
}


bool IsOverride(AcDbDatabase* pDb, AcDbDimStyleTableRecord* pRec)
{
#ifndef _ACR14				//-- by iknow... 2005.10.10 --//
	if(pDb->dimadec() != pRec->dimadec())		return true;
	if(pDb->dimaltrnd() != pRec->dimaltrnd())	return true;
	if(pDb->dimatfit() != pRec->dimatfit())		return true;
	if(pDb->dimazin() != pRec->dimazin())		return true;
	if(pDb->dimdsep() != pRec->dimdsep())		return true;
	if(pDb->dimfrac() != pRec->dimfrac())		return true;
	if(pDb->dimldrblk() != pRec->dimldrblk())	return true;
	if(pDb->dimlunit() != pRec->dimlunit())	return true;
	if(pDb->dimlwd() != pRec->dimlwd())		return true;
	if(pDb->dimlwe() != pRec->dimlwe())		return true;
	if(pDb->dimtmove() != pRec->dimtmove())	return true;
	if(pDb->dimblk() != pRec->dimblk())		return true;
	if(pDb->dimblk1() != pRec->dimblk1())	return true;
	if(pDb->dimblk2() != pRec->dimblk2())	return true;
	CString ap1 = pDb->dimapost();
	CString ap2 = pRec->dimapost();
	if(ap1 != ap2 && (!ap1.IsEmpty() || !ap2.IsEmpty()))	return true;
	CString p1 = pDb->dimpost();
	CString p2 = pRec->dimpost();
	if(p1 != p2 && (!p1.IsEmpty() || !p2.IsEmpty()))		return true;

#endif			// R14 의 경우...

	if(pDb->dimalt() != pRec->dimalt())		return true;
	if(pDb->dimaltd() != pRec->dimaltd())	return true;
	if(pDb->dimaltf() != pRec->dimaltf())	return true;
	if(pDb->dimalttd() != pRec->dimalttd())	return true;
	if(pDb->dimalttz() != pRec->dimalttz())	return true;
	if(pDb->dimaltu() != pRec->dimaltu())	return true;
	if(pDb->dimaltz() != pRec->dimaltz())	return true;
	if(pDb->dimasz() != pRec->dimasz())		return true;
	if(pDb->dimaunit() != pRec->dimaunit())	return true;
	if(pDb->dimcen() != pRec->dimcen())		return true;
	if(pDb->dimdec() != pRec->dimdec())		return true;
	if(pDb->dimdle() != pRec->dimdle())		return true;
	if(pDb->dimdli() != pRec->dimdli())		return true;
	if(pDb->dimexe() != pRec->dimexe())		return true;
	if(pDb->dimexo() != pRec->dimexo())		return true;
	if(pDb->dimgap() != pRec->dimgap())		return true;
	if(pDb->dimjust() != pRec->dimjust())	return true;
	if(pDb->dimlfac() != pRec->dimlfac())	return true;
	if(pDb->dimlim() != pRec->dimlim())		return true;
	if(pDb->dimrnd() != pRec->dimrnd())		return true;
	if(pDb->dimsah() != pRec->dimsah())		return true;
	if(pDb->dimscale() != pRec->dimscale())	return true;
	if(pDb->dimsd1() != pRec->dimsd1())		return true;
	if(pDb->dimsd2() != pRec->dimsd2())		return true;
	if(pDb->dimse1() != pRec->dimse1())		return true;
	if(pDb->dimse2() != pRec->dimse2())		return true;
	if(pDb->dimsoxd() != pRec->dimsoxd())	return true;
	if(pDb->dimtad() != pRec->dimtad())		return true;
	if(pDb->dimtdec() != pRec->dimtdec())	return true;
	if(pDb->dimtfac() != pRec->dimtfac())	return true;
	if(pDb->dimtih() != pRec->dimtih())		return true;
	if(pDb->dimtix() != pRec->dimtix())		return true;
	if(pDb->dimtm() != pRec->dimtm())		return true;
	if(pDb->dimtofl() != pRec->dimtofl())	return true;
	if(pDb->dimtoh() != pRec->dimtoh())		return true;
	if(pDb->dimtol() != pRec->dimtol())		return true;
	if(pDb->dimtolj() != pRec->dimtolj())	return true;
	if(pDb->dimtp() != pRec->dimtp())		return true;
	if(pDb->dimtsz() != pRec->dimtsz())		return true;
	if(pDb->dimtvp() != pRec->dimtvp())		return true;
	if(pDb->dimtxsty() != pRec->dimtxsty())	return true;
	if(pDb->dimtxt() != pRec->dimtxt())		return true;
	if(pDb->dimtzin() != pRec->dimtzin())	return true;
	if(pDb->dimupt() != pRec->dimupt())		return true;
	if(pDb->dimzin() != pRec->dimzin())		return true;
	if((pDb->dimclrd()).colorIndex() != (pRec->dimclrd()).colorIndex()) return true;
	if((pDb->dimclre()).colorIndex() != (pRec->dimclre()).colorIndex()) return true;
	if((pDb->dimclrt()).colorIndex() != (pRec->dimclrt()).colorIndex()) return true;

	return false;
}


Acad::ErrorStatus addDimstyle(const TCHAR *strRef, const TCHAR *strAdd)	
{
	Acad::ErrorStatus es;
	CString str(strAdd);
	if (str.FindOneOf(_T("`*=|;:<>,\"?/\\")) != -1 || str == _T("")) // 직접 체크 해야함.	
		return Acad::eInvalidInput;

	AcDbDimStyleTable *pTbl=NULL;
	if ((es=acdbCurDwg()->getDimStyleTable(pTbl,AcDb::kForWrite))==Acad::eOk)
	{
		AcDbDimStyleTableRecord *pRef=NULL;
		if ((es=pTbl->getAt(strRef, pRef, AcDb::kForRead))==Acad::eOk)
		{
			AcDbDimStyleTableRecord *pAdd = new AcDbDimStyleTableRecord;
			if (pAdd)
			{
				pAdd->setName(strAdd);
				if((es=pTbl->add(pAdd))==Acad::eOk)
				{				
					if((es=copyDimstyle(pRef, pAdd))==Acad::eOk)	// copyDimstyleData 에서 교체..
					{
						pTbl->close();
						pRef->close();
						pAdd->close();
						return es;
					}
				} // 이미 존재하는이름.  eDuplicateRecordName
			}
			else
			{
				delete pAdd;
				es = Acad::eOutOfMemory;
			}

			pRef->close();
		} // 이전 이름 없을때.   eKeyNotFound
		pTbl->close();
	}
	return es;
}


Acad::ErrorStatus
copyDimstyleData(AcDbDimStyleTableRecord* source,AcDbDimStyleTableRecord* target)
{
//	14용으로 수정..
	AcDbDatabase* pDb = acdbCurDwg();
	AcDbDimStyleTableRecord* newRec = new AcDbDimStyleTableRecord;
	if(newRec) {
		pDb->getDimstyleData(newRec);  // newRec에 임시 백업.
		pDb->setDimstyleData(source);
		pDb->getDimstyleData(target);  // target으로 받아오기..
		pDb->setDimstyleData(newRec);
		delete newRec;
	}
	return Acad::eOk;
}


Acad::ErrorStatus copyDimstyle(AcDbDimStyleTableRecord* source, AcDbDimStyleTableRecord* target)
{
	Acad::ErrorStatus es;
//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#if _R14_	
	target->setDimtol(source->dimtol());
	target->setDimlim(source->dimlim());
	target->setDimtih(source->dimtih());
	target->setDimtoh(source->dimtoh());
	target->setDimse1(source->dimse1());
	target->setDimse2(source->dimse2());
	target->setDimalt(source->dimalt());
	target->setDimtofl(source->dimtofl());
	target->setDimsah(source->dimsah());
	target->setDimtix(source->dimtix());
	target->setDimsoxd(source->dimsoxd());
	target->setDimsd1(source->dimsd1());
	target->setDimsd2(source->dimsd2());
	target->setDimtolj(source->dimtolj());
	target->setDimupt(source->dimupt());
	target->setDimaltd(source->dimaltd());
	target->setDimzin(source->dimzin());
	target->setDimjust(source->dimjust());
	target->setDimfit(source->dimfit());
	target->setDimtzin(source->dimtzin());
	target->setDimaltz(source->dimaltz());
	target->setDimalttz(source->dimalttz());
	target->setDimtad(source->dimtad());
	target->setDimunit(source->dimunit());
	target->setDimaunit(source->dimaunit());
	target->setDimdec(source->dimdec());
	target->setDimtdec(source->dimtdec());
	target->setDimaltu(source->dimaltu());
	target->setDimalttd(source->dimalttd());
	target->setDimtxsty(source->dimtxsty());
	target->setDimscale(source->dimscale());
	target->setDimasz(source->dimasz());
	target->setDimexo(source->dimexo());
	target->setDimdli(source->dimdli());
	target->setDimexe(source->dimexe());
	target->setDimrnd(source->dimrnd());
	target->setDimdle(source->dimdle());
	target->setDimtp(source->dimtp());
	target->setDimtm(source->dimtm());
	target->setDimtxt(source->dimtxt());
	target->setDimcen(source->dimcen());
	target->setDimtsz(source->dimtsz());
	target->setDimaltf(source->dimaltf());
	target->setDimlfac(source->dimlfac());
	target->setDimtvp(source->dimtvp());
	target->setDimtfac(source->dimtfac());
	target->setDimgap(source->dimgap());

	TCHAR *strOut=NULL;	
	if((es=source->getDimpost(strOut))!=Acad::eOk)		return es;
	es=target->setDimpost(strOut);
	if (strOut)				free(strOut);
	if (es!=Acad::eOk)		return es;


	if((es=source->getDimapost(strOut))!=Acad::eOk)		return es;
	es=target->setDimapost(strOut);
	if (strOut)				free(strOut);
	if (es!=Acad::eOk)		return es;

	if((es=source->getDimblk(strOut))!=Acad::eOk)		return es;
	es=target->setDimblk(strOut);
	if (strOut)				free(strOut);
	if (es!=Acad::eOk)		return es;

	if((es=source->getDimblk1(strOut))!=Acad::eOk)		return es;
	es=target->setDimblk1(strOut);
	if (strOut)				free(strOut);
	if (es!=Acad::eOk)		return es;


	if((es=source->getDimblk2(strOut))!=Acad::eOk)		return es;
	es=target->setDimblk2(strOut);
	if (strOut)				free(strOut);
	if (es!=Acad::eOk)		return es;

    target->setDimclrd(source->dimclrd());
    target->setDimclre(source->dimclre());
    target->setDimclrt(source->dimclrt());

//-- by iknow... 2004.12.13 --//	refactoring...
#else
//#elif _R15_

	if((es=target->setDimadec  ( source->dimadec  ()))!=Acad::eOk)	return es;
	if((es=target->setDimalt   ( source->dimalt   ()))!=Acad::eOk)	return es;
	if((es=target->setDimaltd  ( source->dimaltd  ()))!=Acad::eOk)	return es;
	if((es=target->setDimaltf  ( source->dimaltf  ()))!=Acad::eOk)	return es;
	if((es=target->setDimaltrnd( source->dimaltrnd()))!=Acad::eOk)	return es;
	if((es=target->setDimalttd ( source->dimalttd ()))!=Acad::eOk)	return es;
	if((es=target->setDimalttz ( source->dimalttz ()))!=Acad::eOk)	return es;
	if((es=target->setDimaltu  ( source->dimaltu  ()))!=Acad::eOk)	return es;
	if((es=target->setDimaltz  ( source->dimaltz  ()))!=Acad::eOk)	return es;
	if((es=target->setDimapost ( source->dimapost ()))!=Acad::eOk)	return es;
	if((es=target->setDimasz   ( source->dimasz   ()))!=Acad::eOk)	return es;
	if((es=target->setDimatfit ( source->dimatfit ()))!=Acad::eOk)	return es;
	if((es=target->setDimaunit ( source->dimaunit ()))!=Acad::eOk)	return es;
	if((es=target->setDimazin  ( source->dimazin  ()))!=Acad::eOk)	return es;
	if((es=target->setDimblk   ( source->dimblk   ()))!=Acad::eOk)	return es;
	if((es=target->setDimblk1  ( source->dimblk1  ()))!=Acad::eOk)	return es;
	if((es=target->setDimblk2  ( source->dimblk2  ()))!=Acad::eOk)	return es;
	if((es=target->setDimcen   ( source->dimcen   ()))!=Acad::eOk)	return es;
	if((es=target->setDimclrd  ( source->dimclrd  ()))!=Acad::eOk)	return es;
	if((es=target->setDimclre  ( source->dimclre  ()))!=Acad::eOk)	return es;
	if((es=target->setDimclrt  ( source->dimclrt  ()))!=Acad::eOk)	return es;
	if((es=target->setDimdec   ( source->dimdec   ()))!=Acad::eOk)	return es;
	if((es=target->setDimdle   ( source->dimdle   ()))!=Acad::eOk)	return es;
	if((es=target->setDimdli   ( source->dimdli   ()))!=Acad::eOk)	return es;
	if((es=target->setDimdsep  ( source->dimdsep  ()))!=Acad::eOk)	return es;
	if((es=target->setDimexe   ( source->dimexe   ()))!=Acad::eOk)	return es;
	if((es=target->setDimexo   ( source->dimexo   ()))!=Acad::eOk)	return es;
	if((es=target->setDimfrac  ( source->dimfrac  ()))!=Acad::eOk)	return es;
	if((es=target->setDimgap   ( source->dimgap   ()))!=Acad::eOk)	return es;
	if((es=target->setDimjust  ( source->dimjust  ()))!=Acad::eOk)	return es;
	if((es=target->setDimldrblk( source->dimldrblk()))!=Acad::eOk)	return es;
	if((es=target->setDimlfac  ( source->dimlfac  ()))!=Acad::eOk)	return es;
	if((es=target->setDimlim   ( source->dimlim   ()))!=Acad::eOk)	return es;
	if((es=target->setDimlunit ( source->dimlunit ()))!=Acad::eOk)	return es;
	if((es=target->setDimlwd   ( source->dimlwd   ()))!=Acad::eOk)	return es;
	if((es=target->setDimlwe   ( source->dimlwe   ()))!=Acad::eOk)	return es;
	if((es=target->setDimpost  ( source->dimpost  ()))!=Acad::eOk)	return es;
	if((es=target->setDimrnd   ( source->dimrnd   ()))!=Acad::eOk)	return es;
	if((es=target->setDimsah   ( source->dimsah   ()))!=Acad::eOk)	return es;
	if((es=target->setDimscale ( source->dimscale ()))!=Acad::eOk)	return es;
	if((es=target->setDimsd1   ( source->dimsd1   ()))!=Acad::eOk)	return es;
	if((es=target->setDimsd2   ( source->dimsd2   ()))!=Acad::eOk)	return es;
	if((es=target->setDimse1   ( source->dimse1   ()))!=Acad::eOk)	return es;
	if((es=target->setDimse2   ( source->dimse2   ()))!=Acad::eOk)	return es;
	if((es=target->setDimsoxd  ( source->dimsoxd  ()))!=Acad::eOk)	return es;
	if((es=target->setDimtad   ( source->dimtad   ()))!=Acad::eOk)	return es;
	if((es=target->setDimtdec  ( source->dimtdec  ()))!=Acad::eOk)	return es;
	if((es=target->setDimtfac  ( source->dimtfac  ()))!=Acad::eOk)	return es;
	if((es=target->setDimtih   ( source->dimtih   ()))!=Acad::eOk)	return es;
	if((es=target->setDimtix   ( source->dimtix   ()))!=Acad::eOk)	return es;
	if((es=target->setDimtm    ( source->dimtm    ()))!=Acad::eOk)	return es;
	if((es=target->setDimtmove ( source->dimtmove ()))!=Acad::eOk)	return es;
	if((es=target->setDimtofl  ( source->dimtofl  ()))!=Acad::eOk)	return es;
	if((es=target->setDimtoh   ( source->dimtoh   ()))!=Acad::eOk)	return es;
	if((es=target->setDimtol   ( source->dimtol   ()))!=Acad::eOk)	return es;
	if((es=target->setDimtolj  ( source->dimtolj  ()))!=Acad::eOk)	return es;
	if((es=target->setDimtp    ( source->dimtp    ()))!=Acad::eOk)	return es;
	if((es=target->setDimtsz   ( source->dimtsz   ()))!=Acad::eOk)	return es;
	if((es=target->setDimtvp   ( source->dimtvp   ()))!=Acad::eOk)	return es;
	if((es=target->setDimtxsty ( source->dimtxsty ()))!=Acad::eOk)	return es;
	if((es=target->setDimtxt   ( source->dimtxt   ()))!=Acad::eOk)	return es;
	if((es=target->setDimtzin  ( source->dimtzin  ()))!=Acad::eOk)	return es;
	if((es=target->setDimupt   ( source->dimupt   ()))!=Acad::eOk)	return es;
	if((es=target->setDimzin   ( source->dimzin   ()))!=Acad::eOk)	return es;
	if((es=target->setDimblk   ( source->dimblk   ()))!=Acad::eOk)	return es;
	if((es=target->setDimblk1  ( source->dimblk1  ()))!=Acad::eOk)	return es;
	if((es=target->setDimblk2  ( source->dimblk2  ()))!=Acad::eOk)	return es;
	if((es=target->setDimldrblk( source->dimldrblk()))!=Acad::eOk)	return es;

#endif

	return es;
}