
leader : dialog {
    label = "LEADER DRAW PROGRAM";
    : row {
        : boxed_column {
        label = "Leader Arrow Image";
            : image {
                key = "verdraw11";
                color = 0;
                height = 9.5;
                aspect_ratio = 1.00; //3333;
            }
        }

    : boxed_column {
        label = "Mark Option ";
        : column {
            : row {
                : image_button {
                        key = "1"; color = 0; height = 2.5; aspect_ratio = 1.3333;
                }
                : image_button {
                        key = "2"; color = 0; height = 2.5; aspect_ratio = 1.3333;
                }
                : image_button {
                        key = "3"; color = 0; height = 2.5; aspect_ratio = 1.3333;
                }
            }
            : row {
                : image_button {
                        key = "4"; color = 0; height = 2.5; aspect_ratio = 1.3333;
                }
                : image_button {
                        key = "5"; color = 0; height = 2.5; aspect_ratio = 1.3333;
                }
                : image_button {
                        key = "6"; color = 0; height = 2.5; aspect_ratio = 1.3333;
                }
            }
            : row {
                : image_button {
                        key = "7"; color = 0; height = 2.5; aspect_ratio = 1.3333;
                }
                : image_button {
                        key = "8"; color = 0; height = 2.5; aspect_ratio = 1.3333;
                }
                : image_button {
                        key = "9"; color = 0; height = 2.5; aspect_ratio = 1.3333;
                }
            }
        }
    }


    }

        : boxed_column {
            : boxed_row {
                label = "Leader Size Set";
                fixed_width = true;
                : edit_box {
                    label    = "Height";
                    key      = "lea_tex_size";
                    mnemonic = "T";
                    edit_width = 4;
                }
                : edit_box {
                    fixed_width = true;
                    label      = "Mark Size";
                    key        = "lea_mak_size";
                    mnemonic   = "M";
                    edit_width = 4;
                }
                : popup_list {
                  label       = "Style";
                  mnemonic    = "y";
                  key         = "t_style";
                  edit_width  = 10;
                  fixed_width = ture;
                }
                //:text {
                //    label     = "    ";
                //    width = 11;
                //}
                : edit_box {
                    fixed_width = true;
                    label       = "Text Angle";
                    key         = "led_angle";
                    mnemonic    = "A";
                    edit_width  = 4;
                }

            }
            : button {
                label    = "      LEADER DRAW TYPE SELECT...      ";
                key      = "leader_type";
//                mnemonic = "D";
            }

        }


    : row {
        : boxed_column {
            label = "Layer, Color";
            : row {
                fixed_width = true;
                : button {
                    label    = "Lead Layer";
                    key      = "s_name1";
                    mnemonic = "N";
					width = 15;
                }
                : text {
                    label     = "    ";
                    key        = "s_name2";
                    width = 5;
                }
                : image_button {
                    key    = "sl_image";
                    color  = 0;
                    width  = 3;
                    aspect_ratio = 0.9;
                }
                : text {
                    label = "BYLAYER";
                    key   = "sl_text";
                    width = 5;
                }
            }
            : row {
                fixed_width = true;
                : button {
                    label    = "Text Layer";
                    key      = "t_name1";
                    mnemonic = "N";
					width = 15;
                }
                : text {
                    label     = "    ";
                    key = "t_name2";
                    width = 5;
                }
                : image_button {
                    key    = "tl_image";
                    color  = 0;
                    width  = 3;
                    aspect_ratio = 0.9;
                }
                : text {
                    label = "BYLAYER";
                    key   = "tl_text";
                    width = 5;
                }
            }
        }
        : boxed_column {
            label = "Leader Angle, Length";
            fixed_width = true;
            : radio_row {
                : radio_button {
                    label      = "Free";
                    key        = "free_angle";
                    mnemonic = "F";
					width = 8;
                }
                : radio_button {
                    label      = "Fix Angle ";
                    key        = "fix_angle";
                    mnemonic = "F";
                }
                : edit_box {
                    key        = "lea_line_angle";
                    edit_width = 4;
                    mnemonic = "g";
                }
            }
            : radio_row {
                : radio_button {
                    label      = "Free";
                    key        = "lfree_length";
                    mnemonic = "F";
					width = 8;
                }
                : radio_button {
                    label      = "Fix Length";
                    key        = "lfix_length";
                    mnemonic = "F";
                }
                : edit_box {
                    key        = "lea_line_length";
                    edit_width = 4;
                    mnemonic = "g";
                }
            }
        }
    }
	spacer;

    ok_cancel;
} // end dialog - col

led_select : dialog {
   label = "LEADER DRAW SELECT";
   : boxed_column {
      : row {
          : image_button {
              key = "1";
              color = 0;
              height = 5.5;
              aspect_ratio = 1.3333;
          }
          : image_button {
              key = "2";
              color = 0;
              height = 5.5;
              aspect_ratio = 1.3333;
          }
          : image_button {
              key = "3";
              color = 0;
              height = 5.5;
              aspect_ratio = 1.3333;
          }
      }
      : row {
          : image_button {
              key = "4";
              color = 0;
              height = 5.5;
              aspect_ratio = 1.3333;
          }
          : image_button {
              key = "5";
              color = 0;
              height = 5.5;
              aspect_ratio = 1.3333;
          }
          : image_button {
              key = "6";
              color = 0;
              height = 5.5;
              aspect_ratio = 1.3333;
          }
      }
      : row {
          : image_button {
              key = "7";
              color = 0;
              height = 5.5;
              aspect_ratio = 1.3333;
          }
          : image_button {
              key = "8";
              color = 0;
              height = 5.5;
              aspect_ratio = 1.3333;
          }
          : image_button {
              key = "9";
              color = 0;
              height = 5.5;
              aspect_ratio = 1.3333;
          }
      }
   }
    ok_button; 
}


ltlib : dialog  {
     aspect_ratio = 0;
     label = "LEADER TEXT LIBRARY";
     : row {
         : list_box {
                       label = "Text Library";
                       key = "fp_list";
                       width =  54;
                       height = 10;
                       allow_accept = true;
         }
     }
     ok_cancel;
}
