  fot : dialog {
    label = "FOOTING DRAW";
    : row {
        fixed_width = true;
        : column {
            : boxed_column {
                label = "Footing Image";
                : image_button {
                   // fixed_width = true;
                    color        = 0;
                    key          = "fot_image";
                   // width       = 25.0;
                    height       = 8.0;
                    aspect_ratio = 1.8;
                }
            }
            : boxed_column {
                label = "Footing Size";
				: column  {
					: edit_box {
					    label      = "Footing_X size";
						mnemonic   = "H";
						key        = "fot_h_foot";
						edit_width = 8;
					}
					: edit_box {
					    label      = "Footing_Y size";
						mnemonic   = "V";
						key        = "fot_v_foot";
						edit_width = 8;
					}
				}
				spacer;
				: column  {
					: edit_box {
					    label      = "Column_X size";
						mnemonic   = "L";
						key        = "fot_h_colu";
						edit_width = 8;
					}
					: edit_box {
					    label      = "Column_Y size";
						mnemonic   = "e";
						key        = "fot_v_colu";
						edit_width = 8;
					}
				}
            } // end boxed_column
            : boxed_column {
                label = "Pile Size";
                : edit_box {
                    label      = "Pile Diameter";
                    mnemonic   = "P";
                    key        = "fot_p_size";
                    edit_width = 8;
                }								                
                : edit_box {
                    label      = "Pile_X number";
                    mnemonic   = "i";
                    key        = "fot_p_nx";
                    edit_width = 8;

                }
                : edit_box {
                    label      = "Pile_Y number";
                    mnemonic   = "t";
                    key        = "fot_p_ny";
                    edit_width = 8;
                }
            } // end boxed_column
        } // end column
        : column {
            : boxed_column {
                label = "Footing Layer";
                : row {
                    : button {
                        label    = "Layer Name";
                        key      = "fot_l_name1";
                        mnemonic = "N";
                    }
                    : text {
                        key        = "fot_l_name2";
                        edit_width = 10;         

                    }
                }
                : row {
                    :text{
                       label = "Color :";
                    }
                    : image_button {
                        key    = "fot_lay_image";
                        color  = 0;
                        width  = 3;
                        aspect_ratio = 0.9;
                    }
                    : text {
                        key   = "fot_lay_text";
                        width = 8;
                    }
                }
            } // end boxed_column

			spacer;
				: boxed_row {
					label = "Draw Mode";
                    : radio_button {
                        label    = "Point";
                        key      = "fot_p_draw";
                        mnemonic = "o";
                    }
                    : radio_button {
                        label    = "Select Line";
                        key      = "fot_s_draw";
                        mnemonic = "S";
                    }
                } // end boxed_row
				: boxed_row {
					label = "Draw Option";
                    : toggle {
                        label    = "Repeat";
                        key      = "fot_repeat";
                        mnemonic = "R";
                    }
                    : toggle {
                        label    = "Box Cut";
                        key      = "fot_b_cut";
                        mnemonic = "B";
                    }
				}
            : boxed_column {
                label = "Footing Location";
                : edit_box {
                    label      = "Coordinate_X :";
                    mnemonic   = "X";
                    key        = "fot_d1";
                    edit_width = 4;
                }
                : edit_box {
                    label      = "Coordinate_Y :";
                    mnemonic   = "Y";
                    key        = "fot_d2";
                    edit_width = 4;
                }
            }
        } // end column
    } // end row
     ok_cancel; //_help;
} // end dialog - col



















//////////////////////////////////////////////////////////////////////////////////////////////////////
//
fot1 : dialog {
    label = "FOOTING DRAW";
    fixed_width = true;
    : row {
        fixed_width = true;
        : column {
            : boxed_column {
                label = "Footing Image";
                : image_button {
                    fixed_width = true;
                    color        = 0;
                    key          = "fot_image";
                    height       = 8.0;
                    aspect_ratio = 1.8;
                }
            }
            : boxed_column {
                label = "Footing Size";
                : edit_box {
                    label      = "Horizontal Length ";
                    mnemonic   = "H";
                    key        = "fot_h_foot";
                    edit_width = 8;
                }
                : edit_box {
                    label      = "Vertical Length   ";
                    mnemonic   = "V";
                    key        = "fot_v_foot";
                    edit_width = 8;
                }
            }
            : boxed_column {
                label = "Column Size";
                : edit_box {
                    label      = "Horizontal Length ";
                    mnemonic   = "L";
                    key        = "fot_h_colu";
                    edit_width = 8;
                }
                : edit_box {
                    label      = "Vertical Length   ";
                    mnemonic   = "e";
                    key        = "fot_v_colu";
                    edit_width = 8;
                }
            } // end boxed_column
            : boxed_column {
                label = "Pile Size";
                : edit_box {
                    label      = "Pile Diameter     ";
                    mnemonic   = "P";
                    key        = "fot_p_size";
                    edit_width = 8;
                }
            } // end boxed_column
        } // end column
        : column {
            fixed_width = true;
            : boxed_column {
                label = "Footing Layer";
                : row {
                    : button {
                        label    = "Layer Name";
                        key      = "fot_l_name1";
                        mnemonic = "N";
                    }
                    : text {
                        key        = "fot_l_name2";
                        edit_width = 10;

                    }
                }
                : row {
                    :text{
                       label = "Color :";
                    }
                    : image_button {
                        key    = "fot_lay_image";
                        color  = 0;
                        width  = 3;
                        aspect_ratio = 0.9;
                    }
                    : text {
                        key   = "fot_lay_text";
                        width = 8;
                    }
                }
            } // end boxed_column
            : boxed_column {
                label = "Draw Option";
                : row {
                    : column {
                        : toggle {
                            label    = "Repeat";
                            key      = "fot_repeat";
                            mnemonic = "R";
                        }
                        : toggle {
                            label    = "Box Cut";
                            key      = "fot_b_cut";
                            mnemonic = "B";
                        }
                    }
                    : column {
                        : radio_button {
                            label    = "Point";
                            key      = "fot_p_draw";
                            mnemonic = "o";
                        }
                        : radio_button {
                            label    = "Select Line";
                            key      = "fot_s_draw";
                            mnemonic = "S";
                        }
                    }
                } // end row
            } // end boxed_column
            : boxed_column {
                label = "Plie Number";
                : edit_box {
                    label      = "Horizontal Number";
                    mnemonic   = "i";
                    key        = "fot_p_nx";
                    edit_width = 4;

                }
                : edit_box {
                    label      = "Vertical Number  ";
                    mnemonic   = "t";
                    key        = "fot_p_ny";
                    edit_width = 4;
                }
            }
            : boxed_column {
                label = "Footing Location";
                : edit_box {
		           label      = "Coordinate_X";
                    mnemonic   = "X";
                    key        = "fot_d1";
                    edit_width = 4;
                }
                : edit_box {
	               label      = "Coordinate_X";
                    mnemonic   = "Y";
                    key        = "fot_d2";
                    edit_width = 4;
                }
            }
        } // end column
    } // end row
     ok_cancel; //_help;
} // end dialog - col

