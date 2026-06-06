#include "StdAfx.h"
#include "adslib.h"
#include "rxdefs.h"
#include "ADSFunc.h"

//static int loadfuncs() // blocked by lado
int loadfuncs()
{
	int i, j;
	for (i=0; i<ELEMENTS(func_table); i++)
	{		
		if(!ads_defun(func_table[i].func_name, (short)i))
			return RSERR;
		
	}

	for (i=0; i<ELEMENTS(exfun2); i++)
	{		
		j = 10;
		j += i;
		if(!ads_defun(exfun2[i].app_name2, (short)j))
			return RSERR;
	}

	for (i=0; i<ELEMENTS(exfun4); i++)
	{
		j = 20;
		j += i;
		if(!ads_defun(exfun4[i].app_name4, (short)j))
			return RSERR;
	}

	for (i=0; i<ELEMENTS(exfun5); i++)
	{
		j = 30;
		j += i;
		if(!ads_defun(exfun5[i].app_name5, (short)j))
			return RSERR;
	}
/*
	for (i=0; i<ELEMENTS(exfun6); i++)
	{
		j = 40;
		j += i;
		if(!ads_defun(exfun6[i].app_name6, (short)j))
			return RSERR;
	}
*/ 
	// blocked by lado
	for (i=0; i<ELEMENTS(exfun7); i++)
	{
		j = 50;
		j += i;
		if(!ads_defun(exfun7[i].app_name7, (short)j))
			return RSERR;
	}

	for (i=0; i<ELEMENTS(exfun8); i++)
	{
		j = 60;
		j += i;
		if(!ads_defun(exfun8[i].app_name8, (short)j))
			return RSERR;
	}

	return RSRSLT;
}

//static int unloadfuncs() // blocked by lado
int unloadfuncs()
{
	int i, j=1;

    for(i=0; i<ELEMENTS(func_table); i++)
    {
        ads_undef(func_table[i].func_name, (short)i);
    }

	for (i=0; i<ELEMENTS(exfun2); i++)
	{
		j = 10;
		j += i;
		if(!ads_undef(exfun2[i].app_name2, (short)j))
			return RSERR;
	}

	for (i=0; i<ELEMENTS(exfun4); i++)
	{
		j = 20;
		j += i;
		if(!ads_undef(exfun4[i].app_name4, (short)j))
			return RSERR;
	}

	for (i=0; i<ELEMENTS(exfun5); i++)
	{
		j = 30;
		j += i;
		if(!ads_undef(exfun5[i].app_name5, (short)j))
			return RSERR;
	}
/*
	for (i=0; i<ELEMENTS(exfun6); i++)
	{
		j = 40;
		j += i;
		if(!ads_undef(exfun6[i].app_name6, (short)j))
			return RSERR;
	}
*/ 
	// blocked by lado
	for (i=0; i<ELEMENTS(exfun7); i++)
	{
		j = 50;
		j += i;
		if(!ads_undef(exfun7[i].app_name7, (short)j))
			return RSERR;
	}

	for (i=0; i<ELEMENTS(exfun8); i++)
	{
		j = 60;
		j += i;
		if(!ads_undef(exfun8[i].app_name8, (short)j))
			return RSERR;
	}

	return RSRSLT;
}

//static int dofun () // blocked by lado
int dofun ()
{    
    struct resbuf *rbdofun=NULL,*rbtmp=NULL, *head=NULL;
    int val, bktmp3, libt1, libt2, i, k, pos, pos1, loop, First, idx, cnt;
    TCHAR NO[4]=_T("\0"); 
    TCHAR tmp[20]=_T("\0"), bktmp1[20]=_T("\0"), bktmp2[50]=_T("\0"), bktmp4[20]=_T("\0"); 
    TCHAR name[6], layer[4], type[2]; 

	TCHAR MsgBUF[80] = _T("\0"); // added by lado  
	TCHAR path[_MAX_PATH]; // for 'PathSeek' - by lado   
	
	// Get the function code and check that it's whthin ragne..
	//
	if ((val = ads_getfuncode()) < 0 || val >= 10)	// Function number 0 ~ 9
	{
		if ((val = ads_getfuncode()) < 0 || val >= 20)	// 10 ~ 19 
		{
			if ((val = ads_getfuncode()) < 0 || val >= 30)	// 20 ~ 29
			{
				if ((val = ads_getfuncode()) < 0 || val >= 40)	// 30 ~ 39
				{
					if ((val = ads_getfuncode()) < 0 || val >= 50)	// 40 ~ 49
					{
						if ((val = ads_getfuncode()) < 0 || val >= 60)	// 50 ~ 59
						{
							if ((val = ads_getfuncode()) < 0 || val >= 70)	// 60 ~ 69
							{
								return RTERROR;
							}
							else
							{
								// get_layer
								if ((rbdofun = ads_getargs()) != NULL)
								{
									if (rbdofun->restype == RTSTR)
										_tcscpy(name, rbdofun->resval.rstring);  
									else
									{
										ads_relrb(rbdofun);
										return RTERROR;
									}
									
									rbtmp = rbdofun->rbnext;
									if (rbtmp->restype == RTSTR)
										_tcscpy(layer, rbtmp->resval.rstring);  
									else
									{
										ads_relrb(rbdofun);
										return RTERROR;
									}
									rbtmp = rbtmp->rbnext;
									if (rbtmp->restype == RTSTR)
									{
										_tcscpy(type, rbtmp->resval.rstring);  
										get_layer(name, layer, type);

										if (!m_bLayerSelectCheck) {
											head = ads_buildlist(RTSTR, layer, RTNONE);
											ads_retlist(head);
											ads_relrb(head);
											return RTERROR;
										}

										// Single Process
										if (_tcsicmp(_tcsupr(type), _T("S")) == 0)  
										{                                   
											if(mValue[0] == _T('-')) 
												head = ads_buildlist(RTSTR, _T(""), RTNONE); 
											else
												head = ads_buildlist(RTSTR, CommonTable[GetLayerPos].List, RTNONE);
											ads_retlist(head);
											ads_relrb(head);
										}										
										// Multiple Process
										else if (_tcsicmp(_tcsupr(type), _T("M")) == 0)  
										{
											if(mValue[0] == _T('-')) 
											{
												Res_buf[0].rList = ads_buildlist(RTSTR, _T(""), RTNONE); 
											}
											else
											{
												cnt = pos = 0;
												loop = First = TRUE;
												while (loop) 
												{
													k = 0;
													for(i = pos; ;i++, pos++) 
													{
														if (!_istalnum(*(mValue + i)))  
														{
															pos++; break;
														}
														NO[k++] = *(mValue + i);
													}
													idx = _ttoi(NO); 
													Res_buf[cnt].rList = ads_newrb(RTSTR);
													Res_buf[cnt].rList->resval.rstring = CommonTable[idx].List;
													if (cnt > 0)
														Res_buf[cnt-1].rList->rbnext = Res_buf[cnt].rList;
													cnt++;
													pos1 = _tcslen(mValue); 
													if (pos > pos1) loop = FALSE;
												}
												ads_retlist(Res_buf[0].rList);
											}
										} // else-if loop
									}
									else
									{
										ads_relrb(rbdofun);
										return RTERROR;
									}
								}
								else
									return RTERROR;
							}
						}// exfun7
						else
						{
							// bkin
							if((rbdofun = ads_getargs()) != NULL)
							{
								if(rbdofun->restype == RTSTR)
									_tcscpy(bktmp1,rbdofun->resval.rstring); 
								else
								{
									ads_relrb(rbdofun);
									return RTERROR;
								}
								rbtmp = rbdofun->rbnext;
								if(rbtmp->restype == RTSTR)
									_tcscpy(bktmp2,rbtmp->resval.rstring); 
								else
								{
									ads_relrb(rbdofun);
									return RTERROR;
								}
								rbtmp = rbtmp->rbnext;
								if(rbtmp->restype == RTSHORT)
									bktmp3 = rbtmp->resval.rint;
								else
								{
									ads_relrb(rbdofun);
									return RTERROR;
								}
								rbtmp = rbtmp->rbnext;
								if(rbtmp->restype == RTSTR)
								{
									_tcscpy(bktmp4,rbtmp->resval.rstring); 
									bkin(bktmp1,bktmp2,bktmp3,bktmp4);	
									ads_relrb(rbdofun);
									return RTNORM;
								}
								else
								{
									ads_relrb(rbdofun);
									return RTERROR;
								}
							}
							else
								return RTERROR;
						}
					}// exfun6
					else
					{
						// lib
						if((rbdofun = ads_getargs()) != NULL)
						{
							if(rbdofun->restype == RTSHORT)
								libt1 = rbdofun->resval.rint;
							else
							{
								ads_relrb(rbdofun);
								return RTERROR;
							}
							rbtmp = rbdofun->rbnext;
							if(rbtmp->restype == RTSHORT)
								libt2 = rbtmp->resval.rint;
							else
							{
								ads_relrb(rbdofun);
								return RTERROR;
							}
						//	LIB(libt1, libt2); // blocked by lado
							ads_relrb(rbdofun);
							return RTNORM;
						}
						else
							return RTERROR;
					}
				}// exfun5
				else
				{
					switch(val)
					{
					case 30 :	// MSGTable 
						if((rbdofun = ads_getargs()) != NULL)
						{
							if(rbdofun->restype == RTSHORT)
							{
								//_MSGTable(rbdofun->resval.rint);
								_MSGTable(rbdofun->resval.rint, MsgBUF); // modified by lado
								ads_retstr(MsgBUF);
							}
							ads_relrb(rbdofun);
							return RTNORM;
						}
						else
							return RTERROR;                  
					case 31 :	// col_numtostr
						if((rbdofun = ads_getargs()) != NULL)
						{
							if(rbdofun->restype == RTSHORT)
							{
								//strcpy(tmp,col_numtostr(rbdofun->resval.rint));
								col_numtostr_(rbdofun->resval.rint, tmp); // modified by lado
								ads_retstr(tmp);
							}
							ads_relrb(rbdofun);
							return RTNORM;
						}
						else
							return RTERROR;
					case 32 :	// PathSeek - by lado
						if((rbdofun = ads_getargs()) != NULL)
						{
							int rc = RTNORM;
							if(rbdofun->restype == RTSHORT)
							{
								rc = PathSeek(rbdofun->resval.rint, path);
								if (rc == RTNORM) ads_retstr(path);
							}
							ads_relrb(rbdofun);
							return rc;
						}
						else
						{
							if (PathSeek(0, path) == RTNORM)
							{
								ads_retstr(path);
								return RTNORM;
							}
							else return RTERROR;
						}
					}					
				}
			}// exfun4
			else
			{
				switch(val)
				{
				case 20 :	// col_strtonum
					if((rbdofun = ads_getargs()) != NULL) 
					{
						if(rbdofun->restype == RTSTR) 
						{							
							TCHAR stmp[5];                                 
							_itot(col_strtonum(rbdofun->resval.rstring),stmp, 10); 
							ads_retstr(stmp);
						}
						ads_relrb(rbdofun);
						return RTNORM;
					}
			 		else
						return RTERROR;
				case 21 :	// autoscale_xdata
					if((rbdofun = ads_getargs()) != NULL)
					{
						if(rbdofun->restype == RTSTR)
							autoscale_xdata(rbdofun->resval.rstring);
						ads_relrb(rbdofun);
						return RTNORM;
					}
					else
						return RTERROR;
				case 22 :	// autoscale_erase
					if((rbdofun = ads_getargs()) != NULL)
					{
						if(rbdofun->restype == RTSTR)
							autoscale_erase(rbdofun->resval.rstring);
						ads_relrb(rbdofun);
						return RTNORM;
					}
					else
						return RTERROR;
				case 23 :	// Make_Clayer
					if((rbdofun = ads_getargs()) != NULL)                        
					{
						if(rbdofun->restype == RTSTR)
							Make_Clayer(rbdofun->resval.rstring);
						ads_relrb(rbdofun);
						return RTNORM;
					}
					else
						return RTERROR;
				}
			}
		}// exfun2
		else
		{
			// setlayer
			if((rbdofun = ads_getargs()) != NULL)
			{
				if(rbdofun->restype == RTSTR)
				{
					//strcpy(tmp, setlayer(rbdofun->resval.rstring));
					setlayer(rbdofun->resval.rstring, tmp); // modified by lado
					ads_retstr(tmp);
				}
				ads_relrb(rbdofun);
				return RTNORM;
			}
			else
				return RTERROR;			
		} 		
	} // func_table
	else
	{
		ads_retvoid();						// command returns void 
		return (*func_table[val].func)();	// Call function 
	}

	return RSRSLT;
}