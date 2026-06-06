width : dialog {
    label = "STREET CORNER DRAW";
    :row {
	//: spacer {	width = 1;	}
	: image {
        key    = "st";
        width  = 12;
		height  = 5;
		//fixed_width = true;
		fixed_height = true;
       // aspect_ratio = 0.9;
	}
	: image {
        key    = "st1";
        width  = 12;
		height  = 5;
		//fixed_width = true;
		fixed_height = true;
       // aspect_ratio = 0.9;
	}
    //	spacer;
    //: spacer {	width = 1;	}
  }
  spacer;
	:row {
		:column {
			label = "A Street Width";
			: radio_button {
				label    = "4m <= A < 6m";
				key      = "AStrWid0";
			}
			: radio_button {
				label    = "6m <= A < 8m";
				key      = "AStrWid1";
			}
		}
		spacer_1;
		:column {
			label = "B Street Width";
			: radio_button {
				label    = "4m <= B < 6m";
				key      = "BStrWid0";
			}
			: radio_button {
				label    = "6m <= B < 8m";
				key      = "BStrWid1";
			}
		}
	}
    spacer_1;
    ok_cancel;
} // end dialog - col
