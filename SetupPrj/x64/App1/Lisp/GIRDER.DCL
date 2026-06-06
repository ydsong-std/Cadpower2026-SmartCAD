angle : dialog {
    label = "GIRDER DRAW";
    : row {
	: list_box {
	    label = "Steel List";
	    key = "s_list";
	    width = 24;
	    height = 6;
	    allow_accept = true;
	}
	: column {
	    spacer_1;
	     : radio_row {
		 key   = "on_off";
		 : radio_button {
		     label	  = "Girder Size(mm)";
		     mnemonic	  = "M";
		     key	  = "tog1";
		 }
		 : radio_button {
		     label	  = "Beam Size(mm)";
		     memonic	  = "S";
		     key	  = "tog2";
		 }
	     }
	     : row {
		 : boxed_column {
		     : edit_box {
			 label	      = "Height:";
			 memonic      = "H";
			 key	      = "length";
			 edit_width   = 4;
			 edit_limit   = 4;
		     }
		     : edit_box {
			 label = "Width:";
			 key   = "width";
			 edit_width   = 4;
			 edit_limit   = 4;
		     }
		     :edit_box {
			 label	      = "Web Thk:";
			 memonic      = "W";
			 key	      = "memb_1";
			 edit_width   = 4;
			 edit_limit   = 4;
		     }
		     :edit_box {
			 label	      = "Flange Thk:";
			 memonic      = "F";
			 key	      = "memb_2";
			 edit_width   = 4;
			 edit_limit   = 4;
		     }
		 }
		 : column {
		     : boxed_column {
			 : edit_box {
			     label	 = "Height:";
			     memonic	 = "e";
			     key	 = "hei";
			     edit_width  = 4;
			     edit_limit  = 4;
			 }
			 : edit_box {
			     label	 = "Flange :";
			     memonic	 = "l";
			     key	 = "thk1";
			     edit_width  = 4;
			     edit_limit  = 4;
			 }
			 : edit_box {
			     label	 = "Length:";
			     key	 = "lenth";
			     edit_width  = 4;
			     edit_limit  = 4;
			 }
		     }
		     : toggle {
			 label	      = "Dimension";
			 memonic      = "D";
			 key	      = "dimm";
		     }
		 }
	     }
	}
    }
    : boxed_column {
      label = "Bolt Assembly";
      : row {
	: edit_box {
	    label	 = "Member :";
	    memonic	 = "B";
	    key 	 = "memb_3";
	    color	 = black;
	}
	: edit_box {
	    label	 = "Edge :";
	    memonic	 = "g";
	    key 	 = "edge";
	}
	: edit_box {
	    label	 = "Pitch:";
	    memonic	 = "p";
	    key 	 = "pit#1";
	}
      }
      :row {
	: edit_box {
	    label	 = "Gauge Gap:";
	    memonic	 = "a";
	    key 	 = "gagg";
	}
	: edit_box {
	    label	 = "Gauge Line:";
	    memonic	 = "G";
	    key 	 = "gagl";
	}
      }
    }
    spacer_1;
    ok_cancel;
}
