// User Library Manager
// Date   : 1995.9.5
// Author : Lim Seok Woo

//dcl_settings : default_dcl_setting { audit_level = 0; }

Block : dialog {
   label = "USER BLOCK MANAGER";
   :row{
   : boxed_column {
     label = "Group Select";
     : popup_list {
             label       = "Main";
             key         = "main";
             width        = 22;
			 edit_width  = 14;
             fixed_width = true;
     }
     : popup_list {
             label       = "Sub ";
             key         = "sub";
			 width        = 22;
             edit_width  = 14;
             fixed_width = true;
     }
     : list_box {
         label = "Description";
           key          = "list";
           width        = 10;
           height       = 12;
     }
     : toggle {
           label    = "Option MSG";
           key      = "msg";
           mnemonic = "O";
     }
     : boxed_column {
       label = "Functions";
       :row{
         : button {
           label    = " Make ";
           key      = "make";
           mnemonic = "M";
		   width        = 8;
           fixed_width = true;
         }
         : button {
           label    = "Delete";
           key      = "delete";
           mnemonic = "D";
		   width        = 8;
           fixed_width = true;
         }
     }
     :row{
         : button {
           label    = "Insert";
           key      = "insert";
           mnemonic = "I";
		   width        = 9;
           fixed_width = true;
         }
         : button {
           label     = " Exit ";
           key       = "exit";
           mnemonic  = "x";
		   width        = 9;
           fixed_width = true;
           is_cancel = true;
         }
      }
     }
   }
   : column {
     : boxed_column {
       label = "Block Display";
       : row {
         : image_button {
           key          = "type1";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type2";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type3";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type4";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
       }
       : row {
         : image_button {
           key          = "type5";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type6";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type7";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type8";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
       }
       : row {
         : image_button {
           key          = "type9";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type10";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type11";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type12";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
       }
       : row {
         : image_button {
           key          = "type13";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type14";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type15";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type16";
           color        = 0;
           width        = 10;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
       }
     }
     :row{
       : text_part{
           label = "  Selected Filename : ";
       }
       : concatenation {
          width = 32;
         : text_part {
           key   = "dir";
         }
         : text_part {
           key   = "filename";
         }
     }
     }
     :row{
     : boxed_row {
       label = "Types";
         : button {
           label    = "Simple";
           key      = "simple";
           mnemonic = "S";
         }
         : button {
           label    = "Detail";
           key      = "detail";
           mnemonic = "t";
         }
         : button {
           label    = "  3D  ";
           key      = "3d";
           mnemonic = "3";
         }
      }
     : boxed_row {
       label = "Page";
         : button {
           label    = "Prev";
           key      = "prev";
           mnemonic = "P";
         }
         : button {
           label    = "Next";
           key      = "next";
           mnemonic = "N";
         }
     }
     }
   }
   }
}

// DOS
Block1 : dialog {
   label = "USER BLOCK MANAGER";
   :row{
   : boxed_column {
     label = "Group Select";
     : popup_list {
             label       = "Main";
             key         = "main";
             //width        = 22;
             edit_width  = 10;
             fixed_width = true;
     }
     : popup_list {
             label       = "Sub ";
             key         = "sub";
             //width        = 22;
             edit_width  = 10;
             fixed_width = true;
     }
     : list_box {
         label = "Description";
           key          = "list";
//           width        = 5;
           height       = 12;
     }
     : toggle {
           label    = "Option MSG";
           key      = "msg";
           mnemonic = "O";
     }
     : boxed_column {
       label = "Functions";
       :row{
         : button {
           label    = " Make ";
           key      = "make";
           mnemonic = "M";
 //                  width        = 8;
//           fixed_width = true;
         }
         : button {
           label    = "Delete";
           key      = "delete";
           mnemonic = "D";
//                   width        = 8;
//           fixed_width = true;
         }
     }
     :row{
         : button {
           label    = "Insert";
           key      = "insert";
           mnemonic = "I";
//                   width        = 9;
//           fixed_width = true;
         }
         : button {
           label     = " Exit ";
           key       = "exit";
           mnemonic  = "x";
//                   width        = 9;
//           fixed_width = true;
           is_cancel = true;
         }
      }
     }
   }
   : column {
     : boxed_column {
       label = "Block Display";
       : row {
         : image_button {
           key          = "type1";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type2";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type3";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type4";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
       }
       : row {
         : image_button {
           key          = "type5";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type6";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type7";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type8";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
       }
       : row {
         : image_button {
           key          = "type9";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type10";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type11";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type12";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
       }
       : row {
         : image_button {
           key          = "type13";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type14";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type15";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
         : image_button {
           key          = "type16";
           color        = 0;
           width        = 8;
           aspect_ratio = 0.7;
           //allow_accept = true;
         }
       }
     }
     :row{
       : text_part{
           label = "  Selected Filename : ";
       }
       : concatenation {
  //        width = 32;
         : text_part {
           key   = "dir";
         }
         : text_part {
           key   = "filename";
         }
     }
     }
     :row{
     : boxed_row {
       label = "Types";
         : button {
           label    = "Simple";
           key      = "simple";
           mnemonic = "S";
         }
         : button {
           label    = "Detail";
           key      = "detail";
           mnemonic = "t";
         }
         : button {
           label    = "  3D  ";
           key      = "3d";
           mnemonic = "3";
         }
      }
     : boxed_row {
       label = "Page";
         : button {
           label    = "Prev";
           key      = "prev";
           mnemonic = "P";
         }
         : button {
           label    = "Next";
           key      = "next";
           mnemonic = "N";
         }
     }
     }
   }
   }
}

Class : dialog {
  label = "CLASS DEFINITION";
  : boxed_row {
    label = "CLASS";
    : row {
      : boxed_column {
        label = "MAIN CLASS";
        : column {
          : list_box {
            key          = "mList";
            width        = 17;
            height       = 10;
          }
        }
        : column {
          : row {
            : text_part {
              label = "Name ";
            }
            : edit_box {
              key        = "mEdit";
              edit_width = 15;
              edit_limit = 15;
            }
          }
        }
      }
      : boxed_column {
        label = "SUB CLASS";
        : column {
          : list_box {
            key          = "sList";
            width        = 17;
            height       = 10;
          }
        }
        : column {
          : row {
            : text_part {
              label = "Name ";
            }
            : edit_box {
              key        = "sEdit";
              edit_width = 15;
              edit_limit = 15;
            }
          }
        }
      }
    }
  }
  : boxed_row {
    label = "BLOCK";
    : column {
      //: row {
	  :concatenation {
        : text_part {
          label = "Name :";
        }
        : edit_box {
          key        = "bkEdit";
          edit_width = 8;
          edit_limit = 8;
        }
      }
    }
    : column {
      //: row {
	  :concatenation {
        : text_part {
          label = "Note :";
        }
        : edit_box {
          key        = "bkNote";
          edit_width = 10;
          edit_limit = 10;
        }
      }
    }
    : column {
      : popup_list {
        label       = "Type";
        key         = "bkType";
        edit_width  = 2;
        fixed_width = true;
      }
    }
  }
  spacer_1;
  : row {
    : button {
      label    = "Make";
      key      = "make";
      mnemonic = "M";
	  width  = 10;
    }
    : button {
      label     = "Cancel";
      key       = "cancel";
      is_cancel = true;
	  width  = 10;
    }
  }
  spacer_1;
}

bExist : dialog {
  label = "WARNING";
  : paragraph {
    : text_part {
      label = " This block file already exists !!! ";
    }
    : text_part {
      label = " Do you want to replace it with the new block ? ";
    }
  }
  spacer_1;
  : row {
    fixed_width = true;
    alignment   = centered;
    : button {
      label    = "Replace";
      mnemonic = "R";
      key      = "yes";
      width    = 8;
    }
    : spacer {
      width = 2;
    }
    : default_button {
      label = "Cancel";
      key   = "no";
      width = 8;
    }
  }
} // end bExist

bDir : dialog {
   label = "Directory Information";
   : column {
     : list_box {
       width        = 15;
       label        = "Directories:";
       key          = list_dirs;
       allow_accept = false;
     }
   }
}
