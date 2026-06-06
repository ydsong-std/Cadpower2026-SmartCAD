an : dialog {
    label = "SITE_ANALISYS PROGRAM";
    : column {
      :row{
       :column{
        : edit_box {
            label      = "Text height:";
            key        = "textsize";
            mnemonic   = "T";
            edit_width = 10;
        }
        : edit_box {
            label      = "Text Decimal:";
            key        = "textdec";
            mnemonic   = "D";
            edit_width = 10;
        }
        : popup_list {
          label       = "Text Style:";
          mnemonic    = "y";
          key         = "sn_style";
          edit_width  = 10;
          fixed_width = ture;
        }
       }
	   spacer;
        : column {
              spacer;
                : radio_button {
                    label    = "Point draw";
                    key      = "pointdraw";
                    mnemonic = "P";
				}
                : radio_button {
                    label    = "Boundary Draw";
                    key      = "selectdraw";
                    mnemonic = "B";
                }
              spacer;
        }
      }
        : boxed_column {
            label = "Layer, Color Setting";
            : row {
                : button {
                    label    = "Site Layer";
                    key      = "s_name1";
                    mnemonic = "L";
					width = 13;
                }
                : text{
                    key        = "s_name2";
                    width = 8;
                }
                : text{
                    label= "Site Color:";
					width = 10;
                }
                : image_button {
                    key    = "sl_image";
                    color  = 0;
                    width  = 3;
                    aspect_ratio = 0.9;
                }
                : text {
                    key        = "sl_text";
                    width      = 8;
                }
            }
            : row {
                : button {
                    label    = "Text Layer";
                    key      = "t_name1";
                    mnemonic = "e";
					width = 13;
                }
                : text {
                    key        = "t_name2";
                    width = 8;
                }
                : text{
                    label= "Text Color:";
					width = 10;
                }
                : image_button {
                    key    = "tl_image";
                    color  = 0;
                    width  = 3;
                    aspect_ratio = 0.9;
                }
                : text {
                    key        = "tl_text";
                    width      = 8;
                }
            }
        }
    }

    : row {
        : image_button {
            key         = "verdraw";
            color        = 0;
            height       = 8.5;
            aspect_ratio = 1.3333;
        }
        : image_button {
            key         = "hordraw";
            color        = 0;
            height       = 8.5;
            aspect_ratio = 1.3333;
        }
    }
    spacer_1;
    ok_cancel; //_help;
    errtile;
} // end dialog - col

col_layer_dcl : dialog {
    subassembly = 0;
    label = "SELECT LAYER";
    initial_focus = "listbox";
    : concatenation {
        children_fixed_width = true;
        key = "clayer";
        : text_part {
            label      = "Current Layer: ";
            mnemonic   = "C";
            width      = 15;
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
            label      = "Layer Name";
            mnemonic   = "L";
            width      = 34;
        }
        : text {
            label      = "State";
            mnemonic   = "S";
            width      = 9;
        }
        : text {
            label      = "Color";
            mnemonic   = "o";
            width      = 8;
        }
        : text {
            label      = "Linetype";
            mnemonic   = "i";
            width      = 12;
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
                mnemonic = "e";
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
