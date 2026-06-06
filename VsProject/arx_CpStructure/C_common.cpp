/*=============================================================================

    PROJECT          : CAD Power
    VERSION          : ?
    FILENAME         : C_COMMON.C
    DATE             : 1995.8
    AUTHER           : Jae-Yeoul Chung
    DISCREPTION      : Common functions

    Gloval Functions :
    Gloval Var       :
    Lines            :

===============================================================================
    CopyRight (c)       1995,     F  O  C  U  S
==============================================================================*/

#include "stdafx.h"
#include <stdio.h>
#include <string.h>
#include <dos.h>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>
#include <adslib.h>
#include <adsdlg.h>
//#include "common.h"
//extern char *senv; // blocked by lado
//extern char *Dcl_name; // blocked by lado

/*struct resbuf *assoc_rb(struct resbuf *rb,int grp)
{
    while((rb!=NULL) && (rb->restype != grp)) rb=rb->rbnext;
    return rb;
}
void get_dwgname(char *name)
{
    size_t l,dlen,plen;
    struct resbuf   rbname,rbprefix;

    ads_getvar ("DWGNAME", &rbname);
    ads_getvar ("DWGPREFIX", &rbprefix);
    dlen    = strlen (rbname.resval.rstring);
    plen    = strlen (rbprefix.resval.rstring);
    l       = dlen > plen ? plen : 0;
    strcpy (name, rbname.resval.rstring + l);
}
void get_dwg_name(char *name)
{
    struct resbuf   rbname;

    ads_getvar ("DWGNAME", &rbname);
    strcpy (name, rbname.resval.rstring);
}*/ // blocked by lado
void get_clayer(TCHAR *name) 
{
    struct resbuf rbname;

    ads_getvar(_T("CLAYER"),&rbname); 
    _tcscpy (name, rbname.resval.rstring); 
}
void set_clayer(TCHAR *name) 
{
    //struct resbuf rbname;

    //ads_setvar("CLAYER",&rbname);
    //ads_command(RTSTR,"LAYER",RTSTR,"S",RTSTR,name,RTSTR,"",RTNONE);
    struct resbuf   rb;

    ads_getvar (_T("CLAYER"), &rb); 
    rb.resval.rstring=name;
    ads_setvar(_T("CLAYER"),&rb); 
}
short setintvar(TCHAR *name,short val) 
{
    short           old;
    struct resbuf   rb;

    ads_getvar (name, &rb);
    old             = rb.resval.rint;
    rb.resval.rint  = val;
    ads_setvar (name, &rb);

    return old;
} 
short getintvar(TCHAR *name) 
{
    struct resbuf   rb;

    ads_getvar (name, &rb);
    return  rb.resval.rint;
}
ads_real setrealvar(TCHAR *name,ads_real val) 
{
    ads_real        old;
    struct resbuf   rb;

    ads_getvar (name, &rb);
    old             = rb.resval.rreal;
    rb.resval.rreal = val;
    ads_setvar (name, &rb);

    return old;
}
ads_real getrealvar(TCHAR *name) 
{
    struct resbuf   rb;

    ads_getvar (name, &rb);
    return  rb.resval.rreal;
}
void setstrvar(TCHAR *name,TCHAR *val) 
{
    struct resbuf   rb;

    ads_getvar (name, &rb);
    rb.resval.rstring=val;
    ads_setvar(name,&rb);
}
void getstrvar(TCHAR *name,TCHAR *val) 
{
    struct resbuf   rb;

    ads_getvar(name, &rb);
    _tcscpy(val,rb.resval.rstring); 
}
void change_point(ads_point tgt,ads_point src)
{
    tgt[X]=src[X];
    tgt[Y]=src[Y];
    tgt[Z]=src[Z];
}
void change_point2(ads_point pnt,ads_real v1,ads_real v2,ads_real v3)
{
    pnt[X]=v1;
    pnt[Y]=v2;
    pnt[Z]=v3;
}
TCHAR *strdel(TCHAR *s,const TCHAR *delstr) 
{
    TCHAR *start,*end; 

    if((start=_tcsstr(s,delstr))==NULL) return NULL; 
    end=start+_tcslen(delstr); 
    memcpy(start,end,_tcslen(s)-(end-s)+1); 

    return start;
}
TCHAR *strndel(TCHAR *s,int start,size_t n) 
{
    memcpy(s+start,s+start+n,_tcslen(s)-(start+n)+1); 
    return s+start;
}
/*
ads_real ads_strang(char *str)
{
    ads_real strval;

    strval=atof(str);

    return strval*0.01745328888;
}
ads_real ads_realang(ads_real val)
{
    return val*0.01745328888;
}

ads_real gl_vec_abs(ads_point ap)
{
   return sqrt(ap[X]*ap[X] + ap[Y]*ap[Y] + ap[Z]*ap[Z]);
}

ads_real ads_dist_pl(ads_point pt,ads_point lsp,ads_point lep)
{
    ads_real   dx, dy, dz,t1,t2;
    ads_point cos,pd;
    ads_real dist;

    dx = pt[X]-lsp[X];
    dy = pt[Y]-lsp[Y];
    dz = pt[Z]-lsp[Z];

    dist=gl_vec_abs(pd);

    cos[X]=pd[X]/dist;
    cos[Y]=pd[Y]/dist;
    cos[Z]=pd[Z]/dist;

    t1 = dx*cos[X]+dy*cos[Y]+dz*cos[Z];
    t2 = dx*dx+dy*dy+dz*dz-t1*t1;
    return sqrt(t2);
}
void pause()
{
    ads_getstring(0,"break",NULL);
}
*/
void null_strdel(TCHAR *str) 
{
    TCHAR *ptr; 
 
    ptr=str;

    while(1){
         if(strdel(ptr,_T(" "))==NULL) break; 
    }
}
/*
short color_dialog(short color)
{
    //struct resbuf rb;
    struct resbuf *blf,*rslt;
    short ret;

    blf=ads_buildlist(RTSTR,"acad_colordlg",RTSHORT,color,RTNONE);
    if(ads_invoke(blf,&rslt)==RTNORM){
         ret=rslt->resval.rint;
         ads_relrb(rslt);
    }
    ads_relrb(blf);

    if(ret==0) return color;
    return ret;
}
*/ // blocked by lado
void layer_make(TCHAR *name,TCHAR *ltype,short col) 
{
/*
    struct resbuf *xl;

    xl=ads_buildlist(RTDXF0,"LAYER",
                     2,name,
                     70,0,
                     62,col,
                     6,ltype,
                     RTNONE);
    ads_entmake(xl);
    ads_relrb(xl);
*/
    TCHAR scol[12]=_T("\0"); 
    _itot((int)col,scol,10); 

    ads_command(RTSTR,_T("LAYER"), 
                RTSTR,_T("M"),RTSTR,name, 
                RTSTR,_T("lt"),RTSTR,ltype,RTSTR,_T(""), 
                RTSTR,_T("C"),RTSTR,scol, 
                RTSTR,_T(""),RTSTR,_T(""),RTNONE); 
}

void mk_layer(TCHAR *name,TCHAR *ltype,short col) 
{
    layer_make(name,ltype,col);
}
void set_layer(TCHAR *name) 
{
    set_clayer(name);
}
/*
int exist_file(char *fname)
{
    struct find_t ffblk;

    return (!_dos_findfirst(fname,_A_NORMAL,&ffblk));
}*/
TCHAR *layer_code_name(TCHAR *code) 
{
    TCHAR layer_name[21]; 

    if(_tcscmp(_T("C01"),code)==0) _tcscpy(layer_name,_T("CEN")); 
    else if(_tcscmp(_T("C03"),code)==0) _tcscpy(layer_name,_T("WAL")); 
    else if(_tcscmp(_T("C17"),code)==0) _tcscpy(layer_name,_T("TEX"));
    else if(_tcscmp(_T("C02"),code)==0) _tcscpy(layer_name,_T("COL"));

    return _tcsdup(layer_name); // strdup 내부에서 malloc해서 return하므로 이는 유효하다. 
}

