dcl_settings : default_dcl_settings { audit_level = 0; }

bcn
: dialog {
    label = "발코니 그리기";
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
					label    = "평면";
					key      = "pla";
					mnemonic = "P";
				}
				: radio_button {
					label    = "입면";
					key      = "elv";
					mnemonic = "E";
				}
			}
			: boxed_column {
				: radio_button {
					label    = "기준점";
					key      = "base";
					mnemonic = "B";					
				}
				: radio_button {
					label    = "선의 중간";
					key      = "auto";
					mnemonic = "L";
				}
			}
		}
        : column {
		: boxed_column {
			: edit_box {
				label = "발코니 폭(W)";
				key = "bw";
				mnemonic = "W";
				//width = 32;
				edit_width = 8;
				edit_limit = 8;
			}
			: edit_box {
				label = "발코니 깊이(D)";
				key = "bd";
				mnemonic = "D";
				//width = 32;
				edit_width = 8;
				edit_limit = 8;
			}
			: edit_box {
				label = "발코니 두께(T)";
				key = "bt";
				mnemonic = "T";
				//width = 32;
				edit_width = 8;
				edit_limit = 8;
			}
			: edit_box {
				label = "발코니 높이(H)";
				key = "bh";
				mnemonic = "H";
				//width = 32;
				edit_width = 8;
				edit_limit = 8;
			}
			: edit_box {
				label = "난간 폭(R)";
				key = "hw";
				mnemonic = "R";
				//width = 32;
				edit_width = 8;
				edit_limit = 8;
			}
			: edit_box {
				label = "난간 높이(L)";
				key = "hh";
				mnemonic = "L";
				//width = 32;
				edit_width = 8;
				edit_limit = 8;
			}
			: edit_box {
				label = "슬라브 두께(S)";
				key = "sh";
				mnemonic = "S";
				//width = 32;
				edit_width = 8;
				edit_limit = 8;
			}			
		spacer;
		}
        : boxed_column {
		    : row {
				: toggle {
					label    = "타일";
					key      = "hat";
					mnemonic = "T";
					edit_width = 15;
				}
				: edit_box {
					label = "타일 간격";
					key = "size";
					edit_width = 8;
					edit_limit = 8;
				}
			}
			: row {
				: button {
					label    = "레이어";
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
