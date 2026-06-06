#ifndef _LADO_MULTI_H_
#define _LADO_MULTI_H_

//--> ryu modify start...2007/10/30
typedef struct multi_fillet{
	ads_name ename;
	ads_real dist;
	ads_point ipt;

	void Set(ads_name _ename, ads_real _dist, ads_point _ipt){
		ads_name_set(_ename, ename);
		ads_point_set(_ipt, ipt);
		dist = _dist;
	}

	void Set(multi_fillet& data){
		Set(data.ename, data.dist, data.ipt);
	}
}M_Fillet;

class MF_List : public CList<M_Fillet*, M_Fillet*>
{
public:
	~MF_List()
	{
		clear();
	}
	
	void Append(MF_List& list){
		POSITION pos = list.GetHeadPosition();
		while(pos){
			M_Fillet* pdata = list.GetNext(pos);
			if(pdata){
				Append(*pdata);
			}
		}
	}
	
	void Append(MF_List* pList){
		POSITION pos  = pList->GetHeadPosition();
		while(pos){
			M_Fillet* pdata = pList->GetNext(pos);
			Append(*pdata);
		}
	}
	
	void Append(M_Fillet& pdata){
		M_Fillet* newdata = new M_Fillet;
		newdata->Set(pdata);
		AddTail(newdata);
	}
	
	void Append(ads_name _ename, ads_real _dist, ads_point _ipt){
		M_Fillet* newdata = new M_Fillet;
		newdata->Set(_ename, _dist, _ipt);
		AddTail(newdata);
	}
	
	M_Fillet* GetData(long index){
		POSITION pos = this->FindIndex(index);
		return this->GetAt(pos);
	}

	void clear(){
		POSITION pos = GetHeadPosition();
		while(pos){
			M_Fillet* deldata = GetNext(pos);
			if(deldata)
				delete deldata;
		}
		RemoveAll();
	}
};
//--> ryu modify end...2007/10/30

void multi_extend();
void multi_fillet();
void multi_trim();
void multi_stretch2();

#endif // _LADO_MULTI_H_