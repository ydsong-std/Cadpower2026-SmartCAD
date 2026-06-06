/* This is the dialog definition file for ddcalc.lsp, 
a shareware utility developed by ArCAD utilities (r)
Copyright(c)1994 by Guri A. Kravitz
1 Hate'ena st. RAANANA 43577 ISRAEL
tel/fax +972-9-918047
*/
dd_calc : dialog {
label = "ArCAD(c) CALCULATOR";
:boxed_row {key = "feedback";allow_edit = false;
children_alignment = right;
// spacer_1;
:edit_box {label = "          ";key = "result";
// width = 12; fixed_width = true;
}
}
:row{
:button{label = "C";key = "clear";}
:button{label = "0.00";key = "dec2";}
:button{label = "0...";key = "float";}
}
:row{
:button{label = "7";key = "b7";}
:button{label = "8";key = "b8";}
:button{label = "9";key = "b9";}
:button{label = "/";key = "devide";}
:button{label = "^";key = "root";}
}
:row{
:button{label = "4";key = "b4";}
:button{label = "5";key = "b5";}
:button{label = "6";key = "b6";}
:button{label = "x";key = "times";}
:button{label = "%";key = "percent";}
}
:row{
:button{label = "1";key = "b1";}
:button{label = "2";key = "b2";}
:button{label = "3";key = "b3";}
:button{label = "-";key = "minus";}
:button{label = "1/x";key = "invert";}
}
:row{
:button{label = "0";key = "b0";}
:button{label = "+/-";key = "plusminus";}
:button{label = ".";key = "point";}
:button{label = "+";key = "plus";}
:button{label = "=";key = "calc";}
}
ok_only;
}
/*END OF DIALOG*/
dd_welcome:dialog{
label = "ArCAD Utilities (c)1994";
:text{label = "Welcome to ArCAD calculator for AutoCAD";is_bold = true;}
:text{label = "For more information on ArCAD Utilities";}
:text{label = "  call now: +972-9-918047 (tel/fax)!   ";}
ok_only;
}