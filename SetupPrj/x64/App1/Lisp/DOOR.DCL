//----------------------------------------------------------------------------
//
//   DOOR.DCL   Version 1.0
//
//   Copyright (C) 1990/3 by Choice
//
//----------------------------------------------------------------------------


dcl_settings : default_dcl_settings { audit_level = 0; }

Current_options : boxed_column {
      label = "Current Options";
        : row {
			: image_button {
				fixed_width = true;
				key = "current_doortype";
				height       = 7.06;
				aspect_ratio = 1.33;
				color        = 0;
			}
			: column {
				spacer;
				spacer;
				: radio_button {
						label = "Detail";
						mnemonic = "D";
						key = "main_detail";
				}
				spacer;
				: radio_button {
						label = "Simple";
						mnemonic = "S";
						key = "main_simple";
				}
				spacer_1;
			}
		}
	    : button {
		    label = "Select Door Type...";
			mnemonic = "S";
	        key = "select_door";
		}

}
/////////////////////////////////////////////////////////////////////////////////////////////////////

Door_options1 : column {
  : boxed_column {
    label = "Door Options";
    : edit_box {
        label = "Door Size:";
        key = "doorsize";
        edit_width = 10;
        edit_limit = 10;
    }
    : row {
      : radio_button {
          label = "Auto Pick:";
          key = "autopick";
          mnemonic = "P";
      }
      : edit_box {
          key = "autopick_dist";
          edit_width = 10;
          edit_limit = 10;
      }
    }
    : radio_button {
           label = "Base Point";
           key = "basepoint";
           mnemonic = "B";
    }
  }
  : boxed_column {
    label = "Layer / Color";
    : row {
            : button {
                label = "Door Layer ";
                mnemonic = "D";
                key = "door_layer";
            }
            : text {
                key = "door_layer_t";
                width = 10;
            }

    }
    : row {
            : text {
                    label = "Door  Color:";
                    key  = "door_color";
					width = 12;
            }
            : image_button {
                fixed_width = true;
                key = "door_color_i";
                height = 1.2;
                aspect_ratio = 1.5;
            }
            : text      {
            key = "door_color_t";
            width = 8;
            }
    }
    : row {
            : text {
                label = "Frame Color:";
                key = "frame_color";
				width = 12;
            }
            : image_button {
                fixed_width = true;
                key = "frame_color_i";
                height = 1.2;
                aspect_ratio = 1.5;
            }
            : text {
                key = "frame_color_t";
                width = 8;
            }
    }
    : row {
            : text {
                label = "Sill  Color:";
                key = "sill_color";
				width = 12;
            }
            : image_button {
                fixed_width = true;
                key = "sill_color_i";
                height = 1.2;
                aspect_ratio = 1.5;
            }
            : text {
                key = "sill_color_t";
                width = 8;
            }
    }
	}
}






///////////////////////////////////////////////////////////////////////////////////////////////////////
Door_options3 : boxed_column {
    label = "Door Options";
    : edit_box {
        label = "Door Size:";
        key = "doorsize";
        edit_width = 10;
        edit_limit = 10;
    }
    : row {
      : radio_button {
          label = "Auto Pick:";
          key = "autopick";
          mnemonic = "P";
      }
      : edit_box {
          key = "autopick_dist";
          edit_width = 10;
          edit_limit = 10;
      }
    }
    : radio_button {
           label = "Base Point";
           key = "basepoint";
           mnemonic = "B";
    }

    : row {
            : button {
                label = "Door Layer ";
                mnemonic = "D";
                key = "door_layer";
            }
            : text {
                key = "door_layer_t";
                width = 10;
            }

    }
    : row {
            : text {
                    label = "Door  Color:";
                    key  = "door_color";
					width = 12;
            }
            : image_button {
                fixed_width = true;
                key = "door_color_i";
                height = 1.2;
                aspect_ratio = 1.5;
            }
            : text      {
            key = "door_color_t";
            width = 8;
            }
    }
    : row {
            : text {
                label = "Frame Color:";
                key = "frame_color";
				width = 12;
            }
            : image_button {
                fixed_width = true;
                key = "frame_color_i";
                height = 1.2;
                aspect_ratio = 1.5;
            }
            : text {
                key = "frame_color_t";
                width = 8;
            }
    }
    : row {
            : text {
                label = "Sill  Color:";
                key = "sill_color";
				width = 12;
            }
            : image_button {
                fixed_width = true;
                key = "sill_color_i";
                height = 1.2;
                aspect_ratio = 1.5;
            }
            : text {
                key = "sill_color_t";
                width = 8;
            }
    }
    : button {
        label = "Select Door Type...";
        mnemonic = "S";
        key = "select_door";
    }
}

Door_options4 : boxed_column {
    label = "Door Options";
        : row {
            : text {
                label = "Door Size 2:";
            }
            : edit_box {
                key = "Door_size_edit1";
                edit_width = 10;
                edit_limit = 10;
            }
        }
        : row {
            : text {
                label = "Door Size 1:";
            }
            : edit_box {
                key = "Door_size_edit2";
                edit_width = 10;
                edit_limit = 10;
            }
        }
        : row {
                : radio_button {
                    label = "Auto Pick:";
                    key = "Door_Auto_Pick";
                    mnemonic = "P";
                }
                : edit_box {
                    key = "Door_Auto_Pick_edit";
                    edit_width = 10;
                    edit_limit = 10;
                }
        }
       : radio_button {
           label = "Base Point";
           key = "Door_Base_Point";
           mnemonic = "B";
       }

        : row {
            : button {
                label = "Door Layer ";
                mnemonic = "L";
                key = "Door_layer_butt";
            }
            : text {
                key = "Door_layer_edit";
                width = 11;
            }

        }
        : row {
            : button {
                label = "Door  Color:";
                mnemonic = "C";
                key = "Door_color_butt";
            }
            : image_button {
                fixed_height = true;
                key = "Door_layer_imageC";
                height = 1.2;
                aspect_ratio = 1.5;
            }
            : text      {
                key = "Door_color_txt";
                width = 8;
            }
        }
        : row {
            : button {
                label = "Frame Color:";
                mnemonic = "F";
                key = "Door_framecolortil";
            }
            : image_button {
                fixed_width = true;
                key = "Door_framecolorimg";
                height = 1.2;
                aspect_ratio = 1.5;
            }
            : text {
                key = "Door_framecolortxt";
                width = 8;
            }
        }
        : row {
            : button {
                label = "Sill Color:";
                mnemonic = "l";
                key = "Door_sillcolortil";
            }
            : image_button {
                fixed_width = true;
                key = "Door_sillcolorimg";
                height = 1.2;
                aspect_ratio = 1.5;
            }
            : text_part {
                key = "Door_sillcolortxt";
                width = 8;
            }
        }
    : button {
        label = "Select Door Type...";
        mnemonic = "S";
        key = "select_door";
    }
}
///////////////////////////////////////////////////////////////////////////////////////////////////////

wall_modify_options : boxed_column {
    label = "Wall Trim Type";
    : row {
        : image_button {
            fixed_width = true;
            key = "walltrim1";
            height = 2.7;
            aspect_ratio = 1.33;
            color = 0;
        }
        : image_button {
            fixed_width = true;
            key = "walltrim2";
            height = 2.7;
            aspect_ratio = 1.33;
            color = 0;
        }
        : image_button {
            fixed_width = true;
            key = "walltrim3";
            height = 2.7;
            aspect_ratio = 1.33;
            color = 0;
        }
        : image_button {
            fixed_width = true;
            key = "walltrim4";
            height = 2.7;
            aspect_ratio = 1.33;
            color = 0;
        }
    }
    : row {
        : edit_box {
            key = "finish_width";
            label = "Finish Width:";
            mnemonic = "D";
            edit_width = 4;
            edit_limit = 4;
        }
        : toggle {
            label = "Full";
            key = "finish_full";
            mnemonic = "F";
        }
    }
}

frame_options : boxed_column {
    label = "Frame Options";
    : column {
        : row {
            fixed_width = true;
            width = 33;
           : image_button {
                key = "doorframe1";
                fixed_width = true;
                fixed_height = true;
                width = 5;
                height = 3;
                aspect_ratio = 1.33;
                color = 0;
            }
            : image_button {
                key = "doorframe2";
                fixed_width = true;
                fixed_height = true;
                width = 5;
                height = 3;
                aspect_ratio = 1.33;
                color = 0;
            }
            : image_button {
                key = "doorframe3";
                fixed_width = true;
                fixed_height = true;
                width = 5;
                height = 3;
                aspect_ratio = 1.33;
                color = 0;
            }
            : image_button {
                key = "doorframe4";
                fixed_width = true;
                fixed_height = true;
                width = 5;
                height = 3;
                aspect_ratio = 1.33;
                color = 0;
            }
			: radio_column {
			    label = "Type";
				: radio_button {
					label = "Wood  ";
					mnemonic = "W";
					key = "woodframe";
				}
				: radio_button {
					label = "Steel ";
					mnemonic = "s";
					key = "steelframe";
				}
			}

        }
        : row {
      /*      : edit_box {
                label = "GapSize:";
                key = "frame_gapsize";
                mnemonic = "G";
                edit_width = 3;
                edit_limit = 3;
            }
		*/
		  : concatenation {
             : edit_box {
                label       = "Size:";
                key         = "framesize";
                mnemonic    = "i";
                fixed_width = true;
				width = 10;
                edit_width  = 3;
                edit_limit  = 3;
            }
           : toggle {
                label       = "Full  ";
                key         = "framefull";
                mnemonic    = "D";
            }
            : edit_box {
                label       = "Margin";
                key         = "frame_margin";
                mnemonic    = "M";
                fixed_width = true;
				width = 10;
                edit_limit  = 4;
                edit_width  = 4;
            }
		}
        }
    }
}

sill_options : boxed_column {
    label = "Sill_Options";
      spacer;
    : row {
      key = "Door_sillkey";
	  :	column {
        : image_button {
            key         = "none";
            fixed_width = true;
            fixed_height = true;
            width = 9;
            height = 5;
        }
  		: text { label       = "     None"; }
	  }
      :	column {
	    : image_button {
            key         = "sill";
            fixed_width = true;
            fixed_height = true;
            width = 9;
            height = 5;
        }
  		: text { label       = "    Sill"; }
	  }
      :	column {
        : image_button {
            key         = "threshold";
            fixed_width = true;
            fixed_height = true;
            width = 9;
            height = 5;
        }
  		: text { label       = "  Threshold"; }
	  }
    }
}

door1 : dialog {
    label = "DOOR PLAN DRAW";
    : row {
        : column {
            Current_options;
            wall_modify_options;
        }
      Door_options1;
    }
    : row {
       frame_options;
       sill_options;
    }
    ok_cancel; //_help;
}

door2 : dialog {
    label = "DOOR DRAW";
    : row {
        : column {
            Current_options;
            wall_modify_options;
        }
        Door_options2;
    }
    : row {
        frame_options;
        sill_options;
    }
//    ok_cancel; //_help;
}

