#pragma once


#define STRING_ENCODE_KEY		_T("CHAUTHO!")
#define STRING_PRODUCT_NAME		_T("CH CAD")
#define STRING_LICENSE_FILE		_T("license.lcf")

#define STRING_APPNAME_TAG		_T("AppName")
#define STRING_AUTHOURL_TAG		_T("AuthoUrl")

#define STRING_COMPANY_TAG		_T("Company")
#define STRING_DEPARTMENT_TAG	_T("Department")
#define STRING_USERNAME_TAG		_T("UserName")

#define STRING_CREATETIME_TAG	_T("CreateTime")
#define STRING_EXPIRETIME_TAG	_T("ExpireTime")
#define STRING_SYSTEMTIME_TAG	_T("SystemTime")
#define STRING_UPDATETIME_TAG	_T("UpdateTime")


#define NUM_MIN_CHECK_INTERVAL	10

BOOL UpdateLicenseFile();
BOOL CheckLicenseFile();

CString GetLicenseText();	//-- by iknow... 2007.3.8 --//
