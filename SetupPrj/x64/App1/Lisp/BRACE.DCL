angle : dialog {
    label = " BRACE DRAW  ";
    : row {
	: list_box {
	    label	 = "Steel List";
	    key 	 = "s_list";
	    mnemonic	 = "L";
	    width	 = 18;
	    height	 = 6;
	    allow_accept = true;
	}
	: column {
	    spacer_1;
	    : row {
		: boxed_column {
		    label = "Brace Size";
		    : edit_box {
			label	  = "Width (mm):";
			key	  = "width";
			mnemonic  = "W";
			edit_width     = 4;
			edit_limit     = 4;
			alignment = left;
		    }
		    :edit_box {
			label	  = "Flange Thk (mm):";
			key	  = "flange";
			mnemonic  = "T";
			edit_width     = 4;
			edit_limit     = 4;
			alignment = left;
		    }
		    :edit_box {
			label	  = "Filler Pitch :";
			key	  = "filler";
			mnemonic  = "S";
			edit_width     = 4;
			edit_limit     = 4;
			alignment = left;
		    }
		    :popup_list {
			label	  = "Brace Type";
			mnemonic  = "B";
			key	  = "mem";
			list="X\n/\n\\";
			alignment = left;
		    }
		}

	    }
	}
    }
    : row {
	: boxed_column {
	    label = "Gap of Center Line";
	    : edit_box {
		label = "First :";
		mnemonic  = "F";
		key = "hei1";
		width	  = 4;
	    }
	    : edit_box {
		label	  = "Second:";
		mnemonic  = "e";
		key	  = "hei2";
		width	  = 4;
	    }
	    : edit_box {
		label	  = "Third :";
		key	  = "hei3";
		mnemonic  = "h";
		width	  = 4;
	    }
	    : edit_box {
		label	  = "Forth :";
		mnemonic  = "F";
		key	  = "hei4";
		width	  = 4;
	    }
	}
	: boxed_column {
	    : text {
	       label	 = "Bolt Spec";
	    }
	    : edit_box {
		label	  = "Member       :";
		key	  = "memb_2";
		mnemonic  = "M";
		edit_width     = 6;
		edit_limit     = 6;
		color	  = black;
	    }
	    : edit_box {
		label	  = "Edge Dist(mm):";
		mnemonic  = "g";
		key	  = "edge";
		edit_width     = 6;
		edit_limit     = 6;
	    }
	    : edit_box {
		label	  = "Pitch    (mm):";
		mnemonic  = "P";
		key	  = "pit#1";
		edit_width     = 6;
		edit_limit     = 6;
	    }
	}
    }
    ok_cancel;

}
