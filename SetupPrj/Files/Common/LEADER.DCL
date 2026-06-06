
leader : dialog {
    label = "지시선 그리기";
    : row {
        : boxed_column {
        label = "지시선 미리보기";
            : image {
                key = "verdraw11";
                color = 0;
                height = 9.5;
                aspect_ratio = 1.00; //3333;
            }
        }

    : boxed_column {
        label = "화살촉 선택";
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
                fixed_width = true;        
                label = "지시선 설정";
            : row {
                : edit_box {
                    fixed_width = true;
alignment = right;
                    label    = "문자크기:";
                    key      = "lea_tex_size";
                    mnemonic = "T";
                    edit_width = 3;
                }
                : edit_box {                
                    fixed_width = true;
alignment = left;                    
                    label      = "화살크기:";
                    key        = "lea_mak_size";
                    mnemonic   = "M";
                    edit_width = 3;
                }
                : popup_list {
                  fixed_width = true;
alignment = right;                  
                  label       = "문자유형:";
                  mnemonic    = "y";
                  key         = "t_style";
                  edit_width  = 10;
                  fixed_width = ture;
                }
                : edit_box {
                    fixed_width = false;
alignment = right;                    
                    label       = "문자각도:";
                    key         = "led_angle";
                    mnemonic    = "A";
                    edit_width  = 3;
                }
            }
            : button {
                label    = "      지시선 유형 선택...      ";
                key      = "leader_type";
            }

        }
    : row {
        : boxed_column {
            label = "레이어, 색 설정";
            : row {
                fixed_width = true;
                : button {
                    label    = "지시선 레이어";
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
                    label    = "문자 레이어    ";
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
            label = "각도, 길이 지정";
            fixed_width = true;
            : radio_row {
                : radio_button {
                    label      = "화면지정";
                    key        = "free_angle";
                    mnemonic = "F";
					width = 8;
                }
                : radio_button {
                    label      = "고정각도:";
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
                    label      = "화면지정";
                    key        = "lfree_length";
                    mnemonic = "F";
					width = 8;
                }
                : radio_button {
                    label      = "고정길이:";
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
