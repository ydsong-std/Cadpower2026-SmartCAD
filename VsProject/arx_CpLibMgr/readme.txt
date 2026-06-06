/////////////////////////////////////////////////////////////////////////////
	Comment - by lado

	R16-Specific
CLibDlg에 'CShellTreeCtrl'을 사용하였다. 이 control은 Shell Folder 환경까지 지원한다.
물론, 네트워크 환경 또한 지원한다. 초기화 속도 면에서 R14에서 사용한 'CDirTreeCtrl'보다
다소 빠른 듯 하다.
Library 파일에서 data를 끌어올 때 'ODTFunc.dll'을 사용하지 않는다.
OpenDWG Toolkit은 R16 계열을 지원하지 않기 때문이다. (자세한 것은 OpenDWG homepage 참조)
이런 이유로, 현재 열려있는 Library 파일에서 data를 끌어오려 할 경우 shared violation
에러가 발생한다.
