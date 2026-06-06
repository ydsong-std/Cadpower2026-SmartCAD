/////////////////////////////////////////////////////////////////////////////
	Comment - by lado

* include AutoCAD Version-specific code --> 'R15'와 같은 keyword로 검색
* include ACAD/ACLT type-specific code --> '_LT'와 같은 keyword로 검색

이 module은 CADPOWER의 시작을 담당하는 module로, 크게 DDSTART와 config 설정/관리로 나뉜다.
'DDSTART'라는 명령은 이전과는 약간 다른 위상을 가진다.
'DDSTART' 명령이 이후의 CADPOWER 사용을 위한 제반 설정(layer,linetype,textstyle 초기화)을
수행하고 아울러 DDSTART dialog를 띄워주는 역할을 한다는 점은 동일하나, R10의 'DDSTART'는
dialog를 띄우는 명령으로서의 의미가 더 강해지고, 새로 생긴 'StartUp'이라는 명령이 기존의
'DDSTART' 명령과 동일한 위상을 지니게 되었다. 이에, CADPOWER 시작시 수행하는 명령 또한
'DDSTART'가 아닌 'StartUp'으로 바뀐 것이다. 코드를 보면 알수 있듯이, 'DDSTART'명령은
config 설정값 중 하나인 'StartMode'에 상관없이 DDSTART dialog를 띄운다.
'StartUp'명령은 'StartMode' option이 non-dialog(none, PM)일 경우 DDSTART dialog만 띄우지 않을 뿐,
'DDSTART'가 하는 여러 설정값들을 config 설정값에 기초하여 setting한다.(InitFromConfig())

또한, R10에서는 DDSTART dialog resource가 본 module 안으로 들어왔고, 단지 배경 bitmap들과
몇몇 bitmap resource들은 따로이 "CpResource"라는 module로 모아두었다.
'LR_LOADMAP3DCOLORS'라는 option으로 끌어온 bitmap은 반드시 8bit이하의 color여야 한다.

PM이 'DDSTART'를 실행시킬 경우를 위한 장치들이 마련되었다. 즉, PM이 일정 경로에(현재는 'TMP' 환경 변수에 의존)
'CpTmp4PM.ini'라는 파일에 new file name과 project 상세정보 등을 담아 생성시켜둔 후 
'StartUp'을 수행하면 'StartMode' option에 관계없이 위의 파일에서 읽어들인 상세정보를
도면의 'DWGPROPS'에 써 넣는다. (R14의 경우 'DWGPROPS'이라는 이름의 XRecord를 생성하여 저장.)
dialog option일 경우 DDSTART dialog에 PM이 넘겨준 file path/name이 fix된 상태로 보여지고,
이후 도면 Form을 삽입할 때 'DWGPROPS'에 담겨진 상세정보에 따라 해당 block table record의
Attribute Definition을 수정한 후 그에 대한 Block Reference를 생성한다. 이렇게 할 경우,
project 상세정보가 Block Reference의 Attribute 설정 상자에서 기본값으로 보여진다.
이후에 동일한 block table record의 도면 Form을 삽입할 때마다 동일한 효과를 얻을 수 있다.
아울러, 삽입하는 Form을 기본 도면 Form으로 등록할 경우 'CpPMSupport' module에서 제공하는
'DWGPROPS' 정보와 기본 도면 Form의 Attribute 정보간 동기화 기능을 사용할 수 있다.
현재 'DDSTART'에서 삽입하는 도면폼은 자동으로 기본 도면 form 등록이 되도록 되어 있다.

Menu 올리는 방식이 바뀌었고, 또한 Menu 구조 자체가 바뀌었다.
하나의 mnu안에 모든 CADPOWER, AutoCAD의 기능을 다 담고 있었던 이전의 방식과는 달리,
R10에서는 mnu내에 CADPOWER 명령에 관한 부분만 모았고, 이 mnu를 acad.mnu와 같이 load하여
pull-down menu는 CADPOWER와 ACAD를 전환하고, toolbar는 서로 공존하는 방식으로 바뀌었다.
이러한 menu load의 관건은 pull-down menu의 전환 menu를 적절히 올리고 관리하는 부분으로,
이에 관한 명령이 바로 CpLoadMenu1, CpLoadMenu2이다.
DDStart에서 올린 CADPOWER Menu를 내리는 방법을 모색하였으나, 결과는 부정적이었다...
CADPOWER가 종료될 때에 CADPOWER Menu를 내릴 수 있게 되면 그 이후 AutoCAD를 실행할 때에 
CADPOWER Menu가 올라와 있지 않게 되므로 사용자로 하여금 현재 CADPOWER 기능이 올라와 있
는지에 대해 헷갈리지 않도록 할 수 있다. 하지만 문제는 Menu를 내리는 시점에 있었다. 일단
필자가 상정해본 시점은 kUnloadAppMsg, kPreQuitMsg, 그리고 AcEditorReactor::quitWillStart()
가 있었다. kUnloadAppMsg는 시점이 너무 늦어서 Menu를 내릴 수 없었고, kPreQuitMsg도 사정
은 비슷해서 역시 Menu를 내릴 수 없었다. 마지막으로 quitWillStart()에서는 충분히 내릴 수
는 있으나 종료시 저장여부를 묻는 대화 창에서 취소를 누를 경우에 Menu 내리는 것을 취소하
게 할 수가 없었다. 더 찾아볼 시간이 없어서 결국 Menu 내리기는 포기하였다.

	R16-Specific
이 module이 처음 load될 때에, AutoCAD 'Options' dialog에 'CADPOWER' tab을 추가하고
현재 profile을 기초로 하여 CADPOWER 고유의 config 설정값을 setting한다.
물론 사용자가 'Options' dialog를 띄웠을 때에는 'CADPOWER' tab에 위에서 설정한 값들이 보여진다.
GetMainMenuGroup() 함수가 R14, R15꺼와 다르다. 이는 R16에서 기본 메뉴가 저장되는 path가 뽑아내기
복잡하기도 하고, profile을 생성할 때에 'MenuFile'항목을 기본으로 써주지 않기도 한 때문이다.

	R16LT-Specific
'StartUp'을 수행하는 방식이 여타 버전과 다르다. 즉, AcRx::kLoadDwgMsg에서 다른 버전들은 ads_queueexpr(
"(command \"StartUp\"")으로 구동하는 반면, R16LT에서는 Idle Processing을 사용한다. 이는 R16LT에
LISP module이 없기 때문인데, 짜증나는 점은 LISP module이 있는 버전에서 Idle Processing을 사용할
경우 acedPostCommand()들이 안먹는다는 것이다. 그래서 하는 수 없이 R16LT만을 다른 방식으로 구현
할 수 밖에 없었다. (주의) 이 부분이 무척 중요하고도 짜증나는 부분임을 명심하기 바란다.

	Export Function
Context Menu 관련 function - addContextMenu, addDefContextMenu, remContextMenu, remDefContextMenu
