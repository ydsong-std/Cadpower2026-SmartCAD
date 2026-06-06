dcl_settings : default_dcl_settings { audit_level = 0; }

acad_hatch_name : dialog {
    label = "CHOOSE HATCH PATTERN";
    aspect_ratio = 0;
    // If you don't box this, it fits on EGA
    : row {
            fixed_width = true;
            alignment = centered;
    }
    : column {
        : row {
            : column {
                : icon_image {
                  key         = /*MSG0*/"0";
                  width = 12;
                  aspect_ratio = 0.75;
                }
                : text {
                    key = /*MSG0*/"il0";
                    width = 12;
                }
            }
            : column {
                : icon_image {
                  key         = /*MSG0*/"1";
                  width = 12;
                  aspect_ratio = 0.75;
                }
                : text {
                    key = /*MSG0*/"il1";
                    width = 12;
                }
            }
            : column {
                : icon_image {
                  key         = /*MSG0*/"2";
                  width = 12;
                  aspect_ratio = 0.75;
                }
                : text {
                    key = /*MSG0*/"il2";
                    width = 12;
                }
            }
        }
        : row {
            : column {
                : icon_image {
                  key         = /*MSG0*/"3";
                  width = 12;
                  aspect_ratio = 0.75;
                }
                : text {
                    key = /*MSG0*/"il3";
                    width = 12;
                }
            }
            : column {
                : icon_image {
                  key         = /*MSG0*/"4";
                  width = 12;
                  aspect_ratio = 0.75;
                }
                : text {
                    key = /*MSG0*/"il4";
                    width = 12;
                }
            }
            : column {
                : icon_image {
                  key         = /*MSG0*/"5";
                  width = 12;
                  aspect_ratio = 0.75;
                }
                : text {
                    key = /*MSG0*/"il5";
                    width = 12;
                }                       
            }
        }
        : row {
            : column {
                : icon_image {
                  key         = /*MSG0*/"6";
                  width = 12;
                  aspect_ratio = 0.75;
                }
                : text {
                    key = /*MSG0*/"il6";
                    width = 12;
                }
            }
            : column {
                : icon_image {
                  key         = /*MSG0*/"7";
                  width = 12;
                  aspect_ratio = 0.75;
                }
                : text {
                    key = /*MSG0*/"il7";
                    width = 12;
                }
            }
            : column {
                : icon_image {
                  key         = /*MSG0*/"8";
                  width = 12;
                  aspect_ratio = 0.75;
                }
                : text {
                    key = /*MSG0*/"il8";
                    width = 12;
                }
            }
        }
    }
    ok_cancel;
}



wall_hatch : dialog {
    label = "WALL HATCH PATTERN";
    aspect_ratio = 0;
	spacer_1;
	: column{
    : row {
        : column {
            : icon_image {
              key         = /*MSG0*/"0";
              width = 12;
              aspect_ratio = 0.75;
            }
            : text {
                key = /*MSG0*/"il0";
                width = 12;
            }
        }
        : column {
            : icon_image {
              key         = /*MSG0*/"1";
              width = 12;
              aspect_ratio = 0.75;
            }
            : text {
                key = /*MSG0*/"il1";
                width = 12;
            }
        }
    }
	: row {
        : column {
            : icon_image {
              key         = /*MSG0*/"2";
              width = 12;
              aspect_ratio = 0.75;
            }
            : text {
                key = /*MSG0*/"il2";
                width = 12;
            }
        }
        : column {
            : icon_image {
              key         = /*MSG0*/"3";
              width = 12;
              aspect_ratio = 0.75;
            }
            : text {
                key = /*MSG0*/"il3";
                width = 12;
            }
        }
    }
	}
		spacer_1;
    ok_cancel;
}





acad_hatch_name1 : dialog {
    label = "CHOOSE HATCH PATTERN";
    aspect_ratio = 0;
    // If you don't box this, it fits on EGA
    : row {
            fixed_width = true;
            alignment = centered;
        : text {
            label = "NOTE: * Patterns Not to Scale.";
        }
    }
    : column {
        : row {
            : column {
                : icon_image {
                  key         = /*MSG0*/"0";
                }
                : text {
                    key = /*MSG0*/"il0";
                    width = 12;
                }
            }
            : column {
                : icon_image {
                  key         = /*MSG0*/"1";
                }
                : text {
                    key = /*MSG0*/"il1";
                    width = 12;
                }
            }
            : column {
                : icon_image {
                  key         = /*MSG0*/"2";
                }
                : text {
                    key = /*MSG0*/"il2";
                    width = 12;
                }
            }
            : column {
                : icon_image {
                  key         = /*MSG0*/"3";
                }
                : text {
                    key = /*MSG0*/"il3";
                    width = 12;
                }
            }
        }
        : row {
            : column {
                : icon_image {
                  key         = /*MSG0*/"4";
                }
                : text {
                    key = /*MSG0*/"il4";
                    width = 12;
                }
            }
            : column {
                : icon_image {
                  key         = /*MSG0*/"5";
                }
                : text {
                    key = /*MSG0*/"il5";
                    width = 12;
                }
            }
            : column {
                : icon_image {
                  key         = /*MSG0*/"6";
                }
                : text {
                    key = /*MSG0*/"il6";
                    width = 12;
                }
            }
            : column {
                : icon_image {
                  key         = /*MSG0*/"7";
                }
                : text {
                    key = /*MSG0*/"il7";
                    width = 12;
                }
            }
        }
        : row {
            : column {
                : icon_image {
                  key         = /*MSG0*/"8";
                }
                : text {
                    key = /*MSG0*/"il8";
                    width = 12;
                }
            }
            : column {
                : icon_image {
                  key         = /*MSG0*/"9";
                }
                : text {
                    key = /*MSG0*/"il9";
                    width = 12;
                }
            }
            : column {
                : icon_image {
                  key         = /*MSG0*/"10";
                }
                : text {
                    key = /*MSG0*/"il10";
                    width = 12;
                }
            }
            : column {
                : icon_image {
                  key         = /*MSG0*/"11";
                }
                : text {
                    key = /*MSG0*/"il11";
                    width = 12;
                }
            }
        }
    }
    spacer_1;
    : row {
        fixed_width = true;
        alignment = centered;
        prev_button;
        : spacer { width = 2; }
        next_button;
        : spacer { width = 2; }
        cancel_button;
    }
}


next_button : button {
        label           = "Next";
        key             = /*MSG0*/"next";
        mnemonic        = /*MSG60*/"N";
        fixed_width     = true;
        width           = 9;
        vertical_alignment = centered;
        horizontal_alignment = centered;
}


prev_button : button {
        label           = "Previous";
        key             = /*MSG0*/"previous";
        mnemonic        = /*MSG62*/"P";
        fixed_width     = true;
        width           = 8;
        vertical_alignment = centered;
        horizontal_alignment = centered;
}

phatch : dialog {
    label = "HATCH DRAW";
    : column {
        : row {
            fixed_width  = true;
            : boxed_column {
                fixed_width  = true;
                label = "Hatch Pattern";
                : image {
                    fixed_width  = true;
                    key          = "h_image";
                    color        = 0;
                    width = 24	;
					height = 9;
                    aspect_ratio = 1.333;
                }
                : row {
                    : text {
                        label = "Pattern:";
                        width = 6;
                    }
                    : text {
                        label = "BYLAYER";
                        key   = "hatch_text";
                        width = 10;
                    }
                }
            }
            : column {
                : boxed_column {
                    label = "Hatch Layer";
                    : row {
                        : button {
                            label    = "Layer  Name";
                            key      = "phat_l_name1";
                            mnemonic = "N";
                        }
                        : text {
                            key        = "phat_l_name2";
                            width = 10;
                        }
                    }
                    : row {
                        : image_button {
                            key    = "phat_lay_image";
                            width  = 3;
                            fixed_width = true;
                            aspect_ratio = 1;
                        }
                        : text {
                            key   = "lay_text";
                            width = 10;
                        }
                    }
                } // end boxed_column
                /*: boxed_column {
                    label = "Hatching Style";
                    : row {
                        : radio_column {
                            fixed_width  = true;
                            : radio_button {
                                key = "phat_n_option";
                                label = "Normal";
                                mnemonic = "N";
                            }
                            : radio_button {
                                key = "phat_o_option";
                                label = "Outer ";
                                mnemonic = "O";
                            }
                            : radio_button {
                                key = "phat_i_option";
                                label = "Ignore";
                                mnemonic = "I";
                            }
                        }
                        //: icon_image {
                        : image_button {
                            key         = "phat_icon_noi";
                            color        = 0;
                            height       = 3.0;
                            aspect_ratio = 1.3333;
                        }
                    }
                    : toggle {
                        label = "Exploded Hatch";
                        key = "phat_exploded";
                        mnemonic = "E";
                    }  
                } */

				spacer;
                : toggle {
                    label = "Exploded Hatch";
                    key = "phat_exploded";
                    mnemonic = "E";
                } 
				:button{
				   label = "Hatch Pattern Type";
				   key = "hat_pat";
                    mnemonic = "P";
				}
            } // end column
        } // end row
        //: boxed_column {
        : column {
            : boxed_row {
				width = 53;
                fixed_width  = true;
                //: toggle {
                //    label = "AutoScale";
                //    key = "phat_autoscale";
                //    mnemonic = "A";
                //}
                spacer;
                : edit_box {
                    key = "phat_hatscale";
                    label = "Scale" ;
                    edit_width = 3;
                    mnemonic = "S";
                }
                spacer;
                : edit_box {
                    key = "phat_hatangle";
                    label = "Angle";
                    edit_width = 3;
                    mnemonic = "g";
                }
                spacer;
                : edit_box {
                    key = "phat_hatspacing1";
                    label = "Spac1" ;
                    edit_width = 3;
                    mnemonic = "p";
                }
                spacer;
                : edit_box {
                    key = "phat_hatspacing2";
                    label = "Spac2";
                    edit_width = 3;
                    mnemonic = "p";
                }
            }

            : row {
                fixed_width  = true;
                : image_button {
                    key         = "0";
                    color        = 0;
                    width = 13;
                    aspect_ratio = 0.75;
                }
                : image_button {
                    key         = "1";
                    color        = 0;
                    width = 13;
                    aspect_ratio = 0.75;
                }
                : image_button {
                    key         = "2";
                    color        = 0;
                    width = 13;
                    aspect_ratio = 0.75;
                }
                : image_button {
                    key         = "3";
                    color        = 0;
                    width = 13;
                    aspect_ratio = 0.75;
                }
            }
        } // box column
    }
    ok_cancel; //_help;
}

