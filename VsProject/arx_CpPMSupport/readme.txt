/////////////////////////////////////////////////////////////////////////////
	Comment - by lado

이 module은 본래 Power Manager의 Form 도면 관리를 위한 여러 명령들의 제공을 목적으로 만들어졌으나,
관련한 process가 바뀌면서 이 module은 CADPOWER에서 관리하고 사용하는 용도로 변경되었다.
이 module의 용도는 임의의 도면 Form을 해당 도면에 기본 도면 Form으로 등록시키고,
도면 Form에 붙는 여러 상세정보를 도면 자체에 저장되는 상세정보와 동기화시키는 것이다.
기본 도면 Form에 관한 정보는 각 도면에 "CP_DWGFORM_REGISTERED"라는 이름의 xrecord로 저장되고,
이렇게 등록된 도면 Form에 붙어있는 상세정보들은 DWGPROPS 형식의 정보로 도면에 저장된다.
또, 어떤 방식으로든 DWGPROPS 정보가 수정되는 경우 이에 기본 도면 Form의 상세정보를 일치시킬 수 있다.

	R16-specific
DWGPROPS의 저장형식은 AutoCAD R16 자체 도면 정보 저장형식인 Summary Info를 따른다.
R15 계열 버전에서는 SummaryInfoReactor가 작동하지 않았었는데,
ObjectARX 2004에서는 SummaryInfoReactor가 작동하는지 여부를 확인해보지 못하였다.
그래서 source는 R15용과 동일하게 되어 있다.
차후에 reactor에 의한 동기화 기능을 구현/test해봐야 할 것이다.
