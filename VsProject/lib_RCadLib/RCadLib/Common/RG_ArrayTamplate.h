#ifndef	__RG_ARRAYTEMPLATE_H__
#define	__RG_ARRAYTEMPLATE_H__

template <class T> 
class RgArrayTemplate
{
public:
    T*		m_pArray;	  	                           // Class T 타입의 동적 배열
    long	m_physicalLen;	                           // 메모리가 할당된 배열의 길이
    long	m_logicalLen;	                           // 배열내에서 값이 지정된 요소의 갯수
    long	m_growLen;		                           // 메모리를 재할당할 시 증가분

    bool   IsValid(long index) const;                  // index가 배열의 타당한 값이면 TRUE, 아니면 FALSE를 리턴한다.

public:
//Constructor 

	// 초기 physical 배열의 길이가 initPhysicalLength이고,
	// 배열의 증가분이 initGrowLength인 Array Template을 생성한다.
	RgArrayTemplate(long initPhysicalLength = 0, long initGrowLength = 8 );

	// 초기 physical 배열의 길이가 initPhysicalLength이고, logical length가 initLogicalLength이고,
	// 배열의 증가분이 initGrowLength이고, 배열의 요소값들이 entry로 초기화된 Array Template을 생성한다.
	RgArrayTemplate(T entry,long initLogicalLength,long initPhysicalLength,long initGrowLength = 8 );
	
	// arr와 동일한 값을 가지는 Array Template을 생성한다.
    RgArrayTemplate(const RgArrayTemplate& arr);

//Destructor
    ~RgArrayTemplate();

// Copy operator.

	//arr 배열의 데이터를 this array로 복사한다
    RgArrayTemplate&    operator =  (const RgArrayTemplate& arr); 

	//index에 있는 벡터의 element의 reference를 리턴한다
    T&             operator [] (long index);				   

	//index에 있는 벡터의 element의 값을 리턴한다
    const T        operator [] (long index) const;

	// index에 있는 값을 리턴한다.
    T              At(long index) const;

	// this array의 index번째 요소에 entry를 지정하고, this array reference를 리턴한다.
    RgArrayTemplate&    SetAt(long index, T	entry);

	// this array의 모든 요소를 entry로 지정하고, this array referenc를 리턴한다.
    RgArrayTemplate&    SetAll(T entry);

	// this array의 첫번째 요소에 대한 reference를 리턴한다.
    T&             First();

	// this array의 첫번째 요소의 값을 리턴한다.
    const T        First() const;

	// this array의 마지막 요소에 대한 reference를 리턴한다.
    T&             Last();

	// this array의 마지막 요소의 값을 리턴한다.
    const T        Last() const;

// Adding array-elements.

	//배열 끝에 entry를 append하고, entry의 index를 리턴한다.
    long              Append(T entry);
	long			  Append4(T* p1,T* p2=NULL,T* p3=NULL,T* p4=NULL);

	//this array 끝에 array 배열을 append하고, this array referece를 리턴한다.
    RgArrayTemplate&    Append(const RgArrayTemplate& array);

	// this array의 index 번째에 entry를 삽입하고, this array reference를 리턴한다.
    RgArrayTemplate&    InsertAt(long	index, T entry);

// Removing array-elements.

	// index번째 요소를 this array로 부터 제거하고, this array reference를 리턴한다.
    RgArrayTemplate&    RemoveAt(long index);

	// start번째 부터 시작하여 처음으로 찾아진 entry가 있으면 TRUE를 리턴하고,
	// 그것을 제거한다. 없으면 FALSE를 리턴한다. 
    bool      Remove(T entry, long start = 0);

	// 첫번째 요소를 제거하고, 제거된 요소의 값을 리턴한다.
    T    RemoveFirst();

	// 마지막 요소를 제거하고, 제거된 요소의 값을 리턴한다.
    T    RemoveLast();

	// 모든 요소를 제거하고, this array reference를 리턴한다.
    RgArrayTemplate&    RemoveAll();

// Query about array-elements.

	// start부터 시작하여 entry를 갖는 요소가 존재하면 TRUE, 아니면 FALSE를 리턴한다.
    bool      Contains(T entry, long start = 0) const;

	// start로 부터 시작하여 entry를 갖는 요소가 존재하면 TRUE를 리턴하고,
	// foundAt에 그 요소의 index를 리턴한다. 존재하지 않으면 FALSE를 리턴한다.
    bool      Find(T entry,long& foundAt, long start = 0) const;

// Array length.

	// this array의 logical lenth를 리턴한다.
    long     Length() const; 
	
	// this array의 logical length가 0이면 TRUE, 아니면 FALSE를 리턴한다.
    bool      IsEmpty() const;

	// this array의 logical length를 리턴한다.
    long     LogicalLength() const;

	// this array의 logical length를 logicalLen으로 설정하고, this array reference를 리턴한다.
	// logical length를 physical length보다 크게 설정할 수는 없다.
	// logical length가 이전의 logical length보다 크면, 설정이 안된 요소들은 garbage가 설정된다.
    RgArrayTemplate&    SetLogicalLength(long logicalLen);

	// this array의 physical length를 리턴한다.
    long     PhysicalLength() const;

	// this array의 physical length를 physicalLen으로 설정하고, this array reference를 리턴한다.
    RgArrayTemplate&    SetPhysicalLength(long physicalLen);

// Automatic resizing.

	// this array의 grow length를 리턴한다.
    long              GrowLength() const;

	// this array의 grow length를 growLen으로 설정하고, this array reference를 리턴한다.
    RgArrayTemplate&    SetGrowLength(long growLen);

// Utility.
//
	// this array의 요소의 순서를 바꾸고, this array reference를 리턴한다.
    RgArrayTemplate&    Reverse();

	// this array의 i와 j번째 요소를 바꾸고, this array reference를 리턴한다.
    RgArrayTemplate&    Swap(long i, long j);

// Treat as simple array of class T

	// m_pArray의 pointer를 리턴한다. 수정이 불가하다.
    const T*       AsArrayPtr() const;

	// m_pArray의 pointer를 리턴한다. 수정이 가능하다.
    T*             AsArrayPtr();
};


// index가 배열의 타당한 값이면 TRUE, 아니면 FALSE를 리턴한다.

template <class T>
inline	bool   
RgArrayTemplate<T>::IsValid     (long index) const
{
	return index >= 0 && index <= m_logicalLen;
}

// 초기 physical 배열의 길이가 initPhysicalLength이고,
// 배열의 증가분이 initGrowLength인 Array Template을 생성한다.
template <class T>
RgArrayTemplate<T>::RgArrayTemplate(long initPhysicalLength, long initGrowLength)
{
	m_physicalLen = initPhysicalLength;
	m_logicalLen = 0;

	if(initGrowLength < 8){
		m_growLen = 8;
	}else{
		m_growLen = initGrowLength;
	}

	if(m_physicalLen){
		m_pArray = new	T [m_physicalLen];
	}else{
		m_pArray = NULL;
	}
}

template	<class T>
// 초기 physical 배열의 길이가 initPhysicalLength이고,  logical length가 initLogicalLength이고,
// 배열의 증가분이 initGrowLength이고, 배열의 요소값들이 entry로 초기화된 Array Template을 생성한다.
RgArrayTemplate<T>::RgArrayTemplate(T entry,long initLogicalLength, long initPhysicalLength, long initGrowLength)
{
	if(initLogicalLength < 0){
		m_logicalLen = 0;
	}else{
		m_logicalLen = initLogicalLength;
	}

	if(initPhysicalLength < m_logicalLen){
		m_physicalLen = m_logicalLen;
	}else{
		m_physicalLen = initPhysicalLength;
	}

	if(initGrowLength < 8){
		m_growLen = 8;
	}else{
		m_growLen = initGrowLength;
	}

	if(m_physicalLen){
		m_pArray = new	T [m_physicalLen];
	}else{
		m_pArray = NULL;
	}

	for(int i=0;i<m_logicalLen;i++){
		m_pArray[i] = entry;
	}
}


// arr와 동일한 값을 가지는 Array Template을 생성한다.
template <class T>
RgArrayTemplate<T>::RgArrayTemplate(const RgArrayTemplate<T>& arr)
{
	m_physicalLen = arr.PhysicalLength();
	m_logicalLen  = arr.LogicalLength();
	m_growLen     = arr.GrowLength();

	if(m_physicalLen)
	{
		m_pArray = new	T[m_physicalLen];

		for(int i=0;i<m_logicalLen;i++){
			m_pArray[i] = arr[i];
		}
	}
	else
	{
		m_pArray = NULL;
	}
}

//Destructor
template <class T>
RgArrayTemplate<T>::~RgArrayTemplate()
{
	if(m_pArray){
		delete	[]	m_pArray;
	}
}

//arr 배열의 데이터를 this array로 복사하고, this reference pointer를 리턴한다.
template <class T>
RgArrayTemplate<T>&    
RgArrayTemplate<T>::operator =  (const RgArrayTemplate<T>& arr)
{
	if(m_pArray){
		delete	[] m_pArray;
	}

	m_physicalLen = arr.PhysicalLength();
	m_logicalLen  = arr.LogicalLength();
	m_growLen     = arr.GrowLength();

	if(m_physicalLen)
	{
		m_pArray = new	T[m_physicalLen];

		for(int i=0;i<m_logicalLen;i++){
			m_pArray[i] = arr[i];
		}
	}
	else
	{
		m_pArray = NULL;
	}
	
	return	*this;
}

// Indexing into the array.
//

//index에 있는 벡터의 element의 reference를 리턴한다
template <class T>
inline	T&             
RgArrayTemplate<T>::operator [] (long index)
{
	ASSERT(IsValid(index)); 

	return m_pArray[index];
}

//index에 있는 벡터의 element의 값을 리턴한다
template <class T>
inline	const T        
RgArrayTemplate<T>::operator [] (long index) const
{
	ASSERT(IsValid(index)); 
	
	return m_pArray[index];
}

// index에 있는 값을 리턴한다.
template <class T>
inline	T              
RgArrayTemplate<T>::At(long index) const
{
	ASSERT(IsValid(index)); 

	return m_pArray[index];
}

// this array의 index번째 요소에 entry를 지정하고, this array reference를 리턴한다.
template <class T>
inline	RgArrayTemplate<T>&    
RgArrayTemplate<T>::SetAt(long index, 
						  T		entry)
{
	if(index < m_logicalLen)
	{
		m_pArray[index] = entry; 
	}
	else if(index == m_logicalLen)
	{
		InsertAt(index, entry);
	}
	else	ASSERT(IsValid(index)); 
	
	return *this;
}

// this array의 모든 요소를 entry로 지정하고, this array referenc를 리턴한다.
template <class T>
RgArrayTemplate<T>&    
RgArrayTemplate<T>::SetAll(T entry)
{
	m_logicalLen = m_physicalLen;

	for(int i=0;i<m_logicalLen;i++)
	{
		m_pArray[i] = entry;
	}

	return	*this;
}

// this array의 첫번째 요소에 대한 reference를 리턴한다.
template <class T>
inline	T&             
RgArrayTemplate<T>::First()
{
	ASSERT(!IsEmpty()); 
	
	return m_pArray[0];
}

// this array의 첫번째 요소의 값을 리턴한다.
template <class T>
inline	const T        
RgArrayTemplate<T>::First() const
{
	ASSERT(!IsEmpty()); 
	
	return m_pArray[0];
}

// this array의 마지막 요소에 대한 reference를 리턴한다.
template <class T>
inline	T&             
RgArrayTemplate<T>::Last()
{
	ASSERT(!IsEmpty()); 
	
	return m_pArray[m_logicalLen-1];
}

// this array의 마지막 요소의 값을 리턴한다.
template <class T>
inline	const T        
RgArrayTemplate<T>::Last() const
{
	ASSERT(!IsEmpty()); 
	
	return m_pArray[m_logicalLen-1];
}

//배열 끝에 entry를 append하고, entry의 index를 리턴한다.
template <class T>
inline	long              
RgArrayTemplate<T>::Append(T entry)
{
	InsertAt(m_logicalLen, entry); 
	
	return m_logicalLen-1;
}

template <class T>
inline	long              
RgArrayTemplate<T>::Append4(T* p1,T* p2,T* p3,T* p4)
{
	if (p1) InsertAt(m_logicalLen, *p1); 
	if (p2) InsertAt(m_logicalLen, *p2); 
	if (p3) InsertAt(m_logicalLen, *p3); 
	if (p4) InsertAt(m_logicalLen, *p4); 
	
	return m_logicalLen-1;
}

//this array 끝에 array 배열을 append하고, this array referece를 리턴한다.
template <class T>
RgArrayTemplate<T>&    
RgArrayTemplate<T>::Append(const RgArrayTemplate<T>& arr)
{
	for(int in=0; in<arr.Length(); in++)
		Append(arr[in]);

	return	*this;
}

// this array의 index 번째에 entry를 삽입하고, this array reference를 리턴한다.
template <class T>
RgArrayTemplate<T>&    
RgArrayTemplate<T>::InsertAt(long index, 
							 T		entry)
{
	ASSERT(index>=0 && index <= m_logicalLen);
	
	if((m_logicalLen+1) > m_physicalLen)
	{
		T*	tmpArray;
		m_physicalLen += m_growLen;

		tmpArray = new T[m_physicalLen];

		for(int i = 0;i<m_logicalLen;i++)
		{
			tmpArray[i] = m_pArray[i];
		}
		
		if(m_pArray)
		{
			delete	[] m_pArray;
		}

		m_pArray = tmpArray;
	}

	for(int i= m_logicalLen - 1; i >= 0 && i >= index ;i--)
	{
		m_pArray[i+1] = m_pArray[i];
	}
		
	m_pArray[index] = entry;

	m_logicalLen++;

	return	*this;
}

// index번째 요소를 this array로 부터 제거하고, this array reference를 리턴한다.
template <class T>
RgArrayTemplate<T>&    
RgArrayTemplate<T>::RemoveAt(long index)
{
	ASSERT(IsValid(index));

	for(int i = index;i<m_logicalLen-1;i++)
	{
		m_pArray[i] = m_pArray[i+1];
	}
	m_logicalLen--;

	return *this;
}

// start번째 부터 시작하여 처음으로 찾아진 entry가 있으면 TRUE를 리턴하고,
// 그것을 제거한다. 없으면 FALSE를 리턴한다. 
template <class T>
bool      
RgArrayTemplate<T>::Remove(T entry, 
						   long start)
{
	for(int i=start;i<m_logicalLen;i++)
	{
		if(m_pArray[i] == entry)
		{
			RemoveAt(i);
			return	TRUE;
		}
	}

	return	FALSE;
}

// 첫번째 요소를 제거하고, this array reference를 리턴한다.
template <class T>
inline	T    
RgArrayTemplate<T>::RemoveFirst()
{
	ASSERT(!IsEmpty()); 

	T	resVal = m_pArray[0];
	
	RemoveAt(0);

	return resVal;
}

// 마지막 요소를 제거하고, this array reference를 리턴한다.
template <class T>
inline	T
RgArrayTemplate<T>::RemoveLast()
{
	ASSERT(!IsEmpty()); 

	T	resVal = m_pArray[m_logicalLen-1];
	
	m_logicalLen--; 
	
	return resVal;
}

// 모든 요소를 제거하고, this array reference를 리턴한다.
template <class T>
inline	RgArrayTemplate<T>&    
RgArrayTemplate<T>::RemoveAll()
{
	m_physicalLen = 0;
	m_logicalLen = 0;
	if(m_pArray)
	{
		delete	[] m_pArray;
		m_pArray = NULL;
	}

	return *this;
}

// start부터 시작하여 entry를 갖는 요소가 존재하면 TRUE, 아니면 FALSE를 리턴한다.
template <class T>
inline	bool      
RgArrayTemplate<T>::Contains(T entry, 
							 long start) const
{
	long dummy; 
	
	return Find(entry, dummy, start); 
}

// start로 부터 시작하여 entry를 갖는 요소가 존재하면 TRUE를 리턴하고,
// foundAt에 그 요소의 index를 리턴한다. 존재하지 않으면 FALSE를 리턴한다.
template <class T>
bool     
RgArrayTemplate<T>::Find(T entry,
						 long& foundAt,
                         long start) const
{
	for(int i=start;i<m_logicalLen;i++)
	{
		if(m_pArray[i] == entry)
		{
			foundAt = i;
			return	TRUE;
		}
	}

	return	FALSE;
}

// this array의 logical lenth를 리턴한다.
template <class T>
inline	long     
RgArrayTemplate<T>::Length() const
{
	return m_logicalLen;
}

// this array의 logical length가 0이면 TRUE, 아니면 FALSE를 리턴한다.
template <class T>
inline	bool      
RgArrayTemplate<T>::IsEmpty() const
{
	return m_logicalLen == 0;
}

// this array의 logical length를 리턴한다.
template <class T>
inline	long                 
RgArrayTemplate<T>::LogicalLength() const
{
	return m_logicalLen;
}

// this array의 logical length를 logicalLen으로 설정하고, this array reference를 리턴한다.
// logical length를 physical length보다 크게 설정할 수는 없다.
// logical length가 이전의 logical length보다 크면, 설정이 안된 요소들은 garbage가 설정된다.
template <class T>
RgArrayTemplate<T>&    
RgArrayTemplate<T>::SetLogicalLength(long logicalLen)
{
	if(logicalLen <= m_physicalLen)
	{
		m_logicalLen = logicalLen;
	}

	return	*this;
}

// this array의 physical length를 리턴한다.
template <class T>
inline	long                 
RgArrayTemplate<T>::PhysicalLength() const
{
	return m_physicalLen;
}

// this array의 physical length를 physicalLen으로 설정하고, this array reference를 리턴한다.
template <class T>
RgArrayTemplate<T>&    
RgArrayTemplate<T>::SetPhysicalLength(long physicalLen)
{
	if(physicalLen > m_physicalLen)
	{
		m_physicalLen = physicalLen;
		T*	tmpArr = new T[physicalLen];

		for(int i=0;i<m_logicalLen;i++)
		{
			tmpArr[i] = m_pArray[i];
		}
		if(m_pArray)
		{
			delete	[] m_pArray;
		}

		m_pArray = tmpArr;
	}
	else if(physicalLen < m_physicalLen && physicalLen >=0 )
	{
		T*	tmpArr = NULL;

		if(physicalLen > 0)
		{
			tmpArr = new T[physicalLen];
		}

		m_physicalLen = physicalLen;
		if(physicalLen < m_logicalLen)
		{
			m_logicalLen = physicalLen;
		}

		for(int i=0;i<m_logicalLen;i++)
		{
			tmpArr[i] = m_pArray[i];
		}

		if(m_pArray)
		{
			delete	[] m_pArray;
		}
		
		m_pArray = tmpArr;
	}
	
	return	*this;
}

// this array의 grow length를 리턴한다.
template <class T>
inline	long              
RgArrayTemplate<T>::GrowLength() const
{
	return m_growLen;
}

// this array의 grow length를 growLen으로 설정하고, this array reference를 리턴한다.
template <class T>
RgArrayTemplate<T>&    
RgArrayTemplate<T>::SetGrowLength(long growLen)
{
	ASSERT(growLen > 0); 

	m_growLen = growLen; 

	return *this; 
}

// this array의 요소의 순서를 바꾸고, this array reference를 리턴한다.
template <class T>
RgArrayTemplate<T>&    
RgArrayTemplate<T>::Reverse()
{
	int	midNdx;
	T	tmpVal;

	midNdx = m_logicaLen / 2;

	for(int i=0;i<mid;i++)
	{
		tmpVal = m_pArray[i];
		m_pArray[i] = m_pArray[m_logical-i];
		m_pArray[m_logicalLen - i] = tmpVal;
	}

	return	*this;
}

// this array의 i와 j번째 요소를 바꾸고, this array reference를 리턴한다.
template <class T>
RgArrayTemplate<T>&    
RgArrayTemplate<T>::Swap(long i, 
						 long j)
{
	ASSERT(IsValid(i) && IsValid(j));
	
	T	tmpVal;

	tmpVal		= m_pArray[i];
	m_pArray[i] = m_pArray[j];
	m_pArray[j] = tmpVal;

	return	*this;
}

// m_pArray의 pointer를 리턴한다. 수정이 불가하다.
template <class T>
inline	const T*       
RgArrayTemplate<T>::AsArrayPtr() const
{
	return m_pArray;
}

// m_pArray의 pointer를 리턴한다. 수정이 가능하다.
template <class T>
inline	T*             
RgArrayTemplate<T>::AsArrayPtr()
{
	return m_pArray;
}

class	RgPoint;

typedef	RgArrayTemplate<int>			RgIntArray;
typedef	RgArrayTemplate<double>			RgDoubleArray;
typedef	RgArrayTemplate<CString>		RgStringArray;
typedef	RgArrayTemplate<void*>			RgPtrArray;

typedef	RgArrayTemplate<RFONTS>			RgFontArray;
typedef	RgArrayTemplate<RDIM_STYLE>		RgDimArray;
typedef	RgArrayTemplate<RLAYER>			RgLayerArray;
typedef	RgArrayTemplate<RLINE_TYPE>		RgLineTypeArray;
typedef	RgArrayTemplate<RTXT_STYLE>		RgTxtArray;

#endif  
 

 
