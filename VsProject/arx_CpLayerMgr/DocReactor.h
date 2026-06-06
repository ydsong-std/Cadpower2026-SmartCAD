#ifndef __DOCREACTOR_H_19990611
#define __DOCREACTOR_H_19990611

class AsdkDocReactor : public AcApDocManagerReactor
{
public:
    //virtual void  documentCreated(AcApDocument* );
    //virtual void  documentToBeDestroyed(AcApDocument* );
	virtual void  documentDestroyed(const TCHAR *filename);	
    //virtual void  documentLockModeChanged(AcApDocument*,
     //                                     AcAp::DocLockMode,
       //                                   AcAp::DocLockMode,
         //                                 AcAp::DocLockMode,
           //                               const char* pCommandName);
    //virtual void  documentBecameCurrent(AcApDocument* );

    virtual void  documentToBeActivated(AcApDocument* pActivatingDoc );
    //virtual void  documentToBeDeactivated(AcApDocument* pDeactivatingDoc );
	//virtual void  documentActivationModified(bool bActivation);
};

extern AsdkDocReactor*      gpDocReactor;  

#endif