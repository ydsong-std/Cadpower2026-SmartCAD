dcl_settings : default_dcl_settings { audit_level = 0; }
stair_type : dialog{
 label="STAIR TYPE SELECT";
 :row{
  :image_button{
    key="s1";
    color=0;
    width=16;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
  :image_button{
    key="s2";
    color=0;
    width=16;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
  :image_button{
    key="s3";
    color=0;
    width=16;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
 }
 :row{
  :image_button{
    key="s4";
    color=0;
    width=16;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
  :image_button{
    key="s5";
    color=0;
    width=16;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
  :image_button{
    key="s6";
    color=0;
    width=16;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
 }
 :row{
  :radio_button{
   label="Detail Plan";
   key="dp";
  }
  :radio_button{
   label="Simple Plan";
   key="sp";
  }
  :radio_button{
   label="Elevation";
   key="el";
  }
  :radio_button{
   label="Section";
   key="se";
  }
 }
 spacer_1;
 ok_cancel;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////
stair_main : dialog {
    label = "STAIR DRAW";
    : row {
       // fixed_width = true;
            : boxed_column {
                label = "Current Options";
                //fixed_width = true;
                : row {
                    fixed_width = true;
                  : column {//
					: image_button {
                        fixed_width = true;
                        key = "curr_stair";
						width		 = 22;
                        height       = 7;
                        aspect_ratio = 1.33;
                        color        = 0;
                    }
					spacer;
				    : button{
						label=" Stair Type...";
						key="select";
						//fixed_width = true;
						//fixed_width = false;
						mnemonic = "S";
					}
				  }
				  spacer_1;
				  //:space	{	width = 5;	}
				  : column {
					: column {	 //radio_column
						fixed_width = true;
						: radio_button {
							fixed_width = true;
							label = "Detail Plan";
							mnemonic = "D";
							key = "dplan";
						}
						: radio_button {
							fixed_width = true;
							label = "Simple Plan";
							mnemonic = "S";
							key = "splan";
						}
						: radio_button {
							fixed_width = true;
							label = "Elevation";
							mnemonic = "E";
							key = "elev";
						}
						: radio_button {
							fixed_width = true;
							label = "Section";
							mnemonic = "S";
							key = "sect";
						}
					}
					: row {	 //radio_
						//lable = "Dn Up"; 
						: radio_button {
							//fixed_width = true;
							label = "DN";
							key = "dn";
						}
						: radio_button {
							//fixed_width = true;
							label = "UP";
							key = "up";
						}
					}
				  }	//column
               }
            }
            : boxed_column {
                label = "General        ";
                //fixed_width = true;
                : edit_box {
                    label = "Landing Width :";
                    key   = "land_w";
                    edit_width = 5;
                    edit_limit = 4;
                    // fixed_width = true;
		    //width = 21;
                }
                : edit_box {
                    label = "Tread Width :";
                    key = "tread_w";
                    edit_width = 5;
                    edit_limit = 4;
                    // fixed_width = true;
		    //width = 21;
                }
                : edit_box {
                    label = "Tread Number :";
                    key   = "tread_n";
                    edit_width = 5;
                    edit_limit = 4;
                    // fixed_width = true;
		    // width = 21;
                }

                    : row{
                        fixed_width = true;
                        : button{
                            label="Stair Layer";
                            key="st_lay";
                        }
                        : text_part{
                            key="st_layt";
                            width=5;
                        }
                    }


            }
    }
    : row {
        : boxed_column {
           // fixed_width=true;
            : text_part {
                key = "label_text";
            }
            : row {
                : image_button {
                    key="label_type1";
                    color=0;
                    width=7;
                    height=4;
                    aspect_ratio=0.75;
                }
                : image_button {
                    key="label_type2";
                    color=0;
                    width=7;
                    aspect_ratio=0.75;
                }
                : image_button {
                    key="label_type3";
                    color=0;
                    width=7;
                    aspect_ratio=0.75;
                }
                : image_button {
                    key="label_type4";
                    color=0;
                    width=7;
                    aspect_ratio=0.75;
                }
            }
			spacer;
			: row {
				: column {
					: edit_box {
						label = "Slab Thickness:";
						key   = "slab_t";
						edit_width = 4;
						edit_limit = 4;
					  //  fixed_width = true;
					//	width = 21;
					}
					spacer;
				}
				: column {
					: edit_box {
						label = "Finish Thk1";
						key   = "slab_t1";
						edit_width = 4;
						edit_limit = 4;
					  //  fixed_width = true;
					//	width = 21;
					}
					: edit_box {
						label = "Finish Thk2";
						key   = "slab_t2";
						edit_width = 4;
						edit_limit = 4;
					  //  fixed_width = true;
					//	width = 21;
					}
				}
			}

        }
        : boxed_column {
            : toggle {
                label = "Hand-Rail";
                mnemonic = "R";
                key   = "handrail";
            }
            : row{
                fixed_width=true;
                : image_button {
                    key="handrail1";
                    color=0;
                    fixed_width = true;
                    fixed_height = true;
                    height=3;
                    width=10;
                    aspect_ratio=0.75;
                }
                : image_button {
                    key="handrail2";
                    color=0;
		fixed_width = true;
		fixed_height = true;
                    height=3;
                    width=10;
                    aspect_ratio=0.75;
                }
            }
			: column {
				: toggle {
					label = "Non-Slip";
					mnemonic = "S";
					key   = "non_slip";
				}
				 : row {
					: text_part {
						key = "tread_gt";
					}
					: edit_box {
						key   = "tread_g";
						edit_width = 4;
						edit_limit = 4;
						fixed_width = true;
					}
				}
			}
           : row{
                fixed_width=true;
                : image_button {
                    fixed_width=true;
                    key="non_slip1";
                    color=0;
					fixed_width = true;
					fixed_height = true;
                    height=3;
                    width=10;
                    aspect_ratio=0.75;
                }
                : image_button {
                    fixed_width=true;
                    key="non_slip2";
                    color=0;
					fixed_width = true;
					fixed_height = true;
                    height=3;
                    width=10;
                    aspect_ratio=0.75;
                }
            }
        }
    }
    ok_cancel;
   // errtile;
}





///////////////////////////////////////////////////////////////////////////////////////////////////////
stair_main1 : dialog {
    label = "STAIR DRAW";
    : row {
        fixed_width = true;
            : boxed_column {
                label = "Current Options";
                fixed_width = true;
                : row {
                    fixed_width = true;
                  : column {//
					: image_button {
                        fixed_width = true;
                        key = "curr_stair";
						width		 = 15;
                        height       = 4;
                        aspect_ratio = 1.33;
                        color        = 0;
                    }
                    : row{
                        fixed_width = true;
                        : button{
                            label="Layer...";
                            key="st_lay";
                        }
                        : text_part{
                            key="st_layt";
                            width=5;
                        }
                    }
				    : button{
						fixed_width = true;
						label=" Stair Type...";
						key="select";
						fixed_width = false;
						mnemonic = "S";
					}
				  }
				  : column {
					: boxed_column {	 //radio_column
						fixed_width = true;
						: radio_button {
							fixed_width = true;
							label = "Detail Plan";
							mnemonic = "D";
							key = "dplan";
						}
						: radio_button {
							fixed_width = true;
							label = "Simple Plan";
							mnemonic = "S";
							key = "splan";
						}
						: radio_button {
							fixed_width = true;
							label = "Elevation";
							mnemonic = "E";
							key = "elev";
						}
						: radio_button {
							fixed_width = true;
							label = "Section  ";
							mnemonic = "S";
							key = "sect";
						}
					}
					: boxed_row {	 //radio_
						//lable = "Dn Up"; 
						: radio_button {
							//fixed_width = true;
							label = "DN";
							key = "dn";
						}
						: radio_button {
							//fixed_width = true;
							label = "UP";
							key = "up";
						}
					}
				  }	//column
               }
            }
            : boxed_column {
                label = "General        ";
                fixed_width = true;
                : edit_box {
                    label = "Landing Width :";
                    key   = "land_w";
                    edit_width = 4;
                    edit_limit = 4;
                    fixed_width = true;
					width = 21;
                }
                : edit_box {
                    label = "Tread Width   :";
                    key = "tread_w";
                    edit_width = 4;
                    edit_limit = 4;
                    fixed_width = true;
					width = 21;
                }
                : edit_box {
                    label = "Tread Number  :";
                    key   = "tread_n";
                    edit_width = 4;
                    edit_limit = 4;
                    fixed_width = true;
					width = 21;
                }
                : row {
                    : text_part {
                        key = "tread_gt";
                    }
                    : edit_box {
                        key   = "tread_g";
                        edit_width = 4;
                        edit_limit = 4;
                        fixed_width = true;
                    }
                }
                : edit_box {
                    label = "Slab Thickness:";
                    key   = "slab_t";
                    edit_width = 4;
                    edit_limit = 4;
                    fixed_width = true;
					width = 21;
                }
            }
    }
    : row {
        : boxed_column {
            fixed_width=true;
            : text_part {
                key = "label_text";
            }
            : row {
                : image_button {
                    key="label_type1";
                    color=0;
                    width=12;
                    aspect_ratio=0.75;
                }
                : image_button {
                    key="label_type2";
                    color=0;
                    width=12;
                    aspect_ratio=0.75;
                }
            }
            : row {
                : image_button {
                    key="label_type3";
                    color=0;
                    width=12;
                    aspect_ratio=0.75;
                }
                : image_button {
                    key="label_type4";
                    color=0;
                    width=12;
                    aspect_ratio=0.75;
                }
            }
        }
        : boxed_column {
            : toggle {
                label = "Hand-Rail";
                mnemonic = "R";
                key   = "handrail";
            }
            : row{
                fixed_width=true;
                : image_button {
                    key="handrail1";
                    color=0;
                    width=12;
                    aspect_ratio=0.75;
                }
                : image_button {
                    key="handrail2";
                    color=0;
                    width=12;
                    aspect_ratio=0.75;
                }
            }
            : toggle {
                label = "Non-Slip";
                mnemonic = "S";
                key   = "non_slip";
            }
            : row{
                fixed_width=true;
                : image_button {
                    fixed_width=true;
                    key="non_slip1";
                    color=0;
                    width=12;
                    aspect_ratio=0.75;
                }
                : image_button {
                    fixed_width=true;
                    key="non_slip2";
                    color=0;
                    width=12;
                    aspect_ratio=0.75;
                }
            }
        }
    }
    ok_cancel;
   // errtile;
}
