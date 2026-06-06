Win_Currents : boxed_column {
    label = "Current Options";
    fixed_width = true;
//    width = 40;
    : row {
        : image_button { 
			fixed_width = true; 
			key = "curr_win";
                        height = 8.50; 
			aspect_ratio = 1.33;
        }
		:spacer {	width = 2;	}

        : column {
            spacer;
            : radio_column {
                label = "Draw Type";
                fixed_width = true;
				width = 15;
                : radio_button { 
					fixed_width = true; 
					label = "Detail";
                    mnemonic = "D"; 
					key = "detail";
                }
                : radio_button { 
					fixed_width = true; 
					label = "Simple";
                    mnemonic = "S"; 
					key = "simple";
                }
            }
            spacer;
            : column {
                label = "Side Type ";
                key = "side_t";
				width = 15;
                : popup_list {
                    fixed_width = true;
                    key = "side";
                    list  = "Left\nRight\n";
                    popup_height = 4;
					edit_width = 10;
                }
			//	spacer;

            }
            spacer;
//            : radio_column {
//                fixed_width = true;
//                label = "Side Type ";
//                key = "side";
//                : radio_button {
//                    label = "Left";
//                    key   = "left_side";
//                    mnemonic = "L";
//                }
//                : radio_button {
//                    label = "Right";
//                    key   = "right_side";
//                    mnemonic = "R";
//                }
//            }
        }
    }
    : button {
//        fixed_width = true;
        label = "Select Window Type...";
        key = "select_window";
        mnemonic = "S";
    }
}

Win_wall_modify_options : boxed_column {
//    : toggle {
        label = "Wall Trim_Type";
        key = "wall_trim";
		width = 40;
//    }
    : row {
        : image_button {
            fixed_width = true;
            key = "wallopen1";
            height = 2.71;
            aspect_ratio = 1.33;
        }
        : image_button {
            fixed_width = true;
            key = "wallopen2";
            height = 2.71;
            aspect_ratio = 1.33;
        }
        : image_button {
            fixed_width = true;
            key = "wallopen3";
            height = 2.71;
            aspect_ratio = 1.33;
        }
        : image_button {
            fixed_width = true;
            key = "wallopen4";
            height = 2.71;
            aspect_ratio = 1.33;
        }
    }
    : row {
        fixed_width = true;
        : edit_box {
            fixed_width = true;
            key = "finish_width";
            label = "Finish Width";
            mnemonic = "k";
            edit_width = 13;
            edit_limit = 13;
        }
        spacer;
        spacer;
        : toggle {
            fixed_width = true;
            label = "Full_Size";
            key = "finish_full";
            mnemonic = "u";
        }
    }
}

Window_options : column {
    : boxed_column {
       label = "Window Options";
       fixed_width = true;
        : row {
            fixed_width = true;
            : edit_box {
                fixed_width = true;
                label = "Opening Size ";
                key = "winsize";
                edit_width = 10;
                edit_limit = 10;
            }
        }
        : row {
            //fixed_width = true;
            : row {
                :spacer{   width = 11;	  }
		: text {
                 // label = "Side 1";
                  key = "win_left_t";
                  text_width = 14;
                }
                : edit_box {
//                  fixed_width = true;
                    key = "win_left";
                    edit_width = 10;
                    edit_limit = 10;
                }
            }
        }
        : row {
            //fixed_width = true;
            : row {
		:spacer{   width = 11;	  }
                : text {
               //     label = "Side 2";
                    key = "win_right_t";
                    text_width = 14;
                }
                : edit_box {
//                    fixed_width = true;
                    key = "win_right";
                    edit_width = 10;
                    edit_limit = 10;
                }
            }
        }
        : row {
            fixed_width = true;
            : radio_column {
                fixed_width = true;
                spacer;
                : radio_button {
                    fixed_width = true;
                    label = "Auto Pick  ";
                    key = "autopick";
                    mnemonic = "P";
                }
                spacer;
                : radio_button {
                    fixed_width = true;
                    label = "Base Point";
                    key = "basepoint";
                    mnemonic = "B";
                }
                spacer;
            }
            : column {
                : edit_box {
                    fixed_width = true;
                    key = "autopick_dist";
                    edit_width = 10;
                    edit_limit = 10;
                }
            }
        }
	}
	: boxed_column {
		label = "Layer / Color";
        : row {
            fixed_width = true;
            : button {
                fixed_width = true;
                label = "Window Layer";
                mnemonic = "a";
                key = "win_layer";
            }
            : text_part {
                key = "win_layer_t";
                width = 10;
            }

        }
        : row {
            fixed_width = true;
            : text {
                label = "Window Color:";
				width = 13;
            }
            : image_button {
                fixed_height = true;
                key = "win_color_i";
                height = 1.2;
                aspect_ratio = 1.5;
            }
            : text {
                fixed_width = true;
                key = "win_color_t";
                width = 8;
            }
        }
        : row {
            fixed_width = true;
            : text {
                label = "Frame  Color:";
				width = 13;
            }
            : image_button {
                fixed_width = true;
                key = "frame_color_i";
                height = 1.2;
                aspect_ratio = 1.5;
            }
            : text {
                fixed_width = true;
                key = "frame_color_t";
                width = 8;
            }
        }
        : row {
            fixed_width = true;
            : text {
                label = "Sill   Color:";
				width = 13;
            }
            : image_button {
                fixed_width = true;
                key = "sill_color_i";
                height = 1.2;
                aspect_ratio = 1.5;
            }
            : text_part {
                fixed_width = true;
                key = "sill_color_t";
                width = 8;
            }
        }
    }
}

Win_frame_options : boxed_column {
    label = "Frame Options";
    :column  {	
        : column {
           : row {
				   fixed_width = true;
				   width = 20;
				: row {
				   : text {
						label = " Wood_Size";
						key = "woodframe_st";
					}
					: edit_box {
						key = "woodframe_s";
						//mnemonic = "z";
						edit_width = 5;
						edit_limit = 6;
					}
				  }
				 : toggle {
					label = "Full_Size";
					key = "woodframe_f";
					//mnemonic = "W";
				}
				:spacer	{width = 10;}
           }

           : row {
				   fixed_width = true;
				   width = 20;
				: row {
				   : text {
						label = "Steel_Size";
						key = "steelframe_st";
					}
					: edit_box {
						key = "steelframe_s";
						//mnemonic = "z";
						edit_width = 5;
						edit_limit = 6;
					}
				}
				: toggle {
					label = "Full_Size";
					key = "steelframe_f";
					//mnemonic = "S";
				}
				: edit_box {
					label = " Margin ";
					key = "frame_margin";
					mnemonic = "z";
					fixed_width = true;
				//    width = 24;
					edit_width = 6;
					edit_limit = 6;
				}
            }
        }
    }
}

Win_sill_options : boxed_column {
    fixed_width = true;
    label = "Win_Sill_Options";
    : radio_row {
        key = "sillkey";
		spacer_1;
		: column {
        : image_button {
       //     label = "None";
            mnemonic = "n";
            key = "none";
           fixed_width = true;
           fixed_height = true;
		   width = 10;
                   height = 3;
        }
		: text { label = "    None"; }
		}
		spacer_1;
		: column {
        : image_button {
      //      label = "Sill";
            mnemonic = "l";
            key = "sill";
           fixed_width = true;
           fixed_height = true;
		   width = 10;
                   height = 3;
        }
		: text { label = "    Sill"; }
		}
		spacer_1;
    }
}

Window : dialog {
    label = "WINDOW DRAW";
    : row {
        : column {
            Win_Currents;
            : row {
                Win_wall_modify_options;
                spacer_0;
            }
        }
        : column {
            fixed_width = true;
            Window_options;
        }
    }
    : row {
        Win_frame_options;
        Win_sill_options;
    }
//    spacer_1;
    ok_cancel_help;//_help;
//    errtile;
}
