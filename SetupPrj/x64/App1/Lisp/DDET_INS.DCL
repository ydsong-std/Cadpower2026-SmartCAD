/* Next available MSG number is  41 */

//----------------------------------------------------------------------------
//
//   ddet_ins.DCL   Version 1.0
//
//----------------------------------------------------------------------------


dcl_settings : default_dcl_settings { audit_level = 0; }


ddet_ins : dialog {
    label = /*MSG1*/"Detail Insert";
    : boxed_column {
        label = /*MSG2*/"Select File Name";
        : row {
            : button {
                label = /*MSG3*/"Block...";
                key = "int_blocks";
                mnemonic = /*MSG4*/"B";
                width = 10;
                fixed_width = true;
            }
            : edit_box {
                label = "";
                key = "current_name";
                width = 36;
                edit_limit = 31;
            }
        }
        : row {
            : button {
                label = /*MSG5*/"File...";
                key = "ext_blocks";
                mnemonic = /*MSG6*/"F";
                width = 10;
                fixed_width = true;
            }
            : edit_box {
                key = "path_name";
                width = 36;
            }
        }
    }
       : boxed_radio_row {
         label = "Scale";
         fixed_height = true;
       : column {
	        : radio_button {
              	    label = "1/16\"=1'-0\"";
              	    key = "sixteenth";
                    }         
                : radio_button {
                    label = "1/8\"=1'-0\"";
                    key = "eighth";
                    }         
	        : radio_button {
                    label = "1/4\"=1'-0\"";
                    key = "fth";
                    }
                : radio_button {
                    label = "3/8\"=1'-0\"";
                    key = "3eighths";
                    }
                : radio_button {
                    label = "1/2\"=1'-0\"";
                    key = "hlf";
                    }
                }
           : column {
                  : radio_button {
                    label = "3/4\"=1'-0\"";
                    key = "3qtr";
                    }
                : radio_button {
                    label = "1\"=1'-0\"";
                    key = "1inch";
                    }
                : radio_button {
                    label = "1 1/2\"=1'-0\"";
                    key = "one1hlf";
                    value = "1";
                    }
                : radio_button {
                    label = "3\"=1'-0\"";
                    key = "3inch";
                    }
                :radio_button {
                    label = "6\"=1'-0\"";
                    key = "6inch";
                    }  
                :radio_button {
                    label = "FULL";
                    key = "full";
                    }
                }    
             }

    ok_cancel_err;
} 


list_blocks : dialog {
    label = /*MSG29*/"Blocks Defined in this Drawing";
    : edit_box {
        label = /*MSG30*/"Pattern:";                              
        key = "pattern";
        mnemonic = /*MSG31*/"P";
    }
    : list_box {                                   
        key = "bl_match";
        width = 32;
        allow_accept = true;
    }
    : edit_box {
        label = /*MSG32*/"Selection:";
        key = "selection";
        mnemonic = /*MSG33*/"S";
    }
    spacer;
    ok_cancel_err;
}

blk_exists : dialog {
    label = /*MSG34*/"Warning";
    : paragraph {
        : text_part {
            label = /*MSG35*/"A Block with this name already exists in the drawing.";
        }
        : text_part {
            label = /*MSG36*/"Do you want to redefine it?";
        }
    }
    spacer_1;
    : row {
        fixed_width = true;
        alignment = centered;
        : button {
            label = /*MSG37*/"Redefine";
            mnemonic = /*MSG38*/"R";
            key = "redefine";
            width = 8;
        }
        : spacer {
            width = 2;
        }
        : default_button {
            label = /*MSG39*/"Cancel";
            mnemonic = /*MSG40*/"C";
            key = "no";
            width = 8;
        }
    }
}

