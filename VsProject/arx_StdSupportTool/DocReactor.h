#ifndef __DOCREACTOR_H_19990611
#define __DOCREACTOR_H_19990611

class AsdkDocReactor : public AcApDocManagerReactor
{
public:
    
	virtual void  documentCreateStarted(AcApDocument* pDocCreating);
    virtual void  documentCreated(AcApDocument* pDocCreating);
    virtual void  documentActivated(AcApDocument* pActivatedDoc);

	virtual void  documentDestroyed(const TCHAR *filename);	
    virtual void  documentToBeActivated(AcApDocument* pActivatingDoc );
   
};

extern AsdkDocReactor*      gpStdDocReactor;  

#endif