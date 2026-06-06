dcl_settings : default_dcl_settings { audit_level = 0; }
mdd :dialog{
    label="M.C Dimension Draw";
    : column {
          :column {
             :row { 
                :image_button {
                      //label = "Cross  Trim";
                      key = "mdd1";
                      width = 13;
                      height = 5;
                      }
                :image_button {
                      //label = " Tee  Trim ";
                      key = "mdd2";
                      width = 13;
                      height = 5;
                      }
                }
             :row {
                : image_button {
                      //label = "Wall  Cap";
                      key = "mdd3";
                      width = 13;
                      height = 5;
                      }
                :image_button {
                      //label = "Change  Wall";
                      key = "mdd4";
                      width = 13;
                      height = 5;
                      }
                }
             }
        :row{
            :column{
                :boxed_column { //---------------
                   label = "Bubles";
                   : edit_box {
                         label="Bub Dia";
                         key = "bub_dia";
                         mnemonic = "D";
                         edit_width=10;
                         edit_limit=10;
                         allow_accept = true;
                   }   
                   : edit_box {
                         label="Line Len";
                         key = "line_len";
                         mnemonic = "L";
                         edit_width=10;
                         edit_limit=10;
                         allow_accept = true;
                   }    
                   : row {
                       :button {
                            label    = "Bub Lay";
                            key      = "bublay";
                            mnemonic = "B";
                            edit_width = 3;
                            fixed_width = true;
                        }
                       :text {
                            //label      = ":";
                            key        = "bubla";
                            edit_width = 5;
                        }
                   }
                   /* : row {
                       :button {
                            label    = "Dim Lay";
                            key      = "dimlay";
                            mnemonic = "D";
                            edit_width = 3;
                            fixed_width = true;
                        }
                       :text {
                            //label      = ":";
                            key        = "dimla";
                            edit_width = 5;
                        }
                   }*/
                }   //------------------------- column
                //-----------------------
                //:boxed_column {
                //   label = "Dimension";
                //}
            //    --------------------------
             }   //------------------------- boxed column
             :column {
                    :boxed_column {
                         label = "Module";
                         :text{
                             label = "Module Unit :";
                             }
                         :radio_column{ //--------
                             key="module";
                             :radio_button{
                                 label="1M (=100)";
                                 key="m1";
                                 }
                             :radio_button{
                                 label="3M (=300)";
                                 key="m3";
                                 }
                         } //-------------------- radio
                    }  //--------  boxed column      
                    /*-------------------------------------             
                    :boxed_column {
                        label="Select MODE";
                        :radio_column{
                             key="select";
                             :radio_button{
                                 label="Dim select";
                                 key="DIM";
                                 }
                             :radio_button{
                                 label="Line select";
                                 key="LINE";
                                 }
                         } // radio_column
                    } //--------  boxed column
                    ---------------------------------------*/        
              }  // column
            } // row
    }
    ok_cancel;
    spacer;
}
