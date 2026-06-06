#include "stdafx.h"
#include "DictFunc.h"

#include "migrtion.h"
#include "dbdict.h"



///////////////////////////////////////////////////////////////////////////////////////////////////

AcDbObjectId getRegularDictId(LPCTSTR dictName, bool createIfNotFound)
{
    AcDbObjectId dictId  = AcDbObjectId::kNull;

    AcDbDictionary* rootDict;
	Acad::ErrorStatus es = acdbCurDwg()->getNamedObjectsDictionary(rootDict, AcDb::kForRead);
	if (es != Acad::eOk)
	{
//		ArxDbgUtils::rxErrorMsg(es);
		return AcDbObjectId::kNull;
	}
// try to first open for read and see if it is already there
    AcDbDictionary* dict;
    dict = openDictForRead(dictName, rootDict);
    if (dict)
	{
        dictId = dict->objectId();
        dict->close();
    }
    else    // the dictionary has not yet been created
	{
        if (createIfNotFound)
		{
            es = rootDict->upgradeOpen();
            if ((es == Acad::eOk) || (es == Acad::eWasOpenForWrite))
			{
                dict = openDictForWrite(dictName, true, rootDict);
                if (dict)
				{
                    dictId = dict->objectId();
                    dict->close();
                }
            }
        }
    }
    rootDict->close();    // don't need it anymore!
    return dictId;
}

AcDbObjectId getSubDictId(LPCTSTR dictName, bool createIfNotFound, AcDbObjectId& idParent)
{
	AcDbObjectId dictId;
	AcDbDictionary* pParent;
	if(acdbOpenObject(pParent, idParent, AcDb::kForRead)==Acad::eOk)
	{
		dictId = getSubDictId(dictName, createIfNotFound, pParent);
		pParent->close();
	}
	return dictId;
}

AcDbObjectId getSubDictId(LPCTSTR dictName, bool createIfNotFound, AcDbDictionary* pParent)
{
    ASSERT(pParent != NULL);
    AcDbObjectId dictId;

// try to first see if it is already there
    Acad::ErrorStatus es = pParent->getAt(dictName, dictId);
    if (es == Acad::eOk)
	{
        return dictId;
    }
    else if (es == Acad::eKeyNotFound)
	{
        if (createIfNotFound)	// upgrade parentDict to write if not already
		{
            if (pParent->isWriteEnabled() == Adesk::kFalse)
			{
                es = pParent->upgradeOpen();
                if ((es != Acad::eOk) && (es != Acad::eWasOpenForWrite))
				{
//                  ArxDbgUtils::rxErrorAlert(es);
                    ASSERT(0);
                    return AcDbObjectId::kNull;
                }
            }
                // create this new dict
            AcDbDictionary* newDict = new AcDbDictionary;
            es = pParent->setAt(dictName, newDict, dictId);
            if (es == Acad::eOk)
			{
                newDict->close();
                return dictId;
            }
            else
			{
                delete newDict;
                return AcDbObjectId::kNull;
            }
        }
        else
            return AcDbObjectId::kNull;
    }
    else
	{
//		ArxDbgUtils::rxErrorAlert(es);
        ASSERT(0);
        return AcDbObjectId::kNull;
    }
}

///////////////////////////////////////////////////////////////////////////////////////////////////

AcDbDictionary* openDictForRead(LPCTSTR dictName)
{
// get the root dict for this database
    AcDbDictionary* dict = NULL;
    AcDbDictionary* rootDict;
	Acad::ErrorStatus es = acdbCurDwg()->getNamedObjectsDictionary(rootDict, AcDb::kForRead);
	if (es == Acad::eOk)
	{
		// now get the sub-dict
        dict = openDictForRead(dictName, rootDict);
        rootDict->close();
	}
	else
	{
//		ArxDbgUtils::rxErrorMsg(es);
    }

    return dict;
}

AcDbDictionary*	openDictForRead(LPCTSTR dictName, const AcDbObjectId& idParent)
{
    ASSERT(dictName != NULL);
    if (idParent == AcDbObjectId::kNull)
        return NULL;

        // figure out what parent directory they want
    AcDbDictionary* pParent;
    Acad::ErrorStatus es = acdbOpenObject(pParent, idParent, AcDb::kForRead);
    if (es != Acad::eOk)
	{
//      ArxDbgUtils::rxErrorMsg(es);
        return NULL;
    }

    AcDbDictionary* dict = openDictForRead(dictName, pParent);
    pParent->close();
    return dict;
}

AcDbDictionary* openDictForRead(LPCTSTR dictName, AcDbDictionary* pParent)
{
    ASSERT(dictName != NULL);
    ASSERT(pParent != NULL);

// get the dictionary that we are looking for
    AcDbObject* obj;
    Acad::ErrorStatus es = pParent->getAt(dictName, obj, AcDb::kForRead);

    if (es == Acad::eOk)
        return AcDbDictionary::cast(obj);
    else
        return NULL;
}

///////////////////////////////////////////////////////////////////////////////////////////////////

AcDbDictionary* openDictForWrite(LPCTSTR dictName, bool createIfNotFound)
{
// get the root dict for this database
    AcDbDictionary* dict = NULL;
    AcDbDictionary* rootDict;
	Acad::ErrorStatus es = acdbCurDwg()->getNamedObjectsDictionary(rootDict, AcDb::kForWrite);
	if (es == Acad::eOk) 		// now get the sub-dict
	{	
        dict = openDictForWrite(dictName, createIfNotFound, rootDict);
        rootDict->close();
	}
	else
	{
//		ArxDbgUtils::rxErrorMsg(es);
    }

    return dict;
}

AcDbDictionary* openDictForWrite(LPCTSTR dictName, bool createIfNotFound, const AcDbObjectId& idParent)
{
    ASSERT(dictName != NULL);
    if (idParent == AcDbObjectId::kNull)
        return NULL;

        // figure out what parent directory they want
    AcDbDictionary* pParent;
    Acad::ErrorStatus es = acdbOpenObject(pParent, idParent, AcDb::kForWrite);
    if (es != Acad::eOk)
	{
//      ArxDbgUtils::rxErrorMsg(es);
        return NULL;
    }
    AcDbDictionary* dict = openDictForWrite(dictName, createIfNotFound, pParent);
    pParent->close();
    return dict;
}

AcDbDictionary* openDictForWrite(LPCTSTR dictName, bool createIfNotFound, AcDbDictionary* pParent)
{
    ASSERT(dictName != NULL);
    ASSERT(pParent != NULL);
    ASSERT(pParent->isWriteEnabled());    // make sure parent is open for write

    AcDbDictionary* dict = NULL;
    AcDbObject* obj;
    Acad::ErrorStatus es;
// get the dictionary that we are looking for
    es = pParent->getAt(dictName, obj, AcDb::kForWrite);
    if (es == Acad::eOk)
	{
        dict = AcDbDictionary::cast(obj);
    }
    else if (es == Acad::eKeyNotFound)
	{
        if (createIfNotFound)
		{
            dict = new AcDbDictionary;
            AcDbObjectId dictId;
            es = pParent->setAt(dictName, dict, dictId);
            if (es != Acad::eOk)
			{
				ads_printf(_T("\nERROR: could not create dictionary "));	
//              acutPrintf(_T("\nERROR: could not create dictionary \"%s\" (%s)"), dictName, ArxDbgUtils::rxErrorStr(es));
                delete dict;
                dict = NULL;
            }
        }
    }
    else
	{
//       ArxDbgUtils::rxErrorMsg(es);
    }

    return dict;
}

///////////////////////////////////////////////////////////////////////////////////////////////////




Acad::ErrorStatus collectDictEntry(const AcDbObjectId& dictId, CStringArray& strarr, AcDbObjectIdArray& idArr)
{
    Acad::ErrorStatus ret = Acad::eInvalidInput;

    AcDbDictionary* dict;
	ret = acdbOpenObject(dict, dictId, AcDb::kForRead);
    if (ret == Acad::eOk)
	{
        AcDbDictionaryIterator* dictIter = dict->newIterator();
        ASSERT(dictIter != NULL);
        if (dictIter != NULL)
		{
            for (; !dictIter->done(); dictIter->next())
			{
				strarr.Add(dictIter->name());
				idArr.append(dictIter->objectId());
            }
            delete dictIter;
            ret = Acad::eOk;
        }
        else
            ret = Acad::eInvalidInput;
        dict->close();
    }
    return ret;

}

Acad::ErrorStatus collectDictEntry(const AcDbObjectId& dictId, CStringArray& strarr, AcRxClass* classType)
{
    Acad::ErrorStatus ret = Acad::eInvalidInput;

    AcDbDictionary* dict;
	ret = acdbOpenObject(dict, dictId, AcDb::kForRead);
    if (ret == Acad::eOk)
	{
        Acad::ErrorStatus es;
        AcDbObject* obj;
        AcDbDictionaryIterator* dictIter = dict->newIterator();
        ASSERT(dictIter != NULL);
        if (dictIter != NULL)
		{
            for (; !dictIter->done(); dictIter->next())
			{
                es = dictIter->getObject(obj, AcDb::kForRead);
                if (es == Acad::eOk)
				{
                    if (classType == NULL)
						strarr.Add(dictIter->name());
					else if (obj->isKindOf(classType))
						strarr.Add(dictIter->name());
                    obj->close();
                }
            }
            delete dictIter;
            ret = Acad::eOk;
        }
        else
            ret = Acad::eInvalidInput;
        dict->close();
    }
    return ret;
}

Acad::ErrorStatus collectDictEntry(const AcDbObjectId& dictId, AcDbObjectIdArray& idArr, AcRxClass* classType)
{
    Acad::ErrorStatus ret = Acad::eInvalidInput;

    AcDbDictionary* dict;
	ret = acdbOpenObject(dict, dictId, AcDb::kForRead);
    if (ret == Acad::eOk)
	{
        Acad::ErrorStatus es;
        AcDbObject* obj;
        AcDbDictionaryIterator* dictIter = dict->newIterator();
        ASSERT(dictIter != NULL);
        if (dictIter != NULL)
		{
            for (; !dictIter->done(); dictIter->next())
			{
                es = dictIter->getObject(obj, AcDb::kForRead);
                if (es == Acad::eOk)
				{
                    if (classType == NULL)
						idArr.append(dictIter->objectId());
					else if (obj->isKindOf(classType))
						idArr.append(dictIter->objectId());
                    obj->close();
                }
            }
            delete dictIter;
            ret = Acad::eOk;
        }
        else
            ret = Acad::eInvalidInput;
        dict->close();
    }
    return ret;
}



bool lookUpDictEntryName(const AcDbObjectId& objId, CString& entryName)
{
    bool retCode = FALSE;
    AcDbObject* obj;

    Acad::ErrorStatus es = acdbOpenAcDbObject(obj, objId, AcDb::kForRead);
    if (es == Acad::eOk)
	{
        AcDbDictionary* dict;
        es = acdbOpenObject(dict, obj->ownerId(), AcDb::kForRead);
        if (es == Acad::eOk)
		{
            TCHAR* name = NULL;	
            if (dict->nameAt(objId, name) == Acad::eOk)
			{
                entryName = name;
                retCode = true;
                acutDelString(name);
            }
            dict->close();
        }
        obj->close();
    }
    return retCode;
}

///////////////////////////////////////////////////////////////////////////////////////////////////


Acad::ErrorStatus removeDictEntry(const AcDbObjectId& dictId, const TCHAR* strRem)	
{
    ASSERT(strRem != NULL);
    if (!dictId)        return Acad::eInvalidInput;

	Acad::ErrorStatus es;
    AcDbDictionary* pDict;
    if((es=acdbOpenObject(pDict, dictId, AcDb::kForWrite))==Acad::eOk)
	{

//		isTreatElementsAsHard	???
		pDict->remove(strRem);
		pDict->close();
    }
	return es;
}


Acad::ErrorStatus renameDictEntry(const AcDbObjectId& dictId, const TCHAR* strOld, const TCHAR* strNew)	
{
    ASSERT(strOld != NULL);
    ASSERT(strNew != NULL);
    if (!dictId)       return Acad::eInvalidInput;

	Acad::ErrorStatus es;
    AcDbDictionary* pDict;
    if ((es=acdbOpenObject(pDict, dictId, AcDb::kForWrite))==Acad::eOk)
	{
		if (pDict->setName(strOld, strNew)==true)
			es=Acad::eOk;
		else
			es=Acad::eInvalidInput;
		pDict->close();
    }
	return es;
}


///////////////////////////////////////////////////////////////////////////////////////////////////

AcDbDictionary* openExtDictForRead(const AcDbObject* obj)
{
    ASSERT(obj != NULL);

        // Get extension dicitonary object Id
    Acad::ErrorStatus es;
    AcDbObjectId extDictId = obj->extensionDictionary();
    if (extDictId == AcDbObjectId::kNull)
        return NULL;

        // Open the dictionary
    AcDbDictionary* extDict;
    es = acdbOpenObject(extDict, extDictId, AcDb::kForRead);
    if (es != Acad::eOk) {
        ASSERT(0);
        return NULL;
    }

    return extDict;
}


AcDbDictionary* openExtDictForWrite(AcDbObject* obj, bool createIfNotFound)
{
    ASSERT(obj != NULL);
    ASSERT(obj->isWriteEnabled());

        // Get extension dicitonary object Id, if it doesn't
        // exist yet, make it if asked for
    Acad::ErrorStatus es;
    AcDbObjectId extDictId = obj->extensionDictionary();
    if (extDictId == AcDbObjectId::kNull)
	{
        if (createIfNotFound)
		{
            es = obj->createExtensionDictionary();
            ASSERT(es == Acad::eOk);
            if (es != Acad::eOk)
			{
//              ArxDbgUtils::rxErrorMsg(es);
                return NULL;
            }
            if ((extDictId = obj->extensionDictionary()) == AcDbObjectId::kNull)
			{
                acutPrintf(_T("\nERROR: Could not create an extension dictionary."));
                return NULL;
            }
        }
        else
            return NULL;
    }
        // Open the dictionary
    AcDbDictionary* extDict;
    es = acdbOpenObject(extDict, extDictId, AcDb::kForWrite);
    if (es != Acad::eOk) {
        ASSERT(0);
        return NULL;
    }

    return extDict;
}
