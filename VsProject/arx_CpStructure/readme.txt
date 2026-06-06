/////////////////////////////////////////////////////////////////////////////
	Comment - by lado

이 project는 이전의 project를 약간 수정하여 만들었다. 이전 project는 string resource에
많은 data들이 있는데, 이들 때문에 resource troblem이 발생하는 문제가 생기기에
그 resource data들을 지우고 code상에서 표현하고자 하였으나, 지우는 과정에서 
resource가 혹시나 꼬이지 않을까 염려하여 아예 project 통채로 새로 만든 것이다.
물론 그 외에도 코드상의 수정이 다소 들어가 있긴 하다.
주된 코드상의 수정 부분은 다음과 같다.

	'CString' instance들을 char*(TCHAR*)로 교체.
- 이것 때문에 실행 도중에 AutoCAD가 종료되어버리는 최악의 사태가 자주 벌어졌었다.
- 사실 여전히 CString으로 남아있는 부분이 있기 때문에 이 문제가 완벽히 해결된 건 아니다.
- 코드중 'A-type', 'B-type'으로 표현된 부분은 test여하에 따라 교체가능한 것을 나타낸다.

	'StructList' dialog의 변화
- tab간의 교체를 불허하여, 하나의 명령으로 들어오면 그 명령에 대한 작업만을 수행할 수 있게 하였다.
- text style, dim style, layer를 선택하여 적용할 수 있게 하였다.
- 내부 구현 코드를 깔끔하게 재구성하였다.