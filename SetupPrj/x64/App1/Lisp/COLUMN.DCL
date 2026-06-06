dcl_settings : default_dcl_settings { audit_level = 0; }
column_data:dialog{
 label="COLUMN PLAN DETAIL DRAW.";
 :row{
  :image_button{
    key="col0";
    color=0;
    width=12;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
  :image_button{
    key="col1";
    color=0;
    width=12;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
  :image_button{
    key="col2";
    color=0;
    width=12;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
 }
 :row{
  :image_button{
    key="col3";
    color=0;
    width=12;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
  :image_button{
    key="col4";
    color=0;
    width=12;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
  :image_button{
    key="col5";
    color=0;
    width=12;
    aspect_ratio=0.75;
//    fixed_width=true;
//    allow_accept=true;
  }
 }
 spacer_1;
 ok_cancel;
}

////////////////////////////////////////////////////////////////////////////////////////////////
// 
col1 : dialog {
   label = "COLUMN DRAW";
   : row
   {
      : column
      {
         : boxed_column
         {
             label = "Column Image";
			 : image
			 {
				fixed_width    = true;
				color          = 0;
				key            = "coll0"; //"col1_image";
				height         = 7.0;
				aspect_ratio   = 1.8;
				//width        = 25;
				//aspect_ratio = 1.5;
			 }
			 }
			 :button{
			  label="Column Type Select";
			  key="cod_type";
			 }
			 : boxed_column
			 {
				label = "Column Size";
				:column
				{
					: edit_box
					{
					   label = "Column_X size : ";
					   mnemonic   = "W";
					   key        = "coll1"; //"col1_width";
					   edit_width = 8;
					}
					: edit_box
					{
					   label      = "Column_Y size : ";
					   key        = "coll2"; //"col1_length";
					   mnemonic   = "L";
					   edit_width = 8;
					}
				}
				spacer;
			 
				:row {
				  : text 
				  {
					 label = "Steel Type";
					 key      = "st";
				  }
				  : radio_button
				  {
					 label    = "H";
					 key      = "h_stl"; //"col2_s_draw";
				  }
				  : radio_button
				  {
					 label    = "I";
					 key      = "i_stl"; //"col2_p_draw";
				  }
				}
				spacer;
				:column {
					: edit_box
					{
					   label      = "Steel_Web : ";
					   mnemonic   = "H";
					   key        = "coll3"; //"col1_hs_width";
					   edit_width = 8;
					}
					: edit_box
					{
					   label      = "Steel_Flag : ";
					   mnemonic   = "S";
					   key        = "coll4"; //"col1_hs_length";
					   edit_width = 8;
					}
				} //column
			 }// boxed_column
			 :boxed_row
			 {
				 //  label      = "Column Angle";
				: edit_box
				{
				   label      = "Column Angle";
				   key        = "colla1"; //"col1_length";
				   mnemonic   = "A";
				   edit_width = 8;
				}
			}
      } // end column
      : column
      {
         : boxed_column
         {
            label = "Column Layer";
            : row
            {
               :button
               {
                  label    = "Layer  Name";
                  key      = "coll6"; //"col1_l_name1";
                  mnemonic = "N";
               }
               : text
               {
                  label      = ":";
                  key        = "coll7"; //"col1_l_name2";
                  edit_width = 12;
               }
            }
            : row
            {
               :text
               {
                  label    = "Layer Color:";
               }
               : image_button
               {
                  key    = "coll8";
                  color  = 0;
                  width  = 3;
                  aspect_ratio = 0.9;
               }
               : text
               {
                  key   = "lay_text";
                  width = 8;
               }
            }
         } // end boxed_column
         
		 : boxed_row
         {
            label = "Draw Mode";
            : radio_button
			{
				label    = "Select Line";
				key      = "coll15"; //"s_draw";
				mnemonic = "S";
				width  = 12;
			}
			: radio_button
			{
				label    = "Point";
				key      = "coll14"; //"p_draw";
				mnemonic = "P";
				width  = 12;
			}
         } // end boxed_row
		 
		 : boxed_column
		 {
            label = "Draw Option";
		    :row
            {
              :toggle
              {
                 label    = "Repeat";
                 key      = "coll11"; //"repeat";
                 mnemonic = "R";
				 width  = 12;
              }
              :toggle
              {
                 label    = "Box cut";
                 key      = "coll12"; //"b_cut";
                 mnemonic = "B";
				 width  = 12;
              }
            }
            :row{
              :toggle
              {
                  label    = "Hatch Draw";
                   key      = "coll13"; //"h_draw";
                   mnemonic = "H";
              }
              : edit_box
               {
                  label      = ":";
                  key        = "hat_space"; //"f_line2";
                  edit_width = 10;
               }
            }
            : row
            {
               : toggle
               {
                  label    = "Finish Line";
                  key      = "coll16"; //"f_line1";
                  mnemonic = "F";
               }
               : edit_box
               {
                  label      = ":";
                  key        = "coll17"; //"f_line2";
                  edit_width = 10;
               }
            }
         } // end column
//         spacer_1;
//             : spacer {
//                height= 3;
//             }

         : boxed_column
         {
            label = "Column Location";
            : edit_box
            {
               label      = "Coordinate_X";
               key        = "coll18"; //"d1";
               mnemonic   = "1";
               edit_width = 8;
            }
            : edit_box
            {
               label      = "Coordinate_Y";
               mnemonic   = "2";
               key        = "coll19"; //"d2";
               edit_width = 8;
            }
         }
      } // end column
   } // end row
		 space;
         ok_cancel; //_help;
} // end dialog - col

////////////////////////////////////////////////////////////////////////

col2 : dialog {
   label = "COLUMN DRAW";
   : row
   {
//    fixed_width = true;

      : column
      {
         : boxed_column
         {
            label = "Column Image";
         : image
         {
            fixed_width = true;
            color        = 0;
            key          = "col2_0"; //"col2_image";
            height       = 7.0;
            aspect_ratio = 1.8;
            //width        = 25;
            //aspect_ratio = 1.5;
         }

         }
		 :button{
          label="Column Type Select";
          key="cod_type";
         } 
         : boxed_column
         {
            label = "Column Size";
			:row {
				: edit_box {
				   label      = "Column Diameter";
				   key        = "col2_1"; //"col2_width";
				   mnemonic   = "D";
				   edit_width = 6;
				}
			}
			spacer;
			:row {
			  : text 
			  {
				 label = "Steel Type";
			     key      = "st";
			  }
			  : radio_button
			  {
				 label    = "H";
				 key      = "h_stl"; //"col2_s_draw";
			  }
			  : radio_button
			  {
				 label    = "I";
				 key      = "i_stl"; //"col2_p_draw";
			  }
		    }
			spacer;
			:column {
				: edit_box {
				   label      = "Steel_Web : ";
				   key        = "col2_2"; //"col2_hs_width";
				   mnemonic   = "W";
				   edit_width = 6;
				}
				: edit_box {
				   label      = "Steel_Flag : ";
				   key        = "col2_3"; //"col2_hs_length";
				   mnemonic   = "L";
				   edit_width = 6;
				}
			}
         } // end boxed_column
      } // end column

      : column
      {
         : boxed_column
         {
            label = "Column Layer";
            : row
            {
//             fixed_width = true;
               :button
               {
                  label    = "Layer  Name";
                  key      = "col2_5"; //"col2_l_name1";
                  mnemonic = "N";
               }
               : text
               {
                  key        = "col2_6"; //"col2_l_name2";
                  edit_width = 10;
               }
            }
            : row
            {
             fixed_width = true;
               :text
               {
                  label    = "Layer Color:";
               }
               : image_button
               {
                  fixed_width = true;
                  key    = "col2_7";
                  width  = 3;
                  height = 0.5;
               }
               : text
               {
                  key   = "lay_text";
                  width = 8;
               }
            }
         } // end boxed_column
		 : boxed_row
		 {
            label = "Draw Mode";
			  : radio_button
			  {
				 fixed_width = true;
				 label    = "Select Line";
				 key      = "col2_14"; //"col2_s_draw";
				 mnemonic = "S";
			  }
			  : radio_button
			  {
				 fixed_width = true;
				 label    = "Point";
				 key      = "col2_13"; //"col2_p_draw";
				 mnemonic = "P";
			  }
			  //spacer_1;
		   }
         : boxed_column
         {
             label = "Draw Option";
          : row
            {
               fixed_width = true;
               :column
               {
//                fixed_width = true;
                  :toggle
                  {
                     label    = "Repeat";
                     key      = "col2_10"; //"col2_repeat";
                     mnemonic = "R";
                  }
                  :toggle
                  {
                     label    = "Box cut";
                     key      = "col2_11"; //"col2_b_cut";
                     mnemonic = "B";
                  }
               }
            } // end row
            :row
            {
               :toggle
               {
                     label    = "Hatch Draw";
                     key      = "col2_12"; //"col2_hdraw";
                     mnemonic = "H";
               }
               : edit_box
               {
                  label      =":";
                  key        = "hat_space"; //"col2_f_line2";
                  edit_width = 10;
               }
            }
            : row
            {
//             fixed_width = true;
               : toggle
               {
                  label    = "Finish Line :";
                  key      = "col2_15"; //"col2_f_line1";
                  mnemonic = "F";
               }
               : edit_box
               {
                  key        = "col2_16"; //"col2_f_line2";
                  edit_width = 10;
               }
            }
//            spacer_1;
         } // end boxed_column
//       fixed_width = true;
      } // end column
   } // end row
         ok_cancel; //_help;
} // end dialog - col


col3 : dialog {
   label = "COLUMN DRAW";
   : row
   {
//    fixed_width = true;

      : column
      {
         : boxed_column
         {
            label = "Column Image";
         : image
         {
            fixed_width = true;
            color        = 0;
            key          = "col2_0"; //"col2_image";
            height       = 7.0;
            width        = 25.5;
            aspect_ratio = 1.8;
            //aspect_ratio = 1.5;
         }

         }
		 :button{
          label="Column Type Select";
          key="cod_type";
         } 
         : boxed_column
         {
            label = "Steel Column Size";
			:row {
			  : text 
			  {
				 label = "Steel Type";
			     key      = "st";
			  }
			  : radio_button
			  {
				 label    = "H";
				 key      = "h_stl"; //"col2_s_draw";
			  }
			  : radio_button
			  {
				 label    = "I";
				 key      = "i_stl"; //"col2_p_draw";
			  }
		    }
			spacer;
			: column {	   //row
				: edit_box {
				   label      = "Steel_Web : ";
				   key        = "col2_2"; //"col2_hs_width";
				   mnemonic   = "W";
				   edit_width = 6;
				}
				: edit_box {
				   label      = "Steel_Flag : ";
				   key        = "col2_3"; //"col2_hs_length";
				   mnemonic   = "L";
				   edit_width = 6;
				}
			}
         } // end boxed_column
      } // end column

      : column
      {
         : boxed_column
         {
            label = "Column Layer";
            : row
            {
//             fixed_width = true;
               :button
               {
                  label    = "Layer  Name";
                  key      = "col2_5"; //"col2_l_name1";
                  mnemonic = "N";
               }
               : text
               {
                  key        = "col2_6"; //"col2_l_name2";
                  edit_width = 10;
               }
            }
            : row
            {
             fixed_width = true;
               :text
               {
                  label    = "Layer Color:";
               }
               : image_button
               {
                  fixed_width = true;
                  key    = "col2_7";
                  width  = 3;
                  height = 0.5;
               }
               : text
               {
                  key   = "lay_text";
                  width = 8;
               }
            }
         } // end boxed_column
		 : boxed_row
		 {
            label = "Draw Mode";
			  : radio_button
			  {
				 fixed_width = true;
				 label    = "Select Line";
				 key      = "col2_14"; //"col2_s_draw";
				 mnemonic = "S";
			  }
			  : radio_button
			  {
				 fixed_width = true;
				 label    = "Point";
				 key      = "col2_13"; //"col2_p_draw";
				 mnemonic = "P";
			  }
			  //spacer_1;
		   }
         : boxed_column
         {
             label = "Draw Option";
          : row
            {
               fixed_width = true;
               :column
               {
//                fixed_width = true;
                  :toggle
                  {
                     label    = "Repeat";
                     key      = "col2_10"; //"col2_repeat";
                     mnemonic = "R";
                  }
                  :toggle
                  {
                     label    = "Box cut";
                     key      = "col2_11"; //"col2_b_cut";
                     mnemonic = "B";
                  }
               }
            } // end row
            :row
            {
               :toggle
               {
                     label    = "Hatch Draw";
                     key      = "col2_12"; //"col2_hdraw";
                     mnemonic = "H";
               }
               : edit_box
               {
                  label      =":";
                  key        = "hat_space"; //"col2_f_line2";
                  edit_width = 10;
               }
            }
            : row
            {
//             fixed_width = true;
               : toggle
               {
                  label    = "Finish Line :";
                  key      = "col2_15"; //"col2_f_line1";
                  mnemonic = "F";
               }
               : edit_box
               {
                  key        = "col2_16"; //"col2_f_line2";
                  edit_width = 10;
               }
            }
//            spacer_1;
         } // end boxed_column
//       fixed_width = true;
      } // end column
   } // end row
         ok_cancel; //_help;
} // end dialog - col









col4 : dialog {
   label = "COLUMN DRAW";
   : row
   {
      : column
      {
         : boxed_column
         {
            label = "Column Image";
         : image
         {
            fixed_width    = true;
            color          = 0;
            key            = "coll0"; //"col1_image";
            height         = 7.0;
            aspect_ratio   = 1.8;
            //width        = 25;
            //aspect_ratio = 1.5;
         }
         }
         :button{
          label="Column Draw Type";
          key="cod_type";
         }
         : boxed_column
         {
            label = "Column Size";
			:row {
				: edit_box
				{
				   label = "Column Width  : ";
				   mnemonic   = "W";
				   key        = "coll1"; //"col1_width";
				   edit_width = 8;
				}
			/*	:image_button
				{
				   key        = "im1"; //"col1_width";
				   width	  = 2;				   fixed_width = true;
				   color      = 253; //
				}*/
			}
			:row {
				: edit_box
				{
				   label      = "Column Length : ";
				   key        = "coll2"; //"col1_length";
				   mnemonic   = "L";
				   edit_width = 8;
				}
			}
			:row {
				: edit_box
				{
				   label      = "Column Angle : ";
				   key        = "colla1"; //"col1_length";
				   mnemonic   = "A";
				   edit_width = 8;
				}
			}
			:row {
				: edit_box
				{
				   label      = "H-Stl  Width  : ";
				   mnemonic   = "H";
				   key        = "coll3"; //"col1_hs_width";
				   edit_width = 8;
				}
			}
			:row {
				: edit_box
				{
				   label      = "H-Stl  Length : ";
				   mnemonic   = "S";
				   key        = "coll4"; //"col1_hs_length";
				   edit_width = 8;
				}
			}
			:row {
				: edit_box
				{
				   label      = "H-Stl  Angle  : ";
				   mnemonic   = "T";
				   key        = "coll5"; //"col1_hs_angle";
				   edit_width = 8;
				}
			}
         } // end boxed_column
      } // end column
      : column
      {
         : boxed_column
         {
            label = "Column Layer";
            : row
            {
               :button
               {
                  label    = "Layer  Name";
                  key      = "coll6"; //"col1_l_name1";
                  mnemonic = "N";
               }
               : text
               {
                  label      = ":";
                  key        = "coll7"; //"col1_l_name2";
                  edit_width = 12;
               }
            }
            : row
            {
               :text
               {
                  label    = "Layer Color:";
               }
               : image_button
               {
                  key    = "coll8";
                  color  = 0;
                  width  = 3;
                  aspect_ratio = 0.9;
               }
               : text
               {
                  key   = "lay_text";
                  width = 8;
               }
            }
         } // end boxed_column
//         spacer_1;
//                 : spacer {
//                    height= 3;
//              }
         : boxed_column
         {
            label = "Draw Option";
            : column
            {
               : boxed_row
               {
                    : radio_button
					{
						label    = "Select Line";
						key      = "coll15"; //"s_draw";
						mnemonic = "S";
						width  = 12;
					}
					: radio_button
					{
						label    = "Point";
						key      = "coll14"; //"p_draw";
						mnemonic = "P";
						width  = 12;
					}
               }
               :row
               {
                  :toggle
                  {
                     label    = "Repeat";
                     key      = "coll11"; //"repeat";
                     mnemonic = "R";
					 width  = 12;
                  }
                  :toggle
                  {
                     label    = "Box cut";
                     key      = "coll12"; //"b_cut";
                     mnemonic = "B";
					 width  = 12;
                  }
               }
            } // end column
            :row{
              :toggle
              {
                  label    = "Hatch Draw";
                   key      = "coll13"; //"h_draw";
                   mnemonic = "H";
              }
              : edit_box
               {
                  label      = ":";
                  key        = "hat_space"; //"f_line2";
                  edit_width = 10;
               }
            }
            : row
            {
               : toggle
               {
                  label    = "Finish Line";
                  key      = "coll16"; //"f_line1";
                  mnemonic = "F";
               }
               : edit_box
               {
                  label      = ":";
                  key        = "coll17"; //"f_line2";
                  edit_width = 10;
               }
            }
         } // end boxed_column
//         spacer_1;
//             : spacer {
//                height= 3;
//             }

         : boxed_column
         {
            label = "Column Location";
            : edit_box
            {
               label      = "Coordinate of D1:";
               key        = "coll18"; //"d1";
               mnemonic   = "1";
               edit_width = 8;
            }
            : edit_box
            {
               label      = "Coordinate of D2:";
               mnemonic   = "2";
               key        = "coll19"; //"d2";
               edit_width = 8;
            }
         }
      } // end column
   } // end row
         ok_cancel; //_help;
} // end dialog - col


col5 : dialog {
   label = "COLUMN DRAW";
   : row
   {
//    fixed_width = true;

      : column
      {
         : boxed_column
         {
            label = "Column Image";
         : image
         {
            fixed_width = true;
            color        = 0;
            key          = "col2_0"; //"col2_image";
            height       = 7.0;
            aspect_ratio = 1.8;
            //width        = 25;
            //aspect_ratio = 1.5;
         }

         }
		 :button{
          label="Column Draw Type";
          key="cod_type";
         } 
         : boxed_column
         {
            label = "Column Size";
			:row {
				: edit_box {
				   label      = "Column Diameter";
				   key        = "col2_1"; //"col2_width";
				   mnemonic   = "D";
				   edit_width = 6;
				}
			}
			:row {
				: edit_box {
				   label      = "H-Stl  Width   ";
				   key        = "col2_2"; //"col2_hs_width";
				   mnemonic   = "W";
				   edit_width = 6;
				}
			}
			:row {
				: edit_box {
				   label      = "H-Stl  Length  ";
				   key        = "col2_3"; //"col2_hs_length";
				   mnemonic   = "L";
				   edit_width = 6;
				}
			}
			:row {
				: edit_box {
				   label      = "H-Stl  Angle   ";
				   key        = "col2_4"; //col2_hs_angle";
				   mnemonic   = "A";
				   edit_width = 6;
				}
			}

         } // end boxed_column
      } // end column

      : column
      {
         : boxed_column
         {
            label = "Column Layer";
            : row
            {
//             fixed_width = true;
               :button
               {
                  label    = "Layer  Name";
                  key      = "col2_5"; //"col2_l_name1";
                  mnemonic = "N";
               }
               : text
               {
                  key        = "col2_6"; //"col2_l_name2";
                  edit_width = 10;
               }
            }
            : row
            {
             fixed_width = true;
               :text
               {
                  label    = "Layer Color:";
               }
               : image_button
               {
                  fixed_width = true;
                  key    = "col2_7";
                  width  = 3;
                  height = 0.5;
               }
               : text
               {
                  key   = "lay_text";
                  width = 8;
               }
            }
         } // end boxed_column
         : boxed_column
         {
            label = "Draw Option";
			: boxed_row
		   {
			  : radio_button
			  {
				 fixed_width = true;
				 label    = "Select Line";
				 key      = "col2_14"; //"col2_s_draw";
				 mnemonic = "S";
			  }
			  : radio_button
			  {
				 fixed_width = true;
				 label    = "Point";
				 key      = "col2_13"; //"col2_p_draw";
				 mnemonic = "P";
			  }
			  //spacer_1;
		   }
           : row
            {
               fixed_width = true;
               :column
               {
//                fixed_width = true;
                  :toggle
                  {
                     label    = "Repeat";
                     key      = "col2_10"; //"col2_repeat";
                     mnemonic = "R";
                  }
                  :toggle
                  {
                     label    = "Box cut";
                     key      = "col2_11"; //"col2_b_cut";
                     mnemonic = "B";
                  }
               }
            } // end row
            :row
            {
               :toggle
               {
                     label    = "Hatch Draw";
                     key      = "col2_12"; //"col2_hdraw";
                     mnemonic = "H";
               }
               : edit_box
               {
                  label      =":";
                  key        = "hat_space"; //"col2_f_line2";
                  edit_width = 10;
               }
            }
            : row
            {
//             fixed_width = true;
               : toggle
               {
                  label    = "Finish Line :";
                  key      = "col2_15"; //"col2_f_line1";
                  mnemonic = "F";
               }
               : edit_box
               {
                  key        = "col2_16"; //"col2_f_line2";
                  edit_width = 10;
               }
            }
//            spacer_1;
         } // end boxed_column
//       fixed_width = true;
      } // end column
   } // end row
         ok_cancel; //_help;
} // end dialog - col


