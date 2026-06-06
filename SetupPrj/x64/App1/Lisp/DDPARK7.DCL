
spark : dialog {
    label = "PARKING DRAW";
    : column {
	: row {
	    : boxed_column {
		label = "Parking Pattern";
		: image_button {
		    fixed_width      = true;
		    color	     = 0;
		    key 	     = "h_image";
		    height	     = 9.0;
		    aspect_ratio     = 1.3333;
		    //width	     = 20;
		    //aspect_ratio   = 0.73;
		}
	    }
	    : column {
		: boxed_column {
		    label = "Parking Layer";
		    : row {
			fixed_width = true;
			: button {
			    label    = "Layer  Name";
			    key      = "pkdr_l_name1";
			    mnemonic = "N";
			}
			: edit_box {
			    key        = "pkdr_l_name2";
			    edit_width = 12;
			}
		    }
		    : row {
			: button {
			    label    = "Layer Color";
			    key      = "pkdr_l_color";
			    mnemonic = "C";
			}
			: image_button {
			    key    = "pkdr_lay_image";
			    color  = 0;
			    width  = 3;
			    aspect_ratio = 0.9;
			}
			: text {
			    label = "BYLAYER";
			    key   = "lay_text";
			    width = 8;
			}
		    }
		} // end boxed_column

		: boxed_column {
		    label = "Draw Option";
		    : toggle {
			label = " Auto Numbering ";
			key = "pkdr_auto_nber";
			mnemonic = "A";
		    }
		    : row {
			fixed_width = true;
			: edit_box {
			    label = "Start";
			    key = "pkdr_start_nber";
			    edit_width = 5;
			    mnemonic = "S";
			}
			: edit_box {
			    label = "Increse";
			    key = "pkdr_start_incr" ;
			    edit_width = 5;
			    mnemonic = "I";
			}
		    } // end row
		} // end boxed_column
	    } // end column
	} // end row
	: row {
	    : boxed_row {
		label = "Draw Select";
		fixed_width = true;
		: text {
		    fixed_width = true;
		    label = "Center";
		    key 	= "pkdr_draw_text";
		    edit_width = 6;
		    edit_limit = 6;
		}
		: image_button {
		    fixed_width = true;
		    key 	= "pkdr_draw_left";
		    color	   = 0;
		    height	 = 3.0;
		    aspect_ratio = 1.3333;
		}
		: image_button {
		    fixed_width = true;
		    key 	= "pkdr_draw_center";
		    color	   = 0;
		    height	 = 3.0;
		    aspect_ratio = 1.3333;
		}
		: image_button {
		    fixed_width = true;
		    key 	= "pkdr_draw_right";
		    color	   = 0;
		    height	 = 3.0;
		    aspect_ratio = 1.3333;
		}
	    }
	    : boxed_column {
		label = "Angle Option";
		fixed_width = true;
		spacer;
		: row {
		    spacer;
		    : edit_box {
			label = "Angle";
			key = "pkdr_angle";
			edit_width = 7;
			mnemonic = "g";
		    }
		    spacer;
		}
		spacer;
	    }
	}
    }
    spacer_1;
    ok_cancel; //_help;
    errtile;
}

col_layer_dcl : dialog {
    subassembly = 0;
    label = "SELECT LAYER";
    initial_focus = "listbox";
    : concatenation {
	children_fixed_width = true;
	key = "clayer";
	: text_part {
	    label = "Current Layer: ";
	    width = 15;
	}
	: text_part {
	    key = "cur_layer";
	    width = 35;
	}
    }
    : row {
	fixed_width = true;
	key = "titles";
	children_fixed_width = true;
	: text {
	    label = "Layer Name";
	    width = 34;
	}
	: text {
	    label = "State";
	    width = 9;
	}
	: text {
	    label = "Color";
	    width = 8;
	}
	: text {
	    label = "Linetype";
	    width = 12;
	}
    }
    : list_box {
	tabs = "32 35 37 39 41 44 53";
	width = 67;
	height = 12;
	key = "list_lay";
	allow_accept = true;
    }
    : row {
	key = "controls";
	: column {
	    key = "lname";
	    fixed_width = true;
	    : edit_box {
		label = "Set Layer Name:";
		mnemonic = "S";
		key = "edit_lay";
		width = 32;
		edit_width = 32;
		edit_limit = 31;
		allow_accept = true;
	    }
	}
    }
    spacer_1;
    ok_cancel; //_help;
    errtile;
}
