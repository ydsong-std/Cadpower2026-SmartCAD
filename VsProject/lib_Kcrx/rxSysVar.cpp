//----------------------------------------------------------------
//
//  rxSysVar.cpp
// 
//  Author		: Lim seok woo
//  Description : rxLib system variable module
//
//----------------------------------------------------------------

//-- by iknow... 2006.5.8 --//
#include "stdafx.h"		
//#include "rxLib.h"

//================================================================
// Class : rxSysVarNode
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxSysVarNode::rxSysVarNode
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSysVarNode::rxSysVarNode(LPCTSTR varName, const resbuf* newVal)
:	m_varName(varName)
{
	CString str;

	m_prevValue = ads_newrb(RTSHORT);	// allocate space for resbuf to be filled in
	if (ads_getvar(varName, m_prevValue) == RTNORM) {

#ifdef _DEBUG
		CString msg;
		msg.Format(_T("\nPUSHING SYSVAR: \"%s\" was "), varName);
		printVal(msg, m_prevValue);
#endif

		// only set new value if one was supplied, caller might want
		// to set it by hand.
		if (newVal != NULL) {
				// make this conditional on some diagnostic flag
#ifdef _DEBUG
			printVal(_T(", setting to "), newVal);
#endif
			rxSysVarStack::setVar(m_varName, newVal);
		}
	}
	else {
		ads_relrb(m_prevValue);
		m_prevValue = NULL;

		str.Format(_T("Could not save state of system variable \"%s\"."), varName);
		rxUtils::stopAlertBox(str);
	}
}

//----------------------------------------------------------------
// Function : rxSysVarNode::~rxSysVarNode
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSysVarNode::~rxSysVarNode()
{
#ifdef _DEBUG
	CString msg;
	msg.Format(_T("\nPOPPING SYSVAR: resetting \"%s\" to "),
				static_cast<LPCTSTR>(m_varName));
	printVal(msg, m_prevValue);
#endif
	if (m_prevValue) {
		rxSysVarStack::setVar(m_varName, m_prevValue);
		ads_relrb(m_prevValue);
	}
}

#ifdef _DEBUG
//----------------------------------------------------------------
// Function : rxSysVarNode::printVal
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSysVarNode::printVal(LPCTSTR msg, const resbuf* rb)
{
	CString valStr;

	if (rb->restype == RTSHORT)
		valStr.Format(_T("%d"), rb->resval.rint);
	else if (rb->restype == RTSTR)
		valStr.Format(_T("\"%s\""), rb->resval.rstring);
	else if (rb->restype == RTREAL)
		valStr.Format(_T("%g"), rb->resval.rreal);
	else if (rb->restype == RT3DPOINT)
		valStr.Format(_T("(%g, %g, %g)"), rb->resval.rpoint[X], rb->resval.rpoint[Y], rb->resval.rpoint[Z]);
	else if (rb->restype == RTPOINT)
		valStr.Format(_T("(%g, %g)"), rb->resval.rpoint[X], rb->resval.rpoint[Y]);
	else {
		ASSERT(0);	// shouldn't be any other type of system var!
	}
	TRACE2(_T("%s %s"), msg, valStr);
}

#endif

//================================================================
// Class : rxSysVarStack
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxSysVarStack::rxSysVarStack
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSysVarStack::rxSysVarStack()
{
}

//----------------------------------------------------------------
// Function : rxSysVarStack::~rxSysVarStack
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSysVarStack::~rxSysVarStack()
{
	rxSysVarNode* varPtr;

	POSITION pos = m_varStack.GetHeadPosition();
	while (pos != NULL) {
		varPtr = static_cast<rxSysVarNode*>(m_varStack.GetNext(pos));
		delete varPtr;
	}
	m_varStack.RemoveAll();
}

//----------------------------------------------------------------
// Function : rxSysVarStack::addNewNode
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSysVarStack::addNewNode(LPCTSTR varName, const resbuf* newVal)
{
	rxSysVarNode* newNode = new rxSysVarNode(varName, newVal);
	m_varStack.AddHead(static_cast<void*>(newNode));
}

//----------------------------------------------------------------
// Function : rxSysVarStack::pop
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSysVarStack::pop(LPCTSTR varName)
{
	ASSERT(varName != NULL);
	ASSERT(!m_varStack.IsEmpty());

	rxSysVarNode* varPtr;

	POSITION pos = m_varStack.GetHeadPosition();
	POSITION savedPos;
	while (pos != NULL) {
		savedPos = pos;
		varPtr = static_cast<rxSysVarNode*>(m_varStack.GetNext(pos));
		if (varPtr && (varPtr->m_varName == varName)) {
			m_varStack.RemoveAt(savedPos);
			delete varPtr;
			return;
		}
	}
	ASSERT(0);	// attempt to pop var that was never pushed!!
}

//----------------------------------------------------------------
// Function : rxSysVarStack::push (int)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSysVarStack::push(LPCTSTR varName, int val)
{
	ASSERT(varName != NULL);

	resbuf rb;
	rb.restype = RTSHORT;
	rb.resval.rint = val;

	addNewNode(varName, &rb);
}

//----------------------------------------------------------------
// Function : rxSysVarStack::push (double)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSysVarStack::push(LPCTSTR varName, double val)
{
	ASSERT(varName != NULL);

	resbuf rb;
	rb.restype = RTREAL;
	rb.resval.rreal = val;

	addNewNode(varName, &rb);
}

//----------------------------------------------------------------
// Function : rxSysVarStack::push (LPCTSTR)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSysVarStack::push(LPCTSTR varName, LPCTSTR val)
{
	ASSERT(varName != NULL);

	resbuf rb;
	rb.restype = RTSTR;
	rb.resval.rstring = _tcsdup(val);	// must use stdlib strdup()!

	addNewNode(varName, &rb);
}

//----------------------------------------------------------------
// Function : rxSysVarStack::push (AcGePoint3d)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSysVarStack::push(LPCTSTR varName, const AcGePoint3d& val)
{
	ASSERT(varName != NULL);

	resbuf rb;
	rb.restype = RT3DPOINT;
	copyPoint(rb.resval.rpoint, asDblArray(val));

	addNewNode(varName, &rb);
}

//----------------------------------------------------------------
// Function : rxSysVarStack::push (AcGePoint2d)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSysVarStack::push(LPCTSTR varName, const AcGePoint2d& val)
{
	ASSERT(varName != NULL);

	resbuf rb;
	rb.restype = RTPOINT;
	copyPoint(rb.resval.rpoint, asDblArray(val));

	addNewNode(varName, &rb);
}

//----------------------------------------------------------------
// Function : rxSysVarStack::push (NULL)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSysVarStack::push(LPCTSTR varName)
{
	ASSERT(varName != NULL);
	addNewNode(varName, NULL);
}

//----------------------------------------------------------------
// Function : rxSysVarStack::setVar 
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxSysVarStack::setVar(LPCTSTR varName, const resbuf* newVal)
{
	CString str;
	if (ads_setvar(varName, newVal) != RTNORM) {
		str.Format(_T("Could not set system variable \"%s\"."), varName);
		rxUtils::stopAlertBox(str);
		return(Acad::eInvalidInput);
	}
	else
		return(Acad::eOk);
}


/////////////////////////////////////////////////////////////////////////////
//////////////////////////// GLOBAL GETVAR FUNCTIONS ////////////////////////
/////////////////////////////////////////////////////////////////////////////

//----------------------------------------------------------------
// Function : getSysVar (int)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
getSysVar(LPCTSTR varName, int& val)
{
	resbuf rb;
	if (ads_getvar(varName, &rb)== RTNORM) {
		ASSERT(rb.restype == RTSHORT);
		val = rb.resval.rint;
		return(Acad::eOk);
	}
	else
		return(Acad::eInvalidInput);
}

//----------------------------------------------------------------
// Function : getSysVar (double)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
getSysVar(LPCTSTR varName, double& val)
{
	resbuf rb;
	if (ads_getvar(varName, &rb) == RTNORM) {
		ASSERT(rb.restype == RTREAL);
		val = rb.resval.rreal;
		return(Acad::eOk);
	}
	else
		return(Acad::eInvalidInput);
}

//----------------------------------------------------------------
// Function : getSysVar (CString)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
getSysVar(LPCTSTR varName, CString& val)
{
	resbuf rb;
	if (ads_getvar(varName, &rb) == RTNORM) {
		ASSERT(rb.restype == RTSTR);
		val = rb.resval.rstring;
		free(rb.resval.rstring);
		return(Acad::eOk);
	}
	else
		return(Acad::eInvalidInput);
}

//----------------------------------------------------------------
// Function : getSysVar (AcGePoint2d)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
getSysVar(LPCTSTR varName, AcGePoint2d& val)
{
	resbuf rb;
	if (ads_getvar(varName, &rb) == RTNORM) {
		ASSERT(rb.restype == RTPOINT);
		val.set(rb.resval.rpoint[X], rb.resval.rpoint[Y]);
		return(Acad::eOk);
	}
	else
		return(Acad::eInvalidInput);
}

//----------------------------------------------------------------
// Function : getSysVar (AcGePoint3d)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
getSysVar(LPCTSTR varName, AcGePoint3d& val)
{
	resbuf rb;
	if (ads_getvar(varName, &rb) == RTNORM) {
		ASSERT(rb.restype == RT3DPOINT);
		val.set(rb.resval.rpoint[X], rb.resval.rpoint[Y], rb.resval.rpoint[Z]);
		return(Acad::eOk);
	}
	else
		return(Acad::eInvalidInput);
}

/////////////////////////////////////////////////////////////////////////////
//////////////////////////// GLOBAL SETVAR FUNCTIONS ////////////////////////
/////////////////////////////////////////////////////////////////////////////

//----------------------------------------------------------------
// Function : setSysVar (int)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
setSysVar(LPCTSTR varName, int val)
{
	ASSERT(varName != NULL);

	resbuf rb;
	rb.restype = RTSHORT;
	rb.resval.rint = val;

	return(rxSysVarStack::setVar(varName, &rb));
}

//----------------------------------------------------------------
// Function : setSysVar (double)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
setSysVar(LPCTSTR varName, double val)
{
	ASSERT(varName != NULL);

	resbuf rb;
	rb.restype = RTREAL;
	rb.resval.rreal = val;

	return(rxSysVarStack::setVar(varName, &rb));
}

//----------------------------------------------------------------
// Function : setSysVar (char*)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
setSysVar(LPCTSTR varName, const TCHAR* val)
{
	ASSERT(varName != NULL);

	resbuf rb;
	rb.restype = RTSTR;
	rb.resval.rstring = const_cast<TCHAR*>(val);

	return(rxSysVarStack::setVar(varName, &rb));
}

//----------------------------------------------------------------
// Function : setSysVar (AcGePoint3d)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
setSysVar(LPCTSTR varName, const AcGePoint3d& val)
{
	ASSERT(varName != NULL);

	resbuf rb;
	rb.restype = RT3DPOINT;
	copyPoint(rb.resval.rpoint, asDblArray(val));

	return(rxSysVarStack::setVar(varName, &rb));
}

//----------------------------------------------------------------
// Function : setSysVar (AcGePoint2d)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
setSysVar(LPCTSTR varName, const AcGePoint2d& val)
{
	ASSERT(varName != NULL);

	resbuf rb;
	rb.restype = RTPOINT;
	copyPoint(rb.resval.rpoint, asDblArray(val));

	return(rxSysVarStack::setVar(varName, &rb));
}

//----------------------------------------------------------------
// Function : saveSysVar
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
saveSysVar(void)
{	
	Acad::ErrorStatus es = Acad::eOk;

	// ACADPREFIX (읽기 전용)
	// Type : String
	// => Stores the directory path, if any, specified by the ACAD 
	//    environment variable, with path separators appended if necessary.

	// ACADVER (읽기 전용)
	// Type : String
	// => Stores the AutoCAD version number, which can have values like 14 or 14a. 
	//    This variable differs from the DXF file $ACADVER header variable, 
	//    which contains the drawing database level number. 

	// ACISOUTVER (읽기 전용)
	// Type : Integer
	// Initial Value : 16
	// => Controls the ACIS version of SAT files created using the ACISOUT command. 
	//    Currently, ACISOUT only supports a value of 16 (for ACIS version 1.6). 
	//    Future releases of AutoCAD will support additional ACIS versions.

	// AFLAGS
	// Type : Integer
	// Initial Value : 0
	// => Sets attribute flags for ATTDEF bit-code. It is the sum of the following:
	//    0		No attribute mode selected		
	//	  1		Invisible		
	//	  2		Constant
	//	  4		Verify							
	//	  8		Preset

	// ANGBASE
	// Type : Real
	// Initial Value : 0.0000
	// => Sets the base angle to 0 with respect to the current UCS.

	// ANGDIR
	// Type : Integer
	// Initial Value : 0
	// => Sets the positive angle direction from angle 0 with respect to the current UCS.
	//    0		Counterclockwise
	//    1		Clockwise

	// APBOX
	// Type : Integer
	// Initial Value : 1
	// => Turns the AutoSnap aperture box on or off. 
	//    The aperture box is displayed in the center of the crosshairs when you snap to an object. 
	//    This option is available only when when Marker, Magnet, or SnapTip is selected.
	//    0		Aperture box is not displayed
	//    1		Aperture box is displayed

	// APERTURE
	// Type : Integer
	// Initial Value : 10
	// => Sets APERTURE command object snap target height, in pixels.

	// AERA (읽기 전용)
	// Type : Real
	// => Stores the last area computed by AREA, LIST, or DBLIST.

	// ATTMODE
	// Type : Integer
	// Initial Value : 1
	// => Controls display of attributes.
	//    0		Off makes all attributes invisible
	//    1		Normal retains current visibility of each attribute: visible attributes are displayed; 
	//          invisible attributes are not
	//    2		On makes all attributes visible

	// ATTREQ
	// Type : Integer
	// Initial Value : 1
	// => Determines whether INSERT uses default attribute settings during insertion of blocks.
	//    0		Assumes the defaults for the values of all attributes
	//    1 	Turns on prompts or dialog box for attribute values, as specified by ATTDIA

	// AUDITCTL
	// Type : Integer
	// Initial Value : 0
	// => Controls whether AUDIT creates an ADT file (audit report).
	//    0		Prevents writing of ADT files
	//    1		Writes ADT files

	// AUNITS
	// Type : Integer
	// Initial Value : 0
	// => Sets units for angles.
	//    0		Decimal degrees
	//    1		Degrees/minutes/seconds
	//    2		Gradians
	//    3		Radians
	//    4		Surveyor's units

	// AUPREC
	// Type : Integer
	// Initial Value : 0
	// => Sets number of decimal places for angular units displayed on the status line or when listing an object.

	// AUTOSNAP
	// Type : Integer
	// Initial Value : 7
	// => Controls the display of the AutoSnap marker and SnapTip and turns the AutoSnap magnet on or off. It is the sum of the following bit values:
	//    0		Turns off the marker, SnapTip, and magnet
	//    1		Turns on the marker
	//    2		Turns on the SnapTip
	//    4		Turns on the magnet

	// BACKZ (읽기 전용)
	// Type : Real	
	// => Stores the back clipping plane offset from the target plane for the current viewport, in drawing units. 
	//    Meaningful only if the back clipping bit in VIEWMODE is on. The distance of the back clipping plane from 
	//    the camera point can be found by subtracting BACKZ from the camera-to-target distance.

	// BLIPMODE
	// Type : Integer
	// Initial Value : 0
	// => Controls whether marker blips are visible.
	//    0		Turns off marker blips
	//    1		Turns on marker blips

	// CDATE (읽기 전용)
	// Type : Real
	// => Sets calendar date and time.

	// CECOLOR
	// Type : String
	// Initial Value : "BYLAYER"
	// => Sets the color of new objects.

	// CELTSCALE
	// Type : Real
	// Initial Value : 1.0000
	// => Sets the current object linetype scaling factor. This sets the linetype scaling 
	//    for new objects relative to the LTSCALE setting. A line created with CELTSCALE=2 
	//	  in a drawing with LTSCALE set to 0.5 would appear the same as a line created with 
	//	  CELTSCALE=1 in a drawing with LTSCALE=1.

	// CELTYPE
	// Type : String
	// Initial Value : "BYLAYER"
	// => Sets the linetype of new objects.

	// CHAMFERA
	// Type : Real
	// Initial Value : 0.5000
	// => Sets the first chamfer distance.

	// CHAMFERB
	// Type : Real
	// Initial Value : 0.5000
	// => Sets the second chamfer distance.

	// CHAMFERC
	// Type : Real
	// Initial Value : 1.0000
	// => Sets the chamfer length.

	// CHAMFERD
	// Type : Real
	// Initial Value : 0.0000
	// => Sets the chamfer angle.

	// CHAMMODE
	// Type : Integer
	// Initial Value : 0
	// => Sets the input method by which AutoCAD creates chamfers.
	//	  0		Requires two chamfer distances
	//    1		Requires one chamfer distance and an angle

	// CIRCLERAD
	// Type : Real
	// Initial Value : 0.0000
	// => Sets the default circle radius. A zero sets no default.

	// CLAYER
	// Type : String
	// Initial Value : "0"
	// => Sets the current layer.

	// CMDACTIVE (읽기 전용)
	// Type : Integer
	// => Stores the bit-code that indicates whether an ordinary command, transparent command, script, or dialog box is active. It is the sum of the following:
	//	  1		Ordinary command is active
	//    2		Ordinary command and a transparent command are active
	//    4		Script is active
	//    8		Dialog box is active
	//    16	AutoLISP or DDE command is active

	// CMDDIA
	// Type : Integer
	// Initial Value : 1
	// => Controls whether dialog boxes are turned on for PLOT and external database commands.
	//	  0		Turns off dialog boxes
	//    1		Turns on dialog boxes

	// CMDECHO
	// Type : Integer
	// Initial Value : 1
	// => Controls whether AutoCAD echoes prompts and input during the AutoLISP (command) function.
	//	  0		Turns off echoing
	//    1		Turns on echoing

	// CMDNAMES (읽기 전용)
	// Type : String
	// => Displays the name of the currently active command and transparent command. 
	//    For example, LINE'ZOOM indicates that the ZOOM command is being used transparently 
	//    during the LINE command.

	// CMLJUST
	// Type : Integer
	// Initial Value : 0
	// => Specifies multiline justification.
	//    0		Top
	//    1		Middle
	//    2		Bottom

	// CMLSCALE
	// Type : Real
	// Initial Value : 1.0000
	// => Controls the overall width of a multiline. A scale factor of 2.0 produces a multiline that 
	//    is twice as wide as the style definition. A zero scale factor collapses the multiline into 
	//    a single line. A negative scale factor flips the order of the offset lines (that is, the 
	//    smallest or most negative is placed on top when the multiline is drawn from left to right).

	// CMLSTYLE
	// Type : String
	// Initial Value "STANDARD"
	// => Sets the multiline style that AutoCAD uses to draw the multiline.

	// COORDS
	// Type : Integer
	// Initial Value : 1
	// => Controls when coordinates are updated on the status line.
	//    0		Coordinate display is updated as you specify points with the pointing device
	//    1		Display of absolute coordinates is continuously updated
	//    2		Display of absolute coordinates is continuously updated, and distance and angle from 
	//		    last point are displayed when a distance or angle is requested

	// CURSORSIZE
	// Type : Integer
	// Initial Value : 5
	// => Determines the size of the crosshairs as a percentage of the screen size. Valid settings 
	//    range from 1 to 100 percent. When set to 100, the crosshairs are full-screen and the ends 
	//    of the crosshairs are never visible. When less than 100, the ends of the crosshairs may be 
	//    visible when the cursor is moved to one edge of the screen. 

	// CVPORT
	// Type : Integer
	// Initial Value : 2
	// => Sets the identification number of the current viewport. You can change this value, thereby 
	//    changing the current viewport, if the following conditions are met:
	//    @ The identification number you specify is that of an active viewport.
	//	  @ A command in progress has not locked cursor movement to that viewport.
	//	  @ Tablet mode is off.

	// DATE (읽기 전용)
	// Type : Real
	// => Stores the current date and time represented as a Julian date and fraction in a real number:

	// DBMOD (읽기 전용)
	// Type : Integer
	// => Indicates the drawing modification status using bit-code. It is the sum of the following:
	//	  1		Object database modified
	//    4		Database variable modified
	//    8		Window modified
	//    16	View modified

	// DCTCUST
	// Type : String
	// Initial Value : ""
	// => Displays the path and file name of the current custom spelling dictionary.

	// DCTMAIN
	// Type : String
	// Initial Value : varies by country
	// => Displays the file name of the current main spelling dictionary. The full path is not shown, 
	//    because this file is expected to reside in the support directory.

	// DELOBJ
	// Type : Integer
	// Initial Value : 1
	// => Controls whether objects used to create other objects are retained or deleted from the drawing database.
	//    0		Objects are retained
	//	  1		Objects are deleted

	// DEMANDLOAD
	// Type : Integer
	// Initial Value : 3
	// => Specifies if and when AutoCAD demand loads a third-party application if a drawing contains custom objects 
	//	  created in that application.
	//    0		Turns off demand loading.
	//    1		Demand loads the source application when you open a drawing that contains custom objects. 
	//          This setting does not demand load the application when you invoke one of the application's commands.
	//    2		Demand loads the source application when you invoke one of the application's commands. 
	//          This setting does not demand load the application when you open a drawing that contains custom objects.
	//    3		Demand loads the source application when you open a drawing that contains custom objects or 
	//          when you invoke one of the application's commands.

	// DIASTAT (읽기 전용)
	// Type : Integer
	// => Stores the exit method of the most recently used dialog box.
	//    0		Cancel
	//    1		OK

	// DIMADEC
	// Type : Integer
	// Initial Value : -1
	// => Controls the number of places of precision displayed for angular dimension text. 
	//    The default value (-1) uses the DIMDEC system variable setting to generate places of precision.  
	//    When DIMADEC is set to a value from 0 to 8, angular dimensions display precisions that differ from 
	//    their linear dimension values.
	//	  -1	Angular dimension is drawn using  the number of decimal places corresponding to the DIMDEC setting
	//    0-8	Angular dimension is drawn using the number of decimal places corresponding to the DIMADEC setting

	// DIMALT
	// Type : Switch
	// Initial Value : Off
	// => Controls use of alternate units in dimensions. See also DIMALTD, DIMALTF, DIMALTZ, DIMALTTZ, DIMALTTD, and DIMAPOST.
	//    Off	Disables alternate units
	//    On	Enables alternate units

	// DIMALTD
	// Type : Integer
	// Initial Value : 2
	// => Controls the number of decimal places in alternate units.

	// DIMALTF
	// Type : Real
	// Initial Value : 25.4000
	// => Controls scale factor in alternate units. If DIMALT is turned on, DIMALTF multiplies linear 
	//	  dimensions by a factor to produce a value in an alternate system of measurement. 
	//	  The initial value represents the number of millimeters in an inch.

	// DIMALTTD
	// Type : Integer
	// Initial Value : 2
	// => Sets the number of decimal places for the tolerance values in the alternate units of a dimension. 
	//    DIMALTTD sets this value when you enter it on the command line or set it under Alternate Units 
	//	  in the DDIM Annotation dialog box.

	// DIMALTTZ
	// Type : Integer
	// Initial Value : 0
	// => Toggles suppression of zeros in tolerance values. 
	//    0		Suppresses zero feet and precisely zero inches.
	//    1		Includes zero feet and precisely zero inches.
	//    2		Includes zero feet and suppresses zero inches.
	//    3		Includes zero inches and suppresses zero feet.
	//    To the preceding values, add:
	//    4		Suppresses leading zeros.
	//    8		Suppresses trailing zeros.
	//    DIMALTTZ sets this value when you enter it on the command line or set it under Alternate Units 
	//    in the Annotation dialog box. 

	// DIMALTU
	// Type : Integer
	// Initial Value : 2
	// => Sets the units format for alternate units of all dimension style family members except angular.
	//    1		Scientific
	//    2		Decimal
	//    3		Engineering
	//    4		Architectural (stacked)
	//    5		Fractional (stacked)
	//    6		Architectural
	//    7		Fractional
	//    8		Windows Desktop (decimal format using Control Panel settings for decimal separator and number grouping symbols)
	//    DIMALTU sets this value when you enter it on the command line or set it under Alternate Units in the Annotation dialog box.

	// DIMALTZ
	// Type : Integer
	// Initial Value : 0
	// => Controls the suppression of zeros for alternate unit dimension values. DIMALTZ stores this value 
	//    when you enter it on the command line or set it under Alternate Units in the Annotation dialog box. 
	//    DIMALTZ values 0-3 affect feet-and-inch dimensions only.
	//    0		Suppresses zero feet and precisely zero inches
	//    1		Includes zero feet and precisely zero inches
	//    2		Includes zero feet and suppresses zero inches
	//    3		Includes zero inches and suppresses zero feet
	//    4		Suppresses leading zeroes in decimal dimensions (for example, 0.5000 becomes .5000)
	//    8		Suppresses trailing zeroes in decimal dimensions (for example, 12.5000 becomes 12.5)
	//    12	Suppresses both leading and trailing zeroes (for example, 0.5000 becomes .5)

	return es;
}

//----------------------------------------------------------------
// Function : recoSysVar
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
recoSysVar(void)
{
	Acad::ErrorStatus es = Acad::eOk;

	return es;
}