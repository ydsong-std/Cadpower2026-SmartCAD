
dimup : dialog {
    label = "Dimension Update";
     : row {
   : column {
		: boxed_column {
			label = "Scale";
			: edit_box {
				 label     = "Dim Scale :";
				 mnemonic  = D;
				 key       = "ss";
				 edit_width = 10;
			}
		/*	: edit_box {
				 label     = "Text Scale :";
				 mnemonic  = T;
				 key       = t1;
				 edit_width = 10;
			}*/
		}
		spacer;
		//: boxed_column {
        //     label = "Double dim gap & Dim block";
             : boxed_row {
			   label = "Dim block";
			   : radio_button {
                    label     = "Dot";
                    key       = "dd";
                }
               : radio_button {
                    label     = "Tick";
                    key       = "tt";
                }
               
             }
			 /*: boxed_row {
				 label = "How";
				 : toggle {
						label     = "Move Point";
						key       = "mm";
				 }
				 : toggle {
						label     = "Select All";
						key       = "s_a";
				 }
				 
				 
			//	 : button {
			//		   label    = "Move Point";
			//		   mnemonic = "M";
			//		   key      = "mm";
			//		   width     = 3;
			//	 }
				 
			 } */
        // }
     }
             : column {
               label = "Select Dim Color";
                   : row {
                       fixed_width = true;
                        : button {
                            fixed_width = true;
                            label = "Dim line";
                            mnemonic = "1";
                            key = "b11";
							width = 11;
                        }
                       : image_button {
                           fixed_height = true;
                           key = "i11";
                           height = 1.2;
                           aspect_ratio = 1.5;
                       }
                       : text      {
                           fixed_width = true;
                           key = "i11T";
                           width = 10;
                       }
                   }
                   : row {
                       fixed_width = true;
                        : button {
                            fixed_width = true;
                            label = "Ext line";
                            mnemonic = "2";
                            key = "b22";
							width = 11;
                        }
                       : image_button {
                           fixed_height = true;
                           key = "i22";
                           height = 1.2;
                           aspect_ratio = 1.5;
                       }
                       : text      {
                           fixed_width = true;
                           key = "i22T";
                           width = 10;
                       }
                   }
                   : row {
                       fixed_width = true;
                        : button {
                            fixed_width = true;
                            label = "Dim text";
                            mnemonic = "3";
                            key = "b33";
							width = 11;
                        }
                       : image_button {
                           fixed_height = true;
                           key = "i33";
                           height = 1.2;
                           aspect_ratio = 1.5;
                       }
                       : text      {
                           fixed_width = true;
                           key = "i33T";
                           width = 10;
                       }
                   }
              }
          }
          spacer_1;
          ok_cancel;
    }

