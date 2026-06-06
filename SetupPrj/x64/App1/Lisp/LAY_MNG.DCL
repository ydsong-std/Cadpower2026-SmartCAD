//
//    LAY_MNG.DCL
//
//    (C) Copyright 1993 by GUNCAD CO.
//
//    By James
//    1993/8/11
//
//   Description
//
//
//   REVISION
//
//   8.11.
//   8.13.

//dcl_settings : default_dcl_settings { audit_level = 3; }

lay_mng
: dialog {
    aspect_ratio = 0;
    label = "LAYER MANAGER";
    : list_box {
        label ="Note                                                         Layer Name    Color             Line_type";
        key   = "list_box";
        width = 63;
        height = 13;
        fixed_width = true;
        fixed_height = true;
		tabs  = "30 35 40";
    }
    : row {
        : boxed_column {
            : edit_box {
                label = "Name        :";
                key   = "name";
                edit_width = 15;
                edit_limit = 15; /* Limits = 255 */
                fixed_width = true;
			//	width = 28;
            }
			:row{
            : edit_box {
                label = "Color         :";
                key   = "color";
                edit_width = 15;
                edit_limit = 15;
                fixed_width = true;
			//	width = 28;
            }
			}
            :row{
			: edit_box {
                label = "Line Type :";
                key   = "line_type";
                edit_width = 15;
                edit_limit = 15;
                fixed_width = true;
			//	width = 28;
            }
			}
            : edit_box {
                label = "Note          :";
                key   = "note";
                edit_width = 25;
                edit_limit = 36;
                fixed_width = true;
				//width = 40;
            }
        } /* boxed_column */
        : boxed_column {
             : popup_list {
                label = "Line Type";
                key   = "pop_line";
                edit_width = 8;
                fixed_width = true;
				width = 5;
            }
           : button {
                label = "Set Color";
                key   = "set_color";
				width = 5;
				mnemonic = "C";
            }
            : button {
                label = "Add";
                key   = "add";
				width = 5;
				mnemonic = "A";
            }
            : button {
                label = "Delete";
                key   = "delete";
				width = 5;
				mnemonic = "D";
            }
     } /* boxed_column */
    } /* row */
    : row {
           : button {
				label = "Open";
				key   = "open";
				width = 12;
				mnemonic = "O";
			}
			: button {
				label = "Save";
				key   = "save";
				width = 12;
				mnemonic = "S";
			}
		//	: button {
		//		label = "Make Now";
		//		key   = "make_now";
		//		width = 10;
		//	}
        //: button {
        //    label = "Set Tiles";
        //    key   = "set_tiles";
        //}
        //: button {
        //    label = "Cancel";
        //    key   = "cancel";
        //    is_cancel = true;
		//	width = 10;
        //}
	:ok_cancel  : row {
	: row {	//column
		fixed_width = true;
		alignment = centerd;
		:ok_button	{	label = "Layer Make Now";	mnemonic = "M";	} 	//	width = 18;
		:cancel_button	{label = "Exit"; width = 15;	mnemonic = "x";	} //   
	}}	
    }
    //spacer_1;
	//ok_cancel;

    errtile;
}

lay_mng1 // for DOS
: dialog {
    aspect_ratio = 0;
    label = "LAYER MANAGER";
    : list_box {
        label ="Note                             Layer Name      Color        Line_type";
        key   = "list_box";
        width = 75;
        height = 13;
        fixed_width = true;
        fixed_height = true;
		tabs  = "30 35 40";
    }
    : row {
        : boxed_column {
            : edit_box {
                label = "Name      :";
                key   = "name";
                edit_width = 15;
                edit_limit = 15; /* Limits = 255 */
                fixed_width = true;
			//	width = 28;
            }
			:row{
            : edit_box {
                label = "Color     :";
                key   = "color";
                edit_width = 15;
                edit_limit = 15;
                fixed_width = true;
			//	width = 28;
            }
			}
            :row{
			: edit_box {
                label = "Line Type :";
                key   = "line_type";
                edit_width = 15;
                edit_limit = 15;
                fixed_width = true;
			//	width = 28;
            }
			}
            : edit_box {
                label = "Note      :";
                key   = "note";
                edit_width = 35;
                edit_limit = 36;
                fixed_width = true;
				//width = 40;
            }
        } /* boxed_column */
        : boxed_column {
             : popup_list {
                label = "Line Type";
                key   = "pop_line";
                edit_width = 10;
                fixed_width = true;
				width = 5;
            }
           : button {
                label = "Set Color";
                key   = "set_color";
				width = 5;
            }
            : button {
                label = "Add";
                key   = "add";
				width = 5;
            }
            : button {
                label = "Delete";
                key   = "delete";
				width = 5;
            }
     } /* boxed_column */
    } /* row */
    : row {
           : button {
				label = "Open";
				key   = "open";
                                width = 18;
			}
			: button {
				label = "Save";
				key   = "save";
                                width = 18;
			}
		//	: button {
		//		label = "Make Now";
		//		key   = "make_now";
		//		width = 10;
		//	}
        //: button {
        //    label = "Set Tiles";
        //    key   = "set_tiles";
        //}
        //: button {
        //    label = "Cancel";
        //    key   = "cancel";
        //    is_cancel = true;
		//	width = 10;
        //}
	:ok_cancel  : row {
	: row {	//column
		fixed_width = true;
		alignment = centerd;
                :ok_button      {       label = "Layer Make Now";     width = 18;    }       //  
                :cancel_button  {label = "Exit"; width = 18;    } //   
	}}	
    }
    //spacer_1;
	//ok_cancel;

    errtile;
}

lay_add
: dialog {
    aspect_ratio = 0;
    label = "ADD LAYER";
    : boxed_column
	{
        : edit_box
		{
            label = "Name        :";
            key   = "name";
            edit_width = 15;
            edit_limit = 15; /* Limits = 255 */
            fixed_width = true;
			width = 28;
        }
		/*
        : edit_box
		{
            label = "Color         :";
            key   = "color";
            edit_width = 15;
            edit_limit = 15;
            fixed_width = true;
			width = 28;
        }
		*/
		: row {
            //fixed_width = true;
			//width = 50;
			: text_part {	label = "Color          :";	}
			: image_button {
				key   = "set_color";
				width = 5;
				height = 1.5;
				fixed_width = true;
				fixed_height = true;
			}
			:text_part{
				key="set_color1";
				width =7;
			}
			:spacer {	width = 20;	}
		}
		: popup_list
		{
            label = "Line Type :";
            key   = "line_type";
            edit_width = 15;
            edit_limit = 15;
            fixed_width = true;
			width = 28;
        }
        : edit_box
		{
            label = "Note          :";
            key   = "note";
            edit_width = 25;
            edit_limit = 36;
            fixed_width = true;
			//width = 43;
        }
    } /* boxed_column */
    spacer_1;
	ok_cancel;
 }