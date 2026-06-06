//
//    CPSET.DCL
//
//    (C) Copyright 1996 by GUNCAD CO.
//
//    Create By Sung-Rok	  1996/ 9/06
//    Update By Eun-Joung	  1996/10/08
//
//    Description
//
//
//    REVISION
//
//


cpset
: dialog {
    aspect_ratio = 0;
    label = "CADPower Variable Setting";
	: boxed_column {
		: row {
			: button {
				label = "Menu File";
				mnemonic = "F";
				key = "menu";
				width = 18;
				fixed_width = ture;
			}
			: toggle {
				key = "menu_ox";
			}
			: text {
				key = "menu_file";
				width = 30;
				fixed_width = ture;
			}
		} //end row
		: row {
			: button {
				label = "Sheet Manager";
				mnemonic = "h";
				key = "sht_mng";
				width = 18;
				fixed_width = ture;
			}
			: toggle {
				key = "sheet_ox";
			}
			: text {
				key = "sheet";
				width = 30;
				fixed_width = ture;
			}
		}
		: row {
			: button {
				label = "Layer Manager";
				mnemonic = "a";
				key = "lay_mng";
				width = 18;
				fixed_width = true;
			}
			: toggle {
				key = "layer_ox";
			}
			: text {
				key = "layer";
				width = 30;
				fixed_width = ture;
			}
		}
		: row {
			//:concatenation{
				: button {
					label       = "Dim Manager";
					mnemonic    = "i";
					key         = "dim_mng";
					width       = 18;
					fixed_width = true;
				}
				: toggle {
					//label = "Scale :";
					key = "scale_ox";
				}
			: text {
			    label = "         ";
				width = 7;
				fixed_width = ture;
			}
		//	}
			: toggle {
				label = "Set Dim";
				key = "dim_ox";
				mnemonic = "D";
			} 
			:spacer	{ width = 2; }
			: toggle {
				label = "Purge";
				key = "purge_ox";
				mnemonic = "P";
			} 
		} 
		/*: row {
			: row {				  //
				label="Font";
			  :column {
			  	: row {
				: concatenation	{
					: toggle {
						label = "Font";
						key = "jin_ox";
						mnemonic = "o";
						width = 10;
					} 
					: popup_list {
						key = "jin";
						width = 15;
					}
				}
				spacer;
  		
				: button {
					label = "Add";
					key = "add";
				}
				: button {
					label = "Del";
					//mnemonic = "u";
					key = "del";
					//width = 20;
					//fixed_width = ture;
				}
				}
				: row {
					: edit_box {
						label = "Font Name";
						key = "font";
					//	width = 15;
						edit_width = 13;
					}
					//spacer;
					: edit_box {
						label = "Font File";
						key = "font1";
					//	width = 5;
						edit_width = 13;
					}
				}
			  }
			}
		}*/
	} //end boxed_column
	: boxed_column {
		: row {
			: button {
				label = "Update";
				mnemonic = "u";
				key = "update";
				width = 20;
				fixed_width = ture;
			}
			:spacer {
				width = 8;
			}
			: button {
				label = "Default";
				mnemonic = "l";
				key = "default";
				width = 20;
				fixed_width = true;
			}
		}//end row
	}
	spacer_1;
		ok_cancel;
    errtile;
}
