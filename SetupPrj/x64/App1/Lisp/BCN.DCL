dcl_settings : default_dcl_settings { audit_level = 0; }

bcn
: dialog {
    label = "CADPower Variable Setting";
	: row {
		: boxed_column {
			: image_button {
				key    = "sld1";
				color  = 0;
				width  = 24;
				height  = 9;
				aspect_ratio = 0.9;
			}
			: boxed_column {
				: radio_button {
					label    = "Plan";
					key      = "pla";
					mnemonic = "P";
				}
				: radio_button {
					label    = "Elevation";
					key      = "elv";
					mnemonic = "E";
				}
			}
			: boxed_column {
				: radio_button {
					label    = "Base point";
					key      = "base";
					mnemonic = "B";					
				}
				: radio_button {
					label    = "Line middle point";
					key      = "auto";
					mnemonic = "L";
				}
			}
		}
        : column {
		: boxed_column {
			: edit_box {
				label = "balcony  Width";
				key = "bw";
				mnemonic = "W";
				//width = 32;
				edit_width = 8;
				edit_limit = 8;
			}
			: edit_box {
				label = "balcony  Depth";
				key = "bd";
				mnemonic = "D";
				//width = 32;
				edit_width = 8;
				edit_limit = 8;
			}
			: edit_box {
				label = "balcony  Thick";
				key = "bt";
				mnemonic = "T";
				//width = 32;
				edit_width = 8;
				edit_limit = 8;
			}
			: edit_box {
				label = "balcony  Height";
				key = "bh";
				mnemonic = "H";
				//width = 32;
				edit_width = 8;
				edit_limit = 8;
			}
			: edit_box {
				label = "handRail  width";
				key = "hw";
				mnemonic = "R";
				//width = 32;
				edit_width = 8;
				edit_limit = 8;
			}
			: edit_box {
				label = "handrAil  height";
				key = "hh";
				mnemonic = "A";
				//width = 32;
				edit_width = 8;
				edit_limit = 8;
			}
		spacer;
		}
        : boxed_column {
		    : row {
				: toggle {
					label    = "Tile";
					key      = "hat";
					mnemonic = "T";
					edit_width = 15;
				}
				: edit_box {
					label = "Tile Size";
					key = "size";
					edit_width = 8;
					edit_limit = 8;
				}
			}
			: row {
				: button {
					label    = "Layer";
					key      = "lay";
					width = 10;
				}
				: text{
					key       = "layer";
					//width = 8;
				}
			}
		}
			:ok_cancel : row {
				: row {
					fixed_width = true;
					alignment = centerd;
					:spacer	{	width = 2;	}
					:ok_button	{	width = 10;	}
				//	:spacer	{	width = 10;	}
					:cancel_button	{	width = 10;	}
					:spacer	{	width = 2;	}
				}
			}
		}
	} // row
//		ok_cancel;
}
