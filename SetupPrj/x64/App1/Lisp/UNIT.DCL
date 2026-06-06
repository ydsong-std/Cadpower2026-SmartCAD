dcl_settings : default_dcl_settings { audit_level = 0; }

unit : dialog {
  label = " UNIT AREA ";
  :row{
	 :column{
		  :boxed_column{
		   label  = "Total Draw Text";
		  :text {
			label = "Room Name           Area(M)      Area(PY)";
		  }   
		  : list_box {
			key    = "k_un_lst1";
			width = 30;
                        height = 3;
			tabs = "15 22";
		  }
          : edit_box {
             label = "Room :";
             key  = "k_un_akey1";
             edit_width = 28;
			 edit_limit = 20;
			 //width = 30;
          }
		  : row {
			  : edit_box {
				 label = "Area(M):";
				 key  = "k_un_akey2";
				 edit_width = 7;
			  }
			  : edit_box {
				 label = "Area(PY):";
				 key  = "k_un_akey3";
				 edit_width = 7;
			  }
		  }
		  :row {
			  : button {
				label = "ADD";
				key   = "k_un_add1";
				width = 7;
			  }
			  : button {
				label        = "DEL";
				key          = "k_un_del1";
				width = 7;
			  }
		//  }
		 // :row {
			  : button {
				label = "UPDATE";
				key   = "k_un_up1";
				width = 7;
			  }
			  : button {
				label        = "<<Area";
				key          = "k_un_area1";
				width = 7;
			  }
		  }

		}
		:boxed_column{
		   label  = "Single Draw Text";
			  : row {
			  : popup_list {
				key    = "k_un_lst2";
				width = 20;
				height = 5;
				allow_accept = true;
			  }
			  : edit_box {
				 label = "Room :";
				 key  = "k_un_akey";
				 edit_width = 10;
				 edit_limit = 20;
			  }
			  }
			  :row {
				  : button {
					label = "ADD";
					key   = "k_un_add";
					width = 5;
				  }
				  : button {
					label        = "DEL";
					key          = "k_un_del";
					width = 5;
				  }
			//  }//row
			//  :row {
				  : button {
					label = "UPDATE";
					key   = "k_un_up";
					width = 5;
				  }
			  }
		} //boxed

	 }//	column
	 :column{
		:column{
			label = "Total Draw Type";
			: image_button {
				   key = "unit_01";
				   height = 7;
				   aspect_ratio = 1.33;
				   color = 0;
				   allow_accept = true;
			}
		}
		spacer;
		:column{
			label = "Single Draw Type";
		   : image_button {
				key = "unit_02";
				height = 7;
				aspect_ratio = 1.33;
				color = 0;
				allow_accept = true;
		   }
		}//column
	} //column
} // row
spacer;  

:column {
label   = "Cell Edit";
  :row{
    : column {
      label   = "Text Att.";
      : edit_box {
        label      = "Size";
        key        = "k_un_size";
        edit_width = 10;
        edit_limit = 10;
      }
      : edit_box {
        label      = "Precision";
        key        = "k_un_pre";
        edit_width = 10;
        edit_limit = 10;
      }
      : popup_list {
         label       = "Style";
         mnemonic    = "y";
         key         = "u_style";
         edit_width  = 10;
         fixed_width = ture;
      }
	  spacer;
    }

    :row {
	  :column {
		label   = "Cell Size";
	  :column {
		  : edit_box {
			label      = "Row";
			key        = "k_un_row";
			edit_width = 10;
			edit_limit = 10;
		  }
		  : edit_box {
			label      = "Column";
			key        = "k_un_col";
			edit_width = 10;
			edit_limit = 10;
		  }
	  }	 
	  spacer;
	  }
	  :column{
	  :row {
		   : button {
			  label = "Text  Layer";
			  key   = "unit_tlayer";
			  width = 15;
		   }
		   : text_part{
			 key="unit_tlay_txt";
			  width = 5;
		   }
	  }
	  :row {
		   : button {
			  label = "Shape Layer";
			  key   = "unit_slayer";
			  width = 15;
		   }
		   : text_part{
			 key="unit_slay_txt";
			  width = 5;
		   }
	  } // row
	  }
	}
  }	//row
  
  spacer;
  }
  
  spacer;
  ok_cancel;
}








// DOS

unit1 : dialog {
  label = " UNIT AREA ";
  :row{
	 :column{
		  :boxed_column{
		   label  = "Total Draw Text";
		  :text {
			label = "Room Name           Area(M)      Area(PY)";
		  }   
		  : list_box {
			key    = "k_un_lst1";
			width = 30;
                        height = 3;
			tabs = "15 22";
		  }
          : edit_box {
             label = "Room :";
             key  = "k_un_akey1";
             edit_width = 28;
			 edit_limit = 20;
			 //width = 30;
          }
		  : row {
			  : edit_box {
				 label = "Area(M):";
				 key  = "k_un_akey2";
				 edit_width = 7;
			  }
			  : edit_box {
				 label = "Area(PY):";
				 key  = "k_un_akey3";
				 edit_width = 7;
			  }
		  }
		  :row {
			  : button {
				label = "ADD";
				key   = "k_un_add1";
				width = 7;
			  }
			  : button {
				label        = "DEL";
				key          = "k_un_del1";
				width = 7;
			  }
		//  }
		 // :row {
			  : button {
				label = "UPDATE";
				key   = "k_un_up1";
				width = 7;
			  }
			  : button {
				label        = "<<Area";
				key          = "k_un_area1";
				width = 7;
			  }
		  }

		}
		:boxed_column{
                   label  = "Single Draw Text";
                    fixed_height = true;
			  : row {
			  : popup_list {
				key    = "k_un_lst2";
				width = 20;
                               // height = 5;
				allow_accept = true;
			  }
			  : edit_box {
				 label = "Room :";
				 key  = "k_un_akey";
				 edit_width = 10;
				 edit_limit = 20;
			  }
			  }
			  :row {
				  : button {
					label = "ADD";
					key   = "k_un_add";
					width = 5;
				  }
				  : button {
					label        = "DEL";
					key          = "k_un_del";
					width = 5;
				  }
			//  }//row
			//  :row {
				  : button {
					label = "UPDATE";
					key   = "k_un_up";
					width = 5;
				  }
			  }
		} //boxed

	 }//	column
	 :column{
                fixed_height = true;
		:column{
			label = "Total Draw Type";
			: image_button {
				   key = "unit_01";
                                   height = 5;
				   aspect_ratio = 1.33;
				   color = 0;
				   allow_accept = true;
			}
		}
                spacer;
                :column{
			label = "Single Draw Type";
		   : image_button {
				key = "unit_02";
                                height = 5;
				aspect_ratio = 1.33;
				color = 0;
				allow_accept = true;
		   }
		}//column
	} //column
} // row
spacer;  


:column {
label   = "Cell Edit";
  :row{
    : column {
      label   = "Text Att.";
      : edit_box {
        label      = "Size";
        key        = "k_un_size";
        edit_width = 10;
        edit_limit = 10;
      }
      : edit_box {
        label      = "Precision";
        key        = "k_un_pre";
        edit_width = 10;
        edit_limit = 10;
      }
      : popup_list {
         label       = "Style";
         mnemonic    = "y";
         key         = "u_style";
         edit_width  = 10;
         fixed_width = ture;
      }
	  spacer;
    }

    :row {
	  :column {
		label   = "Cell Size";
	  :column {
		  : edit_box {
			label      = "Row";
			key        = "k_un_row";
			edit_width = 10;
			edit_limit = 10;
		  }
		  : edit_box {
			label      = "Column";
			key        = "k_un_col";
			edit_width = 10;
			edit_limit = 10;
		  }
	  }	 
	  spacer;
	  }
	  :column{
	  :row {
		   : button {
			  label = "Text  Layer";
			  key   = "unit_tlayer";
			  width = 15;
		   }
		   : text_part{
			 key="unit_tlay_txt";
			  width = 5;
		   }
	  }
	  :row {
		   : button {
			  label = "Shape Layer";
			  key   = "unit_slayer";
			  width = 15;
		   }
		   : text_part{
			 key="unit_slay_txt";
			  width = 5;
		   }
	  } // row
	  }
	}
  }	//row
  
  spacer;
  }


  spacer;
  ok_cancel;
}



//////////////////////////////////////////////////
unit2 : dialog {
  label = " UNIT AREA ";
  :column {
	label   = "Cell Edit";
  :row{
    : column {
      label   = "Text Att.";
      : edit_box {
        label      = "Size";
        key        = "k_un_size";
        edit_width = 10;
        edit_limit = 10;
      }
      : edit_box {
        label      = "Precision";
        key        = "k_un_pre";
        edit_width = 10;
        edit_limit = 10;
      }
      : popup_list {
         label       = "Style";
         mnemonic    = "y";
         key         = "u_style";
         edit_width  = 10;
         fixed_width = ture;
      }
	  spacer;
    }
    :column {
	  :column {
		label   = "Cell Size";
	  :row {
		  : edit_box {
			label      = "Row";
			key        = "k_un_row";
			edit_width = 5;
			edit_limit = 5;
		  }
		  : edit_box {
			label      = "Column";
			key        = "k_un_col";
			edit_width = 5;
			edit_limit = 5;
		  }
	  }	 
	  spacer;
	  }
	  :row {
		   : button {
			  label = "TEXT  LAYER";
			  key   = "unit_tlayer";
			  width = 20;
		   }
		   : text_part{
			 key="unit_tlay_txt";
			  width = 5;
		   }
	  }
	  :row {
		   : button {
			  label = "SHAPE LAYER";
			  key   = "unit_slayer";
			  width = 20;
		   }
		   : text_part{
			 key="unit_slay_txt";
			  width = 5;
		   }
	  } // row
	}
  }	//row
  spacer;
  }
  spacer;
  :row{
    :boxed_column{
       label  = "Room Name        Area(M)  Area(PY)";
          : list_box {
            key    = "k_un_lst1";
            width = 30;
            height = 5;
			tabs = "15 22";
          }
    }
    :column{
    label = "Total Draw Type";
    : image_button {
               key = "unit_01";
               height = 7;
               aspect_ratio = 0.75;
               color = 0;
               allow_accept = true;
    }
    }
  }
  :row{
    :boxed_column{
       label  = "Room Text";
          : list_box {
            key    = "k_un_lst2";
            width = 30;
            height = 5;
            allow_accept = true;
          }
          : edit_box {
             label = "Text:";
             key  = "k_un_akey";
            width = 30;
          }
		  :row {
			  : button {
				label = "ADD";
				key   = "k_un_add";
				width = 15;
			  }
			  : button {
				label        = "DEL";
				key          = "k_un_del";
				width = 15;
			  }
		  }

    }
    :column{
    label = "Single Draw Type";
       : image_button {
            key = "unit_02";
            //height = 8;
            aspect_ratio = 0.75;
            color = 0;
            allow_accept = true;
       }
    }
  }
  spacer;
  ok_cancel;
}
///////////////////////////////////////////////



unit_yn : dialog {
  label = " >> WARNING <<";
  : text {
    label = " The content is already exist ...";
  }
  : text {
    label = " Do you want to replace ? ";
  }
  yes_no;
}


yes_button : retirement_button {
        label           = /*MSG1*/"  YES  ";
        key             = "yes";
        is_default      = true;
}
no_button : retirement_button {
        label           = /*MSG3*/"  NO  ";
        key             = "no";
        is_cancel       = true;
}

yes_no : column {
    : row {
        fixed_width = true;
        alignment = centered;
        yes_button;
        : spacer { width = 2; }
        no_button;
    }
}
